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

namespace Zephir\Statements;

use ReflectionException;
use Zephir\CompilationContext;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression;
use Zephir\Expression\EvaluationOrder;
use Zephir\Types\Types;
use Zephir\Variable\Variable;

use function array_unshift;
use function count;
use function implode;
use function in_array;
use function sprintf;

/**
 * unset() statement
 */
class UnsetStatement extends StatementAbstract
{
    /**
     * Containers that are a property: an offset unset on one goes through the
     * property's write slot.
     */
    private const PROPERTY_BASES = [
        'property-access',
        'property-string-access',
        'property-dynamic-access',
        'static-property-access',
    ];

    /**
     * Every form of unset can throw: an ArrayAccess offsetUnset(), __unset(),
     * a readonly property, a container PHP rejects. PHP stops there, so the
     * statement stops there too rather than running on with the exception
     * pending.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2705
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function compile(CompilationContext $compilationContext): void
    {
        $this->emitUnset($compilationContext);
        $compilationContext->emitExceptionCheck();
    }

    /**
     * @throws Exception
     * @throws ReflectionException
     */
    private function emitUnset(CompilationContext $compilationContext): void
    {
        $flags = 'PH_SEPARATE';

        $compilationContext->headersManager->add('kernel/array');
        $expression = $this->statement['expr'];

        if ('list' === $expression['type']) {
            $expression = $expression['left'];
        }

        if ($this->unsetReference($expression, $compilationContext)) {
            return;
        }

        switch ($expression['type']) {
            case 'array-access':
                [$base, $offsets] = $this->splitOffsets($expression);

                $base    = EvaluationOrder::runContainer(
                    $base,
                    EvaluationOrder::runsCode($offsets),
                    $compilationContext
                );
                $offsets = EvaluationOrder::runOffsets($offsets, false, $compilationContext);

                /**
                 * Unset of object property.
                 *
                 * zephir_unset_property_array() unsets the offset in the
                 * property's own slot, so it is the whole statement.
                 * Falling through to the generic array-access path below
                 * emitted it a second time, which for an ArrayAccess property
                 * meant two offsetUnset() calls where PHP makes one.
                 *
                 * @see https://github.com/zephir-lang/zephir/issues/2702
                 */
                if (1 === count($offsets) && 'property-access' === $base['type']) {
                    $this->generateUnsetPropertyFromObject($base, $offsets[0], $compilationContext);

                    return;
                }

                if (count($offsets) > 1 || in_array($base['type'], self::PROPERTY_BASES, true)) {
                    $this->generateUnsetPath($base, $offsets, $compilationContext);

                    return;
                }

                $variable = $this->resolveLocalContainer($base, $compilationContext);

                $expr = new Expression($offsets[0]);
                $expr->setReadOnly(true);
                $exprIndex = $expr->compile($compilationContext);
                $exprIndex = $compilationContext->backend->boxArrayKey($exprIndex, $compilationContext);
                break;

            case 'property-access':
            case 'property-string-access':
                $expr = new Expression(
                    EvaluationOrder::runContainer($expression['left'], false, $compilationContext)
                );
                $expr->setReadOnly(true);
                $exprVar      = $expr->compile($compilationContext);
                $variable     = $compilationContext->symbolTable->getVariableForWrite(
                    $exprVar->getCode(),
                    $compilationContext,
                    $this->statement
                );
                $compilationContext->backend->unsetProperty(
                    $variable,
                    (string) $expression['right']['value'],
                    $compilationContext
                );

                return;

            case 'property-dynamic-access':
                $expr = new Expression(
                    EvaluationOrder::runContainer($expression['left'], false, $compilationContext)
                );
                $expr->setReadOnly(true);
                $exprVar      = $expr->compile($compilationContext);
                $variable     = $compilationContext->symbolTable->getVariableForWrite(
                    $exprVar->getCode(),
                    $compilationContext,
                    $this->statement
                );
                if ('string' === $expression['right']['type']) {
                    $compilationContext->backend->unsetProperty(
                        $variable,
                        (string) $expression['right']['value'],
                        $compilationContext
                    );
                } else {
                    $variableCode = $compilationContext->backend->getVariableCode($variable);
                    $compilationContext->headersManager->add('kernel/object');
                    $propExpr     = new Expression($expression['right']);
                    $propExpr->setReadOnly(true);
                    $propCompiled = $propExpr->compile($compilationContext);
                    $propVariable = $compilationContext->symbolTable->getVariableForRead(
                        $propCompiled->getCode(),
                        $compilationContext,
                        $this->statement
                    );
                    $propCode = $compilationContext->backend->getVariableCode($propVariable);
                    $compilationContext->codePrinter->output(
                        'zephir_unset_property_zval(' . $variableCode . ', ' . $propCode . ');'
                    );
                }

                return;

            default:
                throw new CompilerException(
                    'Cannot use expression type: ' . $expression['type'] . ' in "unset"',
                    $expression
                );
        }

        /**
         * @see \Zephir\Backend\Backend::fetchGlobalForWrite()
         */
        $compilationContext->backend->fetchGlobalForWrite($variable, $compilationContext);
        $compilationContext->backend->arrayUnset($variable, $exprIndex, $flags, $compilationContext);
    }

