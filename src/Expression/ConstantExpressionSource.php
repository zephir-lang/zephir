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

namespace Zephir\Expression;

use Closure;
use Zephir\Exception\CompilerException;
use Zephir\Name;

use function implode;
use function sprintf;
use function var_export;

/**
 * Writes a constant expression as PHP source, for the engine to evaluate (the
 * default of a parameter in arg_info) or for a stub.
 *
 * Parentheses are not kept in the tree of an operator, so they are put back
 * where PHP's precedence asks for them, as zend_ast_export() does.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
final class ConstantExpressionSource
{
    /**
     * The operator, its precedence, and the lowest one an operand on its left
     * and on its right may have without parentheses (php-src zend_ast.c).
     */
    private const BINARY = [
        'mul'                => ['*', 210, 210, 211],
        'div'                => ['/', 210, 210, 211],
        'mod'                => ['%', 210, 210, 211],
        'add'                => ['+', 200, 200, 201],
        'sub'                => ['-', 200, 200, 201],
        'bitwise_shiftleft'  => ['<<', 190, 190, 191],
        'bitwise_shiftright' => ['>>', 190, 190, 191],
        'concat'             => ['.', 185, 185, 186],
        'less'               => ['<', 180, 181, 181],
        'greater'            => ['>', 180, 181, 181],
        'less-equal'         => ['<=', 180, 181, 181],
        'greater-equal'      => ['>=', 180, 181, 181],
        'equals'             => ['==', 170, 171, 171],
        'not-equals'         => ['!=', 170, 171, 171],
        'identical'          => ['===', 170, 171, 171],
        'not-identical'      => ['!==', 170, 171, 171],
        'bitwise_and'        => ['&', 160, 160, 161],
        'bitwise_xor'        => ['^', 150, 150, 151],
        'bitwise_or'         => ['|', 140, 140, 141],
        'and'                => ['&&', 130, 130, 131],
        'or'                 => ['||', 120, 120, 121],
        'coalesce'           => ['??', 110, 111, 110],
    ];

    private const UNARY = ['not' => '!', 'bitwise_not' => '~', 'minus' => '-', 'plus' => '+'];

    private const UNARY_PRECEDENCE   = 240;
    private const TERNARY_PRECEDENCE = 100;
    private const OFFSET_PRECEDENCE  = 260;

    /**
     * @param Closure(string): string      $className spells a class name of the source
     * @param Closure(string): string|null $string    spells a string, given with the escapes of the source
     */
    public function __construct(private Closure $className, private ?Closure $string = null)
    {
    }

    /**
     * @param int $precedence the lowest one that needs no parentheses here
     *
     * @throws CompilerException when $node cannot be part of a constant expression
     */
    public function write(array $node, int $precedence = 0): string
    {
        if (isset($node['native'])) {
            return $node['native']['qualified'];
        }

        $type = $node['type'];

        if (isset(self::BINARY[$type])) {
            [$operator, $own, $left, $right] = self::BINARY[$type];

            return $this->grouped(
                $this->write($node['left'], $left) . " $operator " . $this->write($node['right'], $right),
                $precedence > $own
            );
        }

        if (isset(self::UNARY[$type])) {
            return $this->grouped(
                self::UNARY[$type] . $this->write($node['left'], self::UNARY_PRECEDENCE + 1),
                $precedence > self::UNARY_PRECEDENCE
            );
        }

        switch ($type) {
            case 'list':
                return $this->write($node['left'], $precedence);

            case 'ternary':
            case 'short-ternary':
                $operand = self::TERNARY_PRECEDENCE + 1;
                $middle  = 'ternary' === $type ? ' ? ' . $this->write($node['right'], $operand) . ' : ' : ' ?: ';

                return $this->grouped(
                    $this->write($node['left'], $operand) . $middle . $this->write($node['extra'], $operand),
                    $precedence > self::TERNARY_PRECEDENCE
                );

            case 'array-access':
                return $this->write($node['left'], self::OFFSET_PRECEDENCE) . '[' . $this->write($node['right']) . ']';

            case 'static-constant-access':
                return ($this->className)($node['left']['value']) . '::' . $node['right']['value'];

            case 'array':
                $items = [];
                foreach ($node['left'] as $item) {
                    $items[] = (isset($item['key']) ? $this->write($item['key']) . ' => ' : '')
                        . $this->write($item['value']);
                }

                return '[' . implode(', ', $items) . ']';

            case 'empty-array':
                return '[]';

            case 'string':
            case 'istring':
            case 'char':
                return null === $this->string
                    ? var_export(Name::decodeSource((string) $node['value']), true)
                    : ($this->string)((string) $node['value']);

            case 'null':
                return 'null';

            case 'constant':
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
            case 'double':
            case 'float':
            case 'bool':
                return (string) $node['value'];
        }

        throw new CompilerException(
            sprintf('Expression of type "%s" is not a compile-time constant expression', $type),
            $node
        );
    }

    private function grouped(string $source, bool $isGrouped): string
    {
        return $isGrouped ? "($source)" : $source;
    }
}
