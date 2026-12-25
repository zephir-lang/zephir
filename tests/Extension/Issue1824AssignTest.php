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
use Stub\Issue1824Assign;

/**
 * `let a ??= b;` behaves as `$a ??= $b;` in PHP. Every method runs on the
 * Zephir class and on the same class in plain PHP, and the value, the
 * diagnostics and the calls made on each argument have to agree.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
final class Issue1824AssignTest extends TestCase
{
    use Issue1824Subjects;

    /**
     * @dataProvider calls
     */
    public function testBehavesLikePhp(string $method, array $calls): void
    {
        $this->assertSameAsPhp(Issue1824Assign::class, Issue1824AssignMirror::class, $method, $calls);
    }

    public static function calls(): array
    {
        $recorder   = self::recorder();
        $values     = [null, 0, '', 'a', [], [1], false, 1.5, $recorder];
        $results    = [null, 'b', [2]];
        $containers = [
            null,
            [],
            ['x' => 1],
            ['x' => null],
            ['x' => ['y' => null]],
            ['x' => ['y' => 2]],
            ['k' => ['j' => 5]],
            ['k' => null],
            'abc',
            '',
            5,
            true,
            self::arrayAccess([]),
            self::arrayAccess(['x' => null, 'k' => null]),
            self::arrayAccess(['x' => 1, 'k' => 2]),
            static fn () => new ArrayObject(['x' => null]),
            $recorder,
        ];
        $objects    = [
            self::plain([]),
            self::plain(['p' => 1]),
            self::plain(['p' => null]),
            self::plain(['p' => ['a' => ['b' => 4]]]),
            self::magic([]),
            self::magic(['p' => 1]),
            self::magic(['p' => null]),
            self::magic(['p' => ['k' => 1]]),
            static fn () => new class () {
                public ?int $p = null;
            },
            null,
            5,
        ];
        $rows       = [['a', 1], ['b', 2], ['a', 3]];

        $calls = [
            'variable'               => self::combine($values, [null, 0, 'b', [2]]),
            'several'                => self::combine($values, [null, 0, 'b', [2]]),
            'chain'                  => self::combine($values, [null, 0, 'b', [2]]),
            'lazy'                   => self::combine($values, [$recorder]),
            'itself'                 => self::combine($values),
            'unassignedVariable'     => self::combine($values),
            'inClosure'              => self::combine($values),
            'staticProperty'         => self::combine($values),
            'betweenYields'          => self::combine($values),
            'inBranches'             => self::combine([1, 0], $values),
            'assignedFromAnOffset'   => [[['k' => ['q', 1]]], [['k' => str_repeat('ab', 9)]], [[]]],
            'keptWhenTheRightThrows' => [[$recorder]],

            'offset'               => [
                ...self::combine($containers, ['x', 0, 1.7, null, true, '1', 'x1', 9], $results),
                // Never an offset. ArrayAccess takes it.
                ...self::combine([null, [], ['x' => 1], 'abc', '', 5, $recorder], [[]], $results),
            ],
            'nestedOffset'         => self::combine($containers, ['b', null]),
            'callInIndex'          => self::combine($containers, [$recorder], ['b']),
            'callsInIndexes'       => self::combine($containers, [$recorder]),
            'expressionInIndex'    => self::combine($containers, [0], ['b']),
            'arrayOffset'          => [[[], 'b'], [[], null], [['n' => 1], 'b'], [['n' => null], 'b']],
            'staticPropertyOffset' => self::combine(['a', 0, null], ['b']),
            'superglobalOffset'    => [['b']],

            'property'            => self::combine($objects, [null, 'b', 6]),
            'quotedProperty'      => self::combine($objects, [null, 'b', 6]),
            'deepPropertyOffset'  => self::combine($objects, [null, 'b', 6]),
            'dynamicProperty'     => self::combine($objects, ['p', 'none', 5, 1.5], [null, 'b', 6]),
            'propertyOffset'      => self::combine($objects, ['k', 0, 'a'], [null, 'b', 6]),
            'propertyOfAProperty' => self::combine(
                [
                    self::plain(['p' => self::plain(['q' => null])]),
                    self::plain(['p' => self::plain(['q' => 4])]),
                    self::plain(['p' => self::plain([])]),
                    self::plain(['p' => self::magic(['q' => null])]),
                    self::plain(['p' => self::magic(['q' => 4])]),
                ],
                [null, 'b']
            ),

            'maybeAnInt'     => [[true], [false]],
            'nativeTypes'    => [[0, false, 0.0, '']],
            'nullableString' => [[], ['v'], [null]],
            'nullableArray'  => [[], [[]], [[2]]],
            'staticVariable' => [[], [], []],
            'grouped'        => [[$rows]],
            'groupedByHand'  => [[$rows]],
            'repeated'       => [[['q' => 'x'], 3], [[], 2]],
        ];

        $sets = [];
        foreach ($calls as $method => $lists) {
            $sets[$method] = [$method, $lists];
        }

        return $sets;
    }

    public function testAssignsThePropertiesOfTheObjectItself(): void
    {
        foreach ([null, 'b', [2]] as $value) {
            $this->assertMatchesPhp(
                static fn () => (new Issue1824Assign())->ownProperties($value),
                static fn () => (new Issue1824AssignMirror())->ownProperties($value)
            );
        }
    }

    /**
     * `let {name} ??= e` writes the symbol table of the caller.
     */
    public function testAssignsAVariableOfTheCaller(): void
    {
        $quoted = static function (bool $assigned) {
            if ($assigned) {
                $sym = 5;
            }
            Issue1824Assign::quotedVariable(6);

            return $sym;
        };

        $dynamic = static function (string $name) {
            $set   = 1;
            $empty = null;
            Issue1824Assign::dynamicVariable($name, 8);

            return [$set, $empty, $missing ?? null];
        };

        $this->assertSame([5, 6], [$quoted(true), $quoted(false)]);
        $this->assertSame([1, null, null], $dynamic('set'));
        $this->assertSame([1, 8, null], $dynamic('empty'));
        $this->assertSame([1, null, 8], $dynamic('missing'));
    }

    /**
     * The value read for the check must not keep the array shared, or every
     * write after it copies the whole array.
     */
    public function testAppendingAfterItDoesNotCopyTheArray(): void
    {
        $time = static function (int $rows): int {
            $best = PHP_INT_MAX;
            for ($i = 0; $i < 5; $i++) {
                $start = hrtime(true);
                Issue1824Assign::cost($rows);
                $best = min($best, hrtime(true) - $start);
            }

            return $best;
        };

        $time(100);

        // 16 times the rows: about 16 times the time, 256 times with a copy.
        $this->assertLessThan(100, $time(32000) / $time(2000));
    }

    /**
     * @dataProvider repeatedCalls
     */
    public function testDoesNotLeak(string $method, array $arguments): void
    {
        $run = static function (int $times) use ($method, $arguments): void {
            for ($i = 0; $i < $times; $i++) {
                self::observe([Issue1824Assign::class, $method], $arguments);
            }
        };

        $run(10);
        $before = memory_get_usage();
        $run(500);

        $this->assertSame($before, memory_get_usage());
    }

    public static function repeatedCalls(): array
    {
        $string = str_repeat('ab', 20);

        return [
            'a loop'               => ['repeated', [['q' => $string], 5]],
            'an offset'            => ['nestedOffset', [['x' => ['y' => $string]], 'b']],
            'a missing offset'     => ['nestedOffset', [[], [$string]]],
            'ArrayAccess'          => ['callsInIndexes', [self::arrayAccess(['k' => ['j' => $string]]), self::recorder()]],
            'a magic property'     => ['dynamicProperty', [self::magic([]), 'p', [$string]]],
            'a throw on the right' => ['keptWhenTheRightThrows', [self::recorder()]],
            'an illegal offset'    => ['offset', [[], [], $string]],
            'a static property'    => ['staticPropertyOffset', ['a', [$string]]],
            'a closure'            => ['inClosure', [null]],
        ];
    }
}
