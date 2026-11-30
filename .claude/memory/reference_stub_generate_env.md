---
name: Stub Extension Generate Environment
description: generating the stub extension needs the psr 1.2.0 and mysqli extensions loaded; the stub builds with embed, loads after psr, and ext/ comparisons need cache slots normalised
type: reference
---

`php zephir generate` of the stub extension needs `psr` 1.2.0 and `mysqli` loaded. On a `php:8.3` image: `pecl install psr-1.2.0`, `docker-php-ext-enable psr`, and `docker-php-ext-install mysqli pdo_mysql`. Build images under the `rancher-desktop` docker context.

The `php:8.0-cli` image needs apt pointed at archive.debian.org, and the stub images also need the `zip` and `gmp` extensions. Image names in use: `zephir-plan-php80`, `zephir-plan-php83`, `zephir-plan-php85`.

The root `config.json` builds the stub with `extra.interface-parents: embed`, so tests that read the root config see `embed`. Its fixture `tests/Zephir/Fixture/Embed` is excluded from the Zephir suite, and `stub/embed` only generates under `embed`: a `none` comparison leaves `stub/embed` out. With `embed`, `messageinterfaceex.zep` warns `extension-not-required` naming psr.

A test container loads stub after psr (a `zz-` ini prefix): the `stub/integration/psr` classes segfault at startup when psr isn't loaded first (Gap B).

Comparing two generated `ext/` trees needs the cache-slot numbers in `_cached(...)`, `zephir_property_assign_op(...)` and `zephir_property_incdec(...)` normalised; adding a class shifts the slots of every later one.
