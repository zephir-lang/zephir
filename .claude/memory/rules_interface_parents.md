---
name: Interface-Parents Implementation Rules
description: generate cache ignores config, bare CLI flags become true, flattened-method changes gated on Method::isFlattened(), lazily autoloaded fixtures live in Fixture/Flatten/Lazy, and arginfo macro differences between PHP 8.0 and 8.1+
type: rules
---

- **Generate cache ignores configuration.** Changing `interface-parents` or an optimization flag in an existing project needs `zephir fullclean` before `generate`.
- **Bare CLI flags become `true`.** `Config` turns `--name` without a value into `true`, so a string setting must reject `true`.
- **Gate on `Method::isFlattened()`.** Arginfo and stub changes for flattened methods are never global. Flattened methods are not `isBundled`, so call sites check their argument counts.
- **Lazy fixtures.** The Zephir suite loads every `.php` under `tests/Zephir`, so a fixture that must be autoloaded lazily goes in `tests/Zephir/Fixture/Flatten/Lazy`, excluded in `phpunit.xml.dist`.
- **Arginfo on PHP 8.0.** 8.0 headers lack `ZEND_ARG_VARIADIC_OBJ_TYPE_MASK`, and `_ZEND_ARG_INFO_FLAGS` takes 2 arguments on 8.0 and 3 from 8.1. Variadic union arginfo needs a `#if PHP_VERSION_ID >= 80100` fallback, and generated arginfo must be compiled on 8.0 to catch a break.

**Why:** each one produced a passing suite with broken generated code until checked with a real compile.
