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
use ReflectionFunction;
use ReflectionMethod;
use ReflectionParameter;
use Zephir\Class\Definition\Reflection\ParameterConverter;
use Zephir\Exception\CompilerException;
use Zephir\Test\Fixture\Flatten\NamespacedConstants;
use Zephir\Test\Fixture\Flatten\Other;
use Zephir\Test\Fixture\Flatten\Php81\EnumDefaults;
use Zephir\Test\Fixture\Flatten\Php81\Intersections;
use Zephir\Test\Fixture\Flatten\Php81\Suit;
use Zephir\Test\Fixture\Flatten\Php81\ObjectDefault;
use Zephir\Test\Fixture\Flatten\Php82\FalseUnions;
use Zephir\Test\Fixture\Flatten\Php82\TrueTypes;
use Zephir\Test\Fixture\Flatten\Shapes;
use Zephir\Test\Fixture\Flatten\UndefinedConstants;

use const PHP_VERSION_ID;

final class ParameterConverterTest extends TestCase
{
    private const OTHER = '\\Zephir\\Test\\Fixture\\Flatten\\Other';

    private const SHAPES = '\\Zephir\\Test\\Fixture\\Flatten\\Shapes';

    public function testSelfResolvesToTheDeclaringClass(): void
    {
        $node = (new ParameterConverter())->convert($this->getParameter(Shapes::class, 'classTypes', 2));

        $this->assertSame(['type' => 'variable', 'value' => self::SHAPES], $node['cast']);
        $this->assertSame('variable', $node['data-type']);
    }

    public function testNullableClassBecomesAUnionWithNull(): void
    {
        $node = (new ParameterConverter())->convert($this->getParameter(Shapes::class, 'classTypes', 1));

        $this->assertSame(
            [['cast' => ['type' => 'variable', 'value' => self::OTHER]], ['data-type' => 'null']],
            $node['data-types']
        );
        $this->assertArrayNotHasKey('cast', $node);
    }

    public function testUntypedParameterIsAVariable(): void
    {
        $node = (new ParameterConverter())->convert($this->getParameter(Shapes::class, 'variadic', 0));

        $this->assertSame('variable', $node['data-type']);
        $this->assertSame(0, $node['mandatory']);
        $this->assertSame(1, $node['variadic']);
        $this->assertArrayNotHasKey('default', $node);
    }

    public function testRequiredParameterHasNoDefault(): void
    {
        $node = (new ParameterConverter())->convert($this->getParameter(Shapes::class, 'classTypes', 0));

        $this->assertArrayNotHasKey('default', $node);
        $this->assertArrayNotHasKey('variadic', $node);
    }

    public function testOptionalParameterHasADefault(): void
    {
        $node = (new ParameterConverter())->convert($this->getParameter(Shapes::class, 'scalarDefaults', 0));

        $this->assertSame(['type' => 'int', 'value' => '1'], $node['default']);
    }

    public function testByReferenceIsFlaggedInStrictMode(): void
    {
        $node = (new ParameterConverter())->convert($this->getParameter(Shapes::class, 'byReference', 0));

        $this->assertSame(1, $node['reference']);
    }

    public function testByReferenceIsDroppedInLenientMode(): void
    {
        $node = (new ParameterConverter(false))->convert($this->getParameter(Shapes::class, 'byReference', 0));

        $this->assertSame(0, $node['reference']);
    }

    public function testSignatureOnlyLeavesEveryParameterUntyped(): void
    {
        $converter = new ParameterConverter(false, true);

        foreach ([['classTypes', 1], ['classTypes', 3], ['unionTypes', 0], ['iterableType', 0]] as [$method, $position]) {
            $node = $converter->convert($this->getParameter(Shapes::class, $method, $position));

            $this->assertSame('variable', $node['data-type'], $method);
            $this->assertArrayNotHasKey('cast', $node, $method);
            $this->assertArrayNotHasKey('data-types', $node, $method);
        }
    }

    public function testSignatureOnlyDropsByReferenceEvenInStrictMode(): void
    {
        $node = (new ParameterConverter(true, true))->convert($this->getParameter(Shapes::class, 'byReference', 0));

        $this->assertSame(0, $node['reference']);
    }

    public function testSignatureOnlyKeepsTheDefault(): void
    {
        $node = (new ParameterConverter(false, true))->convert($this->getParameter(Shapes::class, 'scalarDefaults', 1));

        $this->assertSame(['type' => 'double', 'value' => '0.1'], $node['default']);
    }

    public function testIterableIsAnArrayOrTraversable(): void
    {
        $node = (new ParameterConverter())->convert($this->getParameter(Shapes::class, 'iterableType', 0));

        $this->assertEqualsCanonicalizing(
            [['data-type' => 'array'], ['cast' => ['type' => 'variable', 'value' => '\\Traversable']]],
            $node['data-types']
        );
    }

    public function testNamespacedConstantFallsBackToTheGlobalOne(): void
    {
        $converter = new ParameterConverter();

        $this->assertSame(
            ['type' => 'constant', 'value' => 'PHP_INT_SIZE'],
            $converter->convert($this->getParameter(NamespacedConstants::class, 'accepts', 1))['default']
        );
        $this->assertSame(
            ['type' => 'constant', 'value' => 'PHP_INT_SIZE'],
            $converter->convert($this->getParameter(NamespacedConstants::class, 'accepts', 2))['default']
        );
    }

    public function testNamespacedConstantIsRejectedInStrictMode(): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('NamespacedConstants::accepts');

