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

use PHPUnit\Framework\TestCase;
use ReflectionClass;
use ReflectionMethod;
use Zephir\Class\Definition\Definition;
use Zephir\Test\Fixture\Reflected\ArrayConstants;
use Zephir\Test\Fixture\Reflected\FloatConstants;

/**
 * A class from a loaded extension is described through reflection. Its
 * parameter counts must match what PHP itself reports for the running
 * version, or calls PHP accepts are rejected at compile time.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2763
 */
final class BuildFromReflectionTest extends TestCase
{
    public static function internalMethodProvider(): array
    {
        return [
            'only a null default'           => ['SplFileInfo', 'getFileInfo'],
            'nullable int null default'     => ['ReflectionClass', 'getConstants'],
            'required then null default'    => ['SplObjectStorage', 'attach'],
            'null default after scalars'    => ['Exception', '__construct'],
            'string then null default'      => ['DateTime', '__construct'],
            'two required then null'        => ['DateTime', 'createFromFormat'],
            'only a variadic'               => ['ReflectionFunction', 'invoke'],
            'required then variadic'        => ['ReflectionMethod', 'invoke'],
        ];
    }

    /**
     * @dataProvider internalMethodProvider
     */
    public function testRequiredParameterCountMatchesPhp(string $class, string $method): void
    {
        $definition = Definition::buildFromReflection(new ReflectionClass($class));

        $this->assertSame(
            (new ReflectionMethod($class, $method))->getNumberOfRequiredParameters(),
            $definition->getMethod($method)->getNumberOfRequiredParameters()
        );
    }

    /**
     * @dataProvider internalMethodProvider
     */
    public function testVariadicFlagMatchesPhp(string $class, string $method): void
    {
        $definition = Definition::buildFromReflection(new ReflectionClass($class));

        $this->assertSame(
            (new ReflectionMethod($class, $method))->isVariadic(),
            $definition->getMethod($method)->isVariadic()
        );
    }

    /**
     * An array constant of a class Zephir does not compile is described the way
     * the parser describes an array literal.
     */
    public function testArrayConstantsAreRepresentable(): void
    {
        $definition = Definition::buildFromReflection(new ReflectionClass(ArrayConstants::class));

        $this->assertSame(['type' => 'empty-array'], $definition->getConstant('NONE')->getValue());
        $this->assertSame(
            [
                'type' => 'array',
                'left' => [
                    ['value' => ['type' => 'int', 'value' => '1']],
                    ['value' => ['type' => 'string', 'value' => 'two']],
                    ['value' => ['type' => 'double', 'value' => '3.5']],
                ],
            ],
            $definition->getConstant('LIST')->getValue()
        );
        $this->assertSame(
            [
                'type' => 'array',
                'left' => [
                    [
                        'key'   => ['type' => 'string', 'value' => 'a'],
                        'value' => ['type' => 'int', 'value' => '1'],
                    ],
                    [
                        'key'   => ['type' => 'string', 'value' => 'b'],
                        'value' => [
                            'type' => 'array',
                            'left' => [
                                ['value' => ['type' => 'bool', 'value' => 'true']],
                                ['value' => ['type' => 'null']],
                            ],
                        ],
                    ],
                ],
            ],
            $definition->getConstant('MAP')->getValue()
        );
    }

    public function testScalarConstantsSitBesideArrayConstants(): void
    {
        $definition = Definition::buildFromReflection(new ReflectionClass(ArrayConstants::class));

        $this->assertSame(['type' => 'int', 'value' => '7'], $definition->getConstant('SCALAR')->getValue());
    }

    public function testInfiniteAndNanConstantsAreKeptAsRawDoubles(): void
    {
        $definition = Definition::buildFromReflection(new ReflectionClass(FloatConstants::class));

        $this->assertSame('double', $definition->getConstant('INF_C')->getValueType());
        $this->assertSame(INF, $definition->getConstant('INF_C')->getValueValue());
        $this->assertSame(-INF, $definition->getConstant('NEG_INF_C')->getValueValue());
        $this->assertNan($definition->getConstant('NAN_C')->getValueValue());
    }
}
