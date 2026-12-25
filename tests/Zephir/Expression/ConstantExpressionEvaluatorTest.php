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

namespace Zephir\Test\Expression;

use PHPUnit\Framework\TestCase;
use Zephir\CompilationContext;
use Zephir\Exception\CompilerException;
use Zephir\Expression\ConstantExpressionEvaluator;
use Zephir\Parser\Php\PhpParser;

/**
 * Folding of constant expressions in declaration position (zephir#2061).
 *
 * Nodes are built by parsing real Zephir source with the built-in parser, so a
 * case reads as the source a user writes and the operator precedence under test
 * is the parser's, not the test's.
 */
final class ConstantExpressionEvaluatorTest extends TestCase
{
    public static function foldProvider(): iterable
    {
        // arithmetic, including the issue's own expression
        yield '-0x7f - 1'    => ['-0x7f - 1', 'int', '-128'];
        yield '1024 * 8'     => ['1024 * 8', 'int', '8192'];
        yield '0xff + 1'     => ['0xff + 1', 'int', '256'];
        yield '7 - 10'       => ['7 - 10', 'int', '-3'];
        yield '4 / 2'        => ['4 / 2', 'int', '2'];
        yield '5 / 2'        => ['5 / 2', 'double', '2.5'];
        yield '7 % 3'        => ['7 % 3', 'int', '1'];
        yield '2.5 * 2'      => ['2.5 * 2', 'double', '5.0'];
        yield '0.1 + 0.2'    => ['0.1 + 0.2', 'double', '0.30000000000000004'];

        // precedence and grouping — `(expr)` parses to a `list` node
        yield '1 + 2 * 3'    => ['1 + 2 * 3', 'int', '7'];
        yield '(1 + 2) * 3'  => ['(1 + 2) * 3', 'int', '9'];
        yield '-(2 + 3)'     => ['-(2 + 3)', 'int', '-5'];

        // bitwise
        yield '0xff << 8 | 0x0f' => ['0xff << 8 | 0x0f', 'int', '65295'];
        yield '6 & 3'            => ['6 & 3', 'int', '2'];
        yield '6 ^ 3'            => ['6 ^ 3', 'int', '5'];
        yield '256 >> 4'         => ['256 >> 4', 'int', '16'];
        yield '~0'               => ['~0', 'int', '-1'];

        // concat
        yield '"a" . "b"' => ['"a" . "b"', 'string', 'ab'];
        yield '"a" . 1'   => ['"a" . 1', 'string', 'a1'];
        yield '"\x4" . "1"'  => ['"\x4" . "1"', 'string', '\0041'];
        yield '"\1" . "23"'  => ['"\1" . "23"', 'string', '\00123'];

        // comparison and logical — PHP semantics, including loose equality
        yield '1 < 2'          => ['1 < 2', 'bool', 'true'];
        yield '1 == "1"'       => ['1 == "1"', 'bool', 'true'];
        yield '1 === "1"'      => ['1 === "1"', 'bool', 'false'];
        yield '2 != 2'         => ['2 != 2', 'bool', 'false'];
        yield '2 !== 2'        => ['2 !== 2', 'bool', 'false'];
        yield '3 >= 3'         => ['3 >= 3', 'bool', 'true'];
        yield '3 <= 2'         => ['3 <= 2', 'bool', 'false'];
        yield '4 > 5'          => ['4 > 5', 'bool', 'false'];
        yield '"\n" == "\x0a"' => ['"\n" == "\x0a"', 'bool', 'true'];
        yield '"\x41" === "A"' => ['"\x41" === "A"', 'bool', 'true'];
        yield 'true && false'  => ['true && false', 'bool', 'false'];
        yield 'false || true'  => ['false || true', 'bool', 'true'];
        yield '!false'         => ['!false', 'bool', 'true'];

        // ternary
        yield '1 < 2 ? 10 : 20' => ['1 < 2 ? 10 : 20', 'int', '10'];
        yield 'false ? 1 : 2'   => ['false ? 1 : 2', 'int', '2'];
        yield '0 ?: 5'          => ['0 ?: 5', 'int', '5'];
        yield '9 ?: 5'          => ['9 ?: 5', 'int', '9'];

        // null coalescing (#1824)
        yield 'null ?? 1'             => ['null ?? 1', 'int', '1'];
        yield '0 ?? 1'                => ['0 ?? 1', 'int', '0'];
        yield 'false ?? 1'            => ['false ?? 1', 'bool', 'false'];
        yield 'null ?? null ?? "c"'   => ['null ?? null ?? "c"', 'string', 'c'];
        yield 'null ?? 2 ? 3 : 4'     => ['null ?? 2 ? 3 : 4', 'int', '3'];
        yield 'null ?? false || true' => ['null ?? false || true', 'bool', 'true'];
        yield '(null ?? 1) + 1'       => ['(null ?? 1) + 1', 'int', '2'];
        yield '1 ?? 1 / 0'            => ['1 ?? 1 / 0', 'int', '1'];

        // offsets, silent on the left of `??` at any depth
        yield '["a": 5]["a"]'             => ['["a": 5]["a"]', 'int', '5'];
        yield '[7, 8][1]'                 => ['[7, 8][1]', 'int', '8'];
        yield '[7, 8]["1"]'               => ['[7, 8]["1"]', 'int', '8'];
        yield '["": 5][null]'             => ['["": 5][null]', 'int', '5'];
        yield '"abc"[1]'                  => ['"abc"[1]', 'string', 'b'];
        yield '"abc"[-1]'                 => ['"abc"[-1]', 'string', 'c'];
        yield '["a": 5]["b"] ?? 6'        => ['["a": 5]["b"] ?? 6', 'int', '6'];
        yield '["a": null]["a"] ?? 6'     => ['["a": null]["a"] ?? 6', 'int', '6'];
        yield '(["a": 5]["b"])["c"] ?? 6' => ['(["a": 5]["b"])["c"] ?? 6', 'int', '6'];
        yield '"abc"[9] ?? 6'             => ['"abc"[9] ?? 6', 'int', '6'];
        yield 'null["a"] ?? 6'            => ['null["a"] ?? 6', 'int', '6'];

        // arrays as operands
        yield '[] ? 1 : 2'       => ['[] ? 1 : 2', 'int', '2'];
        yield '![1]'             => ['![1]', 'bool', 'false'];
        yield '[1, 2] == [1, 2]' => ['[1, 2] == [1, 2]', 'bool', 'true'];
        yield '[1] === ["1"]'    => ['[1] === ["1"]', 'bool', 'false'];

        // a char literal is its byte value, as everywhere else in Zephir
        yield "'a' + 1" => ["'a' + 1", 'int', '98'];

        // null and bool coerce the way PHP coerces them
        yield 'null + 1'  => ['null + 1', 'int', '1'];
        yield 'true + 1'  => ['true + 1', 'int', '2'];
    }

