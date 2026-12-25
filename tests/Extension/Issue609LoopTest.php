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

use ArrayIterator;
use ArrayObject;
use Closure;
use stdClass;
use Stub\Issue609Loop;

use function array_filter;
use function iterator_to_array;

use const PHP_VERSION_ID;

/**
 * `for &v in x`, PHP's `foreach ($x as &$v)`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
final class Issue609LoopTest extends Issue609TestCase
{
    protected function setUp(): void
    {
        self::resetStatics();
    }

    /**
     * @dataProvider arrays
     * @dataProvider objects
     * @dataProvider errors
     */
    public function testBehavesLikePhp(Closure $scenario): void
    {
        $this->assertBehavesLike(Issue609LoopMirror::class, Issue609Loop::class, $scenario);
    }

    /**
     * @dataProvider arrays
     * @dataProvider objects
     * @dataProvider errors
     */
    public function testRepeatedCallsKeepNoMemory(Closure $scenario): void
    {
        $this->assertKeepsNoMemory(static function () use ($scenario) {
            self::resetStatics();
            self::outcome($scenario, Issue609Loop::class);
        });
    }

    public static function arrays(): array
    {
        $list = [1, 2, 3];
        $map  = ['a' => 1, 7 => 2, 'c' => 3];

        $scenarios = [];
        foreach (['list' => $list, 'map' => $map, 'empty' => []] as $name => $array) {
            foreach (
                [
                    'values',
                    'noKey',
                    'boundKey',
                    'captured',
                    'result',
                    'parentheses',
                    'jumps',
                    'leaves',
                    'caught',
                    'grows',
                    'twice',
                    'keepsCopy',
                ] as $method
            ) {
                $scenarios += self::callsTwice(["$method: $name" => [$array]]);
            }

            $scenarios += self::callsTwice([
                "parameter: $name"             => [$array, 'x'],
                "replaces: $name"              => [$array, [7, 8, 9]],
                "replaces: $name with a map"   => [$array, ['x' => 7, 'y' => 8]],
                "replaces: $name with nothing" => [$array, []],
            ]) + [
                "generate: $name"    => [static fn ($c) => iterator_to_array((new $c())->generate($array), false)],
                "byReference: $name" => [static function ($c) use ($array) {
                    $value = 'x';

                    return [(new $c())->byReference($array, $value), $value];
                }],
            ];
        }

        return $scenarios + self::callsTwice([
            'keys: list'            => [$list],
            'keys: map'             => [$map],
            'property'              => [],
            'literal'               => [],
            'element'               => [['k' => ['x', 'y']], 'k'],
            'shrinks: seen'         => [$list, 0],
            'shrinks: next'         => [$list, 1],
            'shrinks: map'          => [$map, 7],
            'nested'                => [[[1, 2], [], ['k' => 3]]],
            'values: with a hole'   => [array_filter([1, 0, 3, 0])],
        ]) + [
            'values: shared elements' => [static function ($c) {
                $element = 1;
                $array   = [&$element, 2];

                return [(new $c())->values($array), $array, $element];
            }],
        ];
    }

    public static function objects(): array
    {
        $properties = static fn () => (object) ['a' => 1, 'b' => 2];
        $typed      = static fn () => new Issue609Typed();

        return self::callsTwice(['own' => []]) + [
            'properties'         => self::leaves($properties, 'values'),
            'their names'        => self::leaves($properties, 'keys'),
            'none'               => self::leaves(static fn () => new stdClass(), 'values'),
            'one added'          => self::leaves($properties, 'addsProperty'),
            'hidden'             => self::leaves(static fn () => new Issue609Hidden(), 'values'),
            'typed property'     => self::leaves($typed, 'propertyOf', 'list'),
            'typed properties'   => self::leaves($typed, 'values'),
            'wrong type'         => self::leaves($typed, 'keys'),
            'uninitialized'      => self::leaves(static fn () => new Issue609Uninitialized(), 'values'),
            'ArrayObject'        => self::leaves(static fn () => new ArrayObject([1, 2]), 'values'),
            'ArrayIterator'      => self::leaves(static fn () => new ArrayIterator(['k' => 1, 2]), 'keys'),
            'iterator aggregate' => self::leaves(static fn () => new Issue609Aggregate(), 'values'),
            'copied object'      => [static function ($c) use ($properties) {
                $object = $properties();
                $copy   = clone $object;
                (new $c())->values($object);

                return [$object, $copy];
            }],
        ];
    }

    public static function errors(): array
    {
        $errors = self::callsTwice([
            'values: null'                   => [null],
            'values: int'                    => [5],
            'values: string'                 => ['text'],
            'values: true'                   => [true],
            'replaces: list with a scalar'   => [[1, 2], 5],
            'element: missing'               => [[], 'k'],
            'element: of a scalar'           => [5, 'k'],
            'propertyOf: missing'            => [new stdClass(), 'k'],
        ]) + [
            'silenced: null'     => [static fn ($c) => @(new $c())->values(null)],
            'silenced: replaced' => [static fn ($c) => @(new $c())->replaces([1, 2], 5)],
            'generator by value' => [static fn ($c) => (new $c())->values((static function () {
                yield 1;
            })())],
        ];

        /** PHP 8.0 and 8.1 word it for a loop, "Cannot iterate on string offsets by reference". */
        if (PHP_VERSION_ID >= 80200) {
            $errors += self::callsTwice(['element: of a string' => ['text', 0]]);
        }

        if (PHP_VERSION_ID >= 80100) {
            $readonly = eval('return new class (1) { public function __construct(public readonly int $value) {} };');
            $errors  += self::callsTwice(['values: readonly' => [$readonly]]);
        }

        return $errors;
    }

    protected static function statics(string $class): array
    {
        return [$class::$list];
    }

    private static function resetStatics(): void
    {
        Issue609Loop::$list = Issue609LoopMirror::$list = [1, 2];
    }
}
