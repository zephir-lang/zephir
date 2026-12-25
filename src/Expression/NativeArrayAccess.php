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

use ReflectionException;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression;
use Zephir\Name;
use Zephir\Variable\Variable;

use function array_map;
use function array_unshift;
use function count;
use function in_array;

/**
 * Resolves expressions that read array indexes
 */
class NativeArrayAccess
{
    protected bool      $expecting = true;
    protected ?Variable $expectingVariable;
    protected bool      $noisy        = true;
    protected bool      $readOnly     = false;
    protected bool      $writeThrough = false;

    /**
     * Compiles foo[x] = {expr}.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function compile($expression, CompilationContext $compilationContext)
    {
        if (!$this->writeThrough) {
            $expression = EvaluationOrder::runElementRead($expression, $compilationContext);
        }

        /**
         * Resolve the left part of the expression.
         *
         * A write context runs the whole way down. PHP fetches
         * `this->a[b][c]` as FETCH_OBJ_W, FETCH_DIM_W, FETCH_DIM_W, so every
         * container in the chain is the storage slot of the one above it, and
         * separating one writes the new table back where its owner sees it.
         * Borrowing the container and separating it in the kernel would instead
         * GC_TRY_DELREF() a reference the zval never took, which is why
         * PH_WRITE and PH_READONLY never meet. The kernel walks the offsets in
         * one call, because only the last element may become a reference.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2691
         */
        $container = $expression['left'];
        $offsets   = [$expression['right']];
        while ($this->writeThrough && in_array($container['type'], ['array-access', 'list'], true)) {
            if ('array-access' === $container['type']) {
                array_unshift($offsets, $container['right']);
            }
            $container = $container['left'];
        }

        if ($this->writeThrough) {
            /* What an offset runs must not free or move the storage fetched for it. */
            $container = EvaluationOrder::runContainer(
                $container,
                EvaluationOrder::runsCode($offsets),
                $compilationContext
            );
            $offsets   = EvaluationOrder::runOffsets(
                $offsets,
                'variable' !== $container['type'],
                $compilationContext
            );
        }

        $expr = new Expression($container);
        $expr->setReadOnly(!$this->writeThrough);
        $expr->setWriteThrough($this->writeThrough);
        $expr->setOffsetWrite($this->writeThrough);
        /*
         * The container is fetched as quietly as this access: in an `isset`,
         * `empty` or `fetch` chain PHP fetches every container with BP_VAR_IS.
         * See https://github.com/zephir-lang/zephir/issues/2832.
         */
        $expr->setNoisy($this->noisy);
        $exprVariable = $expr->compile($compilationContext);

        /**
         * Only dynamic variables can be used as arrays
         */
        switch ($exprVariable->getType()) {
            case 'variable':
            case 'array':
                $variableVariable = $compilationContext->symbolTable->getVariableForRead(
                    $exprVariable->getCode(),
                    $compilationContext,
                    $expression
                );
                switch ($variableVariable->getType()) {
                    case 'variable':
                    case 'array':
                    case 'string':
                        break;

                    default:
                        throw new CompilerException(
                            'Variable type: ' . $variableVariable->getType() . ' cannot be used as array',
                            $expression['left']
                        );
                }
                break;

            case 'string':
            case 'istring':
                /**
                 * A string literal source, PHP's `"abc"[1]`. Box it into a
                 * temp zval so the same offset path can read it.
                 */
                $literalVariable = $compilationContext->symbolTable->getTempLocalVariableForWrite(
                    'variable',
                    $compilationContext
                );
                $compilationContext->backend->assignString(
                    $literalVariable,
                    Name::addSlashes($exprVariable->getCode()),
                    $compilationContext
                );

                return $this->accessStringOffset($expression, $literalVariable, $compilationContext);

            default:
                throw new CompilerException(
                    'Cannot use expression: ' . $exprVariable->getType() . ' as an array',
                    $expression['left']
                );
        }

