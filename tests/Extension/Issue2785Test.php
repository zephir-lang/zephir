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

use LogicException;
use PHPUnit\Framework\TestCase;
use RuntimeException;
use Stub\Generators;
use Stub\Issue2785;
use Stub\Issue2785Child;

/**
 * A generator body sees the class, `$this` and arguments of the call that
 * created it, whoever iterates it. Every expected value is what the same
 * generator written in PHP yields.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2785
 */
final class Issue2785Test extends TestCase
{
    private const CHILD_NAMES = ['Issue2785Child', Issue2785Child::class, Issue2785Child::class, Issue2785Child::class];

    public static function name(): string
    {
        return 'Issue2785Test';
    }

    public function testStaticResolvesToTheCalledClassUnderIteratorToArray(): void
    {
        $this->assertSame(self::CHILD_NAMES, iterator_to_array(Issue2785Child::names(), false));
    }

    public function testStaticResolvesToTheCalledClassUnderForeachInAMethod(): void
    {
        $values = [];
        foreach (Issue2785Child::names() as $value) {
            $values[] = $value;
        }

        $this->assertSame(self::CHILD_NAMES, $values);
    }

    public function testStaticResolvesToTheCalledClassWhenZephirCodeIterates(): void
    {
        $this->assertSame(self::CHILD_NAMES, Issue2785::collect(Issue2785Child::names()));
    }

    public function testStaticResolvesToAPhpSubclass(): void
    {
        $subclass = new class () extends Issue2785Child {
            public static function name(): string
            {
                return 'php';
            }
        };
        $class = get_class($subclass);

        $this->assertSame(['php', $class, $class, $class], iterator_to_array($subclass::names(), false));
    }

    public function testInstanceGeneratorKeepsItsObjectInsideAnotherObject(): void
    {
        $resumer = new class () {
            public static function name(): string
            {
                return 'resumer';
            }

            public function label(): string
            {
                return 'resumer-label';
            }

            public function drain(iterable $generator): array
            {
                $values = [];
                foreach ($generator as $value) {
                    $values[] = $value;
                }

                return $values;
            }
        };

        $this->assertSame(
            ['Issue2785Child', 'label:' . Issue2785Child::class, 'label:' . Issue2785Child::class],
            $resumer->drain((new Issue2785Child())->labels())
        );
    }

    public function testFuncGetArgsReadTheArgumentsOfTheCreatingCall(): void
    {
        $this->assertSame([2, ['x', 'y'], 'x'], iterator_to_array(Issue2785::arguments('x', 'y'), false));
    }

    public function testFuncNumArgsCountsOnlyThePassedArguments(): void
    {
        $this->assertSame([1, ['x'], 'x'], iterator_to_array(Issue2785::arguments('x'), false));
    }

    public function testExceptionFromTheBodyLeavesAUserlandForeach(): void
    {
        $values = [];
        try {
            foreach ((new Generators())->boom() as $value) {
                $values[] = $value;
            }
            $values[] = 'after';
        } catch (RuntimeException $e) {
            $values[] = $e->getMessage();
        }

        $this->assertSame([1, 'boom'], $values);
    }

    public function testExceptionFromPhpCodeTheBodyCallsLeavesAUserlandForeach(): void
    {
        $values = [];
        try {
            foreach (Issue2785::failing(fn () => throw new LogicException('callback')) as $value) {
                $values[] = $value;
            }
            $values[] = 'after';
        } catch (LogicException $e) {
            $values[] = $e->getMessage();
        }

        $this->assertSame([1, 'callback'], $values);
    }
}
