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

namespace Zephir\Optimizers;

use Zephir\Branch;
use Zephir\CompilationContext;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression;
use Zephir\LiteralCompiledExpression;
use Zephir\Variable\Variable;

use function end;
use function is_numeric;
use function is_object;

/**
 * Resolves evaluation of expressions returning a C-int expression that can be used by 'if'/'while'/'do-while'
 * statements
 */
class EvalExpression
{
    protected ?bool $unreachable     = null;
    protected ?bool $unreachableElse = null;
    protected array $usedVariables   = [];

    /**
     * Returns the variable evaluated by the EvalExpression.
     *
     * @return Variable
     */
    public function getEvalVariable()
    {
        return end($this->usedVariables);
    }

    /**
     * @return array
     */
    public function getUsedVariables(): array
    {
        return $this->usedVariables;
    }

    /**
     * Checks if the evaluation produce unreachable code.
     *
     * @return bool|null
     */
    public function isUnreachable(): ?bool
    {
        return $this->unreachable;
    }

    /**
     * Checks if the evaluation not produce unreachable code.
     *
     * @return bool|null
     */
    public function isUnreachableElse(): ?bool
    {
        return $this->unreachableElse;
    }

    /**
     * Optimizes expressions.
     *
     * @param                    $exprRaw
     * @param CompilationContext $compilationContext
     *
     * @return bool|string
     *
     * @throws Exception
     */
    public function optimize($exprRaw, CompilationContext $compilationContext)
    {
        $temporaries = $compilationContext->symbolTable->temporaries();
        $mark        = $temporaries->mark();

        return $temporaries->releaseAfter(
            $this->evaluate($exprRaw, $compilationContext),
            $mark,
            $compilationContext
        );
    }

