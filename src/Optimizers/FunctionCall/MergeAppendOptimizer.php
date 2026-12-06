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

use function count;

/**
 * MergeAppendOptimizer.
 *
 * Optimizes calls to 'merge_append' using internal function
 */
class MergeAppendOptimizer extends OptimizerAbstract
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

        if (2 != count($expression['parameters'])) {
            return false;
        }

        /*
         * Process the expected symbol to be returned
         */
        $call->processExpectedReturn($context);

        $context->headersManager->add('kernel/array');

        /**
         * The first argument is written, so it is passed the way a
         * by-reference argument is: a variable by address, a property, a
         * static property or an element as the slot it lives in. A borrowed
         * read of it would make the kernel's separation drop a reference it
         * does not hold, or write into an array other holders share.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2795
         */
        $call->setByReferenceParameters([0 => true]);

        $resolvedParams = $call->getReadOnlyResolvedParams($expression['parameters'], $context, $expression);

        $target   = $expression['parameters'][0]['parameter'];
        $variable = 'variable' === $target['type']
            ? $context->symbolTable->getVariable($target['value'], $context)
            : null;

        if (null !== $variable) {
            $variable->increaseMutates();
            $context->backend->fetchGlobalForWrite($variable, $context);
        }

        $context->codePrinter->output('zephir_merge_append(' . $resolvedParams[0] . ', ' . $resolvedParams[1] . ');');

        return new CompiledExpression('null', null, $expression);
    }
}
