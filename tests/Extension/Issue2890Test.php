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

use Issue2890Mirror;
use Issue2890Storage;
use PHPUnit\Framework\TestCase;
use Stub\Issue2890;

use function array_combine;
use function array_reverse;
use function gc_collect_cycles;
use function memory_get_peak_usage;
use function memory_get_usage;
use function memory_reset_peak_usage;
use function range;
use function restore_error_handler;
use function set_error_handler;
use function sprintf;
use function str_repeat;

/**
 * An array a method returns is shared, as PHP's `return` shares it, and the
 * result of a call keeps the array the callee returned until a write
 * separates it. Every case runs against Issue2890Mirror, the same code in
 * plain PHP.
 *
 * The arrays the tests seed are built at run time (range(), appends), so the
 * object is their only holder: a literal of the test file would be a second
 * one.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2890
 */
final class Issue2890Test extends TestCase
{
    /**
     * Room for the zvals and frames of a call: far below the 256 KiB a copy
     * of a 10,000-element array takes.
     */
    private const SLACK = 4096;

    protected function tearDown(): void
    {
        Issue2890::setList([]);
        Issue2890Mirror::setList([]);
    }

    public function testReturningALocalThatSharesThePropertyDoesNotCopyIt(): void
    {
        $subject = new Issue2890();
        $subject->set(range(1, 10000));

        $before = memory_get_usage();
        $result = $subject->localOfProperty();

        $this->assertLessThan(self::SLACK, memory_get_usage() - $before);
        $this->assertSame($subject->items, $result);
    }

    public function testReturningALocalTheCallerStillHoldsDoesNotCopyIt(): void
    {
        $subject = new Issue2890();
        $value   = range(1, 10000);

        $before = memory_get_usage();
        $result = $subject->returnParameter($value);

        $this->assertLessThan(self::SLACK, memory_get_usage() - $before);
        $this->assertSame($value, $result);
    }

    public function testReturningAMethodCallDoesNotCopyTheArray(): void
    {
        $subject = new Issue2890();
        $subject->set(range(1, 10000));

        $before = memory_get_usage();
        $result = $subject->returnCall();

        $this->assertLessThan(self::SLACK, memory_get_usage() - $before);
        $this->assertSame($subject->items, $result);
    }

    public function testReturningAStaticCallDoesNotCopyTheArray(): void
    {
        Issue2890::setList(range(1, 10000));

        $before = memory_get_usage();
        $result = Issue2890::returnStaticCall();

        $this->assertLessThan(self::SLACK, memory_get_usage() - $before);
        $this->assertSame(Issue2890::getList(), $result);
    }

    public function testReturningAFunctionCallDoesNotCopyTheArray(): void
    {
        $subject = new Issue2890();
        $subject->set(range(1, 10000));

        $before = memory_get_usage();
        $result = $subject->returnFunctionCall();

        $this->assertLessThan(self::SLACK, memory_get_usage() - $before);
        $this->assertSame($subject->items, $result);
    }

    public function testReturningACallResultHeldByALocalDoesNotCopyIt(): void
    {
        $subject = new Issue2890();
        $subject->set(range(1, 10000));

        $before = memory_get_usage();
        $result = $subject->readItems();

        $this->assertLessThan(self::SLACK, memory_get_usage() - $before);
        $this->assertSame($subject->items, $result);
    }

    public function testHoldingACallResultInALocalDoesNotCopyIt(): void
    {
        $subject = new Issue2890();
        $subject->set(range(1, 10000));

        [$held, $count] = $subject->holdCallResult();

        $this->assertLessThan(self::SLACK, $held);
        $this->assertSame(10000, $count);
    }

    /**
     * The local holds the only reference: PHP hands it over, so the peak is
     * the array once, not the array and its copy.
     *
     * @requires function memory_reset_peak_usage
     */
    public function testReturningALocalPeaksAsPhpDoes(): void
    {
        $peaks = [];
        foreach ([Issue2890::class, Issue2890Mirror::class] as $class) {
            $subject = new $class();
            $subject->build(10);

            $peaks[$class] = $this->peakOf(static function () use ($subject): void {
                $subject->build(10000);
            });
        }

        $this->assertLessThanOrEqual(
            $peaks[Issue2890Mirror::class] + self::SLACK,
            $peaks[Issue2890::class],
            sprintf('PHP peaks at %d bytes, Zephir at %d', $peaks[Issue2890Mirror::class], $peaks[Issue2890::class])
        );
    }

