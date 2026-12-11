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
use stdClass;
use Stub\Issue2800;

/**
 * A variable holding an int and an int are computed inline, any other value
 * by PHP's operator. Either way the result, the diagnostics and the thrown
 * error must be PHP's, so every case compares the extension with the same
 * PHP code. Issue2744Test covers the shapes with a literal 3 and a `long`
 * argument; these add the edges of the inline path.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2800
 */
final class Issue2800Test extends TestCase
{
    use AssertsPhpParity;

    private Issue2800 $test;

    protected function setUp(): void
    {
        $this->test = new Issue2800();
    }

    /**
     * A GMP number overloads the operators, so it shows the operand order its
     * handler is given.
     */
    private static function values(): array
    {
        $overloaded = extension_loaded('gmp') ? ['gmp' => gmp_init(5)] : [];

        return $overloaded + [
            'zero'                 => 0,
            'int'                  => 7,
            'minus one'            => -1,
            'max int'              => PHP_INT_MAX,
            'min int'              => PHP_INT_MIN,
            'float'                => 2.5,
            'numeric int string'   => '4',
            'numeric float string' => '1.5',
            'leading-numeric'      => '5abc',
            'non-numeric string'   => 'abc',
            'empty string'         => '',
            'null'                 => null,
            'true'                 => true,
            'false'                => false,
            'array'                => [1],
            'object'               => new stdClass(),
        ];
    }

    /**
     * Each method and the PHP code it must match.
     */
    private static function shapes(): array
    {
        return [
            'addOne'          => static fn ($a) => $a + 1,
            'subOne'          => static fn ($a) => $a - 1,
            'mulTwo'          => static fn ($a) => $a * 2,
            'oneMinus'        => static fn ($a) => 1 - $a,
            'minusOneTimes'   => static fn ($a) => -1 * $a,
            'addUint'         => static fn ($a) => $a + 4,
            'subUlong'        => static fn ($a) => $a - 4,
            'mulChar'         => static fn ($a) => $a * 97,
            'charMinus'       => static fn ($a) => 97 - $a,
            'selfOneMinus'    => static fn ($a) => 1 - $a,
            'assignedToOther' => static fn ($a) => [$a, ($a + 1) * 2],
            'byReference'     => static function ($a): array {
                $bump = static function () use (&$a) {
                    $a = $a + 1;

                    return $a * 2;
                };

                return [$bump(), $a];
            },
            'increment'       => static function ($a) {
                $a++;

                return $a;
            },
            'decrement'       => static function ($a) {
                $a--;

                return $a;
            },
        ];
    }

    public static function valueProvider(): iterable
    {
        foreach (array_keys(self::shapes()) as $method) {
            foreach (self::values() as $label => $value) {
                yield $method . ' ' . $label => [$method, $value];
            }
        }
    }

    /**
     * @dataProvider valueProvider
     */
    public function testShouldMatchPhp(string $method, mixed $value): void
    {
        $php = self::shapes()[$method];

        $this->assertMatchesPhp(
            fn () => $this->test->{$method}($value),
            fn () => $php($value)
        );
    }

    public static function roundsProvider(): array
    {
        return [
            'int'            => [7],
            'near max int'   => [PHP_INT_MAX - 1],
            'near min int'   => [PHP_INT_MIN + 1],
            'float'          => [2.5],
            'numeric string' => ['4'],
            'null'           => [null],
            'array'          => [[1]],
        ];
    }

    /**
     * A round that overflows to float hands the float to the next round.
     *
     * @dataProvider roundsProvider
     */
    public function testCompoundAssignmentsShouldMatchPhp(mixed $value): void
    {
        if (PHP_INT_MIN + 1 === $value && self::phpWrapsInPlaceSubtraction()) {
            $this->markTestSkipped('This PHP wraps `$a -= 3` below PHP_INT_MIN, php-src GH-17666 fixed in 8.3.18');
        }

        $this->assertMatchesPhp(
            fn () => $this->test->compoundRounds($value, 3),
            static function () use ($value): array {
                $a       = $value;
                $results = [];
                for ($i = 0; $i < 3; $i++) {
                    $a += 1;
                    $results[] = $a;
                    $a -= 3;
                    $results[] = $a;
                    $a *= 2;
                    $results[] = $a;
                }

                return $results;
            }
        );
    }

    /**
     * PHP before 8.3.18 built without the compiler's overflow builtins, as on
     * Windows, writes `$a -= $b` before it checks for an overflow, so the
     * result wraps to an int instead of the float PHP gives elsewhere.
     */
    private static function phpWrapsInPlaceSubtraction(): bool
    {
        $subtract = static function (int $a, int $b): int|float {
            $a -= $b;

            return $a;
        };

        return is_int($subtract(PHP_INT_MIN, 1));
    }

    public static function divisionProvider(): iterable
    {
        $divisors = ['two' => 2, 'three' => 3, 'zero' => 0, 'minus one' => -1, 'min int' => PHP_INT_MIN];
        foreach (self::values() as $label => $value) {
            foreach ($divisors as $divisorLabel => $divisor) {
                yield $label . ' by ' . $divisorLabel => [$value, $divisor];
            }
        }
    }

    /**
     * @dataProvider divisionProvider
     */
    public function testDivisionShouldMatchPhp(mixed $value, int $long): void
    {
        $this->assertMatchesPhp(fn () => $this->test->divLong($value, $long), fn () => $value / $long, 'for var / long');
        $this->assertMatchesPhp(fn () => $this->test->longDiv($long, $value), fn () => $long / $value, 'for long / var');
    }

    /**
     * @dataProvider divisionProvider
     */
    public function testModuloShouldMatchPhp(mixed $value, int $long): void
    {
        $this->assertMatchesPhp(fn () => $this->test->modLong($value, $long), fn () => $value % $long, 'for var % long');
        $this->assertMatchesPhp(fn () => $this->test->longMod($long, $value), fn () => $long % $value, 'for long % var');
    }
}
