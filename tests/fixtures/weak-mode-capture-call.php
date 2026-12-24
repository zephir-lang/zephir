<?php

/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view
 * the LICENSE file that was distributed with this source code.
 */

/*
 * No strict_types declaration on purpose: strictness belongs to the file
 * that makes the call, so a call made from here coerces arguments weakly.
 *
 * Calls `$callee($first, $second, $out, ...$rest)` with `$out` passed by
 * reference, as preg_match() takes its matches, and returns the result with
 * what the callee left in `$out`.
 */
return static function (callable $callee, mixed $first, mixed $second, mixed ...$rest): array {
    $out    = 'untouched';
    $result = $callee($first, $second, $out, ...$rest);

    return [$result, $out];
};
