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

use PHPUnit\Framework\TestCase;
use Stub\Issue1634;

/**
 * Each expectation is PHP's own `!$x` or `(bool) $x` of the same value.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1634
 */
final class Issue1634Test extends TestCase
{
    private const NAN_WARNING = 'unexpected NAN value was coerced to bool';

    private Issue1634 $test;

    protected function setUp(): void
    {
        $this->test = new Issue1634();
    }

    public static function strings(): array
    {
        return [
            'empty'       => [''],
            'zero'        => ['0'],
            'letter'      => ['a'],
            'double zero' => ['00'],
            'space'       => [' '],
            'zero float'  => ['0.0'],
        ];
    }

    public static function arrays(): array
    {
        return [
            'empty'     => [[]],
            'zero'      => [[0]],
            'null'      => [[null]],
            'keyed'     => [['k' => false]],
        ];
    }

    public static function doubles(): array
    {
        return [
            'zero'          => [0.0],
            'negative zero' => [-0.0],
            'fraction'      => [0.1],
            'tiny'          => [1e-300],
            'negative'      => [-2.5],
            'infinity'      => [INF],
        ];
    }

    public static function bytes(): array
    {
        return [
            'nul'   => [0],
            'digit' => [48],
            'one'   => [1],
            'a'     => [97],
        ];
    }

    /**
     * @dataProvider strings
     */
    public function testNotString(string $value): void
    {
        $this->assertSame(!$value, $this->test->notString($value));
    }

    /**
     * @dataProvider strings
     */
    public function testNotNotString(string $value): void
    {
        $this->assertSame(!!$value, $this->test->notNotString($value));
    }

    /**
     * @dataProvider strings
     */
    public function testNotOptionalString(string $value): void
    {
        $this->assertSame(!$value, $this->test->notOptionalString($value));
    }

    public function testNotOptionalStringOmitted(): void
    {
        $this->assertTrue($this->test->notOptionalString());
    }

    /**
     * @dataProvider strings
     */
    public function testNotStringLocal(string $value): void
    {
        $this->assertSame(!$value, $this->test->notStringLocal($value));
    }

    /**
     * @dataProvider strings
     */
    public function testNotStringOrNull(string $value): void
    {
        $this->assertSame(!$value || $value === null, $this->test->notStringOrNull($value));
    }

    /**
     * @dataProvider strings
     */
    public function testNotStringAnd(string $value): void
    {
        $this->assertSame(!$value && 1, $this->test->notStringAnd($value, 1));
    }

    /**
     * @dataProvider arrays
     */
    public function testNotArray(array $value): void
    {
        $this->assertSame(!$value, $this->test->notArray($value));
    }

    /**
     * @dataProvider arrays
     */
    public function testNotNotArray(array $value): void
    {
        $this->assertSame(!!$value, $this->test->notNotArray($value));
    }

    /**
     * @dataProvider arrays
     */
    public function testIfArray(array $value): void
    {
        $this->assertSame((bool) $value, $this->test->ifArray($value));
    }

    /**
     * @dataProvider arrays
     */
    public function testIfNotArray(array $value): void
    {
        $this->assertSame(!$value, $this->test->ifNotArray($value));
    }

    /**
     * @dataProvider doubles
     */
    public function testNotDouble(float $value): void
    {
        $this->assertSame(!$value, $this->test->notDouble($value));
    }

    /**
     * @dataProvider doubles
     */
    public function testIfDouble(float $value): void
    {
        $this->assertSame((bool) $value, $this->test->ifDouble($value));
    }

    /**
     * @dataProvider doubles
     */
    public function testBoolFromDouble(float $value): void
    {
        $this->assertSame((bool) $value, $this->test->boolFromDouble($value));
    }

    /**
     * @dataProvider doubles
     */
    public function testCastDouble(float $value): void
    {
        $this->assertSame((bool) $value, $this->test->castDouble($value));
    }

    /**
     * @dataProvider doubles
     */
    public function testTernaryDouble(float $value): void
    {
        $this->assertSame($value ? true : false, $this->test->ternaryDouble($value));
    }

    public function testNotUlongZero(): void
    {
        $this->assertTrue($this->test->notUlong(0));
    }

    public function testNotUlongOne(): void
    {
        $this->assertFalse($this->test->notUlong(1));
    }

    /**
     * @dataProvider bytes
     */
    public function testNotChar(int $byte): void
    {
        $this->assertSame(!$byte, $this->test->notChar($byte));
    }

    /**
     * @dataProvider bytes
     */
    public function testNotUchar(int $byte): void
    {
        $this->assertSame(!$byte, $this->test->notUchar($byte));
    }

    public function testNotLiterals(): void
    {
        $expected = [
            'empty'       => !'',
            'zero'        => !'0',
            'abc'         => !'abc',
            'escapedZero' => !"\x30",
            'zeroDouble'  => !0.0,
            'double'      => !1.5,
            'char'        => !ord('a'),
            'null'        => !null,
            'emptyArray'  => ![],
            'array'       => ![1],
        ];

        $this->assertSame($expected, $this->test->notLiterals());
    }

    public function testBoolFromStringLiterals(): void
    {
        $this->assertSame(
            [(bool) '', (bool) '0', (bool) 'abc', (bool) "\x30"],
            $this->test->boolFromStringLiterals()
        );
    }

    public function testBoolFromEmptyArray(): void
    {
        $this->assertFalse($this->test->boolFromEmptyArray());
    }

    public function testBoolFromArray(): void
    {
        $this->assertTrue($this->test->boolFromArray());
    }

    public static function nanConversions(): array
    {
        return [
            'not'     => ['notDouble', false],
            'if'      => ['ifDouble', true],
            'assign'  => ['boolFromDouble', true],
            'cast'    => ['castDouble', true],
            'ternary' => ['ternaryDouble', true],
        ];
    }

    /**
     * @dataProvider nanConversions
     */
    public function testNanConvertsLikePhp(string $method, bool $expected): void
    {
        $this->assertSame($expected, @$this->test->$method(NAN));
    }

    /**
     * @dataProvider nanConversions
     */
    public function testNanWarnsFromPhp85(string $method): void
    {
        $warnings = [];
        set_error_handler(static function (int $errno, string $message) use (&$warnings): bool {
            $warnings[] = $message;

            return true;
        });

        try {
            $this->test->$method(NAN);
        } finally {
            restore_error_handler();
        }

        $expected = PHP_VERSION_ID >= 80500 ? [self::NAN_WARNING] : [];
        $this->assertSame($expected, $warnings);
    }
}
