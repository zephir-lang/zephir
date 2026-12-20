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
use Stub\Issue2892;
use UnexpectedValueException;

/**
 * A subclass reads and writes the protected properties its parent inherits
 * from a grandparent outside the extension, as the same PHP class does.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2892
 */
final class Issue2892Test extends TestCase
{
    public function testReadsGrandparentPropertyThroughThis(): void
    {
        $this->assertSame(self::twin('m', 7)->readMessage(), (new Issue2892('m', 7))->readMessage());
    }

    public function testAssignsGrandparentPropertyToALocal(): void
    {
        $this->assertSame(self::twin('m', 7)->readCode(), (new Issue2892('m', 7))->readCode());
    }

    public function testReadsGrandparentPropertyOfAnotherInstance(): void
    {
        $this->assertSame(
            self::twin('m', 7)->readOther(self::twin('other', 3)),
            (new Issue2892('m', 7))->readOther(new Issue2892('other', 3))
        );
    }

    public function testWritesGrandparentProperty(): void
    {
        $zephir = new Issue2892('m', 7);
        $php    = self::twin('m', 7);

        $this->assertSame($php->writeMessage('changed'), $zephir->writeMessage('changed'));
        $this->assertSame($php->getMessage(), $zephir->getMessage());
    }

    private static function twin(string $message, int $code): UnexpectedValueException
    {
        return new class ($message, $code) extends UnexpectedValueException {
            public function readMessage()
            {
                return $this->message;
            }

            public function readCode()
            {
                $code = $this->code;

                return $code;
            }

            public function readOther(self $other): array
            {
                return [$other->message, $other->code];
            }

            public function writeMessage(string $message)
            {
                $this->message = $message;

                return $this->message;
            }
        };
    }
}
