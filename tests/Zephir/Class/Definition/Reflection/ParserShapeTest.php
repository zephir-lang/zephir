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
use ReflectionMethod;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\Reflection\ConstantConverter;
use Zephir\Class\Definition\Reflection\MethodConverter;
use Zephir\Class\Definition\Reflection\ReturnTypeConverter;
use Zephir\Name;
use Zephir\Parser\Php\PhpParser;
use Zephir\Test\Fixture\Flatten\Php82\FalseUnions;
use Zephir\Test\Fixture\Flatten\Shapes;

use function array_map;
use function count;
use function file_get_contents;
use function is_array;
use function json_encode;
use function ksort;
use function sort;

use const PHP_VERSION_ID;

/**
 * The converters must produce the nodes Zephir's own parser builds, so every
 * shape is compared with the parse of the same declaration written in Zephir.
 * Position keys are ignored, as are the order of union members, which PHP
 * canonicalizes.
 */
final class ParserShapeTest extends TestCase
{
    private const FIXTURE = __DIR__ . '/../../../Fixture/Flatten/Parser/shapes.zep';

    private const FIXTURE_82 = __DIR__ . '/../../../Fixture/Flatten/Parser/shapes82.zep';

    private array $definition;

    protected function setUp(): void
    {
        $this->definition = $this->parseDefinition(self::FIXTURE);
    }

    public static function methodProvider(): array
    {
        return [
            'class, nullable class, self and union with a class' => ['classTypes'],
            'unions of builtin types, mixed, object, callable'   => ['unionTypes'],
            'scalar defaults'                                    => ['scalarDefaults'],
            'array defaults'                                     => ['arrayDefaults'],
            'constant defaults'                                  => ['constantDefaults'],
            'by-reference and variadic'                          => ['byReference'],
            'untyped variadic'                                   => ['variadic'],
            'iterable'                                           => ['iterableType'],
            'class parameter and return type'                    => ['acceptsCountable'],
        ];
    }

    /**
     * @dataProvider methodProvider
     */
    public function testParametersMatchTheParser(string $name): void
    {
        $actual = (new MethodConverter())->convertParameters(new ReflectionMethod(Shapes::class, $name));

        $this->assertSame(
            $this->normalize($this->findMethod($name)['parameters']),
            $this->normalize($actual)
        );
    }

    public static function returnTypeProvider(): array
    {
        return [
            'void'                  => ['returnsVoid'],
            'nullable class'        => ['returnsNullable'],
            'class'                 => ['returnsClass'],
            'self'                  => ['returnsSelf'],
            'union with null'       => ['returnsUnion'],
            'builtin'               => ['returnsBuiltin'],
            'mixed'                 => ['returnsMixed'],
            'static'                => ['create'],
            'class parameter'       => ['acceptsCountable'],
        ];
    }

    /**
     * @dataProvider returnTypeProvider
     */
    public function testReturnTypesMatchTheParser(string $name): void
    {
        $actual = (new ReturnTypeConverter())->convert(new ReflectionMethod(Shapes::class, $name));

        $this->assertSame(
            $this->normalize($this->findMethod($name)['return-type']),
            $this->normalize($actual)
        );
    }

    public function testConstantsMatchTheParser(): void
    {
        $constants = (new ConstantConverter())->convertAll(new ReflectionClass(Shapes::class));

        foreach ($this->definition['constants'] as $node) {
            $this->assertArrayHasKey($node['name'], $constants);
            $this->assertSame(
                $this->normalize($node['default']),
                $this->normalize($constants[$node['name']]->getValue()),
                $node['name']
            );
            $this->assertSame($node['docblock'] ?? null, $constants[$node['name']]->getDocBlock(), $node['name']);
        }

        $this->assertGreaterThan(count($this->definition['constants']), count($constants));
    }

    public function testMethodDocblockMatchesTheParser(): void
    {
        $method = (new MethodConverter())->convert(
            new ReflectionMethod(Shapes::class, 'classTypes'),
            new Definition('Zephir\\Test\\Fixture\\Flatten', 'Target')
        );

        $this->assertSame($this->findMethod('classTypes')['docblock'], $method->getDocBlock());
    }

    public static function falseUnionProvider(): array
    {
        return [
            'false or null'   => ['falseOrNull'],
            'string or false' => ['stringOrFalse'],
        ];
    }

    /**
     * @dataProvider falseUnionProvider
     */
    public function testFalseUnionsMatchTheParser(string $name): void
    {
        if (PHP_VERSION_ID < 80200) {
            $this->markTestSkipped('The fixture needs PHP 8.2');
        }

        $parsed    = $this->findMethod($name, $this->parseDefinition(self::FIXTURE_82));
        $reflected = new ReflectionMethod(FalseUnions::class, $name);

        $this->assertSame(
            $this->normalize($parsed['parameters'] ?? []),
            $this->normalize((new MethodConverter())->convertParameters($reflected))
        );
        $this->assertSame(
            $this->normalize($parsed['return-type']),
            $this->normalize((new ReturnTypeConverter())->convert($reflected))
        );
    }

    private function parseDefinition(string $file): array
    {
        $ast = (new PhpParser())->parse((string) file_get_contents($file), $file);

        return $ast[1]['definition'];
    }

    private function findMethod(string $name, ?array $definition = null): array
    {
        foreach (($definition ?? $this->definition)['methods'] as $method) {
            if ($name === $method['name']) {
                return $method;
            }
        }

        $this->fail("The parser fixture has no method {$name}");
    }

    /**
     * Drops the position keys and orders the members of unions.
     */
    private function normalize(mixed $node): mixed
    {
        if (!is_array($node)) {
            return $node;
        }

        unset($node['file'], $node['line'], $node['char']);
        $node = array_map(fn (mixed $item) => $this->normalize($item), $node);

        // The parser keeps a string as written, a quote escaped; addSlashes() makes both the same C string.
        if ('string' === ($node['type'] ?? null)) {
            $node['value'] = Name::addSlashes($node['value']);
        }

        foreach (['data-types', 'list'] as $key) {
            if (isset($node[$key])) {
                $members = array_map('json_encode', $node[$key]);
                sort($members);
                $node[$key] = $members;
            }
        }

        ksort($node);

        return $node;
    }
}
