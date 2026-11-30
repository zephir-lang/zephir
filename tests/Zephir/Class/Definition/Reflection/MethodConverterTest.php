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
use ReflectionMethod;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\Reflection\MethodConverter;
use Zephir\Class\Method\Method;
use Zephir\Exception\CompilerException;
use Zephir\Test\Fixture\Flatten\AbstractBase;
use Zephir\Test\Fixture\Flatten\Shapes;

final class MethodConverterTest extends TestCase
{
    private Definition $definition;

    protected function setUp(): void
    {
        $this->definition = new Definition('Zephir\\Test\\Fixture\\Flatten', 'Target');
    }

    public function testConvertsAPublicMethod(): void
    {
        $method = $this->convert('scalarDefaults');

        $this->assertSame('scalarDefaults', $method->getName());
        $this->assertSame(['public'], $method->getVisibility());
        $this->assertFalse($method->isStatic());
        $this->assertFalse($method->isAbstract());
        $this->assertCount(7, $method->getParameters());
        $this->assertSame(0, $method->getNumberOfRequiredParameters());
        $this->assertTrue($method->isVoid());
    }

    public function testConvertsAStaticMethod(): void
    {
        $method = $this->convert('create');

        $this->assertTrue($method->isStatic());
        $this->assertSame(['public', 'static'], $method->getVisibility());
    }

    public function testCountsTheRequiredParameters(): void
    {
        $this->assertSame(4, $this->convert('classTypes')->getNumberOfRequiredParameters());
    }

    public function testAbstractClassMethodKeepsTheKeyword(): void
    {
        $method = (new MethodConverter())->convert(new ReflectionMethod(AbstractBase::class, 'build'), $this->definition);

        $this->assertSame(['protected', 'abstract'], $method->getVisibility());
        $this->assertTrue($method->isAbstract());
        $this->assertSame(1, $method->getNumberOfRequiredParameters());
    }

    public function testConcreteMethodIsNotAbstract(): void
    {
        $method = (new MethodConverter())->convert(new ReflectionMethod(AbstractBase::class, 'describe'), $this->definition);

        $this->assertSame(['public'], $method->getVisibility());
    }

    public function testConvertsTheReturnType(): void
    {
        $method = $this->convert('returnsNullable');

        $this->assertSame('return-type', $method->getReturnTypesRaw()['type']);
        $this->assertSame(['\\Zephir\\Test\\Fixture\\Flatten\\Other' => '\\Zephir\\Test\\Fixture\\Flatten\\Other'], $method->getReturnClassTypes());
    }

    public function testVariadicIsKept(): void
    {
        $this->assertTrue($this->convert('variadic')->isVariadic());
    }

    public function testKeepsTheDocblock(): void
    {
        $this->assertStringContainsString('A class type', $this->convert('classTypes')->getDocBlock());
        $this->assertNull($this->convert('variadic')->getDocBlock());
    }

    public function testByReferenceNamesTheMethodInStrictMode(): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage(Shapes::class . '::byReference()');

        $this->convert('byReference');
    }

    public function testByReferenceIsDroppedInLenientMode(): void
    {
        $method = (new MethodConverter(false))->convert(new ReflectionMethod(Shapes::class, 'byReference'), $this->definition);

        $this->assertSame(2, $method->getParameters()->count());
    }

    public function testSignatureOnlyKeepsTheCallShape(): void
    {
        $method = $this->convertSignature('scalarDefaults');

        $this->assertSame('scalarDefaults', $method->getName());
        $this->assertCount(7, $method->getParameters());
        $this->assertSame(0, $method->getNumberOfRequiredParameters());
        $this->assertSame(['type' => 'int', 'value' => '1'], $method->getParameters()->getParameters()[0]['default']);
        $this->assertTrue($this->convertSignature('variadic')->isVariadic());
        $this->assertTrue($this->convertSignature('create')->isStatic());
        $this->assertFalse($this->convertSignature('classTypes')->isStatic());
    }

    public function testSignatureOnlyDropsVisibilityTypesAndDocblock(): void
    {
        $method = $this->convertSignature('classTypes');

        $this->assertSame([], $method->getVisibility());
        $this->assertFalse($method->isPublic());
        $this->assertFalse($method->isVoid());
        $this->assertFalse($method->hasReturnTypes());
        $this->assertSame([], $method->getReturnTypes());
        $this->assertNull($method->getDocBlock());

        foreach ($method->getParameters()->getParameters() as $parameter) {
            $this->assertSame('variable', $parameter['data-type']);
            $this->assertArrayNotHasKey('cast', $parameter);
            $this->assertArrayNotHasKey('data-types', $parameter);
        }
    }

    public function testSignatureOnlyAcceptsAByReferenceParameter(): void
    {
        $method = $this->convertSignature('byReference');

        $this->assertSame(2, $method->getParameters()->count());
        $this->assertTrue($method->isVariadic());
    }

    private function convertSignature(string $name): Method
    {
        return (new MethodConverter(false, true))->convert(new ReflectionMethod(Shapes::class, $name), $this->definition);
    }

    private function convert(string $name): Method
    {
        return (new MethodConverter())->convert(new ReflectionMethod(Shapes::class, $name), $this->definition);
    }
}
