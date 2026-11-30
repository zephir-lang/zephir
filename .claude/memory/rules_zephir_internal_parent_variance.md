---
name: Internal-Parent Variance Check
description: how VarianceChecker reads Zephir and parent types, what it skips, and its ReturnTypeWillChange exemption
type: rules
---

`VarianceChecker` compares each Zephir method with the internal parent interface's `ReflectionMethod` by PHP's rules:
contravariant parameters (untyped and `mixed` equal), only optional parameters added, by-reference and variadic
matching, covariant returns (tentative ones included), `void` stays `void`, static and visibility matching.

- **Zephir types are read as their arginfo:** `callable`, `object`, `resource` and `var` count as untyped, `char` as
  `string`. Zephir emits a `string` return for any parameterless `__toString`.
- **Skipped:** flattened, bundled and reflected-internal-inherited methods. A parent type Zephir cannot write
  (intersection, `never`, `true`, standalone `null`) warns `unchecked-parent-signature` and skips that method.
- **`#[\ReturnTypeWillChange]`** on a Zephir method skips only the tentative-return check, as PHP does: Zephir adds
  method attributes before `zend_class_implements`.
- **Messages** name the interface as the source wrote it, not php-psr's `PsrExt\...` reflection name.
- Parent *classes* (`extends \ArrayIterator`) are not checked; see the follow-ups plan.

**How to apply:** a change to type rendering or arginfo must keep the check's reading of types in step, and the stub
extension and cphalcon must still generate with zero variance failures.
