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

namespace Zephir\Operators\Unary;

use ReflectionException;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression;
use Zephir\Name;
use Zephir\Operators\AbstractOperator;
use Zephir\Variable\Variable;

/**
 * `!x` is PHP's `!(bool) x` for every Zephir type: a string is false when it
 * is "" or "0", an array when it is empty, a double when it is 0.0.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1634
 */
class NotOperator extends AbstractOperator
{
    /**
     * @throws Exception
     * @throws ReflectionException
     */
    public function compile($expression, CompilationContext $compilationContext): CompiledExpression
    {
        $this->checkLeft($expression);

        $leftExpr = new Expression($expression['left']);
        $leftExpr->setReadOnly($this->readOnly);
        $left = $leftExpr->compile($compilationContext);

        switch ($left->getType()) {
            case 'null':
                return new CompiledExpression('bool', '1', $expression);

            case 'bool':
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
                return new CompiledExpression('bool', '!(' . $left->getCode() . ')', $expression);

            case 'char':
            case 'uchar':
                return new CompiledExpression('bool', '!(' . $left->getCharCode() . ')', $expression);

            case 'double':
                $code = $left->getCode();
                if (is_numeric($code)) {
                    return new CompiledExpression('bool', (float) $code ? '0' : '1', $expression);
                }

                $compilationContext->headersManager->add('kernel/operators');

                return new CompiledExpression('bool', '!zephir_is_true_double(' . $code . ')', $expression);

            case 'string':
            case 'istring':
                $value = Name::decodeSource((string) $left->getCode());

                return new CompiledExpression('bool', !$value ? '1' : '0', $expression);

            case 'array':
            case 'variable':
                $variable = $compilationContext->symbolTable->getVariableForRead(
                    $left->getCode(),
                    $compilationContext,
                    $expression['left']
                );

                return $this->notVariable($variable, $expression, $compilationContext);

            default:
                throw new CompilerException('Unknown type: ' . $left->getType(), $expression);
        }
    }

    /**
     * @throws CompilerException
     */
    private function notVariable(
        Variable $variable,
        array $expression,
        CompilationContext $compilationContext
    ): CompiledExpression {
        switch ($variable->getType()) {
            case 'bool':
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
            case 'char':
            case 'uchar':
                return new CompiledExpression('bool', '!' . $variable->getName(), $expression);

            case 'double':
                $compilationContext->headersManager->add('kernel/operators');

                return new CompiledExpression(
                    'bool',
                    '!zephir_is_true_double(' . $variable->getName() . ')',
                    $expression
                );

            case 'variable':
            case 'mixed':
            case 'string':
            case 'array':
                $compilationContext->headersManager->add('kernel/operators');
                $symbol = $compilationContext->backend->getVariableCode($variable);

                return new CompiledExpression('bool', '!zephir_is_true(' . $symbol . ')', $expression);

            default:
                throw new CompilerException('Unknown type: ' . $variable->getType(), $expression);
        }
    }
}
