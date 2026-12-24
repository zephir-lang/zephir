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
use Zephir\Expression;
use Zephir\Optimizers\OptimizerAbstract;

use function array_merge;
use function count;

/**
 * ArrayKeysExistsOptimizer.
 *
 * Optimizes calls to 'array_key_exists' using internal function
 */
class ArrayKeyExistsOptimizer extends OptimizerAbstract
{
    /**
     * @param array              $expression
     * @param Call               $call
     * @param CompilationContext $context
     *
     * @return false|CompiledExpression
     * @throws Exception
     */
    public function optimize(array $expression, Call $call, CompilationContext $context)
    {
        if (!isset($expression['parameters'])) {
            return false;
        }

        if (2 != count($expression['parameters'])) {
            return false;
        }

        $context->headersManager->add('kernel/array');

        $parameters = $expression['parameters'];
        if ('string' === ($parameters[0]['parameter']['type'] ?? null)) {
            $resolvedParams = [$this->literalKey($parameters[0]['parameter'], $context)];
            $resolvedParams = array_merge(
                $resolvedParams,
                $call->getReadOnlyResolvedParams([$parameters[1]], $context, $expression)
            );
        } else {
            $resolvedParams = $call->getReadOnlyResolvedParams($parameters, $context, $expression);
        }

        // array_key_exists() throws for a non-array or an illegal key
        return new CompiledExpression('bool', $context->emitCheckedBool($this->getCode($resolvedParams)), $expression);
    }

    /**
     * A literal key, made once for the process and boxed without a copy
     * instead of copied into a new string on each call.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2794
     */
    private function literalKey(array $parameter, CompilationContext $context): string
    {
        $code = (new Expression($parameter))->compile($context)->getCode();
        $key  = $context->symbolTable->getTempVariableForWrite('variable', $context);
        $context->backend->assignInternedString($key, $code, $context);

        return $context->backend->getVariableCode($key);
    }

    /**
     * @param array $resolvedParams
     *
     * @return string
     */
    protected function getCode(array $resolvedParams): string
    {
        // Note: the first parameter is key in php array_key_exists
        return 'zephir_array_key_exists('
            . $resolvedParams[1] . ', '
            . $resolvedParams[0] . ')';
    }
}
