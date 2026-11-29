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

namespace Zephir\Test\Class\Definition\Reflection;

use PHPUnit\Framework\TestCase;
use ReflectionClass;
use ReflectionClassConstant;
use Zephir\Class\Definition\Reflection\ConstantConverter;
use Zephir\Exception\CompilerException;
use Zephir\Test\Fixture\Flatten\Php81\EnumConstants;
use Zephir\Test\Fixture\Flatten\Shapes;
use Zephir\Test\Fixture\Reflected\FloatConstants;

use function array_keys;

use const PHP_VERSION_ID;

final class ConstantConverterTest extends TestCase
{
    public function testConvertsScalarConstants(): void
    {
        $constant = (new ConstantConverter())->convert(new ReflectionClassConstant(Shapes::class, 'NAME'));

        $this->assertSame('NAME', $constant->getName());
        $this->assertSame(['type' => 'string', 'value' => 'shapes'], $constant->getValue());
    }

    public function testConvertsArrayConstants(): void
    {
        $constant = (new ConstantConverter())->convert(new ReflectionClassConstant(Shapes::class, 'ITEMS'));

        $this->assertSame('array', $constant->getType());
        $this->assertCount(2, $constant->getValue()['left']);
    }

    public function testConvertAllIsKeyedByName(): void
    {
        $constants = (new ConstantConverter())->convertAll(new ReflectionClass(Shapes::class));

        $this->assertEqualsCanonicalizing(
            ['FOO', 'NAME', 'RATIO', 'FLAG', 'NOTHING', 'ITEMS', 'MAP', 'INT_KEYS', 'TRICKY', 'INHERITED'],
            array_keys($constants)
        );
        $this->assertSame(['type' => 'string', 'value' => 'ancestor'], $constants['INHERITED']->getValue());
    }

    public function testConstantWithoutADocblockHasNone(): void
    {
        $constant = (new ConstantConverter())->convert(new ReflectionClassConstant(Shapes::class, 'NAME'));

        $this->assertNull($constant->getDocBlock());
    }

    public function testDocblockLosesItsOuterSlashes(): void
    {
        $docblock = (new ConstantConverter())
            ->convert(new ReflectionClassConstant(Shapes::class, 'FOO'))
            ->getDocBlock();

        $this->assertStringStartsWith('**', $docblock);
        $this->assertStringEndsWith('*', $docblock);
        $this->assertStringContainsString('The first constant.', $docblock);
    }

    public function testEnumCaseIsRejected(): void
    {
        $this->skipBefore81();

        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage(EnumConstants::class . '::FAVORITE');

        (new ConstantConverter())->convertAll(new ReflectionClass(EnumConstants::class));
    }

    private function skipBefore81(): void
    {
        if (PHP_VERSION_ID < 80100) {
            $this->markTestSkipped('The fixture needs PHP 8.1');
        }
    }

    public function testInfiniteConstantIsRejectedInStrictMode(): void
    {
        $this->expectException(CompilerException::class);

        (new ConstantConverter())->convert(new ReflectionClassConstant(FloatConstants::class, 'INF_C'));
    }

    public function testInfiniteConstantIsARawDoubleInLenientMode(): void
    {
        $constant = (new ConstantConverter(false))->convert(new ReflectionClassConstant(FloatConstants::class, 'INF_C'));

        $this->assertSame(['type' => 'double', 'value' => INF], $constant->getValue());
    }
}
