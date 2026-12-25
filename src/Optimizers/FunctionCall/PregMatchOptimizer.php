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

namespace Zephir\Optimizers\FunctionCall;

use Zephir\Call;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression;
use Zephir\Optimizers\OptimizerAbstract;
use Zephir\Variable\Globals;
use Zephir\Variable\Variable;

use function array_slice;
use function count;
use function in_array;

/**
 * Zephir\Optimizers\FunctionCall\PregMatchOptimizer.
 *
 * Optimizes calls to 'preg_match' using internal function.
 */
class PregMatchOptimizer extends OptimizerAbstract
{
    public const GLOBAL_MATCH = 0;

    /**
     * {@inheritdoc}
     *
     * @param array              $expression
     * @param Call               $call
     * @param CompilationContext $context
     *
     * @return CompiledExpression
     *
     * @throws CompilerException
     */
    public function optimize(array $expression, Call $call, CompilationContext $context)
    {
        if (!isset($expression['parameters']) || count($expression['parameters']) < 2) {
            throw new CompilerException(
                sprintf(
                    'preg_match() expects at least 2 parameters, %d given',
                    isset($expression['parameters']) ? count($expression['parameters']) : 0
                ),
                $expression
            );
        }

        if (count($expression['parameters']) > 5) {
            throw new CompilerException(
                sprintf(
                    'preg_match() expects at most 5 parameters, %d given',
                    count($expression['parameters'])
                ),
                $expression
            );
        }

        $target  = $this->matchesSuperGlobal($expression, $context);
        $matches = null;
        if (null === $target) {
            $matches = $this->createMatches($expression, $context);
            if ($context->symbolTable->isAliased($matches)) {
                /** The captures are assigned as `let` assigns them, see LetStatement::assignReference(). */
                $target  = $matches;
                $matches = null;
            }
        }
        $matches ??= $context->symbolTable->getTempVariableForWrite('variable', $context);

        /*
         * Process the expected symbol to be returned
         */
        $call->processExpectedReturn($context);

        $symbolVariable = $call->getSymbolVariable(true, $context);
        $this->checkNotVariable($symbolVariable, $expression);

        // zephir_preg_match
        $context->headersManager->add('kernel/string');

        try {
            [$pattern, $resolvedParams] = $this->resolveArguments($expression, $call, $context);

            if ($call->mustInitSymbolVariable()) {
                $symbolVariable->initVariant($context);
            }

            $symbol        = $context->backend->getVariableCode($symbolVariable);
            $matchesSymbol = $context->backend->getVariableCode($matches);

            $context->codePrinter->output(
                sprintf(
                    'zephir_preg_match(%s, %s, %s, %s, %d, %s, %s);',
                    $symbol,
                    $pattern,
                    $resolvedParams[0],
                    $matchesSymbol,
                    static::GLOBAL_MATCH,
                    $resolvedParams[2] ?? 'NULL',
                    $resolvedParams[3] ?? 'NULL'
                )
            );

            /**
             * PHP's own preg_match() runs for an argument it does not take as
             * it is, and throws for one it rejects.
             */
            $context->emitExceptionCheck();

            if (null !== $target) {
                $target->isSuperGlobal()
                    ? $context->backend->assignSuperGlobal($target, $matches, $context)
                    : $context->backend->assignReference($target, $matches, $context);
            }

            return new CompiledExpression('variable', $symbolVariable->getRealName(), $expression);
        } catch (Exception $e) {
            throw new CompilerException($e->getMessage(), $expression, $e->getCode(), $e);
        }
    }

    /**
     * The pattern and the other arguments, each converted once. A literal
     * pattern is made once for the process instead of copied into a new
     * string on each call. The flags and the offset stay values, for the
     * kernel to check as PHP does.
     *
     * @return array{0: string, 1: array<int, string>} the pattern, then the
     *                                                 subject, matches, flags
     *                                                 and offset as passed
     *
     * @see https://github.com/zephir-lang/zephir/issues/2804
     */
    private function resolveArguments(array $expression, Call $call, CompilationContext $context): array
    {
        $parameters = $expression['parameters'];
        if ('string' !== ($parameters[0]['parameter']['type'] ?? null)) {
            $resolvedParams = $call->getReadOnlyResolvedParams($parameters, $context, $expression);

            return [$resolvedParams[0], array_slice($resolvedParams, 1)];
        }

        $code    = (new Expression($parameters[0]['parameter']))->compile($context)->getCode();
        $pattern = $context->symbolTable->getTempVariableForWrite('variable', $context);
        $context->backend->assignInternedString($pattern, $code, $context);

        return [
            $context->backend->getVariableCode($pattern),
            $call->getReadOnlyResolvedParams(array_slice($parameters, 1), $context, $expression),
        ];
    }

    /**
     * The superglobal `matches` names, if any. Its local only borrows the
     * global (see Backend::assignSuperGlobal()), so the captures go to a
     * temporary that is then assigned to the global.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2856
     */
    private function matchesSuperGlobal(array $expression, CompilationContext $context): ?Variable
    {
        $parameter = $expression['parameters'][2]['parameter'] ?? null;
        if ('variable' !== ($parameter['type'] ?? null) || !(new Globals())->isSuperGlobal($parameter['value'])) {
            return null;
        }

        $declared = $context->symbolTable->getVariable($parameter['value']);
        if (null !== $declared && !$declared->isSuperGlobal()) {
            return null;
        }

        return $context->symbolTable->getVariableForWrite($parameter['value'], $context, $parameter);
    }

    /**
     * Process the matches result.
     *
     *     preg_match(pattern, subject, matches)
     *
     * @param array              $expression
     * @param CompilationContext $context
     *
     * @return Variable
     */
    private function createMatches(array $expression, CompilationContext $context)
    {
        if (isset($expression['parameters'][2])) {
            $type = $expression['parameters'][2]['parameter']['type'];

            if ('variable' !== $type) {
                throw new CompilerException('Only variables can be passed by reference', $expression);
            }

            $name = $expression['parameters'][2]['parameter']['value'];

            if (!$variable = $context->symbolTable->getVariable($name)) {
                throw new CompilerException(
                    sprintf("Cannot mutate variable '%s' because it wasn't defined", $name),
                    $expression
                );
            }

            /**
             * `matches` is an out-parameter: zephir_preg_match() writes the
             * captures into it. Nothing else records that, and a variable with
             * no recorded write looks never-assigned to the compiler.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2654
             */
            $variable->increaseMutates();

            if (!in_array($variable->getType(), ['variable', 'array'], true)) {
                throw new CompilerException(
                    sprintf(
                        "The '%s' variable must be either a variable or an array, got %s",
                        $name,
                        $variable->getType()
                    ),
                    $expression
                );
            }

            if (false == $variable->isInitialized()) {
                $variable->initVariant($context);
                $variable->setIsInitialized(true, $context);
            } else {
                /**
                 * `var matches;` is not registered yet, and the captures would
                 * never be released.
                 *
                 * @see https://github.com/zephir-lang/zephir/issues/2932
                 */
                $context->backend->observeLocal($variable, $context);
            }
        } else {
            $variable = $context->symbolTable->addTemp('variable', $context);
            $variable->initVariant($context);
        }

        $variable->setDynamicTypes('array');

        return $variable;
    }
}
