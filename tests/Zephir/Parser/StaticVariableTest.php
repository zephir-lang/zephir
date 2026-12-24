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
 * `static name [= expr], ...;` declares static variables. It is a statement of
 * its own type, so nothing that handles `var` takes one for a plain local.
 *
 * @see https://github.com/zephir-lang/zephir/issues/941
 */
final class StaticVariableTest extends TestCase
{
    public function testStaticVariableIsAStatementOfItsOwnType(): void
    {
        $this->assertSame('static', $this->statements('static somevar;')[0]['type'] ?? null);
    }

    public function testStatementKeys(): void
    {
        $statement = $this->statements('static somevar;')[0];

        $this->assertSame(['type', 'variables', 'file', 'line', 'char'], array_keys($statement));
    }

    public function testVariableWithoutAValueHasNoExpression(): void
    {
        $statement = $this->statements('static somevar;')[0];

        $this->assertSame(['variable', 'file', 'line', 'char'], array_keys($statement['variables'][0]));
    }

    public function testVariableCarriesItsInitialValue(): void
    {
        $variable = $this->statements('static somevar = "static var";')[0]['variables'][0];

        $this->assertSame(
            ['somevar', 'string', 'static var'],
            [$variable['variable'], $variable['expr']['type'], $variable['expr']['value']]
        );
    }

    public function testInitialValueCanBeAnyExpression(): void
    {
        $variable = $this->statements('static somevar = strlen("abc");')[0]['variables'][0];

        $this->assertSame('fcall', $variable['expr']['type']);
    }

    public function testOneStatementDeclaresSeveralVariables(): void
    {
        $statement = $this->statements('static a, b = 1, C;')[0];

        $this->assertSame(['a', 'b', 'C'], array_column($statement['variables'], 'variable'));
    }

    public function testStaticCallStaysACall(): void
    {
        $this->assertSame('scall', $this->statements('static::method();')[0]['type'] ?? null);
    }

    /**
     * @dataProvider invalidStatements
     */
    public function testInvalidStatementIsASyntaxError(string $statement): void
    {
        $this->assertSame('error', $this->parse($statement)['type'] ?? null);
    }

    public static function invalidStatements(): array
    {
        return [
            'no name'           => ['static;'],
            'a number'          => ['static 5;'],
            'a type'            => ['static int x;'],
            'no value'          => ['static x = ;'],
            'a trailing comma'  => ['static x, ;'],
            'no semicolon'      => ['static x'],
            'a compound assign' => ['static x += 1;'],
        ];
    }

    private function parse(string $statement): array
    {
        return (new PhpParser())->parse(
            "class Test\n{\n    public function test()\n    {\n        " . $statement . "\n    }\n}\n",
            'test.zep'
        );
    }

    private function statements(string $statement): array
    {
        return $this->parse($statement)[0]['definition']['methods'][0]['statements'] ?? [];
    }
}
