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

final class EvalTest extends TestCase
{
    public function testEval(): void
    {
        $test = new \Stub\EvalTest();

        $this->assertSame(2, $test->evalCode('return 1 + 1;'));
        $this->assertSame(8, $test->evalCode('$g = pow(2, 2); return $g * 2;'));
    }

    /**
     * The static variables of the evaluated code itself were never released
     * since PHP 8.1.
     *
     * @issue https://github.com/zephir-lang/zephir/issues/2934
     */
    public function testStaticVariablesOfTheCodeAreReleased(): void
    {
        $test  = new \Stub\EvalTest();
        $calls = function (int $times) use ($test): int {
            for ($i = 0; $i < $times; ++$i) {
                $this->assertSame(1, $test->evalCode('static $list = []; $list[] = str_repeat("x", 100); return count($list);'));
            }

            return memory_get_usage();
        };

        $before = $calls(10);
        $this->assertLessThan(10000, $calls(1000) - $before);
    }
}
