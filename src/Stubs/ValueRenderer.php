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

namespace Zephir\Stubs;

use Zephir\Class\Attribute;
use Zephir\Exception;
use Zephir\Expression\ConstantExpressionSource;
use Zephir\Name;

use function addcslashes;
use function implode;
use function in_array;
use function ord;
use function preg_match;
use function sprintf;
use function str_split;

/**
 * Prints values and attributes of the AST as PHP source, for the stub generator
 * and the API documentation. Documentation shows an expression as it is written,
 * a stub what the compiler made of it.
 */
trait ValueRenderer
{
    /**
     * The name is emitted exactly as written — an alias, a relative name or a
     * leading `\` all resolve to what the .zep source meant, because the stub
     * carries the same namespace and the same `use` statements.
     *
     * Arguments come from the reduced list, which is why this runs after code
     * generation (Compiler::stubs() calls generate() first): an expression
     * argument such as `2 * 3` has no PHP spelling as an AST node, exactly as
     * for a property default.
     *
     * @throws Exception\LogicException
     */
    protected function renderAttribute(Attribute $attribute): string
    {
        $arguments = [];
        foreach ($attribute->getArguments() as $argument) {
            $value       = $this->wrapPHPValue(['default' => $argument['expr']]);
            $arguments[] = null === $argument['name'] ? $value : $argument['name'] . ': ' . $value;
        }

        return '#[' . $attribute->getName()
            . ([] === $arguments ? '' : '(' . implode(', ', $arguments) . ')') . ']';
    }

    /**
     * Prepare AST default value to PHP code print.
     *
     * @throws Exception\NotImplementedException
     */
    protected function wrapPHPValue(array $parameter): string
    {
        // A parameter default that reads a constant names it (#1824).
        if (isset($parameter['default-source'])) {
            return $this->writeExpression($parameter['default-source']);
        }

        /**
         * A PHP-version-dependent constant (`\Attribute::TARGET_ALL`) keeps its
         * source spelling: the number is only right for the PHP that ran
         * Zephir, which 8.5 renumbered [#2738].
         */
        if (isset($parameter['default']['native'])) {
            return $parameter['default']['native']['source'];
        }

        switch ($parameter['default']['type']) {
            case 'null':
                $returnValue = 'null';
                break;

            case 'string':
            case 'istring':
            case 'char':
                $returnValue = $this->phpStringLiteral(Name::decodeSource((string) $parameter['default']['value']));
                break;

            case 'constant':
                $returnValue = $parameter['default']['value'];
                break;

            case 'empty-array':
                $returnValue = '[]';
                break;

            case 'array':
                $parameters = [];

                foreach ($parameter['default']['left'] as $value) {
                    $source = '';

                    if (isset($value['key'])) {
                        $source .= $this->wrapPHPValue([
                                'default' => $value['key'],
                                'type'    => $value['key']['type'],
                            ]) . ' => ';
                    }

                    $parameters[] = $source . $this->wrapPHPValue([
                            'default' => $value['value'],
                            'type'    => $value['value']['type'],
                        ]);
                }

                $returnValue = '[' . implode(', ', $parameters) . ']';
                break;

            case 'static-constant-access':
                $returnValue = $parameter['default']['left']['value'] . '::' . $parameter['default']['right']['value'];
                break;

            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
            case 'double':
            case 'float':
            case 'bool':
                $returnValue = $parameter['default']['value'];
                break;

            default:
                throw new Exception\LogicException(
                    sprintf(
                        'Stubs - value with type: %s is not supported',
                        $parameter['default']['type']
                    )
                );
        }

        return (string)$returnValue;
    }

    /**
     * A constant expression with the names it has in the .zep source.
     *
     * @throws Exception\CompilerException
     */
    protected function writeExpression(array $node): string
    {
        $writer = new ConstantExpressionSource(
            static fn (string $name): string => $name,
            fn (string $text): string => $this->phpStringLiteral(Name::decodeSource($text))
        );

        return $writer->write($node);
    }

    /**
     * PHP source of a string value: single-quoted, or double-quoted with
     * escapes when it holds a control byte a single-quoted string cannot
     * spell. The value is the runtime one, not Zephir's spelling of it, which
     * used to be escaped a second time. See #2825.
     */
    private function phpStringLiteral(string $value): string
    {
        if (1 !== preg_match('/[\x00-\x1F\x7F]/', $value)) {
            return "'" . addcslashes($value, "'\\") . "'";
        }

        $escapes = ["\n" => '\n', "\r" => '\r', "\t" => '\t', "\v" => '\v', "\f" => '\f', "\e" => '\e'];
        $literal = '';
        foreach (str_split($value) as $byte) {
            $literal .= match (true) {
                isset($escapes[$byte])                   => $escapes[$byte],
                in_array($byte, ['\\', '"', '$'], true) => '\\' . $byte,
                ord($byte) < 0x20 || 0x7F === ord($byte) => sprintf('\\x%02X', ord($byte)),
                default                                  => $byte,
            };
        }

        return '"' . $literal . '"';
    }
}
