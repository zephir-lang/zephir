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

namespace Zephir\Operators\Other;

use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression;
use Zephir\Name;
use Zephir\Operators\AbstractOperator;

use function is_array;

/**
 * Perform concatenations and optimizations
 */
class ConcatOperator extends AbstractOperator
{
    /**
     * Performs concat compilation.
     *
     * @throws CompilerException
     */
    public function compile(array $expression, CompilationContext $compilationContext): CompiledExpression
    {
        $this->checkLeft($expression, CompilerException::class, $expression);
        $this->checkRight($expression, CompilerException::class, $expression);

        $compilationContext->headersManager->add('kernel/concat');

        /**
         * Try to optimize the concatenation.
         */
        $optimized = $this->_getOptimizedConcat($expression, $compilationContext, $isFullString);
        if (is_array($optimized)) {
            if (!$isFullString) {
                $expected = $this->getExpectedComplexLiteral($compilationContext);
            } else {
                $expected = $this->getExpectedComplexLiteral($compilationContext, 'string');
            }

            $expected->setDynamicTypes('string');
            $expectedCode = $compilationContext->backend->getVariableCode($expected);
            $compilationContext->codePrinter->output(
                sprintf('ZEPHIR_CONCAT_%s(%s, %s);', strtoupper($optimized[0]), $expectedCode, $optimized[1])
            );
            $compilationContext->emitExceptionCheck();

            return new CompiledExpression('variable', $expected->getName(), $expression);
        }

        /**
         * If the expression cannot be optimized, fall back to the standard compilation.
         */
        $leftExpr = new Expression($expression['left']);
        $left     = $this->compileExpression($leftExpr, $compilationContext, $expression['left']['type']);

        if ('variable' == $left->getType()) {
            $variableLeft = $compilationContext->symbolTable->getVariableForRead(
                $left->getCode(),
                $compilationContext,
                $expression['right']
            );
            $variableLeft = $compilationContext->backend->getVariableCode($variableLeft);
        }

        $rightExpr = new Expression($expression['right']);
        $right     = $this->compileExpression($rightExpr, $compilationContext, $expression['left']['type']);

        if ('variable' == $right->getType()) {
            $variableRight = $compilationContext->symbolTable->getVariableForRead(
                $right->getCode(),
                $compilationContext,
                $expression['right']
            );
            $variableRight = $compilationContext->backend->getVariableCode($variableRight);
        }

        $expected     = $this->getExpectedComplexLiteral($compilationContext);
        $expectedCode = $compilationContext->backend->getVariableCode($expected);

        if ('string' == $left->getType() && 'variable' == $right->getType()) {
            $compilationContext->codePrinter->output(
                'ZEPHIR_CONCAT_SV(' . $expectedCode . ', "' . Name::addSlashes($left->getCode()) . '", ' . $variableRight . ');'
            );
        }

        if ('variable' == $left->getType() && 'string' == $right->getType()) {
            $compilationContext->codePrinter->output(
                'ZEPHIR_CONCAT_VS(' . $expectedCode . ', ' . $variableLeft . ', "' . Name::addSlashes($right->getCode()) . '");'
            );
        }

        if ('variable' == $left->getType() && 'variable' == $right->getType()) {
            $compilationContext->codePrinter->output(
                'zephir_concat_function(' . $expectedCode . ', ' . $variableLeft . ', ' . $variableRight . ');'
            );
        }

        $expected->setDynamicTypes('string');

        return new CompiledExpression('variable', $expected->getName(), $expression);
    }