        /**
         * Resolve the dimension according to variable's type
         */
        switch ($variableVariable->getType()) {
            case 'array':
            case 'variable':
                return $this->accessDimensionArray(
                    $expression,
                    $variableVariable,
                    $compilationContext,
                    $offsets
                );

            case 'string':
                return $this->accessStringOffset($expression, $variableVariable, $compilationContext);
        }
    }

    /**
     * Sets if the variable must be resolved into a direct variable symbol
     * create a temporary value or ignore the return value.
     */
    public function setExpectReturn(bool $expecting, ?Variable $expectingVariable = null): void
    {
        $this->expecting         = $expecting;
        $this->expectingVariable = $expectingVariable;
    }

    /**
     * Sets whether the expression must be resolved in "noisy" mode.
     */
    public function setNoisy(bool $noisy): void
    {
        $this->noisy = $noisy;
    }

    /**
     * Sets if the result of the evaluated expression is read only.
     */
    public function setReadOnly(bool $readOnly): void
    {
        $this->readOnly = $readOnly;
    }

    /**
     * Sets whether the caller will write through the fetched value instead of
     * only reading it, which is what a by-reference call argument does.
     *
     * Such a read is never a borrow. It emits PH_WRITE, and the kernel follows
     * PHP's `zend_fetch_dimension_address_inner()` as far as it can: a native
     * array element becomes a real reference, so the write reaches the container
     * however many holders the *value* had, and an ArrayAccess container yields
     * the owned offsetGet() result plus PHP's "Indirect modification of
     * overloaded element ... has no effect" notice. Ownership is the same on
     * both paths, so the target is observed and the memory frame releases it
     * either way.
     *
     * Borrowing here used to lose the write whenever the value was shared, and
     * to leak one allocation per call for an ArrayAccess container.
     *
     * @see Zephir\Call::passByReference()
     * @see https://github.com/zephir-lang/zephir/issues/2682
     * @see https://github.com/zephir-lang/zephir/issues/2691
     */
    public function setWriteThrough(bool $writeThrough): void
    {
        $this->writeThrough = $writeThrough;
    }

    /**
     * @param array<int, array> $offsets every offset of a write context, the only one of a read
     *
     * @throws Exception
     * @throws ReflectionException
     */
    protected function accessDimensionArray(
        array $expression,
        Variable $variableVariable,
        CompilationContext $compilationContext,
        array $offsets
    ): CompiledExpression {
        $arrayAccess = $expression;

        if ('variable' == $variableVariable->getType()) {
            if ($variableVariable->hasAnyDynamicType('unknown')) {
                throw new CompilerException('Cannot use non-initialized variable as an array', $arrayAccess['left']);
            }

            /**
             * Trying to use a non-object dynamic variable as object
             */
            if ($variableVariable->hasDifferentDynamicType(['undefined', 'array', 'null'])) {
                $compilationContext->logger->warning(
                    'Possible attempt to access array-index on a non-array dynamic variable',
                    ['non-array-access', $arrayAccess['left']]
                );
            }
        }

        /**
         * A native char destination cannot receive a zval, so the fetch goes
         * through a temp and only the byte is handed over afterwards. This is
         * the dynamic counterpart of what `accessStringOffset()` does for a
         * compile-time `string` source, and it keeps `char c; let c = s[i];`
         * working whether `s` was declared `string` or `var`.
         *
         * It has to happen before the symbol is resolved below, or the char
         * would be registered in the memory frame as if it were a zval.
         */
        $charDestination = null;
        if (
            null !== $this->expectingVariable
            && in_array($this->expectingVariable->getType(), ['char', 'uchar'], true)
        ) {
            $charDestination         = $this->expectingVariable;
            $this->expectingVariable = null;
        }

        /**
         * A read-only target borrows the value: the kernel skips the addref
         * (ZVAL_COPY_VALUE) and the emitter neither observes the target nor
         * lets the memory frame release it. Only a container that owns its
         * values can back that bargain. An ArrayAccess object builds the value
         * inside offsetGet() and owns nothing once it has returned, so a
         * container that might be one hands over an owned value instead, and
         * the target has to keep its own reference to it. So does an array with
         * an element that may be a reference, which others write.
         *
         * The declared type does not settle this, so the NativeArrayPass does.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2682
         */
        $canBorrow = !$this->writeThrough
            && $compilationContext->symbolTable->ownsElements($variableVariable->getRealName());

        /**
         * Resolves the symbol that expects the value.
         *
         * A borrowing read and any other read resolve the symbol identically.
         * They part only over the temp that stands in when the caller has no
         * variable of its own, which is what borrowedTempVariable() picks.
         */
        $borrowing      = $this->readOnly && $canBorrow;
        $symbolVariable = $this->expectingVariable;

        if ($this->expecting && $this->expectingVariable) {
            if ('return_value' !== $symbolVariable->getName()) {
                $symbolVariable->observeVariant($compilationContext);
                $this->readOnly = false;
            } else {
                $symbolVariable = $this->borrowedTempVariable($borrowing, $compilationContext);
            }
        } else {
            $symbolVariable = $this->borrowedTempVariable($borrowing, $compilationContext);
        }

        /**
         * Variable that receives property accesses must be polymorphic
         */
        if (!$symbolVariable->isVariable()) {
            throw new CompilerException(
                'Cannot use variable: ' . $symbolVariable->getType() . ' to assign array index',
                $expression
            );
        }

        /**
         * At this point, we don't know the type fetched from the index
         */
        $symbolVariable->setDynamicTypes('undefined');

        if ($this->writeThrough) {
            /**
             * The kernel makes the element itself a reference, so the callee's
             * write reaches the container and the target owns what it is given
             * on both runtime paths. ZEPHIR_MAKE_REF() must not run on top of
             * that.
             */
            $symbolVariable->setIsWriteContextReference(true);
            $flags = $this->noisy ? 'PH_NOISY | PH_WRITE' : 'PH_WRITE';
        } elseif ($canBorrow && $this->readOnly) {
            $flags = $this->noisy ? 'PH_NOISY | PH_READONLY' : 'PH_READONLY';
        } else {
            $flags = $this->noisy ? 'PH_NOISY' : '0';
        }

        /**
         * Right part of expression is the index.
         */
        $exprOffsets = $this->compileOffsets($offsets, $compilationContext);
        $compilationContext->headersManager->add('kernel/array');

        if (count($exprOffsets) > 1) {
            $compilationContext->backend->fetchGlobalForWrite($variableVariable, $compilationContext);
            $compilationContext->backend->observeLocal($variableVariable, $compilationContext);
            $compilationContext->backend->fetchElementReference(
                $symbolVariable,
                $compilationContext->backend->getWriteContainerCode($variableVariable),
                $exprOffsets,
                $compilationContext
            );

            return new CompiledExpression('variable', $symbolVariable->getRealName(), $expression);
        }

        $exprIndex = $exprOffsets[0];
        if ('variable' === $exprIndex->getType()) {
            $exprIndex = $compilationContext->symbolTable->getVariableForRead(
                $exprIndex->getCode(),
                $compilationContext,
                $expression
            );
        }

        if ($this->writeThrough) {
            $compilationContext->backend->fetchGlobalForWrite($variableVariable, $compilationContext);
            $compilationContext->backend->observeLocal($variableVariable, $compilationContext);
        }

        $compilationContext->backend->arrayFetch(
            $symbolVariable,
            $variableVariable,
            $exprIndex,
            $flags,
            $arrayAccess,
            $compilationContext
        );

        if (null !== $charDestination) {
            $compilationContext->headersManager->add('kernel/operators');
            $compilationContext->codePrinter->output(sprintf(
                '%s = (unsigned char) zephir_get_charval(%s);',
                $charDestination->getName(),
                $compilationContext->backend->getVariableCode($symbolVariable)
            ));

            return new CompiledExpression('variable', $charDestination->getName(), $expression);
        }

        return new CompiledExpression('variable', $symbolVariable->getRealName(), $expression);
    }

    /**
     * @param array<int, array> $offsets
     *
     * @return CompiledExpression[]
     *
     * @throws Exception
     * @throws ReflectionException
     */
    private function compileOffsets(array $offsets, CompilationContext $compilationContext): array
    {
        return array_map(
            static fn (array $offset): CompiledExpression => $compilationContext->backend->boxArrayKey(
                (new Expression($offset))->compile($compilationContext),
                $compilationContext
            ),
            $offsets
        );
    }

    /**
     * The temp that receives the value when the caller has no variable of its
     * own to put it in.
     *
     * A borrowing read must not register it with the memory frame, because the
     * container still owns the value and the frame would release what it never
     * took. Every other read must, because the target holds the only reference.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2682
     */
    private function borrowedTempVariable(bool $borrowing, CompilationContext $compilationContext): Variable
    {
        if ($borrowing) {
            return $compilationContext->symbolTable->getTempNonTrackedUninitializedVariable(
                'variable',
                $compilationContext
            );
        }

        return $compilationContext->symbolTable->getTempVariableForObserve(
            'variable',
            $compilationContext
        );
    }

    /**
     * @throws ReflectionException
     * @throws Exception
     */
    protected function accessStringOffset(
        array $expression,
        Variable $variableVariable,
        CompilationContext $compilationContext
    ): CompiledExpression {
        if ($this->writeThrough) {
            throw new CompilerException('Cannot create references to/from string offsets', $expression);
        }

        /**
         * A string offset read is PHP's `$s[$i]`, whose value is a 1-char string.
         * When the destination is a zval we must box it as one; when it is a
         * native C scalar we write the raw byte straight in. See #1629.
         */
        $boxAsString = $this->needsStringBoxing($compilationContext);

        if ($this->expecting) {
            if ($this->expectingVariable && !$boxAsString) {
                $symbolVariable = $this->expectingVariable;
                if ('char' != $symbolVariable->getType() && 'uchar' != $symbolVariable->getType()) {
                    $symbolVariable = $compilationContext->symbolTable->getTempNonTrackedVariable(
                        'uchar',
                        $compilationContext
                    );
                }
            } else {
                $symbolVariable = $compilationContext->symbolTable->getTempNonTrackedVariable(
                    'uchar',
                    $compilationContext
                );
            }
        }

        /**
         * Right part of expression is the index.
         */
        $expr      = new Expression($expression['right']);
        $exprIndex = $expr->compile($compilationContext);

        $codePrinter  = $compilationContext->codePrinter;
        $variableCode = $compilationContext->backend->getVariableCode($variableVariable);
        $offset       = $compilationContext->backend->resolveStringOffset(
            $exprIndex,
            $compilationContext,
            $expression['right']
        );

        /**
         * PH_NOISY is the kernel's equivalent of PHP's BP_VAR_R: warn on an
         * out-of-range offset and yield "". Without it the read is the
         * BP_VAR_IS one an `isset`/`fetch` guard performs: silent, yielding
         * null.
         */
        $flags = $this->noisy ? 'PH_NOISY' : '0';

        $compilationContext->headersManager->add('kernel/string');

        if ($boxAsString) {
            $stringVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                'variable',
                $compilationContext,
                $expression
            );

            $codePrinter->output(sprintf(
                'zephir_string_offset_read%s(%s, %s, %s, %s);',
                $offset['suffix'],
                $compilationContext->backend->getVariableCode($stringVariable),
                $variableCode,
                $offset['code'],
                $flags
            ));
            $compilationContext->emitExceptionCheck();

            return new CompiledExpression('variable', $stringVariable->getName(), $expression);
        }

        $codePrinter->output(sprintf(
            '%s = zephir_string_offset_byte%s(%s, %s, %s);',
            $symbolVariable->getName(),
            $offset['suffix'],
            $variableCode,
            $offset['code'],
            $flags
        ));
        $compilationContext->emitExceptionCheck();

        return new CompiledExpression('variable', $symbolVariable->getName(), $expression);
    }

    /**
     * Whether the byte read out of the string has to be boxed into a 1-char
     * string zval rather than handed over as a raw C byte.
     *
     * It does when the destination is dynamic (`var`) or `string`, and when
     * there is no destination variable at all -- `let a[] = s[i]`, `f(s[i])`,
     * `echo s[i]`. It does not for a native scalar destination (`char`, `int`,
     * `double`, ...), which wants the byte.
     *
     * `return_value` is decided by the declared return type: a method
     * declaring `-> char` or `-> int` carries an `IS_LONG` arg-info, so
     * returning a 1-char string there would be a TypeError. An untyped return,
     * or one that admits `string`, gets the string PHP would have produced.
     */
    private function needsStringBoxing(CompilationContext $compilationContext): bool
    {
        if (!$this->expecting) {
            return false;
        }

        if (null === $this->expectingVariable) {
            return true;
        }

        if ('return_value' === $this->expectingVariable->getName()) {
            $method = $compilationContext->currentMethod;

            if (null === $method || !$method->hasReturnTypes()) {
                return true;
            }

            return !$method->areReturnTypesIntCompatible() || $method->areReturnTypesStringCompatible();
        }

        return in_array(
            $this->expectingVariable->getType(),
            ['variable', 'mixed', 'string', 'istring'],
            true
        );
    }
}
