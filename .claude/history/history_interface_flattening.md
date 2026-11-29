# Interface Flattening History

## 2026-11-29 — Phase 3: flattening made opt-in and faithful

Flattening became `extra.interface-parents=flatten` (default `none`). The first flattening, which ran unconditionally from `shouldFlattenInterface()`, had these defects, all fixed: class-typed parameters resolved inside the child's namespace and `self` became `<ns>\self`; by-reference, variadic, nullable, union and return types were lost; array, object and float defaults were wrong; parent constants were not copied; grandparents lost their relationship; the first of several same-named methods won silently; only interfaces already loaded in the compiler process could flatten; IDE stubs were incomplete; no test covered the path. `Name::encodeSource` also gained `"` escaping, a bug that predated the branch.

## 2026-11-29 — Embed chosen over injection and bridge classes

Link-time injection through `interface_gets_implemented` worked for PHP-written implementers on 8.1–8.5 with opcache (with inheritance-cache bookkeeping) but cannot reach compiled classes or covariant returns; patching the internal CE per request crashed; a Phalcon-style PHP bridge needs PHP files. All rejected for an all-Zephir user base in favour of embedding the interface and registering it at MINIT when absent. The embed prototype also showed registering over an existing name is a use-after-free and an incompatible `zend_class_implements` at startup does not stop PHP.

## 2026-11-28 — Rebase onto 1.11.0 broke CompilerFile.php

The branch's `use function in_array;` duplicated upstream's import after the rebase, so loading `CompilerFile.php` fataled; fixed in 7445c76df. The proof repo had been testing the pre-rebase 0.20.1 series from the fork until the rebased branch was pushed.
