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
use Zephir\Exception\CompilerException;
use Zephir\Optimizers\OptimizerAbstract;

use function array_combine;
use function array_keys;
use function count;

/**
 * SubstrOptimizer.
 *
 * Optimizes calls to 'strpos' using internal function
 */
class SubstrOptimizer extends OptimizerAbstract
{
    /**
     * @param array              $expression
     * @param Call               $call
     * @param CompilationContext $context
     *
     * @return bool|CompiledExpression|mixed
     *
     * @throws CompilerException
     */
    public function optimize(array $expression, Call $call, CompilationContext $context)
    {
        if (!isset($expression['parameters'])) {
            return false;
        }

        if (count($expression['parameters']) < 2 || count($expression['parameters']) > 3) {
            throw new CompilerException("'substr' require two or three parameters");
        }

        /**
         * A literal offset or length goes into the C call as it is written,
         * so it is not converted as an argument as well.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2804
         */
        $parameters = $expression['parameters'];
        $literals   = [];
        foreach ([1, 2] as $param) {
            if ('int' === ($parameters[$param]['parameter']['type'] ?? null)) {
                $literals[$param] = $parameters[$param]['parameter']['value'] . ' ';
                unset($parameters[$param]);
            }
        }

        $resolvedParams = array_combine(
            array_keys($parameters),
            $call->getReadOnlyResolvedParams($parameters, $context, $expression)
        );
        $params         = [];
        $flags          = '0';

        for ($param = 1; $param <= 2; ++$param) {
            if (isset($literals[$param])) {
                $params[] = $literals[$param];
                continue;
            }
            if (!isset($resolvedParams[$param])) {
                $params[] = '0';
                if (2 == $param) {
                    $flags = 'ZEPHIR_SUBSTR_NO_LENGTH';
                }
                continue;
            }
            $context->headersManager->add('kernel/operators');
            $params[] = 'zephir_get_intval(' . $resolvedParams[$param] . ')';
        }

        /*
         * Process the expected symbol to be returned
         */
        $call->processExpectedReturn($context);

        $symbolVariable = $call->getSymbolVariable(true, $context);
        $this->checkNotVariableString($symbolVariable, $expression);

        $context->headersManager->add('kernel/string');

        $symbolVariable->setDynamicTypes('string');

        $this->checkInitSymbolVariable($call, $symbolVariable, $context);

        $symbol = $context->backend->getVariableCode($symbolVariable);
        $context->codePrinter->output(
            'zephir_substr(' . $symbol . ', ' . $resolvedParams[0] . ', ' . $params[0] . ', ' . $params[1] . ', ' . $flags . ');'
        );

        return new CompiledExpression('variable', $symbolVariable->getRealName(), $expression);
    }
}
