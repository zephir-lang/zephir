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
use PHPUnit\Framework\TestCase;
use Stub\Issue2924;
use Traversable;

use function iterator_to_array;
use function str_repeat;

/**
 * A `catch` assigns its variable, whatever the variable is, and its body may
 * assign any other. Every method runs on the Zephir class and on the same
 * class in plain PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2924
 */
final class Issue2924Test extends TestCase
{
    use AssertsPhpParity;

    /**
     * @dataProvider catchVariables
     */
    public function testACatchVariableTakesALaterValue(string $method, bool $fails): void
    {
        $this->assertMatchesPhp(
            static fn () => (new Issue2924())->$method($fails),
            static fn () => (new Issue2924Mirror())->$method($fails),
            "in $method()"
        );
    }

    public static function catchVariables(): array
    {
        $cases = [];
        foreach (['nothing', 'values', 'fetched', 'insideCatch', 'twice'] as $method) {
            $cases["$method, caught"]    = [$method, true];
            $cases["$method, no throw"] = [$method, false];
        }

        return $cases;
    }

    /**
     * A parameter, a static or captured variable, and a variable the compiler
     * has known the class or the value of.
     *
     * @dataProvider otherCatchVariables
     */
    public function testAnyVariableTakesTheException(string $method, callable $arguments): void
    {
        $call = static function (string $class) use ($method, $arguments): array {
            $passed = $arguments();
            $values = [];
            foreach ([true, false, true, false] as $fails) {
                $value    = (new $class())->$method($fails, ...$passed);
                $values[] = $value instanceof Traversable ? iterator_to_array($value, false) : $value;
            }

            return [$values, $passed];
        };

        $this->assertMatchesPhp(
            static fn () => $call(Issue2924::class),
            static fn () => $call(Issue2924Mirror::class),
            "in $method()"
        );
    }

    public static function otherCatchVariables(): array
    {
        $none   = static fn (): array => [];
        $array  = static fn (): array => [[str_repeat('p', 40)]];
        $string = static fn (): array => [str_repeat('p', 40)];

        return [
            'parameter holding an array'   => ['parameter', $array],
            'parameter holding a string'   => ['parameter', $string],
            'defaults'                     => ['byDefault', $none],
            'defaults, passed'             => ['byDefault', static fn (): array => [[1], str_repeat('q', 40)]],
            'nested'                       => ['nested', $array],
            'loop'                         => ['looped', $array],
            'variadic parameter'           => ['variadic', $array],
            'typed parameters'             => ['typed', static fn (): array => [
                new Issue2924(),
                new Issue2924(),
                str_repeat('m', 40),
                new ArrayObject([1]),
            ]],
            'known before'                 => ['known', $none],
            'numbers before'               => ['numbers', $none],
            'static variable'              => ['staticVariable', $none],
            'captured variables'           => ['captured', $none],
            'parameter of a generator'     => ['generated', $array],
            'references'                   => ['references', $none],
        ];
    }

    /**
     * The caller's local or property is the catch variable.
     *
     * @dataProvider referenceParameters
     */
    public function testAReferenceParameterTakesTheException(string $method, bool $fails): void
    {
        $call = static function (object $subject) use ($method, $fails): array {
            $local        = str_repeat('l', 40);
            $subject->str = str_repeat('p', 40);

            return [
                $subject->$method($fails, $local),
                $subject->text($local),
                $subject->$method($fails, $subject->str),
                $subject->text($subject->str),
            ];
        };

        $this->assertMatchesPhp(
            static fn () => $call(new Issue2924()),
            static fn () => $call(new Issue2924Mirror()),
            "in $method()"
        );
    }

    public static function referenceParameters(): array
    {
        return [
            'caught'                    => ['byReference', true],
            'no throw'                  => ['byReference', false],
            'caught, assigned later'    => ['byReferenceLater', true],
            'no throw, assigned later'  => ['byReferenceLater', false],
        ];
    }
}
