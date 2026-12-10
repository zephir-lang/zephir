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

use Issue2798Mirror;
use PHPUnit\Framework\TestCase;
use Stub\Issue2798;

use function function_exists;
use function in_array;
use function memory_get_usage;
use function str_repeat;
use function xdebug_info;

/**
 * A call to a method that opens a memory frame allocates nothing for the
 * frame, as a call to a PHP method allocates nothing for its call frame. A
 * `string` parameter that defaults to a literal or to null allocates nothing
 * either, and a string parameter returned before a later call releases what
 * the frame holds.
 *
 * Every case runs against Issue2798Mirror, the same code in plain PHP.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2798
 */
final class Issue2798Test extends TestCase
{
    use AssertsPhpParity;

    /**
     * @dataProvider usageProvider
     */
    public function testCallAllocatesNothingWhileItRuns(string $method, array $arguments): void
    {
        if ([] !== $arguments && function_exists('xdebug_info') && in_array('develop', xdebug_info('mode'), true)) {
            $this->markTestSkipped('Xdebug\'s develop mode keeps a copy of the arguments of each internal call');
        }

        $this->assertSame(0, $this->usageInside(new Issue2798Mirror(), $method, $arguments), 'PHP: ' . $method);
        $this->assertSame(0, $this->usageInside(new Issue2798(), $method, $arguments), 'Zephir: ' . $method);
    }

    public static function usageProvider(): array
    {
        return [
            'a call opening the frame'           => ['frameUsage', []],
            'four nested frames'                 => ['nestedUsage', [4]],
            'more than 24 variables in a frame'  => ['manyLocalsUsage', []],
            'two string parameters and a frame'  => [
                'stringParamsUsage',
                [str_repeat('n', 64) . '1', str_repeat('a', 64) . '2'],
            ],
            'a string parameter left to its literal default' => ['defaultLiteralUsage', []],
        ];
    }

    /**
     * @dataProvider defaultsProvider
     */
    public function testStringDefaultsMatchPhp(string $method, array $arguments): void
    {
        $this->assertMatchesPhp(
            static fn () => (new Issue2798())->{$method}(...$arguments),
            static fn () => (new Issue2798Mirror())->{$method}(...$arguments),
            $method
        );
    }

    public static function defaultsProvider(): array
    {
        $cases = [];
        foreach (['defaultLiteral', 'defaultLiteralFramed'] as $method) {
            $cases[$method . ' omitted'] = [$method, []];
            $cases[$method . ' given']   = [$method, ['given']];
            $cases[$method . ' empty']   = [$method, ['']];
        }

        foreach (['defaultNull', 'defaultNullFramed'] as $method) {
            $cases[$method . ' omitted']       = [$method, []];
            $cases[$method . ' explicit null'] = [$method, [null]];
            $cases[$method . ' given']         = [$method, ['given']];
        }

        foreach (['earlyReturn', 'earlyReturnDefault'] as $method) {
            $cases[$method . ' early'] = [$method, ['given']];
            $cases[$method . ' late']  = [$method, ['x']];
        }
        $cases['earlyReturnDefault omitted'] = ['earlyReturnDefault', []];

        return $cases;
    }

    /**
     * @dataProvider retainingProvider
     */
    public function testCallsRetainNothing(string $method): void
    {
        $this->assertSame(0, $this->retained([new Issue2798Mirror(), $method]), 'PHP: ' . $method);
        $this->assertSame(0, $this->retained([new Issue2798(), $method]), 'Zephir: ' . $method);
    }

    public static function retainingProvider(): array
    {
        return [
            'string returned before the call opening the frame'      => ['earlyReturn'],
            'defaulted string returned before the call opening it'   => ['earlyReturnDefault'],
            'literal default given, with a frame'                    => ['defaultLiteralFramed'],
            'null default given, with a frame'                       => ['defaultNullFramed'],
            'literal default given, without a frame'                 => ['defaultLiteral'],
            'null default given, without a frame'                    => ['defaultNull'],
        ];
    }

    /**
     * A frame takes more variables than the compiler counted, from C code,
     * and releases every one of them.
     */
    public function testFrameReleasesVariablesBeyondItsSlots(): void
    {
        $object = new Issue2798();
        $object->observeBeyondSlots(100);

        $before = memory_get_usage();
        $object->observeBeyondSlots(100);

        $this->assertSame($before, memory_get_usage());
    }

    /**
     * What the call holds while it runs: the usage the method reads, less the
     * usage before the call. The method runs twice first, so that a call site
     * cache or a string made once is not counted.
     */
    private function usageInside(object $object, string $method, array $arguments): int
    {
        $object->{$method}(...$arguments);
        $object->{$method}(...$arguments);

        $before = memory_get_usage();
        $inside = $object->{$method}(...$arguments);

        return $inside - $before;
    }

    /**
     * What 200 calls with fresh strings leave behind.
     */
    private function retained(callable $call): int
    {
        $call(str_repeat('a', 1024) . 'warm');

        $before = memory_get_usage();
        for ($i = 0; $i < 200; $i++) {
            $call(str_repeat('a', 1024) . $i);
        }

        return memory_get_usage() - $before;
    }
}
