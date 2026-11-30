---
name: Interface-Parents Implementation Rules
description: generate cache ignores config, bare CLI flags become true, flattened-method changes gated on Method::isFlattened(), lazily autoloaded fixtures live in Fixture/Flatten/Lazy, arginfo macro differences between PHP 8.0 and 8.1+, the core-extension test exceptions, conditional embed kernel files and the reuse compare
type: rules
---

- **Generate cache ignores configuration.** Changing `interface-parents` or an optimization flag in an existing project needs `zephir fullclean` before `generate`.
- **Bare CLI flags become `true`.** `Config` turns `--name` without a value into `true`, so a string setting must reject `true`. CLI options reach only `extra.*` keys, so `requires.*` settings (`extensions`, `optional-extensions`) are set in config.json only.
- **Gate on `Method::isFlattened()`.** Arginfo and stub changes for flattened methods are never global. Flattened methods are not `isBundled`, so call sites check their argument counts.
- **Lazy fixtures.** The Zephir suite loads every `.php` under `tests/Zephir`, so a fixture that must be autoloaded lazily goes in `tests/Zephir/Fixture/Flatten/Lazy`, excluded in `phpunit.xml.dist`.
- **Arginfo on PHP 8.0.** 8.0 headers lack `ZEND_ARG_VARIADIC_OBJ_TYPE_MASK`, and `_ZEND_ARG_INFO_FLAGS` takes 2 arguments on 8.0 and 3 from 8.1. Variadic union arginfo needs a `#if PHP_VERSION_ID >= 80100` fallback, and generated arginfo must be compiled on 8.0 to catch a break.
- **Core-extension test.** `ReflectionExtension::getVersion() === PHP_VERSION` identifies extensions bundled with PHP except dom (`20031129`), mysqlnd and zip, which are listed as exceptions for the `extension-not-required` warning.
- **Embed kernel files are conditional.** `kernel/embed.{c,h}` are copied into `ext/kernel` and listed in the build files only when the extension embeds, and removed otherwise, so `none` output stays byte-identical to upstream. Check a kernel change under both modes.
- **The reuse compare covers the whole interface:** methods in both directions including inherited ones, constants by value, and the parent set. Parameters compare only by whether a default exists, not its value or the parameter names.
- **The project's own module counts as userland.** With a build of the project loaded, its embedded copies reflect as internal from its own module. `EmbedPolicy::isInternal()` compares against `Config::getExtensionFileName()` lower-cased, which is PHP's module name; `EmbedPolicy::getExtensionName()` is only the C-symbol and Embedded-namespace prefix. A regenerate with the build loaded drops the embedded copy's docblocks, so compare its C ignoring comments.
- **Dropping happens first.** `OptionalInterfaces` runs at the start of `CompilerFile::checkDependencies`, before every reader of the parent list; with `none` and an empty `optional-interfaces` it makes no class lookups. Each drop test needs its own lazy fixture, since a name loaded by an earlier test is no longer absent.
- **Settings validation lives in `Zephir\Config\InterfaceSettingsValidator`**, built by `Config` in its constructor and in `fromServer()`. `Config` sits at Sonar's 20-method limit, so a new setting's validation goes in the validator.

**Why:** each one produced a passing suite with broken generated code until checked with a real compile.
