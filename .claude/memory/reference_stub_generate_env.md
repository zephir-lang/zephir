---
name: Stub Extension Generate Environment
description: generating the stub extension needs the psr 1.2.0 and mysqli extensions loaded
type: reference
---

`php zephir generate` of the stub extension needs `psr` 1.2.0 and `mysqli` loaded. On a `php:8.3` image: `pecl install psr-1.2.0`, `docker-php-ext-enable psr`, and `docker-php-ext-install mysqli pdo_mysql`. Build images under the `rancher-desktop` docker context.
