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

use function is_array;

/**
 * `??` binds as in PHP: right to left, tighter than `? :` and `?:`, looser
 * than every other operator. `??=` is an assignment operator of `let`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
final class CoalesceTest extends TestCase
{
    /**
     * @dataProvider groupings
     */
    public function testBindsAsInPhp(string $expression, string $grouped): void
    {
        $this->assertSame($grouped, $this->grouping($this->expression($expression)));
    }

    public static function groupings(): array
    {
        return [
            'right to left'            => ['a ?? b ?? c', '(a coalesce (b coalesce c))'],
            'grouped by hand'          => ['(a ?? b) ?? c', '((a coalesce b) coalesce c)'],
            'below ||'                 => ['a || b ?? c || d', '((a or b) coalesce (c or d))'],
            'below &&'                 => ['a && b ?? c', '((a and b) coalesce c)'],
            'below ===, not above'     => ['a ?? b === c', '(a coalesce (b identical c))'],
            'below .'                  => ['a . b ?? c . d', '((a concat b) coalesce (c concat d))'],
            'below +'                  => ['a ?? b + c', '(a coalesce (b add c))'],
            'below !'                  => ['!a ?? b', '((not a) coalesce b)'],
            'above ? :'                => ['a ?? b ? c : d', '((a coalesce b) ternary c d)'],
            'above ?:'                 => ['a ?? b ?: c', '((a coalesce b) short-ternary c)'],
            'in the arms of a ternary' => ['a ? b ?? c : d ?? a', '(a ternary (b coalesce c) (d coalesce a))'],
        ];
    }

    public function testNodeKeys(): void
    {
        $this->assertSame(
            ['type', 'left', 'right', 'file', 'line', 'char'],
            array_keys($this->expression('a ?? b'))
        );
    }

    /**
     * @dataProvider targets
     */
    public function testAssignsEveryKindOfTarget(string $target, string $type): void
    {
        $assignment = $this->statements("let $target ??= b;")[0]['assignments'][0];

        $this->assertSame([$type, 'coalesce-assign'], [$assignment['assign-type'], $assignment['operator']]);
    }

    public static function targets(): array
    {
        return [
            'a variable'              => ['a', 'variable'],
            'an offset'               => ['a["k"][1]', 'array-index'],
            'a property'              => ['a->p', 'object-property'],
            'an offset of a property' => ['a->p["k"]', 'object-property-array-index'],
            'a static property'       => ['self::p', 'static-property'],
        ];
    }

    public function testTheTernaryIsNotTakenForIt(): void
    {
        $this->assertSame('(a short-ternary b)', $this->grouping($this->expression('a ?: b')));
        $this->assertSame('(a ternary b c)', $this->grouping($this->expression('a ? b : c')));
        $this->assertSame('(a ternary (b) c)', $this->grouping($this->expression('a ?(b): c')));
    }

    /**
     * @dataProvider syntaxErrors
     */
    public function testInvalidStatementIsASyntaxError(string $statement): void
    {
        $this->assertSame('error', $this->parse($statement)['type'] ?? null);
    }

    public static function syntaxErrors(): array
    {
        return [
            'nothing on the right'   => ['return a ?? ;'],
            'nothing on the left'    => ['return ?? b;'],
            'a space inside'         => ['return a ? ? b;'],
            'an assignment by itself' => ['a ??= b;'],
            'as an expression'       => ['return (a ??= b);'],
            'no value'               => ['let a ??= ;'],
        ];
    }

    /**
     * The tree with the operators written out, or the name of a variable.
     */
    private function grouping(array $node): string
    {
        if ('variable' === $node['type']) {
            return $node['value'];
        }

        if ('list' === $node['type']) {
            $inner = $this->grouping($node['left']);

            return '(' === $inner[0] ? $inner : "($inner)";
        }

        $right = isset($node['right']) ? ' ' . $this->grouping($node['right']) : '';
        $extra = isset($node['extra']) && is_array($node['extra']) ? ' ' . $this->grouping($node['extra']) : '';

        return 'not' === $node['type']
            ? '(not ' . $this->grouping($node['left']) . ')'
            : '(' . $this->grouping($node['left']) . ' ' . $node['type'] . $right . $extra . ')';
    }

    private function expression(string $expression): array
    {
        return $this->statements("return $expression;")[0]['expr'];
    }

    private function statements(string $statement): array
    {
        return $this->parse($statement)[0]['definition']['methods'][0]['statements'] ?? [];
    }

    private function parse(string $statement): array
    {
        return (new PhpParser())->parse(
            "class Test\n{\n    public function test()\n    {\n        " . $statement . "\n    }\n}\n",
            'test.zep'
        );
    }
}