    /**
     * @throws Exception
     */
    private function evaluate(array $exprRaw, CompilationContext $compilationContext): bool|string
    {
        $conditions = $this->optimizeNot($exprRaw, $compilationContext);

        if (null !== $conditions) {
            return $conditions;
        }

        /**
         * Discard first level parentheses
         */
        if ('list' === $exprRaw['type']) {
            $expr = new Expression($exprRaw['left']);
        } else {
            $expr = new Expression($exprRaw);
        }

        $expr->setReadOnly(true);
        $expr->setEvalMode(true);
        $compiledExpression = $expr->compile($compilationContext);

        /**
         * Possible corrupted expression?
         */
        if (!is_object($compiledExpression)) {
            throw new CompilerException('Corrupted expression: ' . $exprRaw['type'], $exprRaw);
        }

        /**
         * Generate the condition according to the value returned by the evaluated expression
         */
        switch ($compiledExpression->getType()) {
            case 'null':
                $this->unreachable = true;

                return '0';

            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
            case 'double':
                $code = $compiledExpression->getCode();
                if (is_numeric($code)) {
                    if ('1' == $code) {
                        $this->unreachableElse = true;
                    } else {
                        $this->unreachable = true;
                    }
                } elseif ('double' === $compiledExpression->getType()) {
                    /**
                     * A double computed at run time may be NAN, which PHP 8.5
                     * and later warn about when it is coerced to bool.
                     */
                    $compilationContext->headersManager->add('kernel/operators');

                    return 'zephir_is_true_double(' . $code . ')';
                }

                return $code;

            case 'char':
            case 'uchar':
                return $compiledExpression->getCharCode();

            case 'bool':
                $code = $compiledExpression->getBooleanCode();
                if ('1' == $code) {
                    $this->unreachableElse = true;
                } else {
                    if ('0' == $code) {
                        $this->unreachable = true;
                    }
                }

                return $code;

            case 'variable':
                $variableRight = $compilationContext->symbolTable->getVariableForRead(
                    $compiledExpression->getCode(),
                    $compilationContext,
                    $exprRaw
                );
                $possibleValue = $variableRight->getPossibleValue();
                /**
                 * Inside a loop the linearly-tracked "possible value" is not
                 * reliable: the variable may be reassigned later in the loop
                 * body, so the next iteration observes a different value. Skip
                 * the constant-folding unreachability optimization there to
                 * avoid false "Unreachable code" positives.
                 *
                 * @see https://github.com/zephir-lang/zephir/issues/1170
                 */
                if ($possibleValue instanceof LiteralCompiledExpression && !$compilationContext->insideCycle) {
                    $possibleValueBranch = $variableRight->getPossibleValueBranch();
                    if ($possibleValueBranch instanceof Branch) {
                        /**
                         * Check if the possible value was assigned in the root branch
                         */
                        if (Branch::TYPE_ROOT == $possibleValueBranch->getType()) {
                            switch ($possibleValue->getType()) {
                                case 'null':
                                    $this->unreachable = true;
                                    break;

                                case 'bool':
                                    if ('0' == $possibleValue->getBooleanCode()) {
                                        $this->unreachable = true;
                                    } else {
                                        $this->unreachableElse = true;
                                    }
                                    break;

                                case 'int':
                                    if (!(int)$possibleValue->getCode()) {
                                        $this->unreachable = true;
                                    } else {
                                        $this->unreachableElse = true;
                                    }
                                    break;

                                case 'double':
                                    if (!(float)$possibleValue->getCode()) {
                                        $this->unreachable = true;
                                    } else {
                                        $this->unreachableElse = true;
                                    }
                                    break;
                            }
                        }
                    }
                }

                $this->usedVariables[] = $variableRight->getName();

                /**
                 * Evaluate the variable
                 */
                switch ($variableRight->getType()) {
                    case 'int':
                    case 'uint':
                    case 'char':
                    case 'uchar':
                    case 'long':
                    case 'bool':
                    case 'ulong':
                        return $variableRight->getName();

                    case 'double':
                        $compilationContext->headersManager->add('kernel/operators');

                        return 'zephir_is_true_double(' . $variableRight->getName() . ')';

                    case 'string':
                        /**
                         * Native zend_string * params: use the companion zval
                         * for emptiness check (ZEPHIR_IS_EMPTY checks null,
                         * false, and empty string). The raw pointer check
                         * (!val) only tests for NULL, missing the empty-string
                         * case.
                         */
                        if ($variableRight->isNativeString()) {
                            $compilationContext->headersManager->add('kernel/operators');
                            return '!(ZEPHIR_IS_EMPTY('
                                . $compilationContext->backend->getVariableCode($variableRight)
                                . '))';
                        }

                        return '!('
                            . $compilationContext->backend->ifVariableValueUndefined(
                                $variableRight,
                                $compilationContext,
                                true,
                                false
                            )
                            . ')';

                    case 'variable':
                    case 'array':
                        $compilationContext->headersManager->add('kernel/operators');
                        $variableRightCode = $compilationContext->backend->getVariableCode($variableRight);

                        return 'zephir_is_true(' . $variableRightCode . ')';

                    default:
                        throw new CompilerException(
                            "Variable can't be evaluated " . $variableRight->getType(),
                            $exprRaw
                        );
                }
                break;

            default:
                throw new CompilerException(
                    'Expression ' . $compiledExpression->getType() . " can't be evaluated",
                    $exprRaw
                );
        }
    }

    /**
     * Skips the not operator by recursively optimizing the expression at its right.
     *
     * @param array              $expr
     * @param CompilationContext $compilationContext
     *
     * @return string|null
     *
     * @throws Exception
     */
    public function optimizeNot(array $expr, CompilationContext $compilationContext): ?string
    {
        /**
         * Compile the expression negating the evaluated expression
         */
        if ('not' == $expr['type']) {
            $conditions = $this->evaluate($expr['left'], $compilationContext);
            if (false !== $conditions) {
                if (null !== $this->unreachable) {
                    $this->unreachable = !$this->unreachable;
                }
                if (null !== $this->unreachableElse) {
                    $this->unreachableElse = !$this->unreachableElse;
                }

                return '!(' . $conditions . ')';
            }
        }

        return null;
    }
}
