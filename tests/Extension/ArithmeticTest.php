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
use Stub\Arithmetic;

final class ArithmeticTest extends TestCase
{
    protected Arithmetic $class;

    protected function setUp(): void
    {
        $this->class = new Arithmetic();
    }

    public function testIntSum(): void
    {
        $this->assertSame($this->class->intSum(), 3);
        $this->assertSame($this->class->int2Sum(), 3);
        $this->assertSame($this->class->intSumSimple(), 3);
    }

    public function testDoubleSum(): void
    {
        $this->assertSame($this->class->doubleSum(), 3.0);
        $this->assertSame($this->class->double2Sum(), 3.0);
        $this->assertSame($this->class->doubleSumSimple(), 3.0);
        $this->assertSame($this->class->doubleSum2Simple(), 3.0);
    }

    public function testSummTest(): void
    {
        $this->assertSame($this->class->varSum(), 3);
        $this->assertSame($this->class->varSumSimple(), 3);
        $this->assertSame($this->class->intDoubleSum(), 3);
        $this->assertSame($this->class->intDoubleSumSimple(), 3);
        $this->assertSame($this->class->doubleIntSum(), 3.0);
        $this->assertSame($this->class->doubleIntSumSimple(), 3.0);
        $this->assertSame($this->class->varIntSum(), 3);
        $this->assertSame($this->class->intVarSum(), 3);
        $this->assertSame($this->class->intVarImplicitCastSum(), 3);
        $this->assertSame($this->class->intVarImplicitCast2Sum(), 3);
        $this->assertSame($this->class->complexSum(), 3.0);
        $this->assertSame(true + true, $this->class->complex2Sum());
        $this->assertSame(true + 1.0, $this->class->complex3Sum());

        $this->assertSame(2.0, $this->class->complex4Sum());
        $this->assertSame(2, $this->class->complex5Sum());
        $this->assertSame(true + 1, $this->class->complex6Sum());
        $this->assertSame(3, $this->class->complex7Sum());
        $this->assertSame(3, $this->class->complex9Sum());
        $this->assertSame($this->class->complex10Sum(), 3.0);
        $this->assertSame($this->class->complex11Sum(), 3.0);
        $this->assertSame($this->class->complex12Sum(), 3);
        $this->assertSame(true + true, $this->class->complex13Sum());
        $this->assertSame($this->class->complex14Sum(), 2);
        $this->assertTrue($this->class->complex15Sum());
        $this->assertSame($this->class->complex17Sum(), 2.0);
        $this->assertSame($this->class->complex18Sum(), 4.0);
        $this->assertSame($this->class->complex19Sum(), 4.0);
        $this->assertSame($this->class->complex20Sum(), 8.0);
        $this->assertSame($this->class->complex21Sum(), 12.0);
        $this->assertSame($this->class->complex22Sum(), 21.0);
        $this->assertSame($this->class->complex23Sum(), 2.0);
        $this->assertSame($this->class->complex24Sum(), 3.0);
    }

    public function testBoolSum(): void
    {
        $this->assertTrue($this->class->boolSum());
        $this->assertTrue($this->class->bool2Sum());
        $this->assertTrue($this->class->bool3Sum());
        $this->assertTrue($this->class->boolSumSimple());
    }

    public function testVarLess(): void
    {
        $this->assertTrue($this->class->less1());
        $this->assertFalse($this->class->less2());

        /*
         * X < 5
         */
        $this->assertFalse($this->class->less3(100));
        $this->assertFalse($this->class->less3(6));
        $this->assertFalse($this->class->less3(5));
        $this->assertTrue($this->class->less3(4));

        /*
         * X < 5.0
         */
        $this->assertFalse($this->class->less4(100));
        $this->assertFalse($this->class->less4(6));
        $this->assertFalse($this->class->less4(5));
        $this->assertTrue($this->class->less4(4));
    }

    public function testVarGreater(): void
    {
        $this->assertFalse($this->class->greater1());
        $this->assertTrue($this->class->greater2());

        /*
         * X > 5
         */
        $this->assertTrue($this->class->greater3(100));
        $this->assertTrue($this->class->greater3(6));
        $this->assertFalse($this->class->greater3(5));
        $this->assertFalse($this->class->greater3(4));

        /*
         * X > 5.0
         */
        $this->assertTrue($this->class->greater4(100));
        $this->assertTrue($this->class->greater4(6));
        $this->assertFalse($this->class->greater4(5));
        $this->assertFalse($this->class->greater4(4));
    }

