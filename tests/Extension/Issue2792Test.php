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
use Stub\Issue2792;

/**
 * A call from Zephir to an internal function runs through the hooks a
 * debugger or profiler installs (zend_execute_internal, the observer API),
 * as a call through zend_call_function() does. Xdebug's own function stack
 * is built from those hooks, so it shows whether they ran.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2792
 */
final class Issue2792Test extends TestCase
{
    public function testXdebugSeesTheInternalFunctionAZephirMethodCalls(): void
    {
        if (!function_exists('xdebug_get_function_stack') || !str_contains((string) ini_get('xdebug.mode'), 'develop')) {
            $this->markTestSkipped('Needs Xdebug in develop mode');
        }

        $stack = (new Issue2792())->map(
            static fn (int $x): array => array_column(xdebug_get_function_stack(), 'function'),
            [1]
        )[0];

        $this->assertSame(['map', 'array_map'], array_slice($stack, -3, 2));
    }
}
