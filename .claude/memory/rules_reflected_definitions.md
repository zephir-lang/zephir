---
name: Checking a Change to Reflected Definitions
description: a change to what buildFromReflection() produces is checked by the characterization tests, a sweep over every internal class, and a diff -r of the stub ext/ tree; the ext/ diff misses the constant fold path
type: rules
---

A change to reflected-definition output is checked three ways:
1. `tests/Zephir/Class/Definition/BuildFromReflectionCharacterizationTest.php`, which pins what call sites read.
2. A before/after sweep over every internal class definition on the PHP versions in CI.
3. `php zephir fullclean && php zephir generate` of the stub extension before and after, compared with `diff -r` (see [[reference_stub_generate_env]]).

**Why:** each catches what the others miss. The stub extension never folds a bundled bool or float constant into its own declarations, so the `ext/` diff cannot see the constant fold path; that path needs its own generated-C regression tests.