    public function testAddSum(): void
    {
        $this->assertSame($this->class->addSum1(), 10);
        $this->assertSame($this->class->addSum2(), 0);
        $this->assertSame($this->class->addSum2b(), 5);
        $this->assertSame($this->class->addSum3(), 1);
        $this->assertSame($this->class->addSum4(), 0);
        $this->assertSame($this->class->addSum5(), 1);
        $this->assertSame($this->class->addSum6(), 1);
        $this->assertSame($this->class->addSum7(), 10.0);
        $this->assertSame($this->class->addSum8(), 0.0);
        $this->assertSame($this->class->addSum8b(), 6.3);

        $this->assertSame($this->class->addSum9(), 1.0);
        $this->assertSame($this->class->addSum10(), 0.0);
        $this->assertSame($this->class->addSum11(), 1.0);
        $this->assertSame($this->class->addSum12(), 10);
        $this->assertSame($this->class->addSum13(), 1);

        $this->assertSame($this->class->addSum14(), 0);
        $this->assertSame($this->class->addSum15(), 1);
        $this->assertSame($this->class->addSum16(), 10.0);
        $this->assertSame($this->class->addSum17(), 1.0);
        $this->assertSame($this->class->addSum18(), 0.0);
        $this->assertSame($this->class->addSum19(), 1.0);
        $this->assertSame($this->class->addSum20(), 1);

        $this->assertSame($this->class->addSum21(), 1.0);
        $this->assertSame(0.0 + 1, $this->class->addSum22());
        $this->assertSame($this->class->addSum23(), 1 + (1 << 10));
        $this->assertSame($this->class->addSum24(1), 1 + (1 << 10));
    }

    public function testSubTest(): void
    {
        $this->assertSame($this->class->intSub(), -1);
        $this->assertSame($this->class->intSub2(), -1);
        $this->assertSame($this->class->intLetSub(), -1);
        $this->assertSame($this->class->intSubSimple(), -1);

        $this->assertSame((bool) (true - true), $this->class->boolSub());
        $this->assertSame((bool) (true - 2), $this->class->bool2Sub());
        $this->assertSame((bool) (true - false), $this->class->bool3Sub());
        $this->assertSame((bool) (true - true), $this->class->bool4Sub());
        $this->assertTrue($this->class->boolSubSimple());
        $this->assertSame($this->class->doubleSub(), -1.0);
        $this->assertSame($this->class->double2Sub(), -1.0);
        $this->assertSame($this->class->doubleSubSimple(), -1.0);
        $this->assertSame($this->class->doubleSub2Simple(), -1.0);
        $this->assertSame($this->class->varSub(), -1);
        $this->assertSame($this->class->varSubSimple(), -1);
        $this->assertSame($this->class->intDoubleSub(), -1);
        $this->assertSame($this->class->intDoubleSubSimple(), -1);
        $this->assertSame($this->class->doubleIntSub(), -1.0);
        $this->assertSame($this->class->doubleIntSubSimple(), -1.0);
        $this->assertSame($this->class->varIntSub(), -1);
        $this->assertSame($this->class->intVarSub(), 1);
        $this->assertSame($this->class->intVarImplicitCastSub(), 1);
        $this->assertSame($this->class->intVarImplicitCast2Sub(), 1);
        $this->assertSame($this->class->complexSub(), 1.0);
        $this->assertSame(true - true, $this->class->complex2Sub());
        $this->assertSame(true - 1.0, $this->class->complex3Sub());
        $this->assertSame(0.0, $this->class->complex4Sub());
        $this->assertSame($this->class->complex5Sub(), 0);
        $this->assertSame(true - 1, $this->class->complex6Sub());
        $this->assertSame($this->class->complex7Sub(), -1);
        $this->assertSame($this->class->complex9Sub(), 1);
        $this->assertSame($this->class->complex10Sub(), 1.0);
        $this->assertSame($this->class->complex11Sub(), 1.0);
        $this->assertSame($this->class->complex12Sub(), 1);
        $this->assertSame(true - true, $this->class->complex13Sub());
        $this->assertSame($this->class->complex14Sub(), 0);
        $this->assertSame($this->class->complex15Sub(), true);
        $this->assertSame($this->class->complex17Sub(), 0.0);
        $this->assertSame($this->class->complex18Sub(), 0.0);
        $this->assertSame($this->class->complex19Sub(), 0.0);
        $this->assertSame($this->class->complex20Sub(), 0.0);
        $this->assertSame($this->class->complex21Sub(), -2.0);
        $this->assertSame($this->class->complex22Sub(), 3.0);
        $this->assertSame($this->class->complex23Sub(), 0.0);
        $this->assertSame($this->class->complex24Sub(), -1.0);
        $this->assertSame($this->class->sub1(), -10);
        $this->assertSame($this->class->sub2(), 0);
        $this->assertSame($this->class->sub2b(), 5);
        $this->assertSame($this->class->sub3(), -1);
        $this->assertSame($this->class->sub4(), 0);
        $this->assertSame($this->class->sub5(), -1);
        $this->assertSame($this->class->sub6(), -1);
        $this->assertSame($this->class->sub7(), -10.0);
        $this->assertSame($this->class->sub8(), 0.0);
        $this->assertSame($this->class->sub8b(), 6.3);
        $this->assertSame($this->class->sub9(), -1.0);
        $this->assertSame($this->class->sub10(), 0.0);
        $this->assertSame($this->class->sub11(), -1.0);
        $this->assertSame($this->class->sub12(), -10);
        $this->assertSame($this->class->sub13(), -1);
        $this->assertSame($this->class->sub14(), 0);
        $this->assertSame($this->class->sub15(), -1);
        $this->assertSame($this->class->sub16(), -10.0);
        $this->assertSame($this->class->sub17(), -1.0);
        $this->assertSame($this->class->sub18(), 0.0);
        $this->assertSame($this->class->sub19(), -1.0);
        $this->assertSame($this->class->sub20(), -1);
        $this->assertSame($this->class->sub21(), -1.0);
        $this->assertSame(0.0 - 1, $this->class->sub22());
        $this->assertSame($this->class->sub23(), 1 - (1 << 10));
        $this->assertSame($this->class->sub24(1), 1 - (1 << 10));
    }