    /**
     * @return array<string, array{string, callable(): array}>
     */
    public static function writersOfACallResult(): array
    {
        $list   = static fn (): array => range(1, 3);
        $nested = static function (): array {
            $row         = [];
            $row['col']  = 1;
            $row['keep'] = 2;

            return ['row' => $row, 'other' => range(1, 2)];
        };

        return [
            'x[] = v'                    => ['appendToCall', $list],
            'x[k] = v'                   => ['setIndexOfCall', $list],
            'x[a][b] = v'                => ['setNestedOfCall', $nested],
            'x[a][] = v'                 => ['appendNestedOfCall', static fn (): array => ['row' => range(1, 2)]],
            'x[k] += v'                  => ['addToIndexOfCall', $list],
            'x[k] .= v'                  => ['concatToIndexOfCall', static fn (): array => ['text' => str_repeat('a', 2)]],
            'unset x[k]'                 => ['unsetIndexOfCall', $list],
            'unset x[a][b]'              => ['unsetNestedOfCall', $nested],
            'x += array'                 => ['unionWithCall', $list],
            'merge_append(x, ...)'       => ['mergeAppendToCall', $list],
            'sort(x)'                    => ['sortCall', static fn (): array => array_reverse(range(1, 3))],
            'ksort(x)'                   => ['ksortCall', static fn (): array => array_combine(['b', 'a'], range(1, 2))],
            'array_push(x, v)'           => ['pushToCall', $list],
            'array_unshift(x, v)'        => ['unshiftToCall', $list],
            'array_pop(x)'               => ['popFromCall', $list],
            'array_splice(x, 1, 1)'      => ['spliceCall', $list],
            'x->push(v)'                 => ['pushMethodOnCall', $list],
            'array x, writes'            => ['appendToTypedCall', $list],
            'static call result'         => ['appendToStaticCall', $list],
            'function call result'       => ['appendToFunctionCall', $list],
            'call_user_func() result'    => ['appendToCallUserFunc', $list],
            'returned call result'       => ['appendToReturnedCall', $list],
            'returned local'             => ['appendToReturnedLocal', $list],
            'property write after call'  => ['writePropertyAfterCall', $list],
            'loop writing the property'  => ['loopOverCallWritingProperty', $list],
        ];
    }

    /**
     * @dataProvider writersOfACallResult
     *
     * @param callable(): array $seed
     */
    public function testAWriteToACallResultLeavesTheCalleesArray(string $method, callable $seed): void
    {
        $states = [];
        foreach ([Issue2890::class, Issue2890Mirror::class] as $class) {
            $subject = new $class();
            $subject->set($seed());
            $class::setList($seed());

            $result         = $subject->{$method}();
            $states[$class] = [$result, $subject->items, $class::getList()];
        }

        $this->assertSame($states[Issue2890Mirror::class], $states[Issue2890::class]);
    }

    public function testAWriteThroughAnOffsetGetResultLeavesTheObject(): void
    {
        $states = [];
        foreach ([Issue2890::class, Issue2890Mirror::class] as $class) {
            $row        = [];
            $row['col'] = 1;
            $store      = new Issue2890Storage(['row' => $row]);
            $errors     = [];

            set_error_handler(static function (int $level, string $message) use (&$errors): bool {
                $errors[] = [$level, $message];

                return true;
            });

            try {
                (new $class())->setNestedOfOffsetGet($store);
            } finally {
                restore_error_handler();
            }

            $states[$class] = [$store->rows, $errors];
        }

        $this->assertSame($states[Issue2890Mirror::class], $states[Issue2890::class]);
        $this->assertSame(['row' => ['col' => 1]], $states[Issue2890::class][0]);
    }

    /**
     * The bytes allocated at the highest point of `$operation`, above what was
     * in use before it.
     */
    private function peakOf(callable $operation): int
    {
        gc_collect_cycles();
        $base = memory_get_usage();
        memory_reset_peak_usage();

        $operation();

        return memory_get_peak_usage() - $base;
    }
}
