---
name: Interface Flattening POC Branch
description: poc/interface-flattening's extra.interface-parents setting (none|flatten|embed|drop), extra.optional-interfaces, the internal-parent variance check for Zephir code whose parent interface only userland PHP declares; the embed design, Gaps A and B, and the Phalcon casing shield
type: domain
---

Branch `poc/interface-flattening` (on `upstream/development`, 1.11.0; pushed to the `origin`
fork, github.com/twistersfury/zephir) handles a Zephir interface or class whose parent
interface Y is not available as `.zep` through `external-dependencies` and is declared only
by userland PHP (e.g. Composer's `psr/log`). The proof repo is [[reference-zephir-interface-poc]].

**Userland vs internal:** `ReflectionClass(Y)->isInternal()`. `true` means C code registered
Y (php-psr, PHP core), so its CE exists at MINIT and Zephir links it directly. Not a namespace
or extension-name allowlist (php-psr's extension name is `psr`), and not `interface_exists()`
alone: Zephir's own `monolog/monolog` dependency loads `Psr\Log\LoggerInterface` during
Zephir's bootstrap.

## `extra.interface-parents`

String setting beside `extra.indent`, from `config.json` or `--interface-parents=<mode>`,
validated when `Config` is built and after CLI parsing:

- **`none`** (default): upstream's behaviour, a direct `zend_class_implements()` against Y's CE.
- **`flatten`**: `InterfaceFlattener` copies Y's methods and constants into X with exact
  signatures through the reflection converters. Userland ancestors flatten transitively,
  internal ones stay implemented, incompatible duplicates and by-reference parameters fail
  compilation naming the method, Y is found through the autoloader, and IDE stubs show full
  signatures. X has no formal relationship to Y, so X's implementers are not `instanceof Y`.
- **`embed`**: see below. `extra.interface-parents-exclude` lists names that fall back to
  `flatten`; a class implementing an excluded name fails compilation.
- **`drop`**: every parent that only userland provides at compile time is removed from the
  definition's parent list (`OptionalInterfaces`, at the start of
  `CompilerFile::checkDependencies`) before anything reads it, with its ancestors. The generated
  C equals that of the source without the parent. Each removal warns `optional-interface-dropped`.

`extra.optional-interfaces` lists parents that may be absent at compile time; in every mode a
listed absent name is dropped the same way, an unlisted one fails. Internal, Zephir and
external-dependency parents are never dropped. Zephir's own Monolog declares
`Psr\Log\LoggerInterface` during startup, so that name is never absent: only `drop` removes it.

**Variance check:** in every mode, each method of a Zephir interface or class is checked
against its internal parent interfaces by PHP's inheritance rules (`VarianceChecker`); a
mismatch fails compilation. See [[rules_zephir_internal_parent_variance]].

## Embed design

A compiled class links at MINIT, before any userland interface exists, so Y itself has to
exist at MINIT. Zephir generates a C copy of each userland interface the code extends or
implements, plus its userland ancestors, under its real name. At MINIT a kernel helper looks
the name up (aliases included):
- absent: register the copy;
- present and an exact signature match: reuse it;
- present and incompatible: fail module startup, naming the interface, method and extensions.

It never registers over an existing entry, then links with `zend_class_implements`.
Compiled implementers, covariant returns and third-party PHP code typed Y all work, and
Composer's copy never autoloads. The copy keeps real return types, so it behaves like the
compile-time psr/log. Embedding applies to every userland parent, with an opt-out list whose
names fall back to `flatten`. An interface internal at compile time is linked and never
embedded, because reflection then shows php-psr's psr/log 1 signatures under `PsrExt\…`.
The Zephir interface keeps its own copied methods, so a signature mismatch is reported on it
alone. Embedded C symbols are prefixed with the extension name, the kernel helper
`zephir_embed_interface` (`kernel/embed.c`) is `visibility("hidden")` so each extension calls its
own copy, and it names the extension from `EG(current_module)->name`.

**Load order:** `requires.optional-extensions` lists extensions that may provide an embedded
interface at runtime; each becomes `ZEND_MOD_OPTIONAL` so it starts first and the copy is reused.
Nothing is listed by default. A project embedding `Psr\` names lists `psr` (php-psr's alias
registration fails silently when the name is taken); one embedding Phalcon interfaces lists
`phalcon` (upstream-Zephir extensions register over an existing name, freeing the copy).

**Nested extensions:** compiling an inner extension with the outer one loaded, the outer's
embedded copy reflects as internal with `getExtensionName()` naming the outer extension, so the
inner one links by name and embeds nothing. Linking to a non-core extension's interface warns
`extension-not-required` unless `requires.extensions` lists that extension.

Link-time injection (`interface_gets_implemented`) and PHP bridge classes are rejected: they
only help PHP-written implementers, and the user's systems are entirely compiled Zephir.

## Gaps outside these modes

- **Gap A:** under `none`, `class Foo implements Y` emits `zend_class_implements()` against
  Y's CE; without Y at MINIT the extension segfaults, because `zephir_get_internal_ce()`
  (`kernel/main.c`) calls `zend_error(E_ERROR)` before a bailout context exists. A catchable
  exception is impossible at MINIT. `embed` covers it.
- **Gap B:** compiling with php-psr and running without it fails the same way. Accepted as
  inherent.

## `external-dependencies` and Phalcon's casing

`Compiler::locateExternalClassFile()` tries the FQN's exact casing and a fully lowercased
path. Phalcon's tree uses a lowercase root with PascalCase sub-paths
(`phalcon/Di/InitializationAwareInterface.zep`), which neither matches, so
`external-dependencies` never engages for `Phalcon\*` sub-namespaced classes. That miss
shields two defects:

- `Expression\PropertyAccess::compile()` validates properties only when `isClass()` succeeds;
  once it does, Phalcon's magic properties (`config->listeners`) fail with
  `classDoesNotHaveProperty`. Accessing through a variable name (`let key = "x"; ->{key}`)
  bypasses the check; `->{"x"}` does not do so reliably.
- `generateClassHeadersPost()` emits `#include`/`extern` only for `class` definitions, so an
  interface extending an external-dependency interface fails the C compile with
  `'phalcon_di_initializationawareinterface_ce' undeclared`.

A casing fix alone would break every Phalcon-convention project; it needs both defects fixed
with it.