    /**
     * @dataProvider foldProvider
     */
    public function testFoldsExpressionToLiteral(string $source, string $type, string $value): void
    {
        $folded = (new ConstantExpressionEvaluator())->fold(
            $this->nodeFor($source),
            $this->createMock(CompilationContext::class)
        );

        $this->assertSame(['type' => $type, 'value' => $value], $folded);
    }

    public function testShortCircuitsTernarySoTheDeadBranchIsNeverEvaluated(): void
    {
        $folded = (new ConstantExpressionEvaluator())->fold(
            $this->nodeFor('true ? 1 : 1 / 0'),
            $this->createMock(CompilationContext::class)
        );

        $this->assertSame(['type' => 'int', 'value' => '1'], $folded);
    }

    public function testShortCircuitsLogicalOperators(): void
    {
        $evaluator = new ConstantExpressionEvaluator();
        $context   = $this->createMock(CompilationContext::class);

        $this->assertSame(
            ['type' => 'bool', 'value' => 'false'],
            $evaluator->fold($this->nodeFor('false && 1 / 0'), $context)
        );
        $this->assertSame(
            ['type' => 'bool', 'value' => 'true'],
            $evaluator->fold($this->nodeFor('true || 1 / 0'), $context)
        );
    }

    public function testIntegerOverflowBecomesADouble(): void
    {
        $folded = (new ConstantExpressionEvaluator())->fold(
            $this->nodeFor('9223372036854775807 + 1'),
            $this->createMock(CompilationContext::class)
        );

        $this->assertSame('double', $folded['type']);
        $this->assertSame(PHP_INT_MAX + 1, (float) $folded['value']);
    }

    public function testFoldsExpressionsInsideAnArray(): void
    {
        $folded = (new ConstantExpressionEvaluator())->fold(
            $this->nodeFor('[1 + 1, "k": 2 * 2, "plain"]'),
            $this->createMock(CompilationContext::class)
        );

        $this->assertSame('array', $folded['type']);
        $this->assertSame(['type' => 'int', 'value' => '2'], $folded['left'][0]['value']);
        $this->assertSame(['type' => 'int', 'value' => '4'], $folded['left'][1]['value']);
        $this->assertSame('k', $folded['left'][1]['key']['value']);
        $this->assertSame('plain', $folded['left'][2]['value']['value']);
    }

    public static function arrayResultProvider(): iterable
    {
        yield 'coalesce'       => ['null ?? [1, 2]', [[null, '1'], [null, '2']]];
        yield 'ternary'        => ['true ? ["a": 1] : []', [['a', '1']]];
        yield 'union'          => ['["a": 1] + ["a": 2, "b": 3]', [['a', '1'], ['b', '3']]];
        yield 'nested offset'  => ['["x": [4]]["x"]', [[null, '4']]];
        yield 'duplicate keys' => ['null ?? ["a": 1, "b": 2, "a": 3]', [['a', '3'], ['b', '2']]];
        yield 'mixed keys'     => ['null ?? [5: 1, 2]', [['5', '1'], ['6', '2']]];
    }

