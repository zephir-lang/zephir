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

namespace Zephir\Test\Class\Definition;

use ArrayObject;
use Closure;
use DateTime;
use Exception;
use PHPUnit\Framework\TestCase;
use ReflectionClass;
use ReflectionMethod;
use ReflectionParameter;
use SplObjectStorage;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Method\Method;
use Zephir\Exception\CompilerException;
use Zephir\Name;
use Zephir\Test\Fixture\Reflected\Base;
use Zephir\Test\Fixture\Reflected\Greeter;
use Zephir\Test\Fixture\Reflected\Shapes;

use function array_key_exists;
use function array_keys;
use function array_map;
use function array_values;
use function gettype;
use function in_array;
use function is_bool;
use function is_float;
use function is_int;

use const PHP_VERSION_ID;

/**
 * Pins what the compiler reads from a definition built by
 * Definition::buildFromReflection() for a class it does not compile.
 *
 * Audit of the readers of Compiler::getInternalClassDefinition():
 *
 * - MethodCall and StaticCall read the method's parameter count, required
 *   count, variadic flag and static flag, its visibility (an empty list is
 *   accessible, a private or protected one would raise "Cannot call ... out of
 *   its scope"), each parameter's data-type (an untyped parameter never warns
 *   "possible-wrong-parameter") and its return types (an empty list leaves the
 *   receiving variable's dynamic and class types as they are).
 * - Definition::checkInterfaceImplements() reads the counts of a bundled
 *   interface's methods.
 * - Visibility reads the visibility of a definition's members through
 *   reflection, as a reflected definition carries none.
 * - StaticConstantAccess reads a constant's type and value, the latter as a
 *   string literal whose quotes are escaped the Zephir way.
 * - CompilerFile reads the properties and the methods of an extended class.
 */
final class BuildFromReflectionCharacterizationTest extends TestCase
{
    public static function classProvider(): array
    {
        return [
            'ArrayObject'        => [ArrayObject::class],
            'DateTime'           => [DateTime::class],
            'Exception'          => [Exception::class],
            'SplObjectStorage'   => [SplObjectStorage::class],
            'Closure'            => [Closure::class],
            'ReflectionClass'    => [ReflectionClass::class],
            'ReflectionMethod'   => [ReflectionMethod::class],
            'userland shapes'    => [Shapes::class],
            'userland abstract'  => [Base::class],
            'userland interface' => [Greeter::class],
        ];
    }

    /**
     * @dataProvider classProvider
     */
    public function testDefinitionIsBundledAndNamedAfterTheClass(string $class): void
    {
        $reflection = new ReflectionClass($class);
        $definition = Definition::buildFromReflection($reflection);

        $this->assertTrue($definition->isBundled());
        $this->assertSame($reflection->getNamespaceName(), $definition->getNamespace());
        $this->assertSame($reflection->getShortName(), $definition->getShortName());
        $this->assertSame(
            '' === $reflection->getNamespaceName() ? '\\' . $reflection->getName() : $reflection->getName(),
            $definition->getCompleteName()
        );
    }

    /**
     * @dataProvider classProvider
     */
    public function testMethodsAreListedInReflectionOrder(string $class): void
    {
        $reflection = new ReflectionClass($class);
        $definition = Definition::buildFromReflection($reflection);

        $this->assertSame(
            array_map(static fn (ReflectionMethod $method): string => $method->getName(), $reflection->getMethods()),
            array_map(static fn (Method $method): string => $method->getName(), array_values($definition->getMethods()))
        );
    }

    /**
     * @dataProvider classProvider
     */
    public function testMethodsReportWhatCallSitesCheck(string $class): void
    {
        $definition = Definition::buildFromReflection(new ReflectionClass($class));

        foreach ((new ReflectionClass($class))->getMethods() as $reflected) {
            $method = $definition->getMethod($reflected->getName());

            $this->assertTrue($method->isBundled(), $reflected->getName());
            $this->assertSame($reflected->isStatic(), $method->isStatic(), $reflected->getName());
            $this->assertSame($reflected->isVariadic(), $method->isVariadic(), $reflected->getName());
            $this->assertSame(
                $reflected->getNumberOfParameters(),
                $method->getNumberOfParameters(),
                $reflected->getName()
            );
            $this->assertSame(
                $reflected->getNumberOfRequiredParameters(),
                $method->getNumberOfRequiredParameters(),
                $reflected->getName()
            );
        }
    }

