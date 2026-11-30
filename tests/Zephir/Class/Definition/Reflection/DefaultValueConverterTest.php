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
use Zephir\Class\Definition\Reflection\DefaultValueConverter;
use Zephir\Exception\CompilerException;
use stdClass;

use const INF;
use const NAN;

final class DefaultValueConverterTest extends TestCase
{
    public static function valueProvider(): array
    {
        return [
            'null'                 => [null, ['type' => 'null']],
            'true'                 => [true, ['type' => 'bool', 'value' => 'true']],
            'false'                => [false, ['type' => 'bool', 'value' => 'false']],
            'int'                  => [42, ['type' => 'int', 'value' => '42']],
            'negative int'         => [-1, ['type' => 'int', 'value' => '-1']],
            'float'                => [0.1, ['type' => 'double', 'value' => '0.1']],
            'whole float'          => [2.0, ['type' => 'double', 'value' => '2.0']],
            'long float'           => [0.30000000000000004, ['type' => 'double', 'value' => '0.30000000000000004']],
            'string'               => ['x', ['type' => 'string', 'value' => 'x']],
            'string with newline'  => ["a\nb", ['type' => 'string', 'value' => 'a\\nb']],
            'string with backslash' => ['a\\b', ['type' => 'string', 'value' => 'a\\\\b']],
            'empty array'          => [[], ['type' => 'empty-array']],
            'list'                 => [
                [1, 'a'],
                [
                    'type' => 'array',
                    'left' => [
                        ['value' => ['type' => 'int', 'value' => '1']],
                        ['value' => ['type' => 'string', 'value' => 'a']],
                    ],
                ],
            ],
            'keyed array'          => [
                ['a' => 1, 5 => [true]],
                [
                    'type' => 'array',
                    'left' => [
                        [
                            'key'   => ['type' => 'string', 'value' => 'a'],
                            'value' => ['type' => 'int', 'value' => '1'],
                        ],
                        [
                            'key'   => ['type' => 'int', 'value' => '5'],
                            'value' => [
                                'type' => 'array',
                                'left' => [['value' => ['type' => 'bool', 'value' => 'true']]],
                            ],
                        ],
                    ],
                ],
            ],
        ];
    }

    /**
     * @dataProvider valueProvider
     */
    public function testValue(mixed $value, array $expected): void
    {
        $this->assertSame($expected, (new DefaultValueConverter())->getValue($value, 'test'));
    }

    public static function unsupportedProvider(): array
    {
        return [
            'object'         => [new stdClass(), 'stdClass'],
            'nested object'  => [[1, new stdClass()], 'stdClass'],
            'infinity'       => [INF, 'INF'],
            'not a number'   => [NAN, 'NAN'],
        ];
    }

    /**
     * @dataProvider unsupportedProvider
     */
    public function testUnsupportedValueIsRejected(mixed $value, string $named): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage($named);
        $this->expectExceptionMessage('(test)');

        (new DefaultValueConverter())->getValue($value, 'test');
    }
}