    public function testMul(): void
    {
        $this->assertSame($this->class->mul1(), 5);
        $this->assertSame($this->class->mul2(5), 25);
        $this->assertSame($this->class->mul3(), 1 * (1 << 10));
    }

    public function testDiv(): void
    {
        $this->assertSame(24.75, $this->class->div1());
        $this->assertSame(24.75, $this->class->div2());
    }

    public function testLetStatement(): void
    {
        $this->assertSame($this->class->letStatementIntMinus(), -1);
        $this->assertSame($this->class->letStatementVarMinus(1), -1);
        $this->assertSame($this->class->letStatementVarMinus(-1), 1);
        $this->assertSame($this->class->letStatementVarMinus(true), -true);
        $this->assertSame($this->class->letStatementVarMinus(false), -false);
        // `-$x` is `$x * -1`, so a non-numeric string is a TypeError as in PHP.
        $empty = '';
        try {
            $php = -$empty;
        } catch (\TypeError $e) {
            $php = $e->getMessage();
        }
        try {
            $zephir = $this->class->letStatementVarMinus($empty);
        } catch (\TypeError $e) {
            $zephir = $e->getMessage();
        }
        $this->assertSame($php, $zephir);
        $this->assertTrue($this->class->letStatementBoolMinus(-1)); // it is zend_bool not zend_var
        $this->assertTrue($this->class->letStatementBoolMinus(1));
        $this->assertTrue($this->class->letStatementBoolMinus(true));
        $this->assertFalse($this->class->letStatementBoolMinus(false));
        $this->assertFalse($this->class->letStatementBoolMinus(0));
    }

    public function testIssue812(): void
    {
        $this->assertSame(1, $this->class->absParam(1));
        $this->assertSame(-1, $this->class->absParam(-1));
        $this->assertSame(-1234567, $this->class->absParam(-1234567));

        $this->assertSame(-1, $this->class->negativeInt(-1));
        $this->assertSame(-1234567, $this->class->negativeInt(-1234567));
        $this->assertSame(1234567, $this->class->negativeInt(1234567));

        $this->assertSame(-1, $this->class->negativeLong(-1));
        $this->assertSame(-1234567, $this->class->negativeLong(-1234567));
        $this->assertSame(1234567, $this->class->negativeLong(1234567));
    }

    public function testIssue2010NumberValPrecision(): void
    {
        // 1e18 + 12 must stay exact, not be rounded through a double
        $this->assertSame(1000000000000000012, $this->class->longPlusVar(12));
        $this->assertSame(1000000000000000012, $this->class->longLiteralPlusVar(12));
    }

    public function testIssue2010ShiftOrPrecedence(): void
    {
        $hmac = [
            195, 27, 216, 98, 57, 79, 54, 206, 194, 54, 232,
            46, 121, 107, 161, 141, 244, 185, 154, 78,
        ];

        $this->assertSame(562951353, $this->class->shiftOrPrecedence($hmac, 14));
    }
}