    /**
     * A reflected method holds no visibility, return type or docblock, so a
     * call to it is never refused for its scope and never types its result.
     *
     * @dataProvider classProvider
     */
    public function testMethodsCarryNoVisibilityReturnTypeOrDocblock(string $class): void
    {
        $definition = Definition::buildFromReflection(new ReflectionClass($class));

        foreach ($definition->getMethods() as $name => $method) {
            $this->assertSame([], $method->getVisibility(), $name);
            $this->assertFalse($method->isPublic(), $name);
            $this->assertFalse($method->isPrivate(), $name);
            $this->assertFalse($method->isProtected(), $name);
            $this->assertFalse($method->isAbstract(), $name);
            $this->assertFalse($method->isFinal(), $name);
            $this->assertFalse($method->isInternal(), $name);
            $this->assertFalse($method->hasReturnTypes(), $name);
            $this->assertFalse($method->isVoid(), $name);
            $this->assertFalse($method->isMixed(), $name);
            $this->assertSame([], $method->getReturnTypes(), $name);
            $this->assertSame([], $method->getReturnClassTypes(), $name);
            $this->assertNull($method->getDocBlock(), $name);
        }
    }

    /**
     * @dataProvider classProvider
     */
    public function testParametersReportNameKindAndOptionality(string $class): void
    {
        $definition = Definition::buildFromReflection(new ReflectionClass($class));

        foreach ((new ReflectionClass($class))->getMethods() as $reflectedMethod) {
            $method = $definition->getMethod($reflectedMethod->getName());
            $nodes  = $method->getParameters()?->getParameters() ?? [];

            $this->assertCount($reflectedMethod->getNumberOfParameters(), $nodes, $reflectedMethod->getName());

            foreach ($reflectedMethod->getParameters() as $position => $reflected) {
                $this->assertParameterNode($reflected, $nodes[$position]);
            }
        }
    }

    /**
     * @dataProvider classProvider
     */
    public function testConstantsAreListedWithTheirTypeAndValue(string $class): void
    {
        $reflection = new ReflectionClass($class);
        $definition = Definition::buildFromReflection($reflection);

        $this->assertSame(array_keys($reflection->getConstants()), array_keys($definition->getConstants()));

        foreach ($reflection->getConstants() as $name => $value) {
            $constant = $definition->getConstant($name);

            $this->assertSame($name, $constant->getName());
            $this->assertSame($this->getZephirType($value), $constant->getValueType(), $name);
            $this->assertSameConstantValue($value, $constant->getValueValue(), $name);
        }
    }

    /**
     * @dataProvider classProvider
     */
    public function testPropertiesAreListedWithTheirVisibility(string $class): void
    {
        $reflection = new ReflectionClass($class);
        $definition = Definition::buildFromReflection($reflection);

        $this->assertSame(
            array_map(static fn ($property): string => $property->getName(), $reflection->getProperties()),
            array_keys($definition->getProperties())
        );

        foreach ($reflection->getProperties() as $reflected) {
            $property = $definition->getProperty($reflected->getName());

            $this->assertSame($reflected->isPublic(), $property->isPublic(), $reflected->getName());
            $this->assertSame($reflected->isProtected(), $property->isProtected(), $reflected->getName());
            $this->assertSame($reflected->isPrivate(), $property->isPrivate(), $reflected->getName());
            $this->assertSame($reflected->isStatic(), $property->isStatic(), $reflected->getName());
        }
    }

