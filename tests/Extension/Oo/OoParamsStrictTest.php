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

namespace Extension\Oo;

use PHPUnit\Framework\TestCase;
use Stub\Oo\OoParams;

final class OoParamsStrictTest extends TestCase
{
    private OoParams $test;

    protected function setUp(): void
    {
        $this->test = new OoParams();
    }

    public function testSetStrictAgeSuccess(): void
    {
        $this->assertSame($this->test->setStrictAge(17), 17);
    }

    public function testSetStrictAverageSuccess(): void
    {
        $this->assertSame($this->test->setStrictAverage(17.1), 17.1);
    }

    public function testSetStrictNameSuccess(): void
    {
        $this->assertSame($this->test->setStrictName('peter'), 'peter');
    }

    public function testShouldThrowTypeErrorForInt1(): void
    {
        $this->expectException(\TypeError::class);
        $this->expectExceptionMessage(
            'Stub\Oo\OoParams::setStrictAge(): Argument #1 ($age) must be of type int, float given'
        );

        $this->test->setStrictAge(17.0);
    }

    public function testShouldThrowTypeErrorForInt2(): void
    {
        $this->expectException(\TypeError::class);
        $this->expectExceptionMessage(
            'Stub\Oo\OoParams::setStrictAge(): Argument #1 ($age) must be of type int, string given'
        );

        $this->test->setStrictAge('17');
    }

    /**
     * @issue https://github.com/zephir-lang/zephir/issues/2746
     */
    public function testShouldThrowTypeErrorForDouble(): void
    {
        $this->expectException(\TypeError::class);
        $this->expectExceptionMessage('must be of type float, string given');

        $this->test->setStrictAverage('a');
    }

    public function testShouldThrowTypeErrorForString(): void
    {
        $this->expectException(\TypeError::class);
        $this->expectExceptionMessage(
            'Stub\Oo\OoParams::setStrictName(): Argument #1 ($name) must be of type string, int given'
        );

        $this->test->setStrictName(1234);
    }

    /**
     * A Zephir method calls like a PHP file without `strict_types`.
     *
     * @issue https://github.com/zephir-lang/zephir/issues/2275
     */
    public function testCallFromZephirLandConvertsTheArgument(): void
    {
        $this->assertSame('12345', $this->test->setStrictNameFromZephirLand());
    }
}
