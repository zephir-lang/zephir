<?php

declare(strict_types=1);

/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view
 * the LICENSE file that was distributed with this source code.
 */

namespace Extension;

use PHPUnit\Framework\TestCase;
use Stub\Pregmatch;

use function memory_get_usage;

final class PregmatchTest extends TestCase
{
    private Pregmatch $test;

    protected function setUp(): void
    {
        $this->test = new Pregmatch();
    }

    public function testPregMatch(): void
    {
        $this->assertSame(1, $this->test->testWithoutReturnAndMatches());
        $this->assertSame(['def'], $this->test->testWithoutReturns());
        $this->assertSame(1, $this->test->testWithoutMatches());
        $this->assertSame(1, $this->test->testPregMatchAll());
        $this->assertSame(1, $this->test->testPregMatchFallback());
        $this->assertSame(1, $this->test->testPregMatch2Params('#asd#', 'asd'));
    }

    /**
     * @issue https://github.com/zephir-lang/zephir/issues/287
     */
    public function testCollectMatches(): void
    {
        $this->assertSame(['asd'], $this->test->testPregMatchSaveMatches('asd', '#asd#'));
    }

    /**
     * @issue https://github.com/zephir-lang/zephir/issues/144
     */
    public function testPregMatchAllFlags(): void
    {
        $arr = $this->test->testMatchAllInZep();
        $this->assertSame($arr[0], [['test1', 'test2'], ['test1', 'test2']]);
        $this->assertSame($arr[1], [['test1', 'test1'], ['test2', 'test2']]);
    }

    /**
     * The captures of a `var matches;` were never released: 216 bytes and more
     * for each call.
     *
     * @issue https://github.com/zephir-lang/zephir/issues/2932
     *
     * @dataProvider declaredOnly
     */
    public function testMatchesDeclaredWithoutAValueAreReleased(string $method, mixed $expected): void
    {
        $this->assertSame($expected, $this->test->$method('some text'));

        $calls = function (int $times) use ($method): int {
            for ($i = 0; $i < $times; ++$i) {
                $this->test->$method('some text');
            }

            return memory_get_usage();
        };

        $before = $calls(10);
        $this->assertLessThan(1000, $calls(1000) - $before);
    }

    public static function declaredOnly(): array
    {
        return [
            'preg_match()'          => ['declaredOnly', ['some']],
            'preg_match_all()'      => ['declaredOnlyAll', 2],
            'array'                 => ['declaredArray', ['some']],
            'in a branch'           => ['declaredOnlyInBranch', ['some']],
            'in a loop'             => ['declaredOnlyInLoop', []],
            'assigned afterwards'   => ['declaredOnlyThenAssigned', ['some text']],
            'returned from a catch' => ['declaredOnlyInTry', ['some']],
        ];
    }
}