    public function testFixtureMethodsHaveTheShapesTheFixtureDeclares(): void
    {
        $definition = Definition::buildFromReflection(new ReflectionClass(Shapes::class));

        $typed = $definition->getMethod('typed');
        $this->assertSame(2, $typed->getNumberOfRequiredParameters());
        $this->assertSame(4, $typed->getNumberOfParameters());

        $byReference = $definition->getMethod('byReference');
        $this->assertSame(1, $byReference->getNumberOfRequiredParameters());
        $this->assertSame(2, $byReference->getNumberOfParameters());

        $variadic = $definition->getMethod('variadic');
        $this->assertTrue($variadic->isVariadic());
        $this->assertSame(1, $variadic->getNumberOfRequiredParameters());
        $this->assertSame(2, $variadic->getNumberOfParameters());

        $onlyVariadic = $definition->getMethod('onlyVariadic');
        $this->assertTrue($onlyVariadic->isVariadic());
        $this->assertSame(0, $onlyVariadic->getNumberOfRequiredParameters());

        $this->assertSame(0, $definition->getMethod('defaults')->getNumberOfRequiredParameters());
        $this->assertSame(4, $definition->getMethod('defaults')->getNumberOfParameters());

        $this->assertTrue($definition->getMethod('helper')->isStatic());
        $this->assertFalse($definition->getMethod('sealed')->isStatic());
        $this->assertTrue($definition->hasMethod('hidden'));
        $this->assertTrue($definition->hasMethod('guarded'));
        $this->assertTrue($definition->hasMethod('create'));
    }

    public function testFixtureConstantsKeepTheirKinds(): void
    {
        $definition = Definition::buildFromReflection(new ReflectionClass(Shapes::class));

        $this->assertSame('int', $definition->getConstant('WHOLE')->getValueType());
        $this->assertSame('double', $definition->getConstant('RATIO')->getValueType());
        $this->assertSame('bool', $definition->getConstant('FLAG')->getValueType());
        $this->assertSame('bool', $definition->getConstant('OFF')->getValueType());
        $this->assertSame('null', $definition->getConstant('NOTHING')->getValueType());
        $this->assertSame('string', $definition->getConstant('QUOTED')->getValueType());
        $this->assertSame('a"b', Name::decodeSource($definition->getConstant('QUOTED')->getValueValue()));
        $this->assertSame('string', $definition->getConstant('HIDDEN')->getValueType());
        $this->assertSame('string', $definition->getConstant('GREETING')->getValueType());
        $this->assertSame('int', $definition->getConstant('BASE_LEVEL')->getValueType());
    }

    public function testAnEnumCaseConstantStillThrows(): void
    {
        if (PHP_VERSION_ID < 80100) {
            $this->markTestSkipped('Enums need PHP 8.1.');
        }

        $this->expectException(CompilerException::class);

        Definition::buildFromReflection(new ReflectionClass('Zephir\Test\Fixture\Flatten\Php81\Suit'));
    }

    private function assertParameterNode(ReflectionParameter $reflected, array $node): void
    {
        $label = $reflected->getDeclaringFunction()->getName() . '($' . $reflected->getName() . ')';

        $this->assertSame($reflected->getName(), $node['name'], $label);
        $this->assertSame('variable', $node['data-type'], $label);
        $this->assertArrayNotHasKey('cast', $node, $label);
        $this->assertArrayNotHasKey('data-types', $node, $label);
        $this->assertSame($reflected->isVariadic(), !empty($node['variadic']), $label);

        if (!$reflected->isVariadic()) {
            $this->assertSame($reflected->isOptional(), array_key_exists('default', $node), $label);
        }
    }

    private function getZephirType(mixed $value): string
    {
        return match (gettype($value)) {
            'boolean' => 'bool',
            'integer' => 'int',
            'NULL'    => 'null',
            default   => gettype($value),
        };
    }

    private function assertSameConstantValue(mixed $expected, mixed $actual, string $label): void
    {
        if (null === $expected) {
            $this->assertNull($actual, $label);

            return;
        }

        if (is_bool($expected)) {
            $this->assertSame($expected, in_array($actual, [true, 'true'], true), $label);

            return;
        }

        if (is_int($expected)) {
            $this->assertSame($expected, (int) $actual, $label);

            return;
        }

        if (is_float($expected)) {
            $this->assertSame($expected, (float) $actual, $label);

            return;
        }

        $this->assertSame($expected, Name::decodeSource($actual), $label);
    }
}
