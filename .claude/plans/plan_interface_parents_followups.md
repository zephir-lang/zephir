---
name: Interface-Parents Follow-ups
description: defects and gaps found while building extra.interface-parents that are outside its scope; each needs its own change
type: plan
---

Each item is independent; pick one, reproduce it, and plan it on its own.

- Global arg-info gaps for ordinary Zephir methods: a single `object`/`callable` parameter is untyped, a class-typed variadic loses its class, the stub renders `callable|string` as `string`
- `zephir_get_internal_ce()` clean fatal instead of the MINIT crash, for any remaining case
- `Method::setReturnTypes()` checks `['cast']['collection']` (Method.php:4273), which the parser never sets
- Class-typed return types produce a `nonexistent-class` warning on chained calls when the returned interface is not loaded at compile time
- The generate cache does not track configuration: changing `extra.interface-parents` (or an optimization flag) in an existing project needs `zephir fullclean`
- On PHP 8.0 a Zephir class whose return type narrows to another Zephir class (`Dial::copy() -> <GI>` over `G::copy() -> <G>`) segfaults at startup: the inheritance check in `zend_class_implements` looks the narrowed type up by name during MINIT. Independent of embedding; Phase 5 covers covariance with a PHP implementer
- Generating a project with its own build loaded turns its own classes into `zephir_get_internal_ce()` calls (14 stub files), and an incremental `make` after that regenerate fails; present since before 8cf0d8fa6
- A mixed-case `extension-name` (e.g. `TF_Shared`) fails at the first `make`; not traced, likely pre-existing
- Configuration validation errors print as an uncaught `Zephir\Exception` with a stack trace, like a `config.json` syntax error; a clean message would be friendlier
- The variance check covers internal parent interfaces only: a Zephir class overriding an internal parent class's method (`class C extends \\ArrayIterator` with `offsetGet(string key)`) compiles, then PHP fails at startup with "must be compatible" (exit 255). Extending the check needs cphalcon's results measured first
- `SignatureTypes::getDeclaredReturnType` has two untested branches (the `||` guard and `[] === $atoms`): mutants there survive
