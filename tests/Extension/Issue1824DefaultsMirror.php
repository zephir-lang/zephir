<?php

/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view
 * the LICENSE file that was distributed with this source code.
 */

declare(strict_types=1);

namespace Extension;

use ArrayObject;
use Attribute;
use DateTimeInterface;
use Stub\Issue1824Defaults;

/**
 * stub/issue1824defaults.zep in plain PHP, with its parent and its interface.
 * PHP is asked for a nullable type where Zephir, as PHP before 8.4 did without
 * a word, makes one of a null default.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
class Issue1824DefaultsMirror extends Issue1824BaseMirror implements Issue1824InterfaceMirror
{
    public const A   = 1;
    public const B   = 2;
    public const S   = 's';
    public const Q   = "it's \"q\" \\ \n";
    public const D   = 1.5;
    public const T   = true;
    public const N   = null;
    public const ARR = ['k' => [1, 2]];

    public function viaInterface(string $p = self::FROM . '!', $z = 9)
    {
        return [$p, $z];
    }

    public static function constant(int $p = self::A, $z = 9)
    {
        return [$p, $z];
    }

    public static function stringConstant(string $p = self::S, $z = 9)
    {
        return [$p, $z];
    }

    public static function untypedConstant($p = self::D, $z = 9)
    {
        return [$p, $z];
    }

    public static function nullConstant($p = self::N, $z = 9)
    {
        return [$p, $z];
    }

    public static function escapedConstant($p = self::Q, $z = 9)
    {
        return [$p, $z];
    }

    public static function arrayConstant(array $p = self::ARR, $z = 9)
    {
        return [$p, $z];
    }

    public static function intConstantForADouble(float $p = self::A, $z = 9)
    {
        return [$p, $z];
    }

    public static function sum(int $p = 1 + 2, $z = 9)
    {
        return [$p, $z];
    }

    public static function flags(int $p = self::A | self::B, $z = 9)
    {
        return [$p, $z];
    }

    public static function partlyFolded(int $p = self::A | 1 + 3, $z = 9)
    {
        return [$p, $z];
    }

    public static function concatenation(string $p = 'a' . 'b', $z = 9)
    {
        return [$p, $z];
    }

    public static function concatenatedConstants(string $p = self::Q . '-' . self::S, $z = 9)
    {
        return [$p, $z];
    }

    public static function reassignedString(string $p = self::S . "'\\\n", $z = 9)
    {
        $p = $p . 'm';

        return [$p, $z];
    }

    public static function reassignedInt(int $p = self::B * 2, $z = 9)
    {
        $p = $p + 1;

        return [$p, $z];
    }

    public static function reassignedVariable($p = self::B * 2, $z = 9)
    {
        $p = [$p];

        return [$p, $z];
    }

    public static function ternary($p = self::T ? self::A : self::B, $z = 9)
    {
        return [$p, $z];
    }

    public static function shortTernary($p = self::N ?: 'x', $z = 9)
    {
        return [$p, $z];
    }

    public static function coalesce($p = self::N ?? 'x', $z = 9)
    {
        return [$p, $z];
    }

    public static function coalesceKeepsTheLeft(int $p = self::A ?? 1, $z = 9)
    {
        return [$p, $z];
    }

    public static function coalesceOfAMissingOffset($p = self::ARR['none']['e'] ?? 'none', $z = 9)
    {
        return [$p, $z];
    }

    public static function offset($p = self::ARR['k'][1], $z = 9)
    {
        return [$p, $z];
    }

    public static function arrayOfExpressions(
        array $p = [self::A | self::B, 'k' => 1 + 1, self::S => [self::D * 2]],
        $z = 9
    )
    {
        return [$p, $z];
    }

    public static function arrayOfConstants(array $p = [self::A, 'k' => self::ARR], $z = 9)
    {
        return [$p, $z];
    }

    public static function arrayUnion(array $p = self::ARR + ['z' => 1], $z = 9)
    {
        return [$p, $z];
    }

    public static function emptyArray(array $p = self::N ?? [], $z = 9)
    {
        return [$p, $z];
    }

    public static function intForADouble(float $p = 1 + 2, $z = 9)
    {
        return [$p, $z];
    }

    public static function division(float $p = self::D / 2, $z = 9)
    {
        return [$p, $z];
    }

    public static function negative(int $p = -self::A, $z = 9)
    {
        return [$p, $z];
    }

    public static function negation(bool $p = !self::T, $z = 9)
    {
        return [$p, $z];
    }

    public static function comparison(bool $p = self::A < self::B && true, $z = 9)
    {
        return [$p, $z];
    }

    public static function nullExpression(?string $p = null ?? null, $z = 9)
    {
        return [$p, $z];
    }

    public static function nullFromATernary(?int $p = true ? null : 1, $z = 9)
    {
        return [$z];
    }

    public static function phpConstant(int $p = \PHP_INT_MAX, $z = 9)
    {
        return [$p, $z];
    }

    public static function phpVersion($p = \PHP_VERSION_ID, $z = 9)
    {
        return [$p, $z];
    }

    public static function phpFlags($p = \E_USER_ERROR | \E_USER_WARNING, $z = 9)
    {
        return [$p, $z];
    }

    public static function phpString(string $p = \PHP_EOL . 'x', $z = 9)
    {
        return [$p, $z];
    }

    public static function constantDefinedLater(string $p = \ISSUE1824_LATE_CONSTANT . 'x', $z = 9)
    {
        return [$p, $z];
    }

    public static function neverDefined($p = \ISSUE1824_NEVER_DEFINED, $z = 9)
    {
        return [$p, $z];
    }

    public static function laterNumber(int $p = \ISSUE1824_LATER_NUMBER, $z = 9)
    {
        return [$p, $z];
    }

    public static function laterWord(int $p = \ISSUE1824_LATER_WORD, $z = 9)
    {
        return [$p, $z];
    }

    public static function foreignConstant(int $p = ArrayObject::ARRAY_AS_PROPS, $z = 9)
    {
        return [$p, $z];
    }

    public static function foreignString(string $p = DateTimeInterface::ATOM . '!', $z = 9)
    {
        return [$p, $z];
    }

    public static function foreignInAnArray(array $p = [ArrayObject::STD_PROP_LIST, self::A], $z = 9)
    {
        return [$p, $z];
    }

    public static function foreignComparison(bool $p = ArrayObject::STD_PROP_LIST > 0, $z = 9)
    {
        return [$p, $z];
    }

    public static function foreignIntForADouble(float $p = ArrayObject::STD_PROP_LIST, $z = 9)
    {
        return [$p, $z];
    }

    public static function versionDependentFlags(int $p = Attribute::TARGET_CLASS | Attribute::IS_REPEATABLE, $z = 9)
    {
        return [$p, $z];
    }

    public static function versionDependentSum($p = Attribute::TARGET_ALL + 1, $z = 9)
    {
        return [$p, $z];
    }

    public static function versionDependentConstant(int $p = Attribute::TARGET_ALL, $z = 9)
    {
        return [$p, $z];
    }

    public static function className(string $p = Issue1824Defaults::class . 'x', $z = 9)
    {
        return [$p, $z];
    }

    public static function parentConstant(int $p = parent::UP + 1, $z = 9)
    {
        return [$p, $z];
    }

    public static function grouped(int $p = (self::A + self::B) * self::B - -1, $z = 9)
    {
        return [$p, $z];
    }

    public static function groupedCoalesce($p = (self::T ? self::N : 5) ?? (self::A . self::B), $z = 9)
    {
        return [$p, $z];
    }

    public static function groupedSigns($p = -(-self::A) - (self::B - self::A), $z = 9)
    {
        return [$p, $z];
    }

    public static function union(int|string $p = self::A . 'u', $z = 9)
    {
        return [$p, $z];
    }

    public static function closure()
    {
        return function (int $p = self::A | self::B, $z = 9) {
            return [$p, $z];
        };
    }

    public static function closureWithAForeignConstant()
    {
        return function ($p = [self::A, ArrayObject::STD_PROP_LIST], $z = 9) {
            return [$p, $z];
        };
    }

    public static function calledFromZephir()
    {
        return [
            self::sum(),
            self::foreignConstant(),
            self::flags(),
            self::constantDefinedLater(),
            self::concatenatedConstants(),
        ];
    }

    public static function generator(int $p = self::A | self::B, $z = 9)
    {
        yield $p;

        yield $z;
    }
}
