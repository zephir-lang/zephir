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
use Stub\Issue1824Related;

/**
 * The defects `??` had in common with `isset`, `empty`, `fetch`, `?:` and
 * `? :`. Every method runs on the Zephir class and on the same class in plain
 * PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
final class Issue1824RelatedTest extends TestCase
{
    use Issue1824Subjects;

    /**
     * @dataProvider calls
     */
    public function testBehavesLikePhp(string $method, array $calls): void
    {
        $this->assertSameAsPhp(Issue1824Related::class, Issue1824RelatedMirror::class, $method, $calls);
    }

    public static function calls(): array
    {
        $nested = self::combine([
            [],
            ['x' => 1],
            ['x' => null],
            ['x' => ['y' => 2]],
            ['x' => 'str'],
            null,
            5,
            'abc',
            self::arrayAccess([]),
            self::arrayAccess(['x' => 1]),
            self::arrayAccess(['x' => null]),
            self::arrayAccess(['x' => ['y' => 3]]),
            self::arrayAccess(['x' => self::arrayAccess(['y' => 4])]),
            self::arrayAccess(['x' => self::arrayAccess([])]),
        ]);

        // An offset PHP refuses throws, or deprecates, with its own text.
        $illegal  = self::combine([['x' => 1, 1 => 0], 'abc', null, 5], ['x', 0, 1.7, '1', null, true, [], self::recorder()]);
        $words    = self::pairs(['a', 0], ['c', 0]);
        $branches = self::combine([1, 0], ['x', '', '5', 'long enough to be allocated']);

        $calls = [
            'issetNested'        => $nested,
            'issetParenthesized' => $nested,
            'emptyNested'        => $nested,
            'fetchNested'        => $nested,
            'issetVariable'      => $illegal,
            'emptyVariable'      => $illegal,

            'issetUndefinedStatic' => [[]],
            'issetStatic'          => self::combine(['k', 'none']),
            'constantOffset'       => self::combine(['a', 'n', 'd']),

            'twoShortTernaries'     => self::pairs([10, 3, 0, null]),
            'twoTernaries'          => self::pairs([10, 3, 0, null]),
            'ternariesInAnArray'    => $words,
            'ternariesInACall'      => $words,
            'ternariesConcatenated' => $words,
            'callInATernary'        => self::combine([1, 0], ['a', 'b'], ['a', 'b']),
            'shortTernaryLoop'      => self::combine([[1, 2, 3], [], null]),
            'ternaryLoop'           => self::combine([[1, 2, 3], [], null]),

            'readsItselfInBranches'      => $branches,
            'arrayOfItselfInBranches'    => $branches,
            'ternaryOfItselfInBranches'  => $branches,
            'coalesceOfItselfInBranches' => $branches,
            'readBeforeItIsAssigned'     => $branches,
            'readInACondition'           => $branches,
            'readInACall'                => $branches,
            'assignedBeforeTheBranches'  => self::combine([1, 0]),

            'nullWhenUnassigned'            => [[true], [false]],
            'identicalToNullWhenUnassigned' => [[true], [false]],
            'passedWhenUnassigned'          => [[true], [false]],
        ];

        $sets = [];
        foreach ($calls as $method => $lists) {
            $sets[$method] = [$method, $lists];
        }

        return $sets;
    }

    /**
     * `static::` names the called class, which may be a PHP one with static
     * properties Zephir never sees.
     */
    public function testLooksUpAStaticPropertyOfTheCalledClass(): void
    {
        $children = [
            [
                get_class(new class () extends Issue1824Related {
                    public static $late = ['x' => 1, 'n' => null];
                }),
                get_class(new class () extends Issue1824RelatedMirror {
                    public static $late = ['x' => 1, 'n' => null];
                }),
            ],
            [
                get_class(new class () extends Issue1824Related {
                    public static $late = null;
                }),
                get_class(new class () extends Issue1824RelatedMirror {
                    public static $late = null;
                }),
            ],
            [Issue1824Related::class, Issue1824RelatedMirror::class],
        ];

        foreach ($children as [$compiled, $php]) {
            $this->assertSameAsPhp($compiled, $php, 'issetLateStatic', [[]]);
            $this->assertSameAsPhp($compiled, $php, 'emptyLateStatic', [[]]);
            $this->assertSameAsPhp($compiled, $php, 'issetLateStaticOffset', [['x'], ['n'], ['none']]);
        }
    }

    /**
     * A value read from a property before an arm that writes the property.
     */
    public function testAnArmMayChangeThePropertyAVariableWasReadFrom(): void
    {
        foreach (['keepsValueAcrossTernary', 'keepsValueAcrossShortTernary'] as $method) {
            foreach ([1, 0] as $condition) {
                $this->assertMatchesPhp(
                    static fn () => (new Issue1824Related())->$method($condition),
                    static fn () => (new Issue1824RelatedMirror())->$method($condition),
                    "in $method($condition)"
                );
            }
        }
    }
}