    /**
     * `unset x` for an `x` that is a reference: it leaves what it refers to,
     * as PHP's `unset($x)` does.
     *
     * @see https://github.com/zephir-lang/zephir/issues/609
     */
    private function unsetReference(array $expression, CompilationContext $compilationContext): bool
    {
        $symbolTable = $compilationContext->symbolTable;
        if ('variable' !== $expression['type'] || !$symbolTable->hasVariable($expression['value'])) {
            return false;
        }

        $variable = $symbolTable->getVariable($expression['value']);
        if (!$symbolTable->isAliased($variable)) {
            return false;
        }

        $compilationContext->headersManager->add('kernel/reference');
        $compilationContext->codePrinter->output('zephir_reference_unset(&' . $variable->getName() . ');');
        $variable->setDynamicTypes('undefined');

        return true;
    }

    /**
     * The container an `unset` writes into when it is neither a property nor
     * a static property: a local, which the kernel separates in place.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    private function resolveLocalContainer(array $containerAst, CompilationContext $compilationContext): Variable
    {
        $expr = new Expression($containerAst);
        $expr->setReadOnly(true);
        $exprVar  = $expr->compile($compilationContext);
        $variable = $compilationContext->symbolTable->getVariableForWrite(
            $exprVar->getCode(),
            $compilationContext,
            $this->statement
        );

        if (!in_array($variable->getType(), ['variable', 'array'])) {
            throw CompilerException::cannotUseVariableTypeAs(
                $variable,
                'in "unset"',
                $containerAst
            );
        }

        /**
         * Only a dynamic variable can carry a wrong dynamic type. A native
         * `array` passes the check above and has no dynamic types at all, so
         * testing it here reported every `unset arr[key]` on a declared array
         * as suspicious. The sibling sites all narrow first; this one did not,
         * and the key was unregistered so the noise never surfaced (#2727).
         */
        if (
            'variable' === $variable->getType()
            && $variable->hasDifferentDynamicType(['undefined', 'array', 'object', 'null'])
        ) {
            $compilationContext->logger->warning(
                'Possible attempt to use non array/object in unset operator',
                ['non-valid-unset', $containerAst]
            );
        }

