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

use Zephir\CompilationContext;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression;
use Zephir\Variable\Variable;

use function in_array;
use function sprintf;

/**
 * What `&e` refers to: the zval of a local, an element or a property, made a
 * reference as PHP makes one of it, or the reference a `function &f()` returns.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
final class Reference
{
    /**
     * The temp that holds the reference, to be let go once it is bound, or null
     * for a local, which holds its own.
     */
    private ?Variable $temp = null;

    /**
     * Whether an expression is a call, which may return a reference.
     */
    public static function isCall(array $expression): bool
    {
        return in_array($expression['type'], ['fcall', 'mcall', 'scall'], true);
    }

    /**
     * Emits what makes the reference and returns the C code of its zval. That
     * of a call is no reference when the callee returned none, which what binds
     * it reports as PHP does.
     *
     * @param array $expression the operand of `&`
     *
     * @throws Exception
     */
    public function take(array $expression, CompilationContext $context): string
    {
        switch ($expression['type']) {
            case 'variable':
                return $this->takeLocal($expression, $context);

            case 'fcall':
            case 'mcall':
            case 'scall':
                return $this->takeResult($expression, $context);

            case 'array-access':
            case 'property-access':
            case 'property-string-access':
            case 'property-dynamic-access':
            case 'static-property-access':
                return $this->takeStorage($expression, $context);

            default:
                throw new CompilerException(
                    'Only a variable, an array element or a property can be referenced with &',
                    $expression
                );
        }
    }

    /**
     * Lets go of the reference, once something else holds it.
     */
    public function release(CompilationContext $context): void
    {
        if (null !== $this->temp) {
            $context->headersManager->add('kernel/reference');
            $context->codePrinter->output(
                'zephir_reference_release(' . $context->backend->getVariableCode($this->temp) . ');'
            );
            $this->temp->setIdle(true);
            $this->temp = null;
        }
    }

    private function takeLocal(array $expression, CompilationContext $context): string
    {
        $name = $expression['value'];
        if ('this' === $name) {
            throw new CompilerException("Cannot take a reference to 'this'", $expression);
        }

        /* A local PHP makes a reference of need not have a value yet. */
        $variable = $context->symbolTable->getVariableForWrite($name, $context, $expression);
        if ($variable->isSuperGlobal()) {
            throw new CompilerException(
                sprintf("A reference to the superglobal '%s' is not supported (#609)", $name),
                $expression
            );
        }

        $variable->setIsInitialized(true, $context);
        $variable->setDynamicTypes('undefined');
        $variable->increaseMutates();
        $variable->increaseUses();

        return '&' . $variable->getName();
    }

    private function takeResult(array $expression, CompilationContext $context): string
    {
        $call = new Expression($expression);
        $call->setExpectReturn(true);
        $call->setByReference(true);

        $result = $call->compile($context);
        if ('variable' !== $result->getType()) {
            throw new CompilerException('Cannot use result of built-in function in write context', $expression);
        }

        $this->temp = $context->symbolTable->getVariableForWrite($result->getCode(), $context, $expression);

        return $context->backend->getVariableCode($this->temp);
    }

    private function takeStorage(array $expression, CompilationContext $context): string
    {
        $fetch = new Expression($expression);
        $fetch->setByReference(true);
        $this->temp = $context->symbolTable->getVariableForRead(
            $fetch->compile($context)->getCode(),
            $context,
            $expression
        );

        $code = $context->backend->getVariableCode($this->temp);
        if ('array-access' === $expression['type']) {
            /* What offsetGet() returned by value belongs to nothing else. */
            $context->codePrinter->output('ZEPHIR_MAKE_WRITE_REF(' . $code . ');');
            $context->emitExceptionCheck();
        }

        return $code;
    }
}
