---
name: Stub Extension Generate Environment
description: generating the stub extension needs the psr 1.2.0 and mysqli extensions loaded
type: reference
---

`php zephir generate` of the stub extension needs `psr` 1.2.0 and `mysqli` loaded. On a `php:8.3` image: `pecl install psr-1.2.0`, `docker-php-ext-enable psr`, and `docker-php-ext-install mysqli pdo_mysql`. Build images under the `rancher-desktop` docker context.

The `php:8.0-cli` image needs apt pointed at archive.debian.org, and the stub images also need the `zip` and `gmp` extensions. Image names in use: `zephir-plan-php80`, `zephir-plan-php83`, `zephir-plan-php85`.
