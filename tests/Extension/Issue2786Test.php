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
use Error;
use IteratorIterator;
use PHPUnit\Framework\TestCase;
use Stub\Issue2786;

/**
 * A method call asks the object's get_method handler, as PHP's does, so a
 * method the handler provides, such as Closure::__invoke(), can be called.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2786
 */
final class Issue2786Test extends TestCase
{
    public function testClosureInvokeReturnsTheClosureResult(): void
    {
        $this->assertSame(21, (new Issue2786())->invoke(fn ($x) => $x + 1, 20));
    }

    public function testClosureInvokeAsStatementRunsTheClosure(): void
    {
        $calls = 0;

        $result = (new Issue2786())->invokeAsStatement(function ($x) use (&$calls) {
            $calls += $x;
        }, 3);

        $this->assertSame(['done', 3], [$result, $calls]);
    }

    public function testClosureInvokeByNameIgnoresCase(): void
    {
        $this->assertSame(40, (new Issue2786())->invokeByName(fn ($x) => $x * 2, '__INVOKE', 20));
    }

    public function testZephirClosureInvoke(): void
    {
        $this->assertSame(15, (new Issue2786())->invokeOwnClosure(5));
    }

    public function testUndefinedMethodOnClosureStillThrows(): void
    {
        $this->expectException(Error::class);
        $this->expectExceptionMessage('Call to undefined method Closure::missing()');

        (new Issue2786())->invokeByName(fn ($x) => $x, 'missing', 1);
    }

    public function testIteratorIteratorForwardsToItsInnerIterator(): void
    {
        $this->assertSame(3, (new Issue2786())->forwardedCount(new IteratorIterator(new ArrayIterator([1, 2, 3]))));
    }

    public function testMethodExistsKeepsTheObjectItWasAsked(): void
    {
        $iterator = new IteratorIterator(new ArrayIterator([1]));

        $this->assertSame(IteratorIterator::class, (new Issue2786())->methodExistsKeepsObject($iterator));
    }
}