        (new ParameterConverter())->convert($this->getParameter(NamespacedConstants::class, 'accepts', 0));
    }

    public function testNamespacedConstantFallsBackToTheRawValueInLenientMode(): void
    {
        $node = (new ParameterConverter(false))->convert(
            $this->getParameter(NamespacedConstants::class, 'accepts', 0)
        );

        $this->assertSame(5, $node['default']);
    }

    public function testUnreadableDefaultIsRejectedInStrictMode(): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('$min');

        (new ParameterConverter())->convert(new ReflectionParameter('mt_rand', 0));
    }

    public function testUnreadableDefaultGetsADummyInLenientMode(): void
    {
        $node = (new ParameterConverter(false))->convert(new ReflectionParameter('mt_rand', 0));

        $this->assertTrue($node['default']);
    }

    public function testObjectDefaultIsRejectedInStrictMode(): void
    {
        $this->skipBefore81();

        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('$a of ' . ObjectDefault::class . '::accepts()');

        (new ParameterConverter())->convert($this->getParameter(ObjectDefault::class, 'accepts', 0));
    }

    public function testObjectDefaultFallsBackToTheRawValueInLenientMode(): void
    {
        $this->skipBefore81();

        $node = (new ParameterConverter(false))->convert($this->getParameter(ObjectDefault::class, 'accepts', 0));

        $this->assertInstanceOf(Other::class, $node['default']);
        $this->assertSame('variable', $node['data-type']);
    }

    public function testIntersectionTypeIsRejectedInStrictMode(): void
    {
        $this->skipBefore81();

        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('intersection type');
        $this->expectExceptionMessage('$a of ' . Intersections::class . '::accepts()');

        (new ParameterConverter())->convert($this->getParameter(Intersections::class, 'accepts', 0));
    }

    public function testIntersectionTypeIsUntypedInLenientMode(): void
    {
        $this->skipBefore81();

        $node = (new ParameterConverter(false))->convert($this->getParameter(Intersections::class, 'accepts', 0));

        $this->assertSame('variable', $node['data-type']);
        $this->assertArrayNotHasKey('cast', $node);
        $this->assertArrayNotHasKey('data-types', $node);
    }

    public static function unrepresentableTypeProvider(): array
    {
        return [
            'standalone true' => ['standaloneTrue', 'type true'],
            'true in a union' => ['trueInUnion', 'type true'],
            'standalone null' => ['standaloneNull', 'standalone type null'],
            'standalone false' => ['standaloneFalse', 'standalone type false'],
        ];
    }

    /**
     * @dataProvider unrepresentableTypeProvider
     */
    public function testUnrepresentableTypeIsRejectedInStrictMode(string $method, string $message): void
    {
        $this->skipBefore82();

        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage($message);

        (new ParameterConverter())->convert($this->getParameter(TrueTypes::class, $method, 0));
    }

    /**
     * @dataProvider unrepresentableTypeProvider
     */
    public function testUnrepresentableTypeIsUntypedInLenientMode(string $method): void
    {
        $this->skipBefore82();

        $node = (new ParameterConverter(false))->convert($this->getParameter(TrueTypes::class, $method, 0));

        $this->assertSame('variable', $node['data-type']);
        $this->assertArrayNotHasKey('data-types', $node);
        $this->assertArrayNotHasKey('cast', $node);
    }

    public static function enumDefaultProvider(): array
    {
        return [
            'enum case'                      => ['direct'],
            'constant holding an enum case' => ['viaConstant'],
        ];
    }

    /**
     * @dataProvider enumDefaultProvider
     */
    public function testEnumDefaultIsRejectedInStrictMode(string $method): void
    {
        $this->skipBefore81();

        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('$s of ' . EnumDefaults::class . '::' . $method . '()');

        (new ParameterConverter())->convert($this->getParameter(EnumDefaults::class, $method, 0));
    }

    /**
     * @dataProvider enumDefaultProvider
     */
    public function testEnumDefaultFallsBackToTheRawValueInLenientMode(string $method): void
    {
        $this->skipBefore81();

        $node = (new ParameterConverter(false))->convert($this->getParameter(EnumDefaults::class, $method, 0));

        $this->assertInstanceOf(Suit::class, $node['default']);
    }

    public function testFalseOrNullIsATwoMemberUnion(): void
    {
        $this->skipBefore82();

        $node = (new ParameterConverter())->convert($this->getParameter(FalseUnions::class, 'falseOrNullParameter', 0));

        $this->assertEqualsCanonicalizing([['data-type' => 'false'], ['data-type' => 'null']], $node['data-types']);
    }

    public function testUndefinedConstantDefaultIsRejectedInStrictMode(): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('Cannot resolve the default value of parameter $a of ' . UndefinedConstants::class);

        (new ParameterConverter())->convert($this->getParameter(UndefinedConstants::class, 'accepts', 0));
    }

    public function testUnloadableClassConstantDefaultIsRejectedInStrictMode(): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('$b of ' . UndefinedConstants::class);

        (new ParameterConverter())->convert($this->getParameter(UndefinedConstants::class, 'accepts', 1));
    }

    public function testFunctionParameterWithoutAClassConvertsToo(): void
    {
        $node = (new ParameterConverter())->convert((new ReflectionFunction('strlen'))->getParameters()[0]);

        $this->assertSame('string', $node['data-type']);
    }

    private function getParameter(string $class, string $method, int $position): ReflectionParameter
    {
        return (new ReflectionMethod($class, $method))->getParameters()[$position];
    }

    private function skipBefore82(): void
    {
        if (PHP_VERSION_ID < 80200) {
            $this->markTestSkipped('The fixture needs PHP 8.2');
        }
    }

    private function skipBefore81(): void
    {
        if (PHP_VERSION_ID < 80100) {
            $this->markTestSkipped('The fixture needs PHP 8.1');
        }
    }
}