    /**
     * @dataProvider arrayResultProvider
     */
    public function testFoldsToAnArray(string $source, array $expected): void
    {
        $folded = (new ConstantExpressionEvaluator())->fold($this->nodeFor($source), $this->createMock(CompilationContext::class));

        $this->assertSame('array', $folded['type']);
        $this->assertSame(
            $expected,
            array_map(
                static fn (array $item): array => [$item['key']['value'] ?? null, $item['value']['value']],
                $folded['left']
            )
        );
        $this->assertFalse(ConstantExpressionEvaluator::needsFolding($folded));
    }

    public function testFoldsToAnEmptyArray(): void
    {
        $folded = (new ConstantExpressionEvaluator())->fold($this->nodeFor('null ?? []'), $this->createMock(CompilationContext::class));

        $this->assertSame(['type' => 'empty-array'], $folded);
    }

    public function testUnwrapsAParenthesisedArray(): void
    {
        $folded = (new ConstantExpressionEvaluator())->fold(
            $this->nodeFor('([1 + 1])'),
            $this->createMock(CompilationContext::class)
        );

        $this->assertSame('array', $folded['type']);
        $this->assertSame(['type' => 'int', 'value' => '2'], $folded['left'][0]['value']);
    }

    public function testKeepsALiteralNodeUntouched(): void
    {
        $node   = $this->nodeFor('10');
        $folded = (new ConstantExpressionEvaluator())->fold(
            $node,
            $this->createMock(CompilationContext::class)
        );

        $this->assertSame($node, $folded);
    }

    public static function needsFoldingProvider(): iterable
    {
        yield 'literal int'            => ['10', false];
        yield 'literal string'         => ['"a"', false];
        yield 'array of literals'      => ['[1, 2]', false];
        yield 'empty array'            => ['[]', false];
        yield 'php constant'           => ['PHP_INT_SIZE', false];
        yield 'static constant access' => ['self::OTHER', false];
        yield 'arithmetic'             => ['1 + 1', true];
        yield 'grouped literal'        => ['(1)', true];
        yield 'array with expression'  => ['[1 + 1]', true];
    }

    /**
     * @dataProvider needsFoldingProvider
     */
    public function testNeedsFoldingIdentifiesWhatCallersMustFold(string $source, bool $expected): void
    {
        $this->assertSame($expected, ConstantExpressionEvaluator::needsFolding($this->nodeFor($source)));
    }

    public static function rejectionProvider(): iterable
    {
        yield 'division by zero'      => ['1 / 0', 'Division by zero'];
        yield 'modulo by zero'        => ['1 % 0', 'Modulo by zero'];
        yield 'negative shift'        => ['1 << -1', 'negative number'];
        yield 'non-numeric string'    => ['"abc" * 2', 'Unsupported operand types'];
        yield 'char in concat'        => ["'a' . \"b\"", 'char'];
        yield 'array as operand'      => ['[1] + 2', 'array cannot be used as an operand'];
        yield 'array in concat'       => ['"a" . [1]', 'array cannot be used as an operand'];
        yield 'missing array key'     => ['["a": 5]["b"]', 'Undefined array key "b"'];
        yield 'missing string offset' => ['"abc"[9]', 'Uninitialized string offset 9'];
        yield 'offset of null'        => ['null["a"]', 'Trying to access array offset on null'];
        yield 'array as offset'       => ['[1][[1]]', 'array cannot be used as an offset'];
        yield 'missing on the right'  => ['null ?? [1][9]', 'Undefined array key 9'];
        yield 'function call'         => ['strlen("a")', 'not a compile-time constant'];
        yield 'variable'              => ['someVariable', 'not a compile-time constant'];
        yield 'object instantiation'  => ['new stdClass()', 'not a compile-time constant'];
    }

    /**
     * @dataProvider rejectionProvider
     */
    public function testRejectsWhatCannotBeFolded(string $source, string $expectedMessage): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessageMatches('/' . preg_quote($expectedMessage, '/') . '/i');

        (new ConstantExpressionEvaluator())->fold(
            $this->nodeFor($source),
            $this->createMock(CompilationContext::class)
        );
    }

    public function testRejectsANonFiniteResult(): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessageMatches('/finite/i');

        // 1.0E+308 * 10 overflows to INF, which has no C literal spelling.
        // Built by hand: the lexer has no exponent form for doubles.
        (new ConstantExpressionEvaluator())->fold(
            [
                'type'  => 'mul',
                'left'  => ['type' => 'double', 'value' => '1.0E+308'],
                'right' => ['type' => 'double', 'value' => '10.0'],
                'file'  => 'c.zep',
                'line'  => 1,
            ],
            $this->createMock(CompilationContext::class)
        );
    }

    /**
     * Parses `const X = <source>;` and returns the initializer node.
     */
    private function nodeFor(string $source): array
    {
        $code = "namespace T;\n\nclass C\n{\n\tconst X = {$source};\n}\n";
        $ir   = (new PhpParser())->parse($code, 'c.zep');

        foreach ($ir as $statement) {
            if ('class' === $statement['type']) {
                return $statement['definition']['constants'][0]['default'];
            }
        }

        self::fail('Unable to parse: ' . $source);
    }
}
