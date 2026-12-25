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

namespace Zephir\Test;

use PHPUnit\Framework\TestCase;
use Zephir\Exception;
use Zephir\ExtensionName;

/**
 * @see https://github.com/zephir-lang/zephir/issues/1626
 */
final class ExtensionNameTest extends TestCase
{
    /**
     * @dataProvider validNameProvider
     */
    public function testNameAndSymbol(string $namespace, mixed $configured, string $name, string $symbol): void
    {
        $extension = ExtensionName::of($namespace, $configured);

        $this->assertSame($name, $extension->name());
        $this->assertSame($symbol, $extension->symbol());
    }

    public static function validNameProvider(): array
    {
        return [
            'lower-case namespace'      => ['stub', null, 'stub', 'stub'],
            'any case'                  => ['AmaTeam', null, 'amateam', 'amateam'],
            'sub namespace'             => ['Main\First', null, 'main_first', 'main_first'],
            'configured'                => ['Main\First', 'first', 'first', 'first'],
            'configured with a hyphen'  => ['Main\First', 'main-first', 'main-first', 'main_first'],
            'configured in any case'    => ['Main\First', 'MainFirst', 'mainfirst', 'mainfirst'],
            'empty means not set'       => ['stub', '', 'stub', 'stub'],
            'not a string means not set' => ['stub', false, 'stub', 'stub'],
            'leading underscore'        => ['_stub', null, '_stub', '_stub'],
        ];
    }

    /**
     * @dataProvider invalidNameProvider
     */
    public function testRejectsANameThatCannotBeBuilt(string $name): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Invalid extension name "' . $name . '".');

        ExtensionName::of('stub', $name);
    }

    public static function invalidNameProvider(): array
    {
        return [
            'dot'           => ['main.first'],
            'digit first'   => ['7zip'],
            'hyphen first'  => ['-main'],
            'space'         => ['main first'],
            'slash'         => ['main/first'],
            'shell'         => ['main$(id)'],
            'trailing line' => ["main\n"],
        ];
    }
}
