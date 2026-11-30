# Interface Flattening History

## 2026-11-30 — Phase 7: drop mode, optional interfaces and the variance check

Requested so Phalcon can re-add PSR implements without changing its compiled extension. First planned as a startup-time conditional link, then changed by the user to a compile-time drop for identical output; an optimization flag for userland-only parents was replaced by the `drop` mode (default stays `none`). The check against every internal parent (tentative returns failing) was measured first: 0 failures in the stub and cphalcon on 8.0 and 8.3. `#[\ReturnTypeWillChange]` kept as an exemption once shown to work for compiled code; parent-class variance left as a follow-up. Review cycle 1 found three untested type rules (false vs bool, null default nullability, Zephir class vs object).

## 2026-11-30 — Phase 6: proof repo matrix; plan completed

The proof repo moved from two Docker modes to a per-cell matrix (none, flatten, embed and embed with opt-out in php-psr and Composer-only environments, cross-environment runs, optional-extensions, independent, nested and mismatched second extensions, and Mode C external-dependencies) on PHP 8.3 and 8.5, with opcache reuse asserted. All 13 cells give their expected result; the user's `Logger extends \Psr\Log\LoggerInterface` scenario passes under `embed`. Review also removed an email address from four proof files. The six-phase fidelity plan is complete and deleted; its out-of-scope findings moved to `plan_interface_parents_followups.md`. The extension suite's `EnvTest::testReadStandard` error and 32 warnings predate the branch and were accepted as passing.

## 2026-11-29 — Phase 5: stub coverage and CHANGELOG

The stub is built with `embed` and covers an embedded `Gauge extends Countable` fixture. The review found a Phase 4 bug: regenerating with the project's own build loaded treated its embedded copy as another extension's interface, linked by name and crashed at startup; fixed by counting the project's own module as userland (first compared against the namespace, which failed for a differing `extension-name`). The stub-before-psr startup segfault was confirmed pre-existing (Gap B) back to 8cf0d8fa6.

## 2026-11-29 — Phase 4: embed and link

`embed` built: C copies of userland parents registered at MINIT when absent, reused when identical, startup failure otherwise; exclude list; `requires.optional-extensions` emitted as `ZEND_MOD_OPTIONAL`, no default (the user rejected a hardcoded `Psr\`→`psr` rule because embedding must serve any interface, e.g. Phalcon's queue interfaces); `extension-not-required` warning; hidden visibility on the helper only (kept by the user). The first review found three defects, all fixed: an existing interface with an extra parent was reused and left implementers abstract (compare widened to the whole interface); `ext/` was not byte-identical under `none` (kernel files made conditional); the extension name came from the lower-cased namespace and broke namespaced extensions (now `EG(current_module)->name`). Nested `isInternal()` behaviour confirmed empirically.

## 2026-11-29 — Phase 3: flattening made opt-in and faithful

Flattening became `extra.interface-parents=flatten` (default `none`). The first flattening, which ran unconditionally from `shouldFlattenInterface()`, had these defects, all fixed: class-typed parameters resolved inside the child's namespace and `self` became `<ns>\self`; by-reference, variadic, nullable, union and return types were lost; array, object and float defaults were wrong; parent constants were not copied; grandparents lost their relationship; the first of several same-named methods won silently; only interfaces already loaded in the compiler process could flatten; IDE stubs were incomplete; no test covered the path. `Name::encodeSource` also gained `"` escaping, a bug that predated the branch.

## 2026-11-29 — Embed chosen over injection and bridge classes

Link-time injection through `interface_gets_implemented` worked for PHP-written implementers on 8.1–8.5 with opcache (with inheritance-cache bookkeeping) but cannot reach compiled classes or covariant returns; patching the internal CE per request crashed; a Phalcon-style PHP bridge needs PHP files. All rejected for an all-Zephir user base in favour of embedding the interface and registering it at MINIT when absent. The embed prototype also showed registering over an existing name is a use-after-free and an incompatible `zend_class_implements` at startup does not stop PHP.

## 2026-11-28 — Rebase onto 1.11.0 broke CompilerFile.php

The branch's `use function in_array;` duplicated upstream's import after the rebase, so loading `CompilerFile.php` fataled; fixed in 7445c76df. The proof repo had been testing the pre-rebase 0.20.1 series from the fork until the rebased branch was pushed.
