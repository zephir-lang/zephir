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

namespace Zephir\Test\Parser;

use PHPUnit\Framework\TestCase;
use Zephir\Parser\Php\PhpParser;

/**
 * The strict type mark of `int! a` is gone, and the syntax error says so.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2275
 */
final class StrictMarkTest extends TestCase
{
    /**
     * @dataProvider markProvider
     */
    public function testMarkIsRefused(string $member): void
    {
        $this->assertSame(
            [
                'type'    => 'error',
                'message' => 'Syntax error, unexpected token "!", the strict type mark was removed in Zephir 2.0.0',
                'file'    => 'strict.zep',
                'line'    => 5,
            ],
            array_slice($this->parse($member), 0, 4)
        );
    }

    public function markProvider(): array
    {
        return [
            'int'              => ['public function run(int! a) { }'],
            'boolean'          => ['public function run(boolean! a = true) { }'],
            'string'           => ['public function run(string! a, var b) { }'],
            'array'            => ['public function run(var a, array! b = []) { }'],
            'callable'         => ['public function run(callable! a) { }'],
            'const'            => ['public function run(const uint! a) { }'],
            'variadic'         => ['public function run(int! ...a) { }'],
            'start of a union' => ['public function run(int! | string a) { }'],
            'closure'          => ['public function run() { return function (int! a) { return a; }; }'],
            'return type'      => ['public function run() -> int! { return 1; }'],
            'return union'     => ['public function run() -> string | int! { return 1; }'],
        ];
    }

    public function testMarkIsRefusedInAFunctionAndAnInterface(): void
    {
        foreach (['function run(int! a) { }', 'interface Run { public function run(int! a); }'] as $source) {
            $ir = (new PhpParser())->parse("namespace Stub;\n" . $source . "\n", 'strict.zep');

            $this->assertSame('error', $ir['type'] ?? null);
            $this->assertStringContainsString('strict type mark', $ir['message']);
            $this->assertSame(2, $ir['line']);
        }
    }

    /** `!` keeps its meaning everywhere else. */
    public function testNotOperatorIsParsed(): void
    {
        $ir = $this->parse('public function run(bool a = false) -> bool { if !a { return !a; } return a != 1; }');

        $this->assertArrayNotHasKey('type', $ir);
        $this->assertSame('class', $ir[1]['type']);
    }

    public function testParameterHasNoStrictFlag(): void
    {
        $ir        = $this->parse('public function run(int a, var b, int | string c) -> int { return a; }');
        $method    = $ir[1]['definition']['methods'][0];
        $nodes     = $method['parameters'];
        $nodes[]   = $method['return-type']['list'][0];

        foreach ($nodes as $node) {
            $this->assertArrayNotHasKey('mandatory', $node);
        }
    }

    private function parse(string $member): array
    {
        return (new PhpParser())->parse("namespace Stub;\n\nclass Strict\n{\n    " . $member . "\n}\n", 'strict.zep');
    }
}
