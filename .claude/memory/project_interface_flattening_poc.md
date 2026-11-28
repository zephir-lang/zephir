---
name: Interface Flattening POC Branch
description: poc/interface-flattening flattens a userland (Composer-only) parent interface's methods into a Zephir interface instead of referencing its CE; how the rule works, its known defects and gaps
type: domain
---

Branch `poc/interface-flattening` (rebased on `upstream/development`, 1.11.0; pushed to the
`origin` fork, github.com/twistersfury/zephir) changes what Zephir emits for a Zephir
`interface X extends Y` when Y is not available as `.zep` through `external-dependencies`
but is reflectable at compile time. `CompilerFile::checkDependencies()` then asks
`shouldFlattenInterface()`:

- `ReflectionClass(Y)->isInternal()` is `true`: Y's CE was registered by C code (a C
  extension such as php-psr, or PHP core/SPL), so it is guaranteed at runtime. Zephir keeps
  `zend_class_implements(x_ce, 1, zephir_get_internal_ce(SL("y")))`.
- `false`: only userland PHP (e.g. Composer's `psr/log`) declared Y, so its CE may not exist
  at MINIT. Y's methods are copied into X's method table and no CE reference is emitted.

`isInternal()` is the discriminator; a namespace or extension-name allowlist is wrong
(php-psr's extension name is `psr`), and `interface_exists()` alone is wrong because Zephir's
own `monolog/monolog` dependency loads `Psr\Log\LoggerInterface` during Zephir's bootstrap
whether or not php-psr is present.

The companion proof repo is [[reference-zephir-interface-poc]].

## Known defects of the flattening (confirmed by compile + runtime checks)

The flattened signatures are lossy, so a correctly written PHP implementer of Y's contract
can fail to load against X:

- class-typed parameters lose their leading backslash and resolve inside X's namespace
  (`\Edge\Other` becomes `Poc\Edge\Other`); `self` becomes `<ns>\self`
- by-reference and variadic parameters are dropped; nullable-without-default loses `?`;
  union types become untyped; return types are never copied
- array defaults collapse to `[]`, object defaults to `null`, floats pass through `(string)`
- Y's constants are not copied, so `X::FOO` fails to compile
- grandparents lose their formal relationship, internal ones (`\Countable`) included
- with several parents, the first method of a name wins silently
- flattening only fires for interfaces already loaded in the compiler process:
  `Compiler::isBundledInterface()` is `interface_exists($fqn, false)`, so a PSR-4-only
  interface fails with "Cannot locate interface"; psr/log works only because monolog loaded it
- IDE stubs of flattened methods lack `public`, `static`, return types, by-ref and variadic
- no test in the repo exercises the flatten path

## Mode B has no PSR relationship

With flattening, `Poc\Logger` has no interfaces at runtime, so an implementer is not
`instanceof Psr\Log\LoggerInterface` and a parameter typed with it throws `TypeError`.
PHP's `instanceof` scans each class's own flattened `interfaces[]` list, which is copied
from its interfaces when the class links, so patching the compiled interface's CE later
never reaches already-linked classes and breaks under opcache's inheritance cache.
A handler on `ce->interface_gets_implemented` that autoloads Y and calls
`zend_do_implement_interface()` on the linking userland class works on PHP 8.1-8.5 with and
without opcache, provided it records the dependency in opcache's inheritance cache; it cannot
reach compiled implementers or make X itself a subtype of Y (covariant returns still fail).

## Gaps outside the flatten path

- **Gap A:** `class Foo implements Y` (Y userland, not in `external-dependencies`) still emits
  `zend_class_implements()` against Y's CE. In Mode B loading the extension segfaults at
  MINIT: `zephir_get_internal_ce()` (`kernel/main.c`) calls `zend_error(E_ERROR)` before a
  bailout context exists. A catchable exception is impossible at MINIT; the reachable
  improvement is a clean fatal with a clearer message.
- **Gap B:** `isInternal()` reflects the compile environment. Compiling with php-psr and
  running without it segfaults the same way. Accepted by the user as inherent.

## `external-dependencies` and Phalcon's casing

`Compiler::locateExternalClassFile()` tries the FQN's exact casing and a fully lowercased
path. Phalcon's tree uses a lowercase root with PascalCase sub-paths
(`phalcon/Di/InitializationAwareInterface.zep`), which neither matches, so
`external-dependencies` never engages for `Phalcon\*` sub-namespaced classes and Zephir
falls back to the reflection path. That casing miss shields two defects:

- `Expression\PropertyAccess::compile()` validates properties only when `isClass()` succeeds;
  once it does, Phalcon's magic properties (`config->listeners`) fail with
  `classDoesNotHaveProperty`. Accessing through a variable name (`let key = "x"; ->{key}`)
  bypasses the check; `->{"x"}` does not do so reliably.
- `generateClassHeadersPost()` emits `#include`/`extern` only for `class` definitions, so an
  interface extending an external-dependency interface fails the C compile with
  `'phalcon_di_initializationawareinterface_ce' undeclared`.

A casing fix alone would therefore break every Phalcon-convention project; it needs both
defects fixed with it.