        return $variable;
    }

    /**
     * `unset base[k1]...[kn]` as the base and its offsets, outermost first.
     *
     * @return array{0: array, 1: array<int, array>}
     */
    private function splitOffsets(array $expression): array
    {
        $offsets = [];

        while ('array-access' === $expression['type']) {
            array_unshift($offsets, $expression['right']);
            $expression = $expression['left'];
        }

        return [$expression, $offsets];
    }

    /**
     * Emits an unset that has to reach the container itself rather than a
     * copy of it: any nested offset, and any offset on a property other than
     * `this->prop[k]`, which zephir_unset_property_array() already covers.
     *
     * A property is taken through its write slot, as PHP's
     * `ZEND_FETCH_OBJ_UNSET` and `ZEND_FETCH_STATIC_PROP_UNSET` take it, and
     * zephir_array_unset_path() walks the offsets as `ZEND_FETCH_DIM_UNSET`
     * does: separating, never creating. The offsets are evaluated first, so
     * nothing they run can move the slot afterwards.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2705
     *
     * @param array<int, array> $offsets
     *
     * @throws Exception
     * @throws ReflectionException
     */
    private function generateUnsetPath(array $base, array $offsets, CompilationContext $compilationContext): void
    {
        $offsetCodes = [];
        foreach ($offsets as $offset) {
            $offsetCodes[] = $this->resolveOffsetAsZval($offset, $compilationContext);
        }

        if (in_array($base['type'], self::PROPERTY_BASES, true)) {
            $compilationContext->headersManager->add('kernel/object');

            $expr = new Expression($base);
            $expr->setReadOnly(true);
            $expr->setWriteThrough(true);
            $compiled  = $expr->compile($compilationContext);
            $container = $compilationContext->symbolTable->getVariableForRead(
                $compiled->getCode(),
                $compilationContext,
                $this->statement
            );
        } else {
            $container = $this->resolveLocalContainer($base, $compilationContext);
            $compilationContext->backend->fetchGlobalForWrite($container, $compilationContext);
        }

        $compilationContext->codePrinter->output(
            sprintf(
                '{ zval *zephir_unset_offsets[] = { %s }; zephir_array_unset_path(%s, %d, zephir_unset_offsets); }',
                implode(', ', $offsetCodes),
                $compilationContext->backend->getVariableCode($container),
                count($offsetCodes)
            )
        );
    }

    /**
     * Emits `unset obj->property[offset]`.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    private function generateUnsetPropertyFromObject(
        array $property,
        array $offset,
        CompilationContext $compilationContext
    ): void {
        $offsetCode = $this->resolveOffsetAsZval($offset, $compilationContext);

        $expr = new Expression($property['left']);
        $expr->setReadOnly(true);
        $exprVar      = $expr->compile($compilationContext);
        $variable     = $compilationContext->symbolTable->getVariableForWrite(
            $exprVar->getCode(),
            $compilationContext,
            $this->statement
        );
        $compilationContext->backend->unsetPropertyArray(
            $variable,
            (string) $property['right']['value'],
            $offsetCode,
            $compilationContext
        );
    }

    /**
     * Resolves an offset expression to C code denoting a `zval *`.
     *
     * zephir_unset_property_array() takes the offset as a zval, so a literal
     * and a native `int` local both have to be boxed. The box is a temporary
     * the memory manager observes, which is what releases the zend_string a
     * string offset owns; the old code reused the temp a read-only property
     * fetch had filled, and nothing released that.
     *
     * The accepted types are those Backend::arrayUnset() accepts, so
     * `unset obj->prop[x]` and `unset arr[x]` reject the same expressions.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2702
     *
     * @throws Exception
     * @throws ReflectionException
     */
    private function resolveOffsetAsZval(array $offsetAst, CompilationContext $compilationContext): string
    {
        $expr = new Expression($offsetAst);
        $expr->setReadOnly(true);
        $resolved = $expr->compile($compilationContext);
        $resolved = $compilationContext->backend->boxArrayKey($resolved, $compilationContext);

        $backend     = $compilationContext->backend;
        $symbolTable = $compilationContext->symbolTable;

        switch ($resolved->getType()) {
            /* A literal key made once for the process, boxed without a copy (#2794) */
            case Types::T_STRING:
                $temp = $symbolTable->getTempVariableForWrite('variable', $compilationContext);
                $backend->assignInternedString($temp, $resolved->getCode(), $compilationContext);

                return $backend->getVariableCode($temp);

            case Types::T_INT:
            case Types::T_UINT:
            case Types::T_LONG:
            case Types::T_ULONG:
                $temp = $symbolTable->getTempVariableForWrite('variable', $compilationContext);
                $backend->assignLong($temp, $resolved->getCode(), $compilationContext);

                return $backend->getVariableCode($temp);

            case Types::T_VARIABLE:
                $variable = $symbolTable->getVariableForRead(
                    $resolved->getCode(),
                    $compilationContext,
                    $offsetAst
                );

                switch ($variable->getType()) {
                    case Types::T_INT:
                    case Types::T_UINT:
                    case Types::T_LONG:
                    case Types::T_ULONG:
                        $temp = $symbolTable->getTempVariableForWrite('variable', $compilationContext);
                        $backend->assignLong($temp, $variable->getName(), $compilationContext);

                        return $backend->getVariableCode($temp);

                    case Types::T_STRING:
                    case Types::T_VARIABLE:
                    case Types::T_MIXED:
                        return $backend->getVariableCode($variable);

                    default:
                        throw new CompilerException(
                            'Variable type: ' . $variable->getType()
                            . ' cannot be used as array index without cast',
                            $offsetAst
                        );
                }

                // no break (all paths return or throw)
            default:
                throw new CompilerException(
                    'Cannot use expression: ' . $resolved->getType() . ' as array index without cast',
                    $offsetAst
                );
        }
    }
}
