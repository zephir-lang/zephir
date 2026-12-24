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
use RuntimeException;
use Stub\Issue1824;

/**
 * `a ?? b` behaves as `$a ?? $b` in PHP. Every method runs on the Zephir class
 * and on the same class in plain PHP, and the value, the diagnostics, the
 * output and the calls made on each argument have to agree.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
final class Issue1824Test extends TestCase
{
    use Issue1824Subjects;

    private const VALUES = [null, 0, 1, '', 'a', [], [1], false, 1.5];

    /**
     * @dataProvider calls
     */
    public function testBehavesLikePhp(string $method, array $calls): void
    {
        $this->assertSameAsPhp(Issue1824::class, Issue1824Mirror::class, $method, $calls);
    }

    public static function calls(): array
    {
        $recorder   = self::recorder();
        $rows       = self::combine([[], ['x' => 1], ['x' => null], ['x' => false], null]);
        $scalars    = self::pairs([null, 0, 1, false, 1.5]);
        $containers = [
            [],
            ['x' => 1],
            ['x' => null],
            ['x' => 0],
            ['x' => ['y' => 2]],
            ['x' => ['y' => null]],
            ['x' => 'str'],
            null,
            5,
            'abc',
            '',
            true,
            1.5,
            self::arrayAccess([]),
            self::arrayAccess(['x' => 1]),
            self::arrayAccess(['x' => null]),
            self::arrayAccess(['x' => ['y' => 3]]),
            self::arrayAccess(['x' => self::arrayAccess(['y' => 4])]),
            self::arrayAccess(['x' => self::arrayAccess([])]),
            static fn () => new ArrayObject(['x' => 1]),
            static fn () => new ArrayObject([]),
            $recorder,
            self::plain(['x' => 1]),
        ];
        $keys       = ['x', 0, '0', '1', 1, -1, 1.0, 1.7, '1.5', true, false, null, 'x1', ' 1', STDIN, 99];
        $objects    = [
            self::plain([]),
            self::plain(['p' => 1]),
            self::plain(['p' => null]),
            self::plain(['p' => ['k' => (object) ['q' => 8]]]),
            self::plain(['p' => ['k' => null]]),
            self::magic([]),
            self::magic(['p' => 1]),
            self::magic(['p' => null]),
            self::magic(['p' => ['k' => self::magic(['q' => 9])]]),
            null,
            5,
            's',
            [],
        ];

        $calls = [
            'offset'         => self::combine($containers, ['B']),
            'nestedOffset'   => self::combine($containers, ['B']),
            'parenthesized'  => self::combine($containers, ['B']),
            'deepOffset'     => self::combine(
                [[], [[1 => [2 => 'deep']]], [[1 => null]], null, 'abc', ['abc']],
                ['B']
            ),
            'offsetVariable' => [
                ...self::combine(
                    [
                        ['x' => 1, 0 => 'zero', 1 => 'one', '' => 'empty'],
                        'abc',
                        self::arrayAccess(['x' => 1, 1 => 2]),
                        static fn () => new ArrayObject(['x' => 1, 1 => 2]),
                        null,
                        7,
                        $recorder,
                    ],
                    $keys,
                    ['B']
                ),
                // Never an offset: an array and an object.
                ...self::combine([['x' => 1], 'abc', null, 7], [[], $recorder], ['B']),
            ],

            'property'        => self::combine($objects, ['B']),
            'propertyChain'   => self::combine($objects, ['B']),
            'dynamicProperty' => self::combine(
                [self::plain(['p' => 1, '5' => 2]), $recorder, self::magic(['p' => 3]), null],
                ['p', 'none', 5, 'secret', 'typed', 'calls', null, 1.5],
                ['B']
            ),

            'staticPropertyOffset' => self::combine(['j', 'z', null, 0], ['B']),
            'constantOffset'       => self::combine(['a', 'n', 'z', 'd'], ['B']),
            'nestedConstantOffset' => self::combine(['e', 'z'], ['B']),
            'literalOffset'        => self::combine([0, 2, 3, -1, '1', 'x'], ['B']),
            'stringLiteralOffset'  => self::combine([0, 2, 3, -1, '1', 'x'], ['B']),
            'stringOffset'         => [...self::combine(['abc'], [0, 2, 3, -1, -4], ['B']), ['', 0, 'B']],

            'chain'                  => [
                [['x' => 1], [], []],
                [[], ['x' => 2], []],
                [[], [], ['x' => 3]],
                [[], [], []],
                [null, null, null],
                [['x' => false], ['x' => 1], []],
            ],
            'keptWhenTheRightThrows' => [[$recorder]],
            'arrayLiteral'           => [[1, ['x' => 5]], [null, []], ['s', null]],
            'castToString'           => [[[]], [['x' => 's']], [['x' => 5]]],
            'assignedToArray'        => [[[]], [['x' => [5]]], [['x' => null]]],
            'whileCondition'         => [[[]], [[1]], [[1, 2, 3]], [[1, 0, 3]], [null]],
            'nativeTypes'            => [[0, false, 0.0, '']],
            'unassignedVariable'     => [[]],
            'nullableString'         => [[], ['v'], [null]],
            'callOnResult'           => [[null], [static fn () => new ArrayObject([1])]],
            'thrown'                 => [[null], [static fn () => new RuntimeException('given')]],
            'operands'               => $scalars,
            'concatOnBothSides'      => $scalars,
            'concatOnTheRight'       => $scalars,
            'repeated'               => [[['l' => [1, 2]], 3], [[], 3], [['x' => 1], 0]],

            'unassignedVariableOffset' => [[]],
            'maybeAnInt'               => [[true], [false]],
            'maybeADouble'             => [[true], [false]],
            'maybeABool'               => [[true], [false]],
            'maybeAssignedInALoop'     => [[true], [false]],
        ];

        $values = self::combine(self::VALUES);
        foreach (['callResult', 'callResultOffset'] as $method) {
            foreach (self::VALUES as $value) {
                $calls[$method][] = [static fn () => static fn () => $value, 'B'];
                $calls[$method][] = [static fn () => static fn () => ['x' => $value], 'B'];
            }
        }

        foreach (
            [
                'staticProperty',
                'undefinedStaticProperty',
                'undefinedStaticPropertyOffset',
                'superglobalOffset',
                'nestedSuperglobalOffset',
            ] as $method
        ) {
            $calls[$method] = $values;
        }

        foreach (
            [
                'condition',
                'elseIfCondition',
                'likelyCondition',
                'switchSubject',
                'ownOffset',
                'assignedToInt',
                'assignedToBool',
                'assignedToDouble',
                'writtenToOffsets',
                'yielded',
                'echoed',
            ] as $method
        ) {
            $calls[$method] = $rows;
        }

        foreach (['lazy' => [], 'conditionWithAnd' => [], 'callInIndex' => ['B']] as $method => $rest) {
            foreach ($rows as [$row]) {
                $calls[$method][] = [$row, $recorder, ...$rest];
            }
        }

        foreach ($rows as [$row]) {
            $calls['undefinedIndex'][] = [$row, [], 'B'];
        }

        foreach (['loopSource', 'loopSourceWithKeys', 'resultIsACopy'] as $method) {
            $calls[$method] = [[[]], [['l' => [3, 4]]], [['l' => null]], [['l' => []]], [null]];
        }

        foreach (['twoArguments', 'negated', 'beforeShortTernary', 'ownDefault'] as $method) {
            $calls[$method] = self::pairs(self::VALUES);
        }

        foreach (['beforeTernary', 'rightOfOr', 'leftOfOr'] as $method) {
            $calls[$method] = self::pairs(self::VALUES, [null, 1]);
        }

        $sets = [];
        foreach ($calls as $method => $lists) {
            $sets[$method] = [$method, $lists];
        }

        return $sets;
    }

    /**
     * @dataProvider ownProperties
     */
    public function testReadsTheObjectItself(string $method, array $arguments, $a): void
    {
        $compiled    = new Issue1824();
        $php         = new Issue1824Mirror();
        $compiled->a = $a;
        $php->a      = $a;

        $this->assertMatchesPhp(
            static fn () => $compiled->$method(...$arguments),
            static fn () => $php->$method(...$arguments),
            "in $method()"
        );
    }

    public static function ownProperties(): array
    {
        return [
            'a null property'      => ['ownProperty', ['B'], null],
            'a property'           => ['ownProperty', ['B'], 3],
            'a falsy property'     => ['ownProperty', ['B'], 0],
            'an undefined property' => ['undefinedOwnProperty', ['B'], null],
            'a property default'   => ['propertyDefault', [], null],
        ];
    }

    public function testKeepsWorkingInAClosure(): void
    {
        foreach ([[], ['x' => 1], ['x' => null], null] as $value) {
            $this->assertSame(
                (Issue1824Mirror::inClosure($value))('B'),
                (Issue1824::inClosure($value))('B')
            );
        }
    }

    /**
     * @dataProvider constants
     */
    public function testIsAConstantExpression(string $name): void
    {
        $this->assertSame(
            constant(Issue1824Mirror::class . '::' . $name),
            constant(Issue1824::class . '::' . $name)
        );
    }

    public static function constants(): array
    {
        return [
            'null on the left'           => ['FOLDED'],
            'an array on the right'      => ['FOLDED_ARRAY'],
            'an offset'                  => ['FOLDED_OFFSET'],
            'a missing offset, silently' => ['FOLDED_MISSING_OFFSET'],
            'a falsy left side'          => ['FOLDED_FALSY'],
        ];
    }

    /**
     * @dataProvider repeatedCalls
     */
    public function testDoesNotLeak(string $method, array $arguments): void
    {
        $run = static function (int $times) use ($method, $arguments): void {
            for ($i = 0; $i < $times; $i++) {
                self::observe([Issue1824::class, $method], $arguments);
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
            'a loop'                   => ['repeated', [['l' => [$string]], 5]],
            'an array offset'          => ['nestedOffset', [['x' => ['y' => $string]], 'B']],
            'a string offset'          => ['offsetVariable', [$string, 3, 'B']],
            'ArrayAccess'              => ['nestedOffset', [self::arrayAccess(['x' => ['y' => $string]]), 'B']],
            'nested ArrayAccess'       => [
                'nestedOffset',
                [self::arrayAccess(['x' => self::arrayAccess(['y' => $string])]), 'B'],
            ],
            'magic properties'         => ['property', [self::magic(['p' => $string]), 'B']],
            'the result of a call'     => ['callResultOffset', [static fn () => static fn () => ['x' => [1]], 'B']],
            'the fallback'             => ['concatOnTheRight', [null, 'b']],
            'a chain'                  => ['chain', [[], [], ['x' => [$string]]]],
            'a throw on the right'     => ['keptWhenTheRightThrows', [self::recorder()]],
            'an illegal offset'        => ['offsetVariable', [['x' => 1], [], 'B']],
            'an illegal string offset' => ['offsetVariable', ['abc', [], 'B']],
        ];
    }
}
