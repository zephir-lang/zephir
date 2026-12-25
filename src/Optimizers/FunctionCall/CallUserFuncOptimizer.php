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
use Zephir\Optimizers\OptimizerAbstract;

use function array_fill;
use function array_merge;
use function array_slice;
use function count;
use function str_starts_with;

/**
 * Optimizer for 'call_user_func'.
 *
 * The callback is resolved by the kernel in the class whose code makes the
 * call, as PHP resolves it in a method. Calling PHP's own function instead
 * would resolve it at the nearest PHP frame, the caller of the Zephir method,
 * where a private method of the class is not callable.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2824
 */
class CallUserFuncOptimizer extends OptimizerAbstract
{
    /**
     * @return bool|CompiledExpression|mixed
     */
    public function optimize(array $expression, Call $call, CompilationContext $context)
    {
        $parameters = $expression['parameters'] ?? [];
        if (!$this->acceptsArguments($parameters)) {
            return false;
        }

        /*
         * Process the expected symbol to be returned
         */
        $call->processExpectedReturn($context);

        $symbolVariable = $call->getSymbolVariable(true, $context);
        $this->checkNotVariable($symbolVariable, $expression);
        if (!$symbolVariable) {
            $symbolVariable = $context->symbolTable->addTemp('variable', $context);
            $symbolVariable->initVariant($context);
        }

        /*
         * Add the last call status to the current symbol table
         */
        $call->addCallStatusFlag($context);

        if ($this->checksCallbackFirst($expression, $parameters)) {
            $resolvedParams = $this->resolveCallbackFirst($call, $parameters, $expression, $context);
            $names          = array_fill(0, count($resolvedParams), null);
        } else {
            $resolvedParams = $call->getReadOnlyResolvedParams($parameters, $context, $expression);
            $names          = $call->getArgumentNames();
        }

        $context->headersManager->add('kernel/fcall');

        $this->checkInitSymbolVariable($call, $symbolVariable, $context);

        $symbol = $context->backend->getVariableCode($symbolVariable);
        $context->codePrinter->output(
            $this->getOutput($symbol, $resolvedParams, $names, $context)
        );
        $call->releaseArguments($context, $symbolVariable);
        $call->addCallStatusOrJump($context);

        return new CompiledExpression('variable', $symbolVariable->getName(), $expression);
    }

    /**
     * The callback comes first, by position or as `callback:`. A `callback:`
     * after it names the parameter already passed, which the engine refuses
     * when it binds the call, so that call is left to it (#2847).
     */
    protected function acceptsArguments(array $parameters): bool
    {
        if ([] === $parameters || 'callback' !== ($parameters[0]['name'] ?? 'callback')) {
            return false;
        }

        foreach (array_slice($parameters, 1) as $parameter) {
            if ('callback' === ($parameter['name'] ?? null)) {
                return false;
            }
        }

        return true;
    }

    /**
     * The name PHP gives the function in its TypeError.
     */
    protected function functionName(): string
    {
        return 'call_user_func';
    }

    /**
     * Whether PHP checks the callback before it evaluates the other arguments:
     * written fully qualified, with every argument by position, PHP compiles
     * the call to ZEND_INIT_USER_CALL. Unqualified in a namespace, where
     * Zephir code always is, it is a plain call, whose arguments come first.
     * Only other arguments whose evaluation can be observed show it.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2788
     */
    protected function checksCallbackFirst(array $expression, array $parameters): bool
    {
        if (!str_starts_with($expression['name'], '\\')) {
            return false;
        }

        foreach ($parameters as $parameter) {
            if (isset($parameter['name'])) {
                return false;
            }
        }

        return [] !== Call::argumentsWithEffects(array_slice($parameters, 1));
    }

    /**
     * Evaluates the callback, holds it, checks it, and only then evaluates the
     * other arguments, as ZEND_INIT_USER_CALL does.
     *
     * @return string[]
     */
    private function resolveCallbackFirst(
        Call $call,
        array $parameters,
        array $expression,
        CompilationContext $context
    ): array {
        [$callback] = (new Call())->getResolvedParams([$parameters[0]], $context, $expression);

        $held = $context->symbolTable->getTempVariableForWrite('variable', $context);
        $context->backend->copyOnWrite($held, $callback, $context);
        $callback = $context->backend->getVariableCode($held);

        $call->resolveBeforeArguments('USER_FUNC', '"' . $this->functionName() . '", ' . $callback, $context);

        $arguments = (new Call())->getReadOnlyResolvedParams(array_slice($parameters, 1), $context, $expression);

        return array_merge([$callback], $arguments);
    }

    /**
     * The arguments after the callback go in an array, the named ones under
     * their names, which the engine binds as call_user_func() forwards them.
     *
     * @param string[]               $resolvedParams
     * @param array<int, ?string>    $names
     */
    protected function getOutput(
        string $symbol,
        array $resolvedParams,
        array $names,
        CompilationContext $context
    ): string {
        if (1 === count($resolvedParams)) {
            return 'ZEPHIR_CALL_USER_FUNC(' . $symbol . ', ' . $resolvedParams[0] . ');';
        }

        $context->headersManager->add('kernel/array');

        $arguments = $context->symbolTable->getTempVariableForWrite('variable', $context);
        $context->backend->initArray($arguments, $context, count($resolvedParams) - 1);

        $code = $context->backend->getVariableCode($arguments);
        foreach (array_slice($resolvedParams, 1, null, true) as $position => $param) {
            $context->codePrinter->output(
                null === $names[$position]
                    ? 'zephir_array_fast_append(' . $code . ', ' . $param . ');'
                    : 'zephir_array_update_key(' . $code . ', '
                        . $context->backend->internedString((string) $names[$position], $context) . ', ' . $param . ', PH_COPY);'
            );
        }

        return 'ZEPHIR_CALL_USER_FUNC_ARGS(' . $symbol . ', ' . $resolvedParams[0] . ', ' . $code . ');';
    }
}