    /**
     * @throws CompilerException
     */
    private function _getOptimizedConcat(
        array $expression,
        CompilationContext $compilationContext,
        &$isFullString
    ): array {
        $originalExpr = $expression;
        $isFullString = true;

        $parts = [];
        while ($expression && isset($expression['left'])) {
            $parts[] = $expression['right'];
            if ('concat' == $expression['left']['type']) {
                $expression = $expression['left'];
            } else {
                $parts[]    = $expression['left'];
                $expression = null;
            }
        }
        if ($expression) {
            $parts[] = $expression['right'];
            $parts[] = $expression['left'];
        }

        $key         = '';
        $concatParts = [];
        $parts       = array_reverse($parts);
        foreach ($parts as $part) {
            $expr         = new Expression($part);
            $compiledExpr = $this->compileExpression($expr, $compilationContext, $part['type']);

            switch ($compiledExpr->getType()) {
                case 'variable':
                    $variable = $compilationContext->symbolTable->getVariableForRead(
                        $compiledExpr->getCode(),
                        $compilationContext,
                        $originalExpr
                    );
                    switch ($variable->getType()) {
                        case 'variable':
                            $key           .= 'v';
                            $concatParts[] = $compilationContext->backend->getVariableCode($variable);
                            $isFullString  = false;
                            break;

                        case 'string':
                            $key           .= 'v';
                            $concatParts[] = $compilationContext->backend->getVariableCode($variable);
                            break;

                        case 'int':
                        case 'uint':
                        case 'long':
                        case 'ulong':
                            $key          .= 'v';
                            $tempVariable = $compilationContext->symbolTable->getTempLocalVariableForWrite(
                                'variable',
                                $compilationContext
                            );
                            $compilationContext->backend->assignLong(
                                $tempVariable,
                                $compiledExpr->getCode(),
                                $compilationContext
                            );
                            $concatParts[] = $compilationContext->backend->getVariableCode($tempVariable);
                            break;

                        case 'double':
                            $key          .= 'v';
                            $tempVariable = $compilationContext->symbolTable->getTempLocalVariableForWrite(
                                'variable',
                                $compilationContext
                            );
                            $compilationContext->backend->assignDouble(
                                $tempVariable,
                                $compiledExpr->getCode(),
                                $compilationContext
                            );
                            $concatParts[] = $compilationContext->backend->getVariableCode($tempVariable);
                            break;

                        case 'bool':
                            $key          .= 'v';
                            $tempVariable = $compilationContext->symbolTable->getTempLocalVariableForWrite(
                                'variable',
                                $compilationContext
                            );
                            $compilationContext->codePrinter->output(
                                sprintf(
                                    'ZVAL_BOOL(&%s, %s);',
                                    $tempVariable->getName(),
                                    $variable->getName()
                                )
                            );
                            $concatParts[] = '&' . $tempVariable->getName();
                            break;

                        case 'char':
                        case 'uchar':
                            /**
                             * A `char` is one byte, and `.` appends that byte
                             * the way `.=` does. Boxing it as a `long` would
                             * append the ordinal instead, so it is boxed as a
                             * one-byte string in a tracked temp, which the
                             * memory frame releases.
                             */
                            $key          .= 'v';
                            $tempVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                                'variable',
                                $compilationContext
                            );
                            $compilationContext->codePrinter->output(
                                sprintf(
                                    'ZVAL_STRINGL(%s, (char *) &%s, 1);',
                                    $compilationContext->backend->getVariableCode($tempVariable),
                                    $variable->getName()
                                )
                            );
                            $concatParts[] = $compilationContext->backend->getVariableCode($tempVariable);
                            break;

                        default:
                            throw new CompilerException(
                                sprintf(
                                    'Variable type: %s cannot be used in concat operation',
                                    $variable->getType()
                                ),
                                $compiledExpr->getOriginal()
                            );
                    }
                    break;

                case 'string':
                    $key           .= 's';
                    $concatParts[] = '"' . Name::addSlashes($compiledExpr->getCode()) . '"';
                    break;

                case 'int':
                case 'uint':
                case 'long':
                case 'ulong':
                    $key          .= 'v';
                    $tempVariable = $compilationContext->symbolTable->getTempLocalVariableForWrite(
                        'variable',
                        $compilationContext
                    );
                    $compilationContext->codePrinter->output(
                        sprintf(
                            'ZVAL_LONG(&%s, %s);',
                            $tempVariable->getName(),
                            $compiledExpr->getCode()
                        )
                    );
                    $concatParts[] = '&' . $tempVariable->getName();
                    break;

                case 'double':
                    $key          .= 'v';
                    $tempVariable = $compilationContext->symbolTable->getTempLocalVariableForWrite(
                        'variable',
                        $compilationContext
                    );
                    $compilationContext->codePrinter->output(
                        sprintf(
                            'ZVAL_DOUBLE(&%s, %s);',
                            $tempVariable->getName(),
                            $compiledExpr->getCode()
                        )
                    );
                    $concatParts[] = '&' . $tempVariable->getName();
                    break;

                case 'bool':
                    $key          .= 'v';
                    $tempVariable = $compilationContext->symbolTable->getTempLocalVariableForWrite(
                        'variable',
                        $compilationContext
                    );
                    $compilationContext->codePrinter->output(
                        sprintf(
                            'ZVAL_BOOL(&%s, %s);',
                            $tempVariable->getName(),
                            $compiledExpr->getBooleanCode()
                        )
                    );
                    $concatParts[] = '&' . $tempVariable->getName();
                    break;

                case 'char':
                case 'uchar':
                    /* A char literal is known at build time, so it needs no zval. */
                    $key           .= 's';
                    $concatParts[] = '"' . Name::addSlashes($compiledExpr->getCode()) . '"';
                    break;

                default:
                    throw new CompilerException(
                        sprintf(
                            'Variable type: %s cannot be used in concat operation',
                            $compiledExpr->getType()
                        ),
                        $compiledExpr->getOriginal()
                    );
            }
        }

        $compilationContext->stringsManager->addConcatKey($key);

        return [$key, implode(', ', $concatParts)];
    }

    private function compileExpression(Expression $expression, CompilationContext $context, $type): CompiledExpression
    {
        try {
            switch ($type) {
                case 'array-access':
                case 'property-access':
                    $expression->setReadOnly(true);
                    break;

                default:
                    $expression->setReadOnly($this->readOnly);
                    break;
            }

            return $expression->compile($context);
        } catch (Exception $e) {
            throw new CompilerException($e->getMessage(), $expression->getExpression());
        }
    }
}
