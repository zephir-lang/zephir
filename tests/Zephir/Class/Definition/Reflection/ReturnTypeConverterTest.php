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
use Zephir\Class\Definition\Reflection\ReturnTypeConverter;
use Zephir\Exception\CompilerException;
use Zephir\Test\Fixture\Flatten\Php81\Intersections;
use Zephir\Test\Fixture\Flatten\Php82\TrueTypes;
use Zephir\Test\Fixture\Flatten\Shapes;

use const PHP_VERSION_ID;

final class ReturnTypeConverterTest extends TestCase
{
    public function testMissingReturnTypeIsNull(): void
    {
        $this->assertNull($this->convert(Shapes::class, 'returnsUntyped'));
    }

    public function testVoid(): void
    {
        $this->assertSame(['type' => 'return-type', 'void' => 1], $this->convert(Shapes::class, 'returnsVoid'));
    }

    public function testStaticIsAStaticCast(): void
    {
        $this->assertSame(
            [
                'type' => 'return-type',
                'list' => [
                    [
                        'type'       => 'return-type-parameter',
                        'cast'       => ['type' => 'variable', 'value' => 'static'],
                        'collection' => 0,
                    ],
                ],
                'void' => 0,
            ],
            $this->convert(Shapes::class, 'create')
        );
    }

    public function testNullableClassIsAClassAndNull(): void
    {
        $node = $this->convert(Shapes::class, 'returnsNullable');

        $this->assertSame(
            [
                [
                    'type'       => 'return-type-parameter',
                    'cast'       => ['type' => 'variable', 'value' => '\\Zephir\\Test\\Fixture\\Flatten\\Other'],
                    'collection' => 0,
                ],
                ['type' => 'return-type-parameter', 'data-type' => 'null', 'mandatory' => 0],
            ],
            $node['list']
        );
    }

    public function testNeverIsRejectedInStrictMode(): void
    {
        $this->skipBefore81();

        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('never');
        $this->expectExceptionMessage(Intersections::class . '::terminates()');

        $this->convert(Intersections::class, 'terminates');
    }

    public function testNeverLeavesTheMethodUntypedInLenientMode(): void
    {
        $this->skipBefore81();

        $this->assertNull(
            (new ReturnTypeConverter(false))->convert(new ReflectionMethod(Intersections::class, 'terminates'))
        );
    }

    public static function unrepresentableProvider(): array
    {
        return [
            'true' => ['returnsTrue', 'type true'],
            'null' => ['returnsNull', 'standalone type null'],
        ];
    }

    /**
     * @dataProvider unrepresentableProvider
     */
    public function testUnrepresentableTypeIsRejectedInStrictMode(string $method, string $message): void
    {
        $this->skipBefore82();

        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage($message);

        $this->convert(TrueTypes::class, $method);
    }

    /**
     * @dataProvider unrepresentableProvider
     */
    public function testUnrepresentableTypeLeavesTheMethodUntypedInLenientMode(string $method): void
    {
        $this->skipBefore82();

        $this->assertNull((new ReturnTypeConverter(false))->convert(new ReflectionMethod(TrueTypes::class, $method)));
    }

    private function convert(string $class, string $method): ?array
    {
        return (new ReturnTypeConverter())->convert(new ReflectionMethod($class, $method));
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
