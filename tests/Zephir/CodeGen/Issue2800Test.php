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

namespace Zephir\Test\CodeGen;

use PHPUnit\Framework\TestCase;

/**
 * `+`, `-` and `*` of a zval and a native integer pass the integer straight
 * to a kernel helper that computes an int operand inline and hands any other
 * value to PHP's operator. The integer is no longer copied into a temporary
 * zval first. A zval with a double, a bool or another zval keeps PHP's
 * operator, and two native numbers keep C arithmetic. `*` takes its operands
 * in the order PHP's VM runs them.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2800
 */
final class Issue2800Test extends TestCase
{
    use CompilesZephirSource;

    private const SOURCE = <<<'ZEP'
namespace Stub\Issue2800;

class Shapes
{
    public function varPlusLiteral(var a)
    {
        return a + 1;
    }

    public function varMinusLiteral(var a)
    {
        return a - 1;
    }

    public function varTimesLiteral(var a)
    {
        return a * 2;
    }

    public function literalPlusVar(var a)
    {
        return 1 + a;
    }

    public function literalMinusVar(var a)
    {
        return 1 - a;
    }

    public function literalTimesVar(var a)
    {
        return 2 * a;
    }

    public function varPlusLong(var a, long b)
    {
        return a + b;
    }

    public function longTimesVar(long b, var a)
    {
        return b * a;
    }

    public function compound(var a)
    {
        let a += 1;
        let a -= 2;
        let a *= 3;

        return a;
    }

    public function varPlusVar(var a, var b)
    {
        return a + b;
    }

    public function varPlusDouble(var a)
    {
        return a + 1.5;
    }

    public function varPlusBool(var a, bool b)
    {
        return a + b;
    }

    public function longPlusLong(long a, long b)
    {
        return a + b;
    }
}
ZEP;

    private string $generated = '';

    protected function setUp(): void
    {
        $this->setUpCodeGen('zephir_issue2800_', ['stub/issue2800']);
        $this->compileSource('Stub\\Issue2800\\Shapes', 'stub/issue2800/shapes.zep', self::SOURCE);
        $this->generated = $this->generatedC('stub/issue2800/shapes.zep');
    }

    protected function tearDown(): void
    {
        $this->tearDownCodeGen();
    }

    public static function nativeIntegerProvider(): array
    {
        return [
            'var + literal' => ['varPlusLiteral', '/zephir_add_zval_long\([^,]+, a, 1\);/'],
            'var - literal' => ['varMinusLiteral', '/zephir_sub_zval_long\([^,]+, a, 1\);/'],
            'var * literal' => ['varTimesLiteral', '/zephir_mul_zval_long\([^,]+, a, 2\);/'],
            'literal + var' => ['literalPlusVar', '/zephir_add_long_zval\([^,]+, 1, a\);/'],
            'literal - var' => ['literalMinusVar', '/zephir_sub_long_zval\([^,]+, 1, a\);/'],
            'literal * var' => ['literalTimesVar', '/zephir_mul_zval_long\([^,]+, a, 2\);/'],
            'var + long'    => ['varPlusLong', '/zephir_add_zval_long\([^,]+, a, b\);/'],
            'long * var'    => ['longTimesVar', '/zephir_mul_long_zval\([^,]+, b, a\);/'],
        ];
    }

    /**
     * @dataProvider nativeIntegerProvider
     */
    public function testShouldPassTheIntegerToTheHelperUnboxed(string $name, string $call): void
    {
        $body = $this->method($name);

        $this->assertMatchesRegularExpression($call, $body);
        $this->assertStringNotContainsString('ZVAL_LONG(', $body, 'The integer must not be boxed');
        $this->assertStringNotContainsString('zephir_add_function(', $body);
        $this->assertStringNotContainsString('zephir_sub_function(', $body);
        $this->assertStringNotContainsString('mul_function(', $body);
    }

    /**
     * PHP's VM runs `2 * $a` as `$a * 2`, which shows in the TypeError for an
     * array, but `1 + $a` and `$b * $a` as written.
     */
    public function testShouldOrderTheOperandsAsPhpRunsThem(): void
    {
        $this->assertMatchesRegularExpression('/zephir_mul_zval_long\([^,]+, a, 2\);/', $this->method('literalTimesVar'));
        $this->assertMatchesRegularExpression('/zephir_add_long_zval\([^,]+, 1, a\);/', $this->method('literalPlusVar'));
        $this->assertMatchesRegularExpression('/zephir_mul_long_zval\([^,]+, b, a\);/', $this->method('longTimesVar'));
    }

    public function testShouldCheckForAnExceptionAfterTheHelper(): void
    {
        $this->assertMatchesRegularExpression(
            '/zephir_add_zval_long\([^;]+\);\s*if \(UNEXPECTED\(EG\(exception\)\)\)/',
            $this->method('varPlusLiteral')
        );
    }

    public function testShouldUseTheHelpersForCompoundAssignments(): void
    {
        $body = $this->method('compound');

        $this->assertStringContainsString('zephir_add_zval_long(', $body);
        $this->assertStringContainsString('zephir_sub_zval_long(', $body);
        $this->assertStringContainsString('zephir_mul_zval_long(', $body);
        $this->assertStringNotContainsString('ZVAL_LONG(', $body);
    }

    public static function zvalOperatorProvider(): array
    {
        return [
            'var + var'    => ['varPlusVar', 'zephir_add_function('],
            'var + double' => ['varPlusDouble', 'zephir_add_function('],
            'var + bool'   => ['varPlusBool', 'zephir_add_function('],
        ];
    }

    /**
     * @dataProvider zvalOperatorProvider
     */
    public function testShouldKeepPhpsOperatorWithoutANativeInteger(string $name, string $operator): void
    {
        $body = $this->method($name);

        $this->assertStringContainsString($operator, $body);
        $this->assertStringNotContainsString('_zval_long(', $body);
        $this->assertStringNotContainsString('_long_zval(', $body);
    }

    public function testShouldKeepCArithmeticForTwoNativeIntegers(): void
    {
        $body = $this->method('longPlusLong');

        $this->assertStringContainsString('(a + b)', $body);
        $this->assertStringNotContainsString('zephir_add_', $body);
    }

    private function method(string $name): string
    {
        $body = $this->methodBody($this->generated, 'PHP_METHOD(Stub_Issue2800_Shapes, ' . $name . ')');
        $this->assertNotSame('', $body, 'Generated method ' . $name . ' not found');

        return $body;
    }
}
