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

namespace Zephir\Backend;

use Zephir\Cache\PropertyCacheSlots;
use Zephir\Class\Method\Method;
use Zephir\Class\Method\Parameters;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Compiler;
use Zephir\Config;
use Zephir\Detectors\YieldDetector;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\FunctionDefinition;
use Zephir\GlobalConstant;
use Zephir\Name;
use Zephir\Types\Types;
use Zephir\Variable\Variable;

use function array_filter;
use function array_key_first;
use function array_reverse;
use function count;
use function file_get_contents;
use function implode;
use function in_array;
use function is_array;
use function is_finite;
use function is_int;
use function is_object;
use function is_string;
use function rtrim;
use function sprintf;
use function strlen;
use function strtoupper;
use function substr;

use const PHP_EOL;

class Backend
{
    protected FcallManagerInterface $fcallManager;

    public function __construct(
        protected Config $config,
        protected string $kernelsPath,
        protected string $templatesPath
    ) {
        $this->fcallManager = new FcallManager();
    }

    public function addArrayEntry(
        Variable $variable,
        $key,
        $value,
        CompilationContext $context,
        $statement = null,
        $useCodePrinter = true
    ): void {
        $type    = null;
        $keyType = 'assoc';

        if (!isset($key)) {
            $keyType = 'append';
        } elseif ($key instanceof CompiledExpression) {
            $typeKey = $key->getType();
            if ('variable' === $typeKey || 'mixed' === $typeKey) {
                $var     = $context->symbolTable->getVariableForRead($key->getCode(), $context);
                $typeKey = $var->getType();
            }
            if (in_array($typeKey, ['int', 'uint', 'long', 'ulong'])) {
                $keyType = 'index';
            }
        }
        if ('null' == $value) {
            if (!isset($key)) {
                $value = $this->resolveValue('null', $context);
                $context->codePrinter->output(
                    'zephir_array_append(' . $this->getVariableCode(
                        $variable
                    ) . ', ' . $value . ', PH_SEPARATE, "' . Compiler::getShortUserPath(
                        $statement['file']
                    ) . '", ' . $statement['line'] . ');'
                );
                $context->emitExceptionCheck();

                return;
            }
        }

        switch ($value->getType()) {
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
                $type = 'long';
                break;

            case 'double':
                $type = 'double';
                break;

            case 'string':
                $type = 'stringl';
                break;

            case 'variable':
            case 'array':
            case 'mixed':
                $type = 'zval';
                break;
        }

        if (null === $type) {
            throw new CompilerException('Unknown type mapping: ' . $value->getType());
        }

        /**
         * A string key is a zend_string: the one a string variable holds, or
         * the literal made once for the process.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2794
         */
        if (isset($key)) {
            if ('variable' == $key->getType()) {
                $var    = $context->symbolTable->getVariableForRead($key->getCode(), $context);
                $keyStr = 'string' == $typeKey
                    ? 'Z_STR_P(' . $this->getVariableCode($var) . ')'
                    : $this->nativeIndexCode($var);
            } else {
                $keyStr = 'string' == $key->getType()
                    ? $this->internedString($key->getCode(), $context)
                    : $key->getCode();
            }
        }

        if ('stringl' == $type) {
            if ($value instanceof Variable) {
                $valueStr = 'Z_STRVAL_P('
                    . $this->getVariableCode($value)
                    . '), Z_STRLEN_P('
                    . $this->getVariableCode($value)
                    . ')';
            } else {
                $valueStr = 'SL("' . Name::addSlashes($value->getCode()) . '")';
            }
        } elseif ('zval' == $type) {
            $valueStr = $this->getVariableCode($value);
        } else {
            $valueStr = $value->getCode();
        }

        if ('assoc' == $keyType) {
            if ('zval' === $type) {
                throw new CompilerException('An array literal adds a zval under a string key with updateArray()');
            }

            $output = 'zephir_array_add_key_'
                . $type
                . '('
                . $this->getVariableCode($variable)
                . ', '
                . $keyStr
                . ', '
                . $valueStr
                . ');';
        } elseif ('append' == $keyType) {
            $output = 'zephir_array_append('
                . $this->getVariableCode($variable)
                . ', '
                . $this->resolveValue($value, $context)
                . ', PH_SEPARATE, "'
                . Compiler::getShortUserPath($statement['file'])
                . '", '
                . $statement['line']
                . ');';
        } else {
            $output = 'add_index_'
                . $type
                . '('
                . $this->getVariableCode($variable)
                . ', '
                . $keyStr
                . ', '
                . $valueStr
                . ');';
        }

        if ($useCodePrinter) {
            $context->codePrinter->output($output);
            // Only an append can meet a container that is not a fresh array
            if ('append' === $keyType) {
                $context->emitExceptionCheck();
            }
        }
    }

    public function addStaticProperty($classEntry, $property, $value, CompilationContext $context): void
    {
        $value = $this->resolveValue($value, $context);
        $context->codePrinter->output(
            sprintf(
                'zephir_add_static_property_cached(%s, %s, SL("%s"), %s, %s);',
                $classEntry,
                $this->staticPropertyScope($context),
                $property,
                $this->staticPropertyCacheSite($context),
                $value
            )
        );
        $context->emitExceptionCheck();
    }

    /**
     * Boxes a `double`, `bool` or literal `null` array key into a temp zval,
     * so that the kernel converts it to the key PHP uses, with PHP's
     * diagnostics for a fractional or non-finite float and, since 8.5, for
     * null. Any other key is returned as is.
     */
    public function boxArrayKey(CompiledExpression $key, CompilationContext $context): CompiledExpression
    {
        $type  = $key->getType();
        $value = 'bool' === $type ? $key->getBooleanCode() : $key->getCode();

        if ('variable' === $type && $context->symbolTable->hasVariable($key->getCode())) {
            $variable = $context->symbolTable->getVariable($key->getCode());
            $type     = $variable->getType();
            $value    = $variable;
        }

        if ('double' !== $type && 'bool' !== $type && 'null' !== $type) {
            return $key;
        }

        if ($value instanceof Variable) {
            $value = $context->symbolTable->getVariableForRead($value->getName(), $context, $key->getOriginal());
        }

        $tempVariable = $context->symbolTable->getTempVariableForWrite('variable', $context);
        match ($type) {
            'double' => $this->assignDouble($tempVariable, $value, $context),
            'bool'   => $this->assignBool($tempVariable, $value, $context),
            'null'   => $this->assignNull($tempVariable, $context),
        };

        return new CompiledExpression('variable', $tempVariable->getName(), $key->getOriginal());
    }

    public function arrayFetch(
        Variable $var,
        Variable $src,
        $index,
        $flags,
        $arrayAccess,
        CompilationContext $context,
        $useCodePrinter = true
    ) {
        $context->headersManager->add('kernel/array');
        $isVariable = $index instanceof Variable;

        switch ($index->getType()) {
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
                $type = 'long';
                break;

            /* Types which map to the same */
            case 'variable':
            case 'mixed':
            case 'string':
                $type = $index->getType();
                break;

            default:
                throw new CompilerException(
                    sprintf('Variable type: %s cannot be used as array index without cast', $index->getType()),
                    $arrayAccess['right']
                );
        }
        if ($isVariable && in_array($index->getType(), ['variable', 'string', 'mixed'])) {
            $output = 'zephir_array_fetch('
                . $this->getVariableCode($var)
                . ', '
                . $this->getVariableCode($src)
                . ', '
                . $this->getVariableCode($index)
                . ', '
                . $flags
                . ', "'
                . Compiler::getShortUserPath($arrayAccess['file'])
                . '", '
                . $arrayAccess['line']
                . ');';
        } else {
            if ($isVariable) {
                $indexAccess = $this->nativeIndexCode($index);
            } else {
                $indexAccess = $index->getCode();
                if ('string' == $type) {
                    $indexAccess = $this->internedString($indexAccess, $context);
                    $type        = 'key';
                }
            }
            $output = 'zephir_array_fetch_'
                . $type
                . '('
                . $this->getVariableCode($var)
                . ', '
                . $this->getVariableCode($src)
                . ', '
                . $indexAccess
                . ', '
                . $flags
                . ', "'
                . Compiler::getShortUserPath($arrayAccess['file'])
                . '", '
                . $arrayAccess['line']
                . ');';
        }

        if ($useCodePrinter) {
            $context->codePrinter->output($output);
            $context->emitExceptionCheck();
        }

        return $output;
    }

    public function arrayIsset(Variable $var, $resolvedExpr, $expression, CompilationContext $context): CompiledExpression
    {
        /**
         * isset() must match PHP semantics: key exists AND value is not null.
         * The *_isset_value_* helpers do both checks; *_isset_* (key-only) is
         * kept for callers that legitimately want existence semantics.
         * See https://github.com/zephir-lang/zephir/issues/2385.
         */
        if (!($resolvedExpr instanceof Variable)) {
            if ('string' == $resolvedExpr->getType()) {
                return new CompiledExpression(
                    'bool',
                    'zephir_array_isset_value_key('
                    . $this->getVariableCode($var)
                    . ', '
                    . $this->internedString($resolvedExpr->getCode(), $context)
                    . ')',
                    $expression
                );
            }

            return new CompiledExpression(
                'bool',
                'zephir_array_isset_value_long('
                . $this->getVariableCode($var)
                . ', '
                . $resolvedExpr->getCode() . ')',
                $expression
            );
        }

        if (in_array($resolvedExpr->getType(), ['int', 'uint', 'long', 'ulong'], true)) {
            return new CompiledExpression(
                'bool',
                'zephir_array_isset_value_long('
                . $this->getVariableCode($var)
                . ', '
                . $this->nativeIndexCode($resolvedExpr)
                . ')',
                $expression
            );
        } elseif (
            'variable' == $resolvedExpr->getType() ||
            'string' == $resolvedExpr->getType() ||
            'mixed' === $resolvedExpr->getType()
        ) {
            return new CompiledExpression(
                'bool',
                'zephir_array_isset_value(' . $this->getVariableCode($var) . ', ' . $this->getVariableCode(
                    $resolvedExpr
                ) . ')',
                $expression
            );
        }

        throw new CompilerException('[' . $resolvedExpr->getType() . ']', $expression);
    }

    public function arrayIssetFetch(
        Variable $target,
        Variable $var,
        $resolvedExpr,
        $flags,
        $expression,
        CompilationContext $context
    ) {
        $code = $this->getVariableCode($target) . ', ' . $this->getVariableCode($var);

        if (!($resolvedExpr instanceof Variable)) {
            if ('string' === $resolvedExpr->getType()) {
                return new CompiledExpression(
                    'bool',
                    'zephir_array_isset_key_fetch(' . $code . ', '
                    . $this->internedString($resolvedExpr->getCode(), $context) . ', ' . $flags . ')',
                    $expression
                );
            } elseif (in_array($resolvedExpr->getType(), ['int', 'uint', 'long', 'ulong'], true)) {
                return new CompiledExpression(
                    'bool',
                    'zephir_array_isset_long_fetch(' . $code . ', ' . $resolvedExpr->getCode() . ', ' . $flags . ')',
                    $expression
                );
            } elseif ('variable' === $resolvedExpr->getType()) {
                $resolvedExpr = $context->symbolTable->getVariableForRead(
                    $resolvedExpr->getCode(),
                    $context,
                    $expression
                );
            } else {
                throw new CompilerException(
                    'Cannot use index type ' . $resolvedExpr->getType() . ' in fetch',
                    $expression
                );
            }
        }

        if (in_array($resolvedExpr->getType(), ['int', 'uint', 'long', 'ulong'], true)) {
            return new CompiledExpression(
                'bool',
                'zephir_array_isset_long_fetch(' . $code . ', ' . $this->nativeIndexCode(
                    $resolvedExpr
                ) . ', ' . $flags . ')',
                $expression
            );
        } elseif (in_array($resolvedExpr->getType(), ['variable', 'mixed', 'string'])) {
            return new CompiledExpression(
                'bool',
                'zephir_array_isset_fetch(' . $code . ', ' . $this->getVariableCode(
                    $resolvedExpr
                ) . ', ' . $flags . ')',
                $expression
            );
        }

        throw new CompilerException('arrayIssetFetch [' . $resolvedExpr->getType() . ']', $expression);
    }

    /**
     * @deprecated Use arrayIssetFetch() instead.
     */
    public function arrayIssetFetch2(
        Variable $target,
        Variable $var,
        $resolvedExpr,
        $flags,
        $expression,
        CompilationContext $context
    ) {
        return $this->arrayIssetFetch($target, $var, $resolvedExpr, $flags, $expression, $context);
    }

    public function arrayUnset(Variable $variable, $exprIndex, $flags, CompilationContext $context): void
    {
        $context->headersManager->add('kernel/array');
        $variableCode = $this->getVariableCode($variable);
        switch ($exprIndex->getType()) {
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
                $context->codePrinter->output(
                    'zephir_array_unset_long(' . $variableCode . ', ' . $exprIndex->getCode() . ', ' . $flags . ');'
                );
                break;

            case 'string':
                $context->codePrinter->output(
                    'zephir_array_unset_key(' . $variableCode . ', '
                    . $this->internedString($exprIndex->getCode(), $context) . ', ' . $flags . ');'
                );
                break;

            case 'variable':
                $variableIndex = $context->symbolTable->getVariableForRead(
                    $exprIndex->getCode(),
                    $context,
                    $exprIndex->getOriginal()
                );
                $indexCode     = $this->getVariableCode($variableIndex);
                switch ($variableIndex->getType()) {
                    case 'int':
                    case 'uint':
                    case 'long':
                    case 'ulong':
                        $context->codePrinter->output(
                            'zephir_array_unset_long(' . $variableCode . ', '
                            . $this->nativeIndexCode($variableIndex) . ', ' . $flags . ');'
                        );
                        break;

                    case 'string':
                    case 'variable':
                    case 'mixed':
                        $context->codePrinter->output(
                            'zephir_array_unset(' . $variableCode . ', ' . $indexCode . ', ' . $flags . ');'
                        );
                        break;

                    default:
                        throw new CompilerException(
                            'Variable type: ' . $variableIndex->getType(
                            ) . ' cannot be used as array index without cast'
                        );
                }
                break;

            default:
                throw new CompilerException(
                    'Cannot use expression: ' . $exprIndex->getType() . ' as array index without cast'
                );
        }
    }

    /**
     * @deprecated Use arrayUnset() instead.
     */
    public function arrayUnset2(Variable $variable, $exprIndex, $flags, CompilationContext $context): void
    {
        $this->arrayUnset($variable, $exprIndex, $flags, $context);
    }

    /**
     * `unset o->p`, PHP's UNSET_OBJ, with the inline cache slot of the
     * property (see propertyCacheSlot()).
     *
     * @see https://github.com/zephir-lang/zephir/issues/2796
     */
    public function unsetProperty(Variable $variable, string $property, CompilationContext $context): void
    {
        $context->headersManager->add('kernel/object');
        $context->codePrinter->output(
            sprintf(
                'zephir_unset_property_cached(%s, %s, %d);',
                $this->getVariableCode($variable),
                $this->internedString($property, $context),
                $this->propertyCacheSlot($variable, $property, $context)
            )
        );
    }

    /**
     * `unset o->p[k]`, PHP's FETCH_OBJ_UNSET then UNSET_DIM, with the inline
     * cache slot of the property. `$offsetCode` is C denoting a `zval *`.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2796
     */
    public function unsetPropertyArray(
        Variable $variable,
        string $property,
        string $offsetCode,
        CompilationContext $context
    ): void {
        $context->headersManager->add('kernel/object');
        $context->codePrinter->output(
            sprintf(
                'zephir_unset_property_array_cached(%s, %s, %d, %s);',
                $this->getVariableCode($variable),
                $this->internedString($property, $context),
                $this->propertyCacheSlot($variable, $property, $context),
                $offsetCode
            )
        );
    }

    public function assignArrayMulti(
        Variable $variable,
        $symbolVariable,
        $offsetExprs,
        CompilationContext $compilationContext
    ): void {
        [$keys, $offsetItems, $numberParams] = $this->resolveOffsetExprs($offsetExprs, $compilationContext);

        $symbol  = $this->resolveValue($symbolVariable, $compilationContext);
        $varCode = $this->getVariableCode($variable);
        $compilationContext->codePrinter->output(
            sprintf(
                'zephir_array_update_multi(%s, %s, SL("%s"), %d, %s);',
                $varCode,
                $symbol,
                $keys,
                $numberParams,
                implode(', ', $offsetItems)
            )
        );
        $compilationContext->emitExceptionCheck();
    }

    /**
     * Emits `container[o1]...[oN] OP= value` as one read-modify-write call.
     *
     * `$containerCode` is already C: a local's getVariableCode(), or a
     * write-context slot pointer for a property. `$operatorFunction` names
     * the engine's binary operator function, such as `add_function`.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2747
     */
    public function assignArrayOperator(
        string $containerCode,
        $valueVariable,
        string $operatorFunction,
        array $offsetExprs,
        CompilationContext $compilationContext
    ): void {
        [$keys, $offsetItems, $numberParams] = $this->resolveOffsetExprs($offsetExprs, $compilationContext);

        $compilationContext->codePrinter->output(
            sprintf(
                'zephir_array_assign_op(%s, %s, %s, SL("%s"), %d%s);',
                $containerCode,
                $this->resolveValue($valueVariable, $compilationContext),
                $operatorFunction,
                $keys,
                $numberParams,
                $offsetItems ? ', ' . implode(', ', $offsetItems) : ''
            )
        );
        $compilationContext->emitExceptionCheck();
    }

    /**
     * `o->p[k] = v`, or `o->p[] = v` without `$key`, with the inline cache
     * slot of the property (see propertyCacheSlot()).
     *
     * @see https://github.com/zephir-lang/zephir/issues/2796
     */
    public function assignArrayProperty(Variable $variable, $property, $key, $value, CompilationContext $context): void
    {
        $resolveValue = $this->resolveValue($value, $context);
        $target       = sprintf(
            '%s, %s, %d',
            $this->getVariableCode($variable),
            $this->internedString((string) $property, $context),
            $this->propertyCacheSlot($variable, (string) $property, $context)
        );
        if (isset($key)) {
            $context->codePrinter->output(
                'zephir_update_property_array_cached(' . $target . ', ' . $this->getVariableCode($key) . ', ' . $resolveValue . ');'
            );
        } else {
            $context->codePrinter->output(
                'zephir_update_property_array_append_cached(' . $target . ', ' . $resolveValue . ');'
            );
        }
        $context->emitExceptionCheck();
    }

    public function assignBool(Variable $variable, $value, CompilationContext $context, $useCodePrinter = true)
    {
        return $this->assignHelper('ZVAL_BOOL', $this->getVariableCode($variable), $value, $context, $useCodePrinter);
    }

    /**
     * Boxes a native C byte (a `char`/`uchar` variable, or a raw C char
     * expression) into a 1-character PHP string.
     *
     * This cannot go through assignHelper(): it unwraps a Variable to its bare
     * name, which would emit `ZVAL_STRING(&s, ch)` — passing a `char` where a
     * `const char *` is expected. The byte's address is what ZVAL_STRINGL needs.
     */
    public function assignChar(
        Variable $variable,
        $value,
        CompilationContext $context,
        bool $useCodePrinter = true
    ): string {
        $output = sprintf(
            'ZVAL_STRINGL(%s, &%s, 1);',
            $this->getVariableCode($variable),
            $value instanceof Variable ? $value->getName() : $value
        );

        if ($useCodePrinter) {
            $context->codePrinter->output($output);
        }

        return $output;
    }

    public function assignDouble(Variable $variable, $value, CompilationContext $context, $useCodePrinter = true)
    {
        return $this->assignHelper('ZVAL_DOUBLE', $this->getVariableCode($variable), $value, $context, $useCodePrinter);
    }

    public function assignLong(Variable $variable, $value, CompilationContext $context, $useCodePrinter = true)
    {
        return $this->assignHelper('ZVAL_LONG', $this->getVariableCode($variable), $value, $context, $useCodePrinter);
    }

    public function assignNull(Variable $variable, CompilationContext $context, $useCodePrinter = true)
    {
        $output = 'ZVAL_NULL(' . $this->getVariableCode($variable) . ');';
        if ($useCodePrinter) {
            $context->codePrinter->output($output);
        }

        return $output;
    }

    public function assignPropertyArrayMulti(
        Variable $variable,
        $valueVariable,
        $propertyName,
        $offsetExprs,
        CompilationContext $compilationContext
    ): void {
        [$keys, $offsetItems, $numberParams] = $this->resolveOffsetExprs($offsetExprs, $compilationContext);
        $valueVariable = $this->resolveValue($valueVariable, $compilationContext);

        /* A local object is a zval, not a pointer to one (#2770) */
        $compilationContext->codePrinter->output(
            sprintf(
                'zephir_update_property_array_multi_cached(%s, %s, %d, %s, SL("%s"), %d, %s);',
                $this->getVariableCode($variable),
                $this->internedString((string) $propertyName, $compilationContext),
                $this->propertyCacheSlot($variable, (string) $propertyName, $compilationContext),
                $valueVariable,
                $keys,
                $numberParams,
                implode(', ', $offsetItems)
            )
        );
        $compilationContext->emitExceptionCheck();
    }

    public function assignStaticPropertyArrayMulti(
        $classEntry,
        $valueVariable,
        $propertyName,
        $offsetExprs,
        CompilationContext $compilationContext
    ): void {
        [$keys, $offsetItems, $numberParams] = $this->resolveOffsetExprs($offsetExprs, $compilationContext);
        $valueVariable = $this->resolveValue($valueVariable, $compilationContext);

        $offsetStr = $offsetItems ? ', ' . implode(', ', $offsetItems) : '';
        $compilationContext->codePrinter->output(
            sprintf(
                'zephir_update_static_property_array_multi_cached(%s, %s, SL("%s"), %s, %s, SL("%s"), %d%s);',
                $classEntry,
                $this->staticPropertyScope($compilationContext),
                $propertyName,
                $this->staticPropertyCacheSite($compilationContext),
                $valueVariable,
                $keys,
                $numberParams,
                $offsetStr
            )
        );
        $compilationContext->emitExceptionCheck();
    }

    /**
     * Assigns a string literal to a zval.
     *
     * `$value` is a C string literal body, or null to assign nothing. It is not
     * a place to pass a Variable: ZVAL_STRING expects a `const char *`, so a
     * string already held as a zval or as a `zend_string *` has to be routed by
     * the caller through getVariableCode() instead of boxed here.
     *
     * The body is written with PHP's escapes and spelled for C here, so every
     * string literal holds the bytes PHP's holds, whatever the caller.
     * Name::addSlashes() leaves text it already spelled as it is.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2638
     * @see https://github.com/zephir-lang/zephir/issues/2794
     */
    public function assignString(
        Variable $variable,
        $value,
        CompilationContext $context,
        bool $useCodePrinter = true
    ): string {
        return $this->assignHelper(
            'ZVAL_STRING',
            $this->getVariableCode($variable),
            is_string($value) ? Name::addSlashes($value) : $value,
            $context,
            $useCodePrinter
        );
    }

    /**
     * Assigns a string made once for the process, such as a literal key a
     * kernel function takes as a zval: interned, so nothing copies,
     * refcounts or frees it.
     */
    public function assignInternedString(Variable $variable, string $code, CompilationContext $context): void
    {
        $context->codePrinter->output(
            'ZVAL_INTERNED_STR(' . $this->getVariableCode($variable) . ', ' . $this->internedString($code, $context) . ');'
        );
    }

    /**
     * Assigns a zval to another.
     */
    public function assignZval(Variable $variable, $code, CompilationContext $context): void
    {
        $code = $this->resolveValue($code, $context);
        if (!$variable->isDoublePointer()) {
            $context->symbolTable->mustGrownStack(true);
            $symbolVariable = $this->getVariableCode($variable);
            $context->codePrinter->output('ZEPHIR_OBS_COPY_OR_DUP(' . $symbolVariable . ', ' . $code . ');');
        } else {
            $context->codePrinter->output($variable->getName() . ' = ' . $code . ';');
        }
    }

    public function callDynamicFunction(
        $symbolVariable,
        Variable $variable,
        CompilationContext $context,
        $params = [],
        $cache = 'NULL',
        $cacheSlot = 0,
        ?string $named = null
    ): void {
        $paramStr = null != $params ? ', ' . implode(', ', $params) : '';

        /**
         * Named arguments go to the engine with no cache (#2824).
         */
        if (null !== $named) {
            $target = $this->getVariableCode($variable) . ', ' . $named . $paramStr;
            $this->emitCall($symbolVariable, 'CALL_ZVAL_FUNCTION_NAMED', $target, $context);

            return;
        }

        if (!isset($symbolVariable)) {
            $context->codePrinter->output(
                'ZEPHIR_CALL_ZVAL_FUNCTION(NULL, ' . $this->getVariableCode(
                    $variable
                ) . ', ' . $cache . ', ' . $cacheSlot . $paramStr . ');'
            );
        } elseif ('return_value' == $symbolVariable->getName()) {
            $context->codePrinter->output(
                'ZEPHIR_RETURN_CALL_ZVAL_FUNCTION(' . $this->getVariableCode(
                    $variable
                ) . ', ' . $cache . ', ' . $cacheSlot . $paramStr . ');'
            );
        } else {
            $context->codePrinter->output(
                'ZEPHIR_CALL_ZVAL_FUNCTION(' . $this->getVariableCode($symbolVariable) . ', ' . $this->getVariableCode(
                    $variable
                ) . ', ' . $cache . ', ' . $cacheSlot . $paramStr . ');'
            );
        }
    }

    public function callMethod(
        $symbolVariable,
        Variable $variable,
        $methodName,
        $cachePointer,
        $params,
        CompilationContext $context,
        ?string $named = null
    ): void {
        $paramStr = null != $params ? ', ' . implode(', ', $params) : '';

        /**
         * Named arguments bind to the parameters of the method the object has
         * (#2824), which is what the site's inline cache holds for the object's
         * class, so a name known at compile time comes with the site's record,
         * which keeps the name made once (#2793). The class comes from the
         * object.
         */
        if (null !== $named) {
            if ($methodName instanceof Variable) {
                $macro  = 'CALL_CLASS_METHOD_ZVAL_NAMED';
                $method = $this->getVariableCode($methodName);
            } else {
                $macro  = 'CALL_CLASS_METHOD_NAMED_CACHED';
                $method = '"' . $methodName . '", ' . $cachePointer;
            }

            $target = 'zephir_fcall_method, NULL, ' . $this->getVariableCode($variable) . ', ' . $method
                . ', ' . $named . $paramStr;
            $this->emitCall($symbolVariable, $macro, $target, $context);

            return;
        }

        /**
         * A name known at compile time comes with the site's own inline cache
         * record; a name held in a variable comes with `NULL, 0` (#2790).
         */
        $macro = 'CALL_METHOD_CACHED';
        if ($methodName instanceof Variable) {
            $macro      = 'CALL_METHOD_ZVAL';
            $methodName = $this->getVariableCode($methodName);
        } else {
            $methodName = '"' . $methodName . '"';
        }

        if (!isset($symbolVariable)) {
            $context->codePrinter->output(
                'ZEPHIR_' . $macro . '(NULL, ' . $this->getVariableCode(
                    $variable
                ) . ', ' . $methodName . ', ' . $cachePointer . $paramStr . ');'
            );
        } elseif ('return_value' == $symbolVariable->getName()) {
            $context->codePrinter->output(
                'ZEPHIR_RETURN_' . $macro . '(' . $this->getVariableCode(
                    $variable
                ) . ', ' . $methodName . ', ' . $cachePointer . $paramStr . ');'
            );
        } else {
            $symbol = $this->getVariableCode($symbolVariable);
            $context->codePrinter->output(
                'ZEPHIR_' . $macro . '(' . $symbol . ', ' . $this->getVariableCode(
                    $variable
                ) . ', ' . $methodName . ', ' . $cachePointer . $paramStr . ');'
            );
        }
    }

    /**
     * Emits `ZEPHIR_[RETURN_]<macro>(...)`: the result goes to the symbol
     * variable, to `return_value` through the RETURN form, or nowhere.
     */
    public function emitCall(?Variable $symbolVariable, string $macro, string $target, CompilationContext $context): void
    {
        if (null === $symbolVariable) {
            $context->codePrinter->output('ZEPHIR_' . $macro . '(NULL, ' . $target . ');');
        } elseif ('return_value' === $symbolVariable->getName()) {
            $context->codePrinter->output('ZEPHIR_RETURN_' . $macro . '(' . $target . ');');
        } else {
            $context->codePrinter->output(
                'ZEPHIR_' . $macro . '(' . $this->getVariableCode($symbolVariable) . ', ' . $target . ');'
            );
        }
    }

    public function checkStrictType($type, $var, CompilationContext $context): void
    {
        $codePrinter = $context->codePrinter;
        $conditions  = [];

        $inputParamVariable = $context->symbolTable->getVariableForWrite($var['name'], $context);
        $inputParamCode     = $this->getVariableCode($inputParamVariable);
        $cond               = 'Z_TYPE_P(' . $inputParamCode . ') != ';
        if ($context->symbolTable->hasVariable($var['name'] . '_param')) {
            $parameterVariable = $context->symbolTable->getVariableForWrite($var['name'] . '_param', $context);
            $parameterCode     = $context->backend->getVariableCode($parameterVariable);
            $cond              = 'Z_TYPE_P(' . $parameterCode . ') != ';
        }

        switch ($type) {
            case 'int':
            case 'uint':
            case 'long':
                $conditions[] = $cond . 'IS_LONG';
                break;
            case 'bool':
                $conditions[] = $cond . 'IS_TRUE';
                $conditions[] = $cond . 'IS_FALSE';
                break;
            case 'double':
                $conditions[] = $cond . 'IS_DOUBLE';
                break;
            case 'string':
            case 'ulong':
                $conditions[] = $cond . 'IS_STRING';
                $conditions[] = $cond . 'IS_NULL';
                break;
            case 'array':
                break;
            case 'object':
            case 'resource':
                $conditions[] = $cond . 'IS_' . strtoupper($type);
                break;
            case 'callable':
                $conditions[] = 'zephir_is_callable(' . $inputParamCode . ') != 1';
                break;
            default:
                throw new CompilerException('Unknown type ' . $type);
        }

        /* Generate verification code */
        if (count($conditions)) {
            $codePrinter->output('if (UNEXPECTED(' . implode(' && ', $conditions) . ')) {');
            $codePrinter->increaseLevel();

            $exceptionMessage = sprintf('SL("Parameter \'%s\' must be of the type %s")', $var['name'], $type);
            $codePrinter->output(
                sprintf(
                    'zephir_throw_exception_string(spl_ce_InvalidArgumentException, %s);',
                    $exceptionMessage
                )
            );

            $codePrinter->output('RETURN_MM_NULL();');
            $codePrinter->decreaseLevel();
            $codePrinter->output('}');
        }

        /* Assign param */
        switch ($type) {
            case 'int':
            case 'long':
                $codePrinter->output($var['name'] . ' = Z_LVAL_P(' . $parameterCode . ');');
                break;
            case 'uint':
                $codePrinter->output($var['name'] . ' = ZEND_ABS(Z_LVAL_P(' . $parameterCode . '));');
                break;
            case 'bool':
                $codePrinter->output(
                    $var['name'] . ' = ' . $this->getBoolCode($parameterVariable, $context, false) . ';'
                );
                break;
            case 'double':
                $codePrinter->output($var['name'] . ' = Z_DVAL_P(' . $parameterCode . ');');
                break;
            case 'string':
            case 'ulong':
                $context->headersManager->add('kernel/operators');
                $context->symbolTable->mustGrownStack(true);
                $codePrinter->output('if (EXPECTED(Z_TYPE_P(' . $parameterCode . ') == IS_STRING)) {');
                $codePrinter->increaseLevel();
                $targetVar = $var['name'];
                $targetVar = '&' . $targetVar;
                $codePrinter->output('zephir_get_strval(' . $targetVar . ', ' . $var['name'] . '_param);');
                $codePrinter->decreaseLevel();
                $codePrinter->output('} else {');
                $codePrinter->increaseLevel();
                $this->initVar($inputParamVariable, $context);
                $codePrinter->decreaseLevel();
                $codePrinter->output('}');
                break;
            case 'array':
                $context->backend->assignZval($inputParamVariable, $parameterVariable, $context);
                break;
            case 'object':
            case 'resource':
            case 'callable':
            case 'mixed':
                break;
            default:
                throw new CompilerException('Unknown type: ' . $type);
        }
    }

    public function concatSelf(Variable $variable, Variable $itemVariable, CompilationContext $context): void
    {
        $variable     = $this->getVariableCode($variable);
        $itemVariable = $this->getVariableCode($itemVariable);
        $context->codePrinter->output('zephir_concat_self(' . $variable . ', ' . $itemVariable . ');');
    }

    public function copyOnWrite(Variable $target, $var, CompilationContext $context): void
    {
        if ('EG(exception)' === $var) {
            $context->codePrinter->output('ZVAL_OBJ(' . $this->getVariableCode($target) . ', EG(exception));');
            $context->codePrinter->output('Z_ADDREF_P(' . $this->getVariableCode($target) . ');');

            return;
        }

        /**
         * The local of a superglobal only borrows it, see assignSuperGlobal().
         */
        if ($target->isSuperGlobal()) {
            $this->setGlobal($target, $this->resolveValue($var, $context), $context);
            $this->fetchGlobal($target, $context);
            $context->emitExceptionCheck();

            return;
        }

        $context->codePrinter->output(
            sprintf(
                'ZEPHIR_CPY_WRT(%s, %s);',
                $this->getVariableCode($target),
                $this->resolveValue($var, $context)
            )
        );
    }

    /**
     * `let <superglobal> = value`, where `value` is a temporary the caller
     * owns and gives up.
     *
     * The local of a superglobal only borrows it (see zephir_get_global()), so
     * it is never released or overwritten: the value is assigned to the global,
     * the temporary drops its reference, so that the global does not have to
     * separate an array it would otherwise share with it, and the local borrows
     * the new value.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2856
     */
    public function assignSuperGlobal(Variable $superGlobal, Variable $value, CompilationContext $context): void
    {
        $code = $this->getVariableCode($value);

        $this->setGlobal($superGlobal, $code, $context);
        $context->codePrinter->output('ZEPHIR_INIT_NVAR(' . $code . ');');
        $this->fetchGlobal($superGlobal, $context);
        $context->emitExceptionCheck();
    }

    public function createClosure(
        Variable $variable,
        $classDefinition,
        CompilationContext $context,
        bool $bindThis = false,
        ?Variable $carrier = null
    ): void {
        $symbol     = $this->getVariableCode($variable);
        $classEntry = $classDefinition->getClassEntry();

        /**
         * Inside a capturing closure with no enclosing object, `this_ptr` is
         * that closure's capture carrier, which a nested closure must not
         * take for its $this.
         */
        $thisArg = $bindThis && 'NULL' !== $context->enclosingObjectCode() ? 'this_ptr' : 'NULL';

        /*
         * Without captures the closure needs no state of its own, so the
         * enclosing object (or nothing) is bound directly, exactly as before.
         */
        if (null === $carrier) {
            $context->codePrinter->output(
                'zephir_create_closure_ex(' . $symbol . ', ' . $thisArg . ', ' . $classEntry . ', SL("__invoke"));'
            );

            return;
        }

        /*
         * With captures the carrier takes the closure's single per-instance
         * slot, and the scope keeps coming from the enclosing object so the
         * body still reaches its protected/private members.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2652
         */
        $context->codePrinter->output(
            'zephir_create_closure_bound(' . $symbol . ', ' . $this->getVariableCode($carrier) . ', '
            . $thisArg . ', ' . $classEntry . ', SL("__invoke"));'
        );
    }

    /**
     * Writes one by-reference closure capture into the carrier object.
     *
     * The reference itself has to land in the property, undereferenced, so the
     * closure and the enclosing scope keep sharing one storage slot.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2652
     */
    public function updateClosureReferenceCapture(
        Variable $carrier,
        string $property,
        Variable $reference,
        CompilationContext $context
    ): void {
        /**
         * zephir_update_property_reference() copies whatever zval it is given,
         * so a variable that never became a reference is stored happily and the
         * capture silently degrades to by-value. Every path that forgets to
         * promote the enclosing variable has to fail here instead.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2668
         */
        if (!$reference->isClosureReference()) {
            throw new CompilerException(
                "Cannot capture '" . $reference->getName()
                . "' by reference: it was never promoted to a PHP reference",
                $reference->getOriginal()
            );
        }

        $context->codePrinter->output(
            sprintf(
                'zephir_update_property_reference_fast(%s, %s, &%s);',
                $this->getVariableCode($carrier),
                $this->internedString($property, $context),
                $reference->getName()
            )
        );
    }

    /**
     * Writes one closure capture into the carrier object, by the capture's
     * name made once for the process. Not routed through updateProperty(),
     * whose inline cache slot would be forced to 0 on a carrier that is not
     * `this` anyway.
     */
    public function updateClosureCapture(
        Variable $carrier,
        string $property,
        $value,
        CompilationContext $context
    ): void {
        $context->codePrinter->output(
            sprintf(
                'zephir_update_property_zval_cached(%s, %s, 0, %s);',
                $this->getVariableCode($carrier),
                $this->internedString($property, $context),
                $this->resolveValue($value, $context)
            )
        );
    }

    public function declareConstant($type, $name, $value, CompilationContext $context): void
    {
        $ce = $context->classDefinition->getClassEntry($context);

        $dType = null;
        switch ($type) {
            case 'bool':
                $value = 'false' == $value ? '0' : 1;
                break;

            case 'long':
            case 'int':
                $dType = 'long';
                break;

            case 'double':
                break;

            case 'string':
            case 'char':
                if ('string' == $type || 'char' == $type) {
                    $value = '"' . Name::addSlashes($value) . '"';
                }
                $dType = 'string';
                break;
        }

        if (!isset($dType)) {
            $dType = $type;
        }

        if ('null' == $dType) {
            $context->codePrinter->output('zephir_declare_class_constant_null(' . $ce . ', SL("' . $name . '"));');
        } else {
            $context->codePrinter->output(
                'zephir_declare_class_constant_' . $dType . '(' . $ce . ', SL("' . $name . '"), ' . $value . ');'
            );
        }
    }

    /**
     * Declares an array class constant by building its value in the class
     * initializer and handing it to zephir_declare_class_constant().
     *
     * @see https://github.com/zephir-lang/zephir/issues/2533
     */
    public function declareArrayConstant(string $name, array $node, CompilationContext $context): void
    {
        $ce      = $context->classDefinition->getClassEntry($context);
        $printer = $context->codePrinter;
        $counter = 0;
        $lines   = [];

        $this->warnLossyFloatKeys($node, $context);
        $rootVar = $this->buildConstantArray($node, $lines, $counter);

        $printer->output('{');
        $printer->increaseLevel();
        foreach ($lines as $line) {
            $printer->output($line);
        }
        $printer->output(
            sprintf('zephir_declare_class_constant_array(%s, SL("%s"), &%s);', $ce, $name, $rootVar)
        );
        $printer->decreaseLevel();
        $printer->output('}');
    }

    /**
     * Emits a class property whose default value is an array literal, built into
     * a persistent immutable array on the class entry (see
     * zephir_declare_property_array), as PHP holds an array default: objects
     * get it with no code run per object, and native trait binding carries it
     * into userland classes that `use` a trait.
     *
     * @param string $visibility ZEND_ACC_* accessor string for the property
     *
     * @see https://github.com/zephir-lang/zephir/issues/2607
     * @see https://github.com/zephir-lang/zephir/issues/2799
     */
    public function declareArrayProperty(string $name, array $node, string $visibility, CompilationContext $context): void
    {
        $ce      = $context->classDefinition->getClassEntry($context);
        $printer = $context->codePrinter;
        $counter = 0;
        $lines   = [];

        $this->warnLossyFloatKeys($node, $context);
        $rootVar = $this->buildConstantArray($node, $lines, $counter);

        $printer->output('{');
        $printer->increaseLevel();
        foreach ($lines as $line) {
            $printer->output($line);
        }
        $printer->output(
            sprintf('zephir_declare_property_array(%s, SL("%s"), &%s, %s);', $ce, $name, $rootVar, $visibility)
        );
        $printer->decreaseLevel();
        $printer->output('}');
    }

    /**
     * Emits a typed class property declaration (issue #2608).
     *
     * Builds the default value into a fresh local zval — array via
     * {@see buildConstantArray()}, scalars via ZVAL_*, and a missing default as
     * ZVAL_UNDEF (uninitialized) — then hands it to the kernel wrapper which
     * makes it persistent and calls the engine's zend_declare_typed_property.
     *
     * @param string      $name       property name
     * @param array|null  $default    default AST node, or null for uninitialized
     * @param string      $visibility ZEND_ACC_* accessor string
     * @param string      $typeMask   MAY_BE_* expression (e.g. "MAY_BE_STRING|MAY_BE_NULL")
     * @param string|null $className  escaped FQCN for a class type, or null
     */
    public function declareTypedProperty(string $name, ?array $default, string $visibility, string $typeMask, ?string $className, CompilationContext $context): void
    {
        $ce      = $context->classDefinition->getClassEntry($context);
        $printer = $context->codePrinter;
        $counter = 0;
        $lines   = [];

        if (null === $default) {
            $rootVar = '_zc0';
            $lines[] = 'zval _zc0;';
            $lines[] = 'ZVAL_UNDEF(&_zc0);';
        } elseif (in_array($default['type'], ['array', 'empty-array'], true)) {
            $this->warnLossyFloatKeys($default, $context);
            $rootVar = $this->buildConstantArray($default, $lines, $counter);
        } else {
            $rootVar = '_zc0';
            $lines[] = 'zval _zc0;';
            $lines[] = $this->typedScalarInit('_zc0', $default);
        }

        $classArg = null === $className
            ? 'NULL, 0'
            : sprintf('SL("%s")', $className);

        $printer->output('{');
        $printer->increaseLevel();
        foreach ($lines as $line) {
            $printer->output($line);
        }
        $printer->output(
            sprintf(
                'zephir_declare_typed_property(%s, SL("%s"), &%s, %s, %s, %s);',
                $ce,
                $name,
                $rootVar,
                $visibility,
                $typeMask,
                $classArg
            )
        );
        $printer->decreaseLevel();
        $printer->output('}');
    }

    /**
     * Declare a union-typed class property that includes at least one class
     * member (issue #2613), e.g. `<A> | <B>` or `string | <Foo>`. The scalar
     * and null members are collapsed into `$typeMask`; the class members are
     * emitted as a C string array so the engine builds the object part of the
     * union (single class, or a zend_type_list for two or more).
     */
    public function declareTypedPropertyUnion(string $name, ?array $default, string $visibility, string $typeMask, array $classNames, CompilationContext $context): void
    {
        $ce      = $context->classDefinition->getClassEntry($context);
        $printer = $context->codePrinter;
        $counter = 0;
        $lines   = [];

        if (null === $default) {
            $rootVar = '_zc0';
            $lines[] = 'zval _zc0;';
            $lines[] = 'ZVAL_UNDEF(&_zc0);';
        } elseif (in_array($default['type'], ['array', 'empty-array'], true)) {
            $this->warnLossyFloatKeys($default, $context);
            $rootVar = $this->buildConstantArray($default, $lines, $counter);
        } else {
            $rootVar = '_zc0';
            $lines[] = 'zval _zc0;';
            $lines[] = $this->typedScalarInit('_zc0', $default);
        }

        $literals = array_map(static fn (string $cn): string => '"' . $cn . '"', $classNames);

        $printer->output('{');
        $printer->increaseLevel();
        foreach ($lines as $line) {
            $printer->output($line);
        }
        $printer->output('const char *_zut[] = { ' . implode(', ', $literals) . ' };');
        $printer->output(
            sprintf(
                'zephir_declare_typed_property_union(%s, SL("%s"), &%s, %s, %s, _zut, %d);',
                $ce,
                $name,
                $rootVar,
                $visibility,
                '' === $typeMask ? '0' : $typeMask,
                count($classNames)
            )
        );
        $printer->decreaseLevel();
        $printer->output('}');
    }

    /**
     * Emits the MINIT-time attachment of one PHP attribute (issue #2466).
     *
     * `$target` is the pre-rendered `zephir_add_*_attribute(<target>` prefix;
     * the attribute name and the argument count are appended here. With no
     * arguments there is no handle worth keeping, so a single call is emitted
     * and no local is declared — the same shape php-src's own generated arginfo
     * uses.
     *
     * Otherwise one zval per argument is materialized in a shared block, an
     * array through buildConstantArray() and a scalar through
     * typedScalarInit(), and handed to the kernel setter, which makes it
     * persistent in the one shape attr_free() can dispose of. Declarations are
     * interleaved with statements, exactly as the array class-constant emitter
     * already does.
     *
     * @param string                                      $target    e.g. 'zephir_add_class_attribute(stub_demo_ce'
     * @param string                                      $name      escaped FQCN, e.g. 'Stub\\Attributes\\Marker'
     * @param list<array{name: string|null, expr: array}> $arguments already reduced to literals
     */
    public function declareAttribute(
        string $target,
        string $name,
        array $arguments,
        CompilationContext $context
    ): void {
        $printer = $context->codePrinter;
        $call    = sprintf('%s, SL("%s"), %d);', $target, $name, count($arguments));

        if ([] === $arguments) {
            $printer->output($call);

            return;
        }

        $printer->output('{');
        $printer->increaseLevel();
        $printer->output('zend_attribute *_za = ' . $call);

        $counter = 0;
        foreach ($arguments as $offset => $argument) {
            $node  = $argument['expr'];
            $lines = [];

            if (in_array($node['type'], ['array', 'empty-array'], true)) {
                $var = $this->buildConstantArray($node, $lines, $counter);
            } else {
                $var     = '_zc' . $counter++;
                $lines[] = sprintf('zval %s;', $var);
                $lines[] = $this->typedScalarInit($var, $node);
            }

            $lines[] = sprintf(
                'zephir_attribute_set_arg(_za, %d, %s, &%s);',
                $offset,
                null === $argument['name'] ? 'NULL, 0' : sprintf('SL("%s")', Name::addSlashes($argument['name'])),
                $var
            );

            foreach ($lines as $line) {
                $printer->output($line);
            }
        }

        $printer->decreaseLevel();
        $printer->output('}');
    }

    /**
     * Renders the ZVAL_* initializer for a scalar typed-property default.
     */
    private function typedScalarInit(string $var, array $default): string
    {
        return match ($default['type']) {
            'int', 'long', 'uint', 'ulong' => sprintf('ZVAL_LONG(&%s, %s);', $var, $default['value']),
            'double', 'float'              => sprintf('ZVAL_DOUBLE(&%s, %s);', $var, $default['value']),
            'bool'                         => sprintf('ZVAL_BOOL(&%s, %s);', $var, 'true' === $default['value'] ? '1' : '0'),
            'null'                         => sprintf('ZVAL_NULL(&%s);', $var),
            'char', 'string', 'istring'    => $this->zvalStringInit($var, (string) $default['value']),
            default => throw new CompilerException('Unsupported typed property default: ' . $default['type']),
        };
    }

    /**
     * Renders a `ZVAL_STRINGL` initializer whose length is measured by the C
     * compiler via `sizeof(literal) - 1` (exactly what the `SL()` macro expands
     * to). `strlen()` on the PHP-side value over-counts escape sequences — a
     * source `"\\"` is two PHP chars but one emitted byte — which corrupted the
     * runtime string. `sizeof()` counts the bytes the compiler actually emits,
     * correct for every escape (and any embedded NUL). `SL()` cannot be nested
     * inside the `ZVAL_STRINGL` macro (the preprocessor counts the macro's args
     * before expanding `SL`, so its hidden comma yields "one arg given"), so the
     * length is spelled out. See #2617.
     */
    private function zvalStringInit(string $var, string $value): string
    {
        $literal = Name::addSlashes($value);

        return sprintf('ZVAL_STRINGL(&%s, "%s", sizeof("%s") - 1);', $var, $literal, $literal);
    }

    /**
     * Recursively emits C that builds an array literal AST node into a fresh
     * local zval, returning the name of that zval. Used for array class
     * constants which must be materialized in the class initializer.
     *
     * @param array    $node    array/empty-array AST node
     * @param string[] $lines   accumulator for the emitted C lines
     * @param int      $counter unique-variable counter (by reference)
     */
    private function buildConstantArray(array $node, array &$lines, int &$counter): string
    {
        $var     = '_zc' . $counter++;
        $items   = $node['left'] ?? [];
        $lines[] = sprintf('zval %s;', $var);
        $lines[] = sprintf('array_init_size(&%s, %d);', $var, count($items) + 1);

        foreach ($items as $item) {
            $value = $item['value'];
            $key   = $item['key'] ?? null;

            if (in_array($value['type'], ['array', 'empty-array'], true)) {
                $child   = $this->buildConstantArray($value, $lines, $counter);
                $lines[] = $this->arrayAddLine($var, $key, 'zval', '&' . $child);
                continue;
            }

            [$func, $arg] = $this->scalarConstantValue($value);
            $lines[]      = $this->arrayAddLine($var, $key, $func, $arg);
        }

        return $var;
    }

    /**
     * Maps a scalar literal AST node to the add_*_index helper suffix and the
     * already-rendered C argument(s).
     *
     * @return array{0: string, 1: string} [helper-suffix, argument-string]
     */
    private function scalarConstantValue(array $value): array
    {
        return match ($value['type']) {
            'int', 'long', 'uint', 'ulong'   => ['long', (string) ($value['value'])],
            'double', 'float'                => ['double', (string) ($value['value'])],
            'bool'                           => ['bool', 'true' === $value['value'] ? '1' : '0'],
            'null'                           => ['null', ''],
            'char', 'string', 'istring'      => [
                // SL() delegates the byte count to the C compiler; see #2617.
                'stringl',
                sprintf('SL("%s")', Name::addSlashes((string) $value['value'])),
            ],
            default                          => throw new CompilerException(
                'Unsupported array constant element type: ' . $value['type']
            ),
        };
    }

    /**
     * Builds a single add_(next_index|index|assoc)_<func> C call line for an
     * array constant element, honoring an optional integer/string key.
     */
    private function arrayAddLine(string $var, ?array $key, string $func, string $arg): string
    {
        $tail = '' === $arg ? '' : ', ' . $arg;

        if ($key === null) {
            return sprintf('add_next_index_%s(&%s%s);', $func, $var, $tail);
        }

        /**
         * A constant whose value depends on the PHP that compiles the C keeps
         * its macro as a key too, where folding the node gave 0. See #2825.
         */
        if (isset($key['native'])) {
            return sprintf('add_index_%s(&%s, (zend_long) (%s)%s);', $func, $var, $key['value'], $tail);
        }

        $keyValue = $this->constantArrayKey($key);
        if (is_int($keyValue)) {
            return sprintf('add_index_%s(&%s, %d%s);', $func, $var, $keyValue, $tail);
        }

        return sprintf(
            // SL() delegates the key byte count to the C compiler; see #2617.
            'add_assoc_%s_ex(&%s, SL("%s")%s);',
            $func,
            $var,
            Name::addSlashes($keyValue),
            $tail
        );
    }

    /**
     * PHP deprecates a float array key that is not an integer when it
     * evaluates the declaration holding it. A declaration is folded at compile
     * time here, so the deprecation is reported at compile time instead.
     */
    public function warnLossyFloatKey(array $key, CompilationContext $context): void
    {
        if (!in_array($key['type'], ['double', 'float'], true)) {
            return;
        }

        $value = (float) $key['value'];
        if (is_finite($value) && $value == (float) (int) $value) {
            return;
        }

        $context->logger->warning(
            'Implicit conversion from float ' . $key['value'] . ' to int loses precision',
            ['lossy-float-key', $key]
        );
    }

    /**
     * Reports every lossy float key of an array literal declaration, nested
     * arrays included.
     */
    private function warnLossyFloatKeys(array $node, CompilationContext $context): void
    {
        foreach ($node['left'] ?? [] as $item) {
            if (isset($item['key'])) {
                $this->warnLossyFloatKey($item['key'], $context);
            }

            if (in_array($item['value']['type'] ?? null, ['array', 'empty-array'], true)) {
                $this->warnLossyFloatKeys($item['value'], $context);
            }
        }
    }

    /**
     * The key PHP gives a literal array key: an integer for a number, a bool
     * or a canonical numeric string, the empty string for null, otherwise the
     * string itself. The conversion is PHP's own, done by the PHP running the
     * compiler; a fractional float loses its fraction as PHP's does, without
     * the deprecation PHP raises when it evaluates the declaration.
     */
    public function constantArrayKey(array $key): int|string
    {
        return match ($key['type']) {
            'int', 'long', 'uint', 'ulong' => (int) $key['value'],
            'double', 'float'              => (int) array_key_first(@[(float) $key['value'] => 0]),
            'bool'                         => 'true' === $key['value'] ? 1 : 0,
            'null'                         => '',
            'char', 'string', 'istring'    => array_key_first([(string) $key['value'] => 0]),
            default                        => throw new CompilerException(
                'Unsupported array constant key type: ' . $key['type'],
                $key
            ),
        };
    }

    public function declareVariables($method, $typeToVariables)
    {
        $varInitCode    = [];
        $additionalCode = $method ? $this->onPreInitVar($method) : '';

        foreach ($typeToVariables as $type => $variables) {
            [$pointer, $code] = $this->getTypeDefinition($type);
            $code           .= ' ';
            $groupVariables = [];

            /**
             * @var Variable[] $variables
             */
            foreach ($variables as $variable) {
                $nextCode = $this->generateInitCode($groupVariables, $type, $pointer, $variable);
                if ($nextCode && $additionalCode) {
                    $additionalCode .= PHP_EOL . $nextCode;
                } else {
                    $additionalCode .= $nextCode;
                }
            }

            $varInitCode[] = $code . implode(', ', $groupVariables) . ';';
        }

        /* Keep order consistent with previous zephir versions (BC-only) */
        $varInitCode = array_reverse($varInitCode);
        if ($additionalCode) {
            $varInitCode[] = $additionalCode;
        }

        return $varInitCode;
    }

    public function destroyIterator(Variable $iteratorVariable, CompilationContext $context): void
    {
        $context->codePrinter->output('zend_iterator_dtor(' . $iteratorVariable->getName() . ');');
    }

    public function fetchClass(
        Variable $zendClassEntry,
        $className,
        $guarded,
        CompilationContext $context,
        string $fetchType = 'ZEND_FETCH_CLASS_AUTO'
    ): void {
        $context->headersManager->add('kernel/object');
        if ($guarded) {
            $context->codePrinter->output('if (!' . $zendClassEntry->getName() . ') {');
        }
        $context->codePrinter->output(
            $zendClassEntry->getName() . ' = zephir_fetch_class_str_ex(' . $className . ', ' . $fetchType . ');'
        );
        if ($guarded) {
            $context->codePrinter->output('}');
        }
    }

    public function fetchClassEntry(string $str): string
    {
        return 'zephir_get_internal_ce(SL("' . $str . '"))';
    }

    /**
     * Makes the local of a superglobal fit for an in-place write.
     *
     * The local only borrows the global (see zephir_get_global()), so the
     * separation an array write starts with must not run on it while another
     * holder, such as `let copy = _GET`, shares the table: it would drop a
     * reference the local never held and write a copy the global never sees.
     * Fetching the global again separates the global's own slot instead and
     * borrows the result, which the slot alone holds, so the write that
     * follows lands in the global. Any other variable owns its value and is
     * left as it is.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2795
     */
    public function fetchGlobalForWrite(Variable $variable, CompilationContext $compilationContext): void
    {
        if ($variable->isSuperGlobal()) {
            $this->fetchGlobal($variable, $compilationContext);
        }
    }

    public function fetchGlobal(Variable $globalVar, CompilationContext $compilationContext, $useCodePrinter = true)
    {
        $name   = $globalVar->getName();
        $output = 'zephir_get_global_fast(&' . $name . ', ' . $this->internedString($name, $compilationContext) . ');';

        if ($useCodePrinter) {
            $compilationContext->headersManager->add('kernel/main');
            $compilationContext->codePrinter->output($output);
        }

        return $output;
    }

    /**
     * Assigns the C value `code` to a superglobal, see zephir_set_global().
     * It can throw: a typed reference to the global refuses the value, or the
     * destructor of the old value throws. The caller checks for the exception
     * once the local borrows the global again.
     */
    private function setGlobal(Variable $globalVar, string $code, CompilationContext $compilationContext): void
    {
        $compilationContext->headersManager->add('kernel/main');
        $compilationContext->headersManager->add('kernel/memory');
        $compilationContext->codePrinter->output(
            sprintf(
                'zephir_set_global_fast(%s, %s);',
                $this->internedString($globalVar->getName(), $compilationContext),
                $code
            )
        );
    }

    /**
     * Reads a property. A noisy read is PHP's `$o->x`: `__get()` without
     * asking `__isset()` first, a warning for an undefined property and an
     * Error for an inaccessible or uninitialized one. A read that is not
     * noisy is the silent fetch of the object in `isset o->x[k]`. Either may
     * throw, and the method stops there as PHP does.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2831
     */
    public function fetchProperty(
        Variable $symbolVariable,
        Variable $variableVariable,
        $property,
        $readOnly,
        CompilationContext $context,
        bool $noisy = true
    ): void {
        $flags = array_filter([$noisy ? 'PH_NOISY_CC' : '', $readOnly ? 'PH_READONLY' : '']);
        $flags = [] === $flags ? '0' : implode(' | ', $flags);

        $variableCode = $this->getVariableCode($variableVariable);
        $symbol       = $this->getVariableCode($symbolVariable);

        if ($property instanceof Variable) {
            $context->codePrinter->output(
                sprintf(
                    'zephir_read_property_zval(%s, %s, %s, %s);',
                    $symbol,
                    $variableCode,
                    $this->getVariableCode($property),
                    $flags
                )
            );
        } elseif ($context->currentMethod && $context->currentMethod->isInitializer()) {
            /* Are we going to init default object property value? */
            $context->codePrinter->output(
                sprintf(
                    'zephir_read_property_ex_fast(%s, %s, %s, %s);',
                    $symbol,
                    $variableCode,
                    $this->internedString((string) $property, $context),
                    $flags
                )
            );
        } else {
            /*
             * Cached read: pass the name made once for the process (no
             * per-call alloc) and the site's inline cache slot.
             */
            $nameSlot  = $this->internedPropertyName((string) $property, $context);
            $cacheSlot = $this->propertyCacheSlot($variableVariable, (string) $property, $context);
            $context->codePrinter->output(
                sprintf(
                    'zephir_read_property_cached(%s, %s, %s, %d, %s);',
                    $symbol,
                    $variableCode,
                    $nameSlot,
                    $cacheSlot,
                    $flags
                )
            );
        }

        $context->emitExceptionCheck();
    }

    /**
     * Fetches a property in write context, as the storage slot itself.
     *
     * PHP's `ZEND_FETCH_OBJ_W` produces an IS_INDIRECT to the property, and
     * everything a by-reference argument needs follows from that: the container
     * can be separated where its owner will see it, a missing element can be
     * created, and a callee that assigns to its argument replaces what the
     * property holds. A copy of the property gives none of those, and the last
     * one frees the property's array under it.
     *
     * `$slot` is a double pointer, so it is emitted without an ampersand and is
     * never registered with the memory frame: it points into a live object.
     * `$fallback` is, because the object may have no slot to give and the value
     * that comes back instead is owned.
     *
     * `$property` is a Variable when the name is only known at runtime,
     * `this->{name}`, which PHP fetches through the same handler.
     *
     * `$readWrite` fetches it for a compound assignment, `ZEND_FETCH_OBJ_RW`,
     * which has no runtime-named form here.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2691
     * @see https://github.com/zephir-lang/zephir/issues/2747
     */
    public function fetchPropertyWrite(
        Variable $slot,
        Variable $variableVariable,
        string|Variable $property,
        Variable $fallback,
        CompilationContext $context,
        bool $readWrite = false
    ): void {
        if ($property instanceof Variable) {
            $context->codePrinter->output(
                sprintf(
                    '%s = zephir_fetch_property_write_zval(%s, %s, %s);',
                    $this->getVariableCode($slot),
                    $this->getVariableCode($variableVariable),
                    $this->getVariableCode($property),
                    $this->getVariableCode($fallback)
                )
            );

            return;
        }

        $context->codePrinter->output(
            sprintf(
                '%s = %s(%s, %s, %d, %s);',
                $this->getVariableCode($slot),
                $readWrite ? 'zephir_fetch_property_rw_cached' : 'zephir_fetch_property_write_cached',
                $this->getVariableCode($variableVariable),
                $this->internedPropertyName($property, $context),
                $this->propertyCacheSlot($variableVariable, $property, $context),
                $this->getVariableCode($fallback)
            )
        );
    }

    /**
     * The same for a static property, `ZEND_FETCH_STATIC_PROP_W`.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2691
     */
    public function fetchStaticPropertyWrite(
        Variable $slot,
        string $classEntry,
        string $property,
        Variable $fallback,
        CompilationContext $context,
        bool $readWrite = false
    ): void {
        $context->codePrinter->output(
            sprintf(
                '%s = %s(%s, %s, SL("%s"), %s, %s);',
                $this->getVariableCode($slot),
                $readWrite ? 'zephir_fetch_static_property_rw_cached' : 'zephir_fetch_static_property_write_cached',
                $classEntry,
                $this->staticPropertyScope($context),
                $property,
                $this->staticPropertyCacheSite($context),
                $this->getVariableCode($fallback)
            )
        );
        $context->emitExceptionCheck();
    }

    /**
     * `isset X::y`, for a property the code can see.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2805
     */
    public function staticPropertyIsset(string $classEntry, string $property, CompilationContext $context): CompiledExpression
    {
        $context->headersManager->add('kernel/object');

        return new CompiledExpression(
            'bool',
            $context->emitCheckedBool(
                sprintf(
                    'zephir_isset_static_property_cached(%s, %s, SL("%s"), %s)',
                    $classEntry,
                    $this->staticPropertyScope($context),
                    $property,
                    $this->staticPropertyCacheSite($context)
                )
            ),
            null
        );
    }

    /**
     * The cache record of one more static property access in the function
     * being compiled, which Method::compile() declares.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2805
     */
    private function staticPropertyCacheSite(CompilationContext $context): string
    {
        return '&_zephir_sprop_cache[' . $context->staticPropertyCacheCounter++ . ']';
    }

    /**
     * The class a static property access checks visibility against: the class
     * the code is written in, as PHP checks it, or none in a function.
     */
    private function staticPropertyScope(CompilationContext $context): string
    {
        return $context->lexicalClassDefinition()?->getClassEntry($context) ?? 'NULL';
    }

    /**
     * The property name of a compile-time-known object-property access, made
     * once for the process like every other literal name (see
     * internedString()). The `isset` and `empty` `_fast` helpers share it.
     */
    private function internedPropertyName(string $key, CompilationContext $context): string
    {
        return $this->internedString($key, $context);
    }

    /**
     * The C expression of a literal array key, property name or superglobal
     * name, made once for the process the first time the C function using it
     * runs, instead of copied and hashed on each use.
     *
     * `$code` is the text as written, a C string body with PHP's escapes:
     * Name::addSlashes() spells them for C, and the C compiler measures the
     * result, so a key holds the bytes PHP's literal holds. Each distinct
     * text of a method has one slot of its `_zephir_interned` array, which
     * Method::compile() declares at function scope.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2794
     */
    public function internedString(string $code, CompilationContext $context): string
    {
        $literal = Name::addSlashes($code);

        if (!isset($context->internedStrings[$literal])) {
            $context->internedStrings[$literal] = count($context->internedStrings);
        }

        return 'ZEPHIR_INTERNED(_zephir_interned[' . $context->internedStrings[$literal] . '], "' . $literal . '")';
    }

    /**
     * Returns the project-global inline-cache slot index for an object
     * property access, or 0 (uncached) when it should not be cached.
     *
     * Only `this->prop` is cached: it is near-monomorphic (this_ptr is the
     * compiling class or a subclass, whose ce the engine re-validates), so a
     * slot keyed by (compiling-class, property) stays warm and correct.
     * Accesses on other objects stay uncached to avoid mis-keyed sharing.
     * See https://github.com/zephir-lang/zephir/issues/1902.
     *
     * A trait's own methods are not cached: PHP copies them into every PHP
     * class using the trait, each copy running in its class's scope, and a
     * record filled in one scope would hand another scope the private
     * property of the first. A Zephir class compiles its own copy.
     * See https://github.com/zephir-lang/zephir/issues/2796.
     */
    private function propertyCacheSlot(Variable $objectVariable, string $key, CompilationContext $context): int
    {
        if ('this' !== $objectVariable->getRealName()) {
            return 0;
        }

        if ($context->classDefinition === null || $context->classDefinition->isTrait()) {
            return 0;
        }

        $className = $context->classDefinition->getCompleteName();
        if (empty($className)) {
            return 0;
        }

        return PropertyCacheSlots::getSlot($className, $key);
    }

    /**
     * @throws Exception
     */
    public function fetchStaticProperty(
        Variable $symbolVariable,
        string $classEntry,
        $property,
        $readOnly,
        CompilationContext $context,
        bool $noisy = true
    ): void {
        $flags = array_filter([$noisy ? 'PH_NOISY_CC' : '', $readOnly ? 'PH_READONLY' : '']);

        $context->codePrinter->output(
            sprintf(
                'zephir_read_static_property_cached(%s, %s, %s, SL("%s"), %s, %s);',
                /**
                 * Resolved rather than spelled out: hand-building `&` + name
                 * wrote over the `zend_reference` of a `use (&x)` capture
                 * instead of into the slot it shares.
                 *
                 * @see https://github.com/zephir-lang/zephir/issues/2668
                 */
                $this->getVariableCode($symbolVariable),
                $classEntry,
                $this->staticPropertyScope($context),
                $property,
                $this->staticPropertyCacheSite($context),
                [] === $flags ? '0' : implode(' | ', $flags)
            )
        );
        $context->emitExceptionCheck();
    }

    public function forStatement(
        Variable $exprVariable,
        $keyVariable,
        $variable,
        $duplicateKey,
        $duplicateHash,
        $statement,
        $statementBlock,
        CompilationContext $compilationContext
    ): void {
        /**
         * Create a temporary zval to fetch the items from the hash.
         */
        $compilationContext->headersManager->add('kernel/fcall');
        $compilationContext->symbolTable->mustGrownStack(true);
        if (!$compilationContext->symbolTable->hasVariable('ZEPHIR_LAST_CALL_STATUS')) {
            $callStatus = new Variable(
                'int',
                'ZEPHIR_LAST_CALL_STATUS',
                $compilationContext->branchManager->getCurrentBranch()
            );
            $callStatus->setIsInitialized(true, $compilationContext);
            $callStatus->increaseUses();
            $callStatus->setReadOnly(true);
            $compilationContext->symbolTable->addRawVariable($callStatus);
        }
        $codePrinter = $compilationContext->codePrinter;

        /**
         * Use type inference to skip branches that cannot be reached at runtime.
         * - 'array' / 'object' in dynamicTypes => that branch is reachable
         * - 'unknown' / 'undefined' => we don't know, keep both branches
         * Scalar-only types (null, bool, string, long, double) get both branches as a
         * fallback: zephir_is_iterable() emits a runtime warning but execution then
         * falls through to the object branch (current behavior).
         */
        $dynamicTypes = $exprVariable->getDynamicTypes();
        $mayBeArray   = isset($dynamicTypes['unknown'])
            || isset($dynamicTypes['undefined'])
            || isset($dynamicTypes['array']);
        $mayBeObject  = isset($dynamicTypes['unknown'])
            || isset($dynamicTypes['undefined'])
            || isset($dynamicTypes['object']);

        if (!$mayBeArray && !$mayBeObject) {
            $mayBeArray  = true;
            $mayBeObject = true;
        }

        $emitTypeWrapper = $mayBeArray && $mayBeObject;

        /**
         * ZEND_HASH_FOREACH macros keep their cursor in block-scoped locals,
         * which a generator resume `goto` would jump past (undefined
         * behavior). When the loop body of a generator step contains a
         * yield, iterate position-based over a snapshot instead: the
         * snapshot zval and the HashPosition are plain function-scope
         * locals the suspension machinery can save/restore, and the
         * snapshot matches PHP's by-value foreach semantics. Issue #1849.
         */
        $suspendable = $mayBeArray
            && $compilationContext->currentMethod?->isGeneratorStep()
            && isset($statement['statements'])
            && (new YieldDetector())->detect($statement['statements']);

        /**
         * PHP's foreach holds what it iterates (FE_RESET_R), so the loop walks
         * the array or object it started with whatever the body does to the
         * variable or property it came from: a write separates that source
         * instead of growing the table under the cursor, and replacing it
         * frees nothing the loop still reads. The hold is dropped right after
         * the loop, so a later write does not copy. A value the loop computed
         * itself, such as a call's result, has no other holder.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2795
         */
        $hold = null;
        if (!$suspendable && self::iteratesSharedSource($statement['expr'])) {
            $hold = $compilationContext->symbolTable->getTempVariableForWrite('variable', $compilationContext);
            $codePrinter->output(
                'ZVAL_COPY(' . $this->getVariableCode($hold) . ', ' . $this->getVariableCode($exprVariable) . ');'
            );
            $exprVariable = $hold;
        }

        $codePrinter->output(
            'zephir_is_iterable(' . $this->getVariableCode(
                $exprVariable
            ) . ', ' . $duplicateHash . ', "' . Compiler::getShortUserPath(
                $statement['file']
            ) . '", ' . $statement['line'] . ');'
        );

        if ($suspendable) {
            $this->forStatementSuspendableArray(
                $exprVariable,
                $keyVariable,
                $variable,
                $emitTypeWrapper,
                $statement,
                $statementBlock,
                $compilationContext
            );
        } elseif ($mayBeArray) {
            $tempVariable = $compilationContext->symbolTable->addTemp('variable', $compilationContext);
            $tempVariable->setIsDoublePointer(true);

            if ($emitTypeWrapper) {
                $codePrinter->output('if (Z_TYPE_P(' . $this->getVariableCode($exprVariable) . ') == IS_ARRAY) {');
                $codePrinter->increaseLevel();
            }

            $reverse = $statement['reverse'] ? 'REVERSE_' : '';

            if (isset($keyVariable)) {
                $arrayNumKey = $compilationContext->symbolTable->addTemp('zend_ulong', $compilationContext);
                $arrayStrKey = $compilationContext->symbolTable->addTemp('zend_string', $compilationContext);
            }

            if (isset($keyVariable) && isset($variable)) {
                $macro = 'ZEND_HASH_' . $reverse . 'FOREACH_KEY_VAL';
                $codePrinter->output(
                    $macro . '(Z_ARRVAL_P(' . $this->getVariableCode($exprVariable) . '), ' . $arrayNumKey->getName(
                    ) . ', ' . $arrayStrKey->getName() . ', ' . $tempVariable->getName() . ')'
                );
            } elseif (isset($keyVariable)) {
                $macro = 'ZEND_HASH_' . $reverse . 'FOREACH_KEY';
                $codePrinter->output(
                    $macro . '(Z_ARRVAL_P(' . $this->getVariableCode($exprVariable) . '), ' . $arrayNumKey->getName(
                    ) . ', ' . $arrayStrKey->getName() . ')'
                );
            } else {
                $macro = 'ZEND_HASH_' . $reverse . 'FOREACH_VAL';
                $codePrinter->output(
                    $macro . '(Z_ARRVAL_P(' . $this->getVariableCode($exprVariable) . '), ' . $tempVariable->getName() . ')'
                );
            }

            $codePrinter->output('{');

            if (isset($keyVariable)) {
                $codePrinter->increaseLevel();
                if ($duplicateKey) {
                    $compilationContext->symbolTable->mustGrownStack(true);
                    $keyVariable->initVariant($compilationContext);
                }
                $codePrinter->output('if (' . $arrayStrKey->getName() . ' != NULL) { ');
                $codePrinter->increaseLevel();
                if ($duplicateKey) {
                    $codePrinter->output(
                        'ZVAL_STR_COPY(' . $this->getVariableCode($keyVariable) . ', ' . $arrayStrKey->getName() . ');'
                    );
                } else {
                    $codePrinter->output(
                        'ZVAL_STR(' . $this->getVariableCode($keyVariable) . ', ' . $arrayStrKey->getName() . ');'
                    );
                }
                $codePrinter->decreaseLevel();
                $codePrinter->output('} else {');
                $codePrinter->increaseLevel();
                $codePrinter->output(
                    'ZVAL_LONG(' . $this->getVariableCode($keyVariable) . ', ' . $arrayNumKey->getName() . ');'
                );
                $codePrinter->decreaseLevel();
                $codePrinter->output('}');
                $codePrinter->decreaseLevel();
            }

            if (isset($variable)) {
                $compilationContext->symbolTable->mustGrownStack(true);
                $codePrinter->increaseLevel();
                $variable->initVariant($compilationContext);
                $codePrinter->output(
                    'ZVAL_COPY(' . $this->getVariableCode($variable) . ', ' . $this->getVariableCode($tempVariable) . ');'
                );
                $codePrinter->decreaseLevel();
            }

            /**
             * Compile statements in the 'for' block
             */
            if (isset($statement['statements'])) {
                $statementBlock->isLoop(true);
                if (isset($statement['key'])) {
                    $statementBlock->getMutateGatherer()->increaseMutations($statement['key']);
                }
                $statementBlock->getMutateGatherer()->increaseMutations($statement['value']);
                $statementBlock->compile($compilationContext);
            }

            $codePrinter->output('} ZEND_HASH_FOREACH_END();');

            if ($emitTypeWrapper) {
                $codePrinter->decreaseLevel();
            }
        }

        if ($mayBeObject) {
            $tempValidVariable = $compilationContext->symbolTable->addTemp('variable', $compilationContext);
            /*
             * A first-iteration flag is used to move next() to the TOP of the while(1)
             * body so that a C `continue` in user code correctly advances the iterator.
             *
             * Without this, `continue` jumps to the while(1) condition, skipping the
             * next() call that was at the bottom of the loop body, producing an infinite
             * loop on the first element that triggered continue.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2546
             */
            $firstIterFlag = $compilationContext->symbolTable->addTemp('bool', $compilationContext);
            $methodCache   = $compilationContext->cacheManager->getMethodCache();

            if ($emitTypeWrapper) {
                $codePrinter->output('} else {');
                $codePrinter->increaseLevel();
            }

            $codePrinter->output(
                'ZEPHIR_CALL_METHOD_CACHED(NULL, ' . $this->getVariableCode($exprVariable) . ', "rewind", '
                . $methodCache->get($compilationContext) . ');'
            );
            $codePrinter->output('zephir_check_call_status();');
            $codePrinter->output($firstIterFlag->getName() . ' = 1;');

            $codePrinter->output('while (1) {');
            $codePrinter->increaseLevel();

            // next() lives here so that `continue` in the user body reaches it.
            $codePrinter->output('if (' . $firstIterFlag->getName() . ') {');
            $codePrinter->increaseLevel();
            $codePrinter->output($firstIterFlag->getName() . ' = 0;');
            $codePrinter->decreaseLevel();
            $codePrinter->output('} else {');
            $codePrinter->increaseLevel();
            $codePrinter->output(
                'ZEPHIR_CALL_METHOD_CACHED(NULL, ' . $this->getVariableCode($exprVariable) . ', "next", '
                . $methodCache->get($compilationContext) . ');'
            );
            $codePrinter->output('zephir_check_call_status();');
            $codePrinter->decreaseLevel();
            $codePrinter->output('}');

            $codePrinter->output(
                'ZEPHIR_CALL_METHOD_CACHED(&' . $tempValidVariable->getName() . ', ' . $this->getVariableCode(
                    $exprVariable
                ) . ', "valid", ' . $methodCache->get($compilationContext) . ');'
            );
            $codePrinter->output('zephir_check_call_status();');
            $codePrinter->output('if (!zend_is_true(&' . $tempValidVariable->getName() . ')) {');
            $codePrinter->increaseLevel();
            $codePrinter->output('break;');
            $codePrinter->decreaseLevel();
            $codePrinter->output('}');

            if (isset($keyVariable)) {
                $codePrinter->output(
                    'ZEPHIR_CALL_METHOD_CACHED(' . $this->getVariableCode($keyVariable) . ', ' . $this->getVariableCode(
                        $exprVariable
                    ) . ', "key", ' . $methodCache->get($compilationContext) . ');'
                );
                $codePrinter->output('zephir_check_call_status();');
            }

            if (isset($variable)) {
                $codePrinter->output(
                    'ZEPHIR_CALL_METHOD_CACHED(' . $this->getVariableCode($variable) . ', ' . $this->getVariableCode(
                        $exprVariable
                    ) . ', "current", ' . $methodCache->get($compilationContext) . ');'
                );
                $codePrinter->output('zephir_check_call_status();');
            }

            if (isset($statement['statements'])) {
                $statementBlock->isLoop(true);
                if (isset($statement['key'])) {
                    $statementBlock->getMutateGatherer()->increaseMutations($statement['key']);
                }
                $statementBlock->getMutateGatherer()->increaseMutations($statement['value']);
                $statementBlock->compile($compilationContext);
            }

            $codePrinter->decreaseLevel();
            $codePrinter->output('}');

            if ($emitTypeWrapper) {
                $codePrinter->decreaseLevel();
                $codePrinter->output('}');
            }
        }

        if (null !== $hold) {
            $codePrinter->output('ZEPHIR_INIT_NVAR(' . $this->getVariableCode($hold) . ');');
        }

        /**
         * The key and the value keep the last element after the loop, and
         * what they held before when it does not run, as with PHP's foreach.
         * Both own what they hold and the memory frame releases them.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2856
         */
    }

    /**
     * Whether a for-in source is a value something else can reach while the
     * loop runs: a variable, or a property, a static property or an element
     * read from a container.
     */
    private static function iteratesSharedSource(array $expression): bool
    {
        while ('list' === $expression['type']) {
            $expression = $expression['left'];
        }

        return in_array(
            $expression['type'],
            [
                'variable',
                'array-access',
                'property-access',
                'property-dynamic-access',
                'property-string-access',
                'static-property-access',
            ],
            true
        );
    }

    /**
     * Suspension-safe `for k, v in <array>` used inside generator step
     * bodies whose loop contains a yield (issue #1849): a HashPosition
     * cursor over a snapshot zval. Both live at function scope and are
     * saved/restored by the generator slot machinery; the current entry is
     * copied into the user variables and the cursor advanced *before* the
     * body runs, so `continue`, `break` and suspension all behave.
     */
    private function forStatementSuspendableArray(
        Variable $exprVariable,
        ?Variable $keyVariable,
        ?Variable $variable,
        bool $emitTypeWrapper,
        $statement,
        $statementBlock,
        CompilationContext $compilationContext
    ): void {
        $codePrinter = $compilationContext->codePrinter;
        $symbolTable = $compilationContext->symbolTable;

        $symbolTable->mustGrownStack(true);

        if ($emitTypeWrapper) {
            $codePrinter->output('if (Z_TYPE_P(' . $this->getVariableCode($exprVariable) . ') == IS_ARRAY) {');
            $codePrinter->increaseLevel();
        }

        /* getTempVariableForWrite() already emits the (N)VAR init. */
        $snapVariable = $symbolTable->getTempVariableForWrite('variable', $compilationContext);
        $snapCode = $this->getVariableCode($snapVariable);
        $codePrinter->output('ZVAL_COPY(' . $snapCode . ', ' . $this->getVariableCode($exprVariable) . ');');

        $positionVariable = $symbolTable->addTemp('HashPosition', $compilationContext);
        $position         = '&' . $positionVariable->getName();

        $currentVariable = $symbolTable->addTemp('variable', $compilationContext);
        $currentVariable->setIsDoublePointer(true);
        $current = $currentVariable->getName();

        $hash    = 'Z_ARRVAL_P(' . $snapCode . ')';
        $reverse = !empty($statement['reverse']);

        $codePrinter->output(
            'zend_hash_internal_pointer_' . ($reverse ? 'end' : 'reset') . '_ex(' . $hash . ', ' . $position . ');'
        );
        $codePrinter->output('while (1) {');
        $codePrinter->increaseLevel();
        $codePrinter->output($current . ' = zend_hash_get_current_data_ex(' . $hash . ', ' . $position . ');');
        $codePrinter->output('if (' . $current . ' == NULL) {');
        $codePrinter->output("\t" . 'break;');
        $codePrinter->output('}');

        if ($keyVariable instanceof Variable) {
            $keyVariable->initVariant($compilationContext);
            $codePrinter->output(
                'zend_hash_get_current_key_zval_ex(' . $hash . ', '
                . $this->getVariableCode($keyVariable) . ', ' . $position . ');'
            );
        }

        if ($variable instanceof Variable) {
            $variable->initVariant($compilationContext);
            $codePrinter->output(
                'ZVAL_COPY(' . $this->getVariableCode($variable) . ', ' . $current . ');'
            );
        }

        $codePrinter->output(
            'zend_hash_move_' . ($reverse ? 'backwards' : 'forward') . '_ex(' . $hash . ', ' . $position . ');'
        );

        if (isset($statement['statements'])) {
            $statementBlock->isLoop(true);
            if (isset($statement['key'])) {
                $statementBlock->getMutateGatherer()->increaseMutations($statement['key']);
            }
            $statementBlock->getMutateGatherer()->increaseMutations($statement['value']);
            $statementBlock->compile($compilationContext);
        }

        $codePrinter->decreaseLevel();
        $codePrinter->output('}');

        if ($emitTypeWrapper) {
            /* Leave the `if (Z_TYPE... == IS_ARRAY) {` open: the object
             * branch that follows emits its own `} else {` and final `}`. */
            $codePrinter->decreaseLevel();
        }
    }

    public function generateInitCode(&$groupVariables, $type, $pointer, Variable $variable): ?string
    {
        $isComplex = in_array($type, Variable::COMPLEX_ZVAL_TYPES, true);

        if ($isComplex && !$variable->isDoublePointer()) {
            $groupVariables[] = $variable->getName();

            return match ($variable->getRealname()) {
                '__$null'  => "\t" . 'ZVAL_NULL(&' . $variable->getName() . ');',
                '__$true'  => "\t" . 'ZVAL_BOOL(&' . $variable->getName() . ', 1);',
                '__$false' => "\t" . 'ZVAL_BOOL(&' . $variable->getName() . ', 0);',
                /**
                 * A local the user declared without a value and never assigned
                 * would otherwise keep the IS_UNDEF left here and hand it to
                 * userland, where var_dump() prints it as `UNKNOWN:0`. PHP
                 * evaluates an unset variable as null.
                 *
                 * Every other zval has to start undefined: that is what makes
                 * its first write register it with the memory frame.
                 *
                 * @see Variable::isNeverAssigned()
                 * @see https://github.com/zephir-lang/zephir/issues/2654
                 */
                default    => "\t" . ($variable->isNeverAssigned() ? 'ZVAL_NULL' : 'ZVAL_UNDEF')
                    . '(&' . $variable->getName() . ');',
            };
        }

        if ($variable->isLocalOnly() && !$variable->isDoublePointer()) {
            $groupVariables[] = $variable->getName();

            return null;
        }

        if ($variable->isSuperGlobal()) {
            $groupVariables[] = $variable->getName();

            return null;
        }

        if ($variable->isDoublePointer()) {
            /* Double pointers for ZE3 are used as zval * */
            $ptr = $isComplex ? $pointer : $pointer . $pointer;
            if ($variable->mustInitNull()) {
                $groupVariables[] = $ptr . $variable->getName() . ' = NULL';
            } else {
                $groupVariables[] = $ptr . $variable->getName();
            }

            return null;
        }

        $defaultValue = $variable->getDefaultInitValue();
        if (null !== $defaultValue) {
            switch ($type) {
                case 'variable':
                case 'string':
                case 'array':
                case 'resource':
                case 'callable':
                case 'object':
                case 'mixed':
                    $groupVariables[] = $pointer . $variable->getName();
                    break;

                case 'char':
                    $defaultValue = (string)$defaultValue;
                    if (strlen($defaultValue) > 4) {
                        if (strlen($defaultValue) > 10) {
                            throw new CompilerException(
                                "Invalid char literal: '" . substr($defaultValue, 0, 10) . "...'",
                                $variable->getOriginal()
                            );
                        } else {
                            throw new CompilerException(
                                "Invalid char literal: '" . $defaultValue . "'",
                                $variable->getOriginal()
                            );
                        }
                    }
                /* no break */

                default:
                    $groupVariables[] = $pointer . $variable->getName() . ' = ' . $defaultValue;
                    break;
            }

            return null;
        }

        if ($variable->mustInitNull() && $pointer) {
            $groupVariables[] = $pointer . $variable->getName() . ' = NULL';

            return null;
        }

        $groupVariables[] = $pointer . $variable->getName();

        return null;
    }

    public function getBoolCode(Variable $variable, CompilationContext $context, $useCodePrinter = true): string
    {
        $code = '(Z_TYPE_P(' . $this->getVariableCode($variable) . ') == IS_TRUE)';
        if ($useCodePrinter) {
            $context->codePrinter->output($code);
        }

        return $code;
    }

    public function getFcallManager(): FcallManagerInterface
    {
        return $this->fcallManager;
    }

    /**
     * Resolves the path to the source kernel files of the backend.
     */
    public function getInternalKernelPath(): string
    {
        return $this->kernelsPath;
    }

    public function getInternalSignature(Method $method, CompilationContext $context): string
    {
        if ($method->isInitializer() && !$method->isStatic()) {
            return 'zend_object *' . $method->getName() . '(zend_class_entry *class_type)';
        }

        if ($method->isInitializer() && $method->isStatic()) {
            return 'void ' . $method->getName() . '()';
        }

        $signatureParameters = [];
        $parameters          = $method->getParameters();
        if (is_object($parameters)) {
            /**
             * A by-reference captured parameter's value lives under a shadow C
             * identifier, and the body reads its trailing `_ext` pointer by
             * that same name.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2668
             */
            $byRefCaptured = $method instanceof Method
                ? array_fill_keys($method->byRefCapturedParameterNames(), true)
                : [];

            foreach ($parameters->getParameters() as $parameter) {
                if (isset($byRefCaptured[$parameter['name']])) {
                    $parameter['name'] .= Parameters::BYREF_SHADOW_SUFFIX;
                }

                /**
                 * The same names Parameters::fetchParameters() gives the
                 * body: a parameter converted into a native local arrives as
                 * `<name>_param`, a zval one under its own name.
                 */
                $signatureParameters[] = match ($parameter['data-type'] ?? Types::T_VARIABLE) {
                    Types::T_OBJECT,
                    Types::T_CALLABLE,
                    Types::T_RESOURCE,
                    Types::T_VARIABLE,
                    Types::T_MIXED => 'zval *' . $parameter['name'] . '_ext ',
                    default        => 'zval *' . $parameter['name'] . '_param_ext',
                };
            }
        }

        $signaturePattern =
            'int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used';

        if (count($signatureParameters)) {
            $signaturePattern = sprintf('%s, %s', $signaturePattern, implode(', ', $signatureParameters));
        }

        return "void {$method->getInternalName()}({$signaturePattern})";
    }

    public function getScalarTempVariable(
        string $type,
        CompilationContext $compilationContext,
    ): Variable {
        return $compilationContext->symbolTable->getTempNonTrackedVariable($type, $compilationContext);
    }

    /**
     * Resolves the path to the source template file of the backend.
     */
    public function getTemplateFileContents(string $filename): string
    {
        $templatePath = rtrim((string)$this->config->get('templatepath', 'backend'), '\\/');
        if (empty($templatePath)) {
            $templatePath = $this->templatesPath;
        }

        return file_get_contents("$templatePath/engine/$filename");
    }

    public function getTypeDefinition($type): array
    {
        if ($type === 'zend_ulong') {
            return ['', 'zend_ulong'];
        } elseif ($type === 'zend_string') {
            return ['*', 'zend_string'];
        }

        $pointer = null;
        switch ($type) {
            case 'int':
                $code = 'zend_long';
                break;

            case 'uint':
                $code = 'zend_ulong';
                break;

            case 'char':
                $code = 'char';
                break;

            case 'uchar':
                $code = 'unsigned char';
                break;

            /**
             * All four integer types describe a PHP `int`, which the engine
             * keeps in a `zend_long` (`int64_t`). A C `long` would instead
             * follow the data model: 64-bit under LP64, 32-bit under LLP64
             * (Windows x64).
             *
             * @see https://github.com/zephir-lang/zephir/issues/2666
             */
            case 'long':
                $code = 'zend_long';
                break;

            case 'ulong':
                $code = 'zend_ulong';
                break;

            case 'bool':
            case 'zephir_ce_guard':
                $code = 'zend_bool';
                break;

            case 'double':
                $code = 'double';
                break;

            case 'string':
            case 'variable':
            case 'array':
            case 'null':
            case 'mixed':
                $pointer = '*';
                $code    = 'zval';
                break;

            case 'HashTable':
                $pointer = '*';
                $code    = 'HashTable';
                break;

            case 'HashPosition':
                $code = 'HashPosition';
                break;

            case 'zend_class_entry':
            case 'static_zend_class_entry':
                $pointer = '*';
                $code    = 'zend_class_entry';
                break;

            case 'zend_function':
                $pointer = '*';
                $code    = 'zend_function';
                break;

            case 'zend_object_iterator':
                $pointer = '*';
                $code    = 'zend_object_iterator';
                break;

            case 'zend_property_info':
                $pointer = '*';
                $code    = 'zend_property_info';
                break;

            case 'zephir_fcall_cache_entry':
            case 'static_zephir_fcall_cache_entry':
                $pointer = '*';
                $code    = 'zephir_fcall_cache_entry';
                break;

            case 'zephir_method_globals':
                $pointer = '*';
                $code = 'zephir_method_globals';
                break;

            default:
                throw new CompilerException('Unsupported type in declare: ' . $type);
        }

        return [$pointer, $code];
    }

    /**
     * @throws CompilerException
     */
    public function getTypeofCondition(
        Variable $variableVariable,
        string $operator,
        string $value,
    ): string {
        $variableName = $this->getVariableCode($variableVariable);

        return match ($value) {
            'array'                  => 'Z_TYPE_P(' . $variableName . ') ' . $operator . ' IS_ARRAY',
            'object'                 => 'Z_TYPE_P(' . $variableName . ') ' . $operator . ' IS_OBJECT',
            'null'                   => 'Z_TYPE_P(' . $variableName . ') ' . $operator . ' IS_NULL',
            'string'                 => 'Z_TYPE_P(' . $variableName . ') ' . $operator . ' IS_STRING',
            'int', 'long', 'integer' => 'Z_TYPE_P(' . $variableName . ') ' . $operator . ' IS_LONG',
            'double', 'float'        => 'Z_TYPE_P(' . $variableName . ') ' . $operator . ' IS_DOUBLE',
            'boolean', 'bool'        => '((Z_TYPE_P(' . $variableName . ') == IS_TRUE || Z_TYPE_P(' . $variableName . ') == IS_FALSE) ' . $operator . ' 1)',
            'resource'               => 'Z_TYPE_P(' . $variableName . ') ' . $operator . ' IS_RESOURCE',
            'callable'               => 'zephir_is_callable(' . $variableName . ') ' . $operator . ' 1',
            default                  => throw new CompilerException(
                sprintf('Unknown type: "%s" in typeof comparison', $value)
            ),
        };
    }

    /**
     * The C expression for an integer array index held in a variable. A
     * native integer local is the value itself, but getVariableCode() only
     * bypasses `int` and `long`, so it would hand a `uint` or `ulong` local
     * over as a `&name` pointer.
     */
    private function nativeIndexCode(Variable $index): string
    {
        if (in_array($index->getType(), ['int', 'uint', 'long', 'ulong'], true)) {
            $index->setUsed(true);

            return $index->getName();
        }

        return $this->getVariableCode($index);
    }

    public function getVariableCode(Variable $variable): string
    {
        $variable->setUsed(true);

        if (
            $variable->isDoublePointer() ||
            in_array($variable->getName(), ['this_ptr', 'return_value']) ||
            in_array($variable->getType(), ['int', 'long'])
        ) {
            return $variable->getName();
        }

        if ($variable->isNativeString()) {
            return '&' . $variable->getName() . '_zv';
        }

        /*
         * A `use (&x)` capture is one storage slot shared by the enclosing
         * scope and the closure. Routing every access through the reference is
         * enough to give both sides PHP's semantics: reads see the other
         * side's writes, and writes land in the shared slot rather than
         * re-pointing a local.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2652
         */
        if ($variable->isClosureReference()) {
            return 'Z_REFVAL_P(&' . $variable->getName() . ')';
        }

        return '&' . $variable->getName();
    }

    /**
     * Wraps a zend_string * variable into a temp zval for use in zval-expecting operations.
     * Returns the temp Variable (type 'variable') with ZVAL_STR already emitted.
     */
    public function wrapZendStringToZval(Variable $variable, CompilationContext $context): Variable
    {
        $tempVar = $context->symbolTable->getTempLocalVariableForWrite('variable', $context);
        $context->codePrinter->output(
            sprintf('ZVAL_STR(&%s, %s);', $tempVar->getName(), $variable->getName())
        );

        return $tempVar;
    }

    public function ifVariableValueUndefined(
        Variable $var,
        CompilationContext $context,
        $useBody = false,
        $useCodePrinter = true
    ): string {
        /**
         * Native zend_string * optional params: initialized to NULL,
         * Z_PARAM_STR only sets the pointer when the argument is provided.
         */
        if ($var->isNativeString()) {
            $body   = '!' . $var->getName();
            $output = 'if (' . $body . ') {';
            if ($useCodePrinter) {
                $context->codePrinter->output($output);
            }

            return $useBody ? $body : $output;
        }

        if ($var->isDoublePointer()) {
            return $this->ifVariableValueUndefined2($var, $context, $useBody, $useCodePrinter);
        }
        $body   = 'ZEPHIR_IS_EMPTY(' . $this->getVariableCode($var) . ')';
        $output = 'if (' . $body . ') {';
        if ($useCodePrinter) {
            $context->codePrinter->output($output);
        }

        return $useBody ? $body : $output;
    }

    public function ifVariableValueUndefined2(
        Variable $var,
        CompilationContext $context,
        $onlyBody = false,
        $useCodePrinter = true
    ): string {
        $body   = '!' . $var->getName();
        $output = 'if (' . $body . ') {';
        if ($useCodePrinter) {
            $context->codePrinter->output($output);
        }

        return $onlyBody ? $body : $output;
    }

    /**
     * Initialize array
     *
     * Init empty array or specific size array.
     *
     * @param Variable           $variable
     * @param CompilationContext $context
     * @param int|null           $size
     *
     * @return void
     */
    public function initArray(Variable $variable, CompilationContext $context, ?int $size = null): void
    {
        $code = $this->getVariableCode($variable);

        if (null === $size) {
            $output = "array_init({$code});";
        } else {
            $output = "zephir_create_array({$code}, {$size}, 0);";
        }

        $context->codePrinter->output($output);
    }

    public function initObject(Variable $variable, $ce, CompilationContext $context, $useCodePrinter = true)
    {
        $variableAccess = $this->getVariableCode($variable);
        if (!isset($ce)) {
            $output = 'object_init(' . $variableAccess . ');';
        } else {
            $output = 'object_init_ex(' . $variableAccess . ', ' . $ce . ');';
        }

        if ($useCodePrinter) {
            $context->codePrinter->output($output);
        }

        return $output;
    }

    public function initVar(
        Variable $variable,
        CompilationContext $context,
        bool $useCodePrinter = true,
        bool $second = false
    ): string {
        $macro = !$second ? 'ZEPHIR_INIT_VAR' : 'ZEPHIR_INIT_NVAR';
        $code  = $macro . '(' . $this->getVariableCode($variable) . ');';
        if ($useCodePrinter) {
            $context->codePrinter->output($code);
        }

        return $code;
    }

    public function onPostCompile(Method $method, CompilationContext $context): void
    {
        if (str_starts_with($method->getName(), 'zephir_init_properties')) {
            $context->codePrinter->increaseLevel();
            $context->codePrinter->output('return Z_OBJ_P(this_ptr);');
            $context->codePrinter->decreaseLevel();
            $context->codePrinter->output('}');
            $context->codePrinter->decreaseLevel();
        }
    }

    public function onPreCompile(Method $method, CompilationContext $context): void
    {
        /**
         * Initialize the properties within create_object, handler code
         */
        if (str_starts_with($method->getName(), 'zephir_init_properties')) {
            $context->codePrinter->increaseLevel();
            $context->codePrinter->output('{');
            $context->codePrinter->increaseLevel();
            $context->codePrinter->output('zval local_this_ptr, *this_ptr = &local_this_ptr;');
            $context->codePrinter->output('ZEPHIR_CREATE_OBJECT(this_ptr, class_type);');
            $context->codePrinter->decreaseLevel();
        }
    }

    public function onPreInitVar(Method $method): string
    {
        if (!$method instanceof FunctionDefinition && !$method->isInternal()) {
            return "zval *this_ptr = getThis();\n"; // TODO: think about a better way to solve this.
        }

        return '';
    }

    /**
     * `isset o->x`, or `empty o->x` with `$empty`, through the object's
     * has_property handler.
     */
    public function propertyIsset(
        Variable $var,
        $key,
        ?CompilationContext $context = null,
        bool $empty = false
    ): CompiledExpression {
        /*
         * PHP isset() semantics — see https://github.com/zephir-lang/zephir/issues/2385.
         *
         * Static-name property isset goes through has_property, which needs
         * a zend_string. The slot of the name a cached read made is reused,
         * declared at function scope so an `isset` or `empty` in any block
         * reaches it.
         */
        if ($context !== null) {
            return new CompiledExpression(
                'bool',
                sprintf(
                    '%s(%s, %s, %d)',
                    $empty ? 'zephir_isempty_property_cached' : 'zephir_isset_property_cached',
                    $this->getVariableCode($var),
                    $this->internedPropertyName((string) $key, $context),
                    $this->propertyCacheSlot($var, (string) $key, $context)
                ),
                null
            );
        }

        if ($empty) {
            throw new CompilerException('empty() of a property needs a compilation context');
        }

        /* Fallback for callers that don't pass a CompilationContext. */
        return new CompiledExpression(
            'bool',
            'zephir_isset_property_value(' . $this->getVariableCode($var) . ', SL("' . $key . '"))',
            null
        );
    }

    /**
     * @throws CompilerException
     */
    public function resolveValue($value, CompilationContext $context): Variable | bool | string
    {
        if ($value instanceof GlobalConstant) {
            switch ($value->getName()) {
                case 'ZEPHIR_GLOBAL(global_null)':
                    $value = 'null';
                    break;
                case 'ZEPHIR_GLOBAL(global_true)':
                    $value = 'true';
                    break;
                case 'ZEPHIR_GLOBAL(global_false)':
                    $value = 'false';
                    break;
                default:
                    throw new CompilerException('Unknown constant ' . $value->getName());
            }
        }

        if ('null' == $value || 'true' == $value || 'false' == $value) {
            $varName = '__$' . $value;
            if (!$context->symbolTable->hasVariable($varName)) {
                $tempVariable = new Variable('variable', $varName, $context->branchManager->getCurrentBranch());
                $context->symbolTable->addRawVariable($tempVariable);
            }

            $tempVariable = $context->symbolTable->getVariableForWrite($varName, $context);
            $tempVariable->increaseUses();
            $tempVariable->setUsed(true);

            if ('null' == $value) {
                $tempVariable->setDynamicTypes('null');
            } else {
                $tempVariable->setDynamicTypes('bool');
            }

            $value = $this->getVariableCode($tempVariable);
        } else {
            if ($value instanceof CompiledExpression) {
                if (in_array($value->getType(), ['array', 'variable', 'mixed'])) {
                    $value = $context->symbolTable->getVariableForWrite($value->getCode(), $context);
                } else {
                    return $value->getCode();
                }
            }
        }

        if ($value instanceof Variable) {
            $value = $this->getVariableCode($value);
        }

        return $value;
    }

    public function returnString($value, CompilationContext $context, $useCodePrinter = true)
    {
        return $this->returnHelper('RETURN_MM_STRING', $value, $context, $useCodePrinter);
    }

    public function subStaticProperty($classEntry, $property, $value, CompilationContext $context): void
    {
        $value = $this->resolveValue($value, $context);
        $context->codePrinter->output(
            sprintf(
                'zephir_sub_static_property_cached(%s, %s, SL("%s"), %s, %s);',
                $classEntry,
                $this->staticPropertyScope($context),
                $property,
                $this->staticPropertyCacheSite($context),
                $value
            )
        );
        $context->emitExceptionCheck();
    }

    /**
     * Renders the offset for the kernel string-offset helpers.
     *
     * A native integer goes straight through. Everything else has to reach the
     * runtime as a zval, because PHP's offset rules -- numeric strings,
     * "String offset cast occurred", the TypeError for arrays and objects --
     * depend on the value, not just its type. The `_zval` suffix selects the
     * helper variant that applies them.
     *
     * @return array{suffix: string, code: string}
     *
     * @throws CompilerException
     */
    public function resolveStringOffset(
        CompiledExpression $exprIndex,
        CompilationContext $compilationContext,
        array $node
    ): array {
        switch ($exprIndex->getType()) {
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
                return ['suffix' => '', 'code' => $exprIndex->getCode()];

            case 'char':
            case 'uchar':
                return ['suffix' => '', 'code' => "'" . $exprIndex->getCode() . "'"];

            case 'variable':
                $variableIndex = $compilationContext->symbolTable->getVariableForRead(
                    $exprIndex->getCode(),
                    $compilationContext,
                    $node
                );

                switch ($variableIndex->getType()) {
                    case 'int':
                    case 'uint':
                    case 'long':
                    case 'ulong':
                    case 'char':
                    case 'uchar':
                        return ['suffix' => '', 'code' => $variableIndex->getName()];

                    case 'variable':
                    case 'mixed':
                    case 'string':
                    case 'istring':
                    case 'array':
                        return [
                            'suffix' => '_zval',
                            'code'   => $this->getVariableCode($variableIndex),
                        ];

                    case 'double':
                        return $this->boxStringOffset('assignDouble', $variableIndex->getName(), $compilationContext);

                    case 'bool':
                        return $this->boxStringOffset('assignBool', $variableIndex->getName(), $compilationContext);
                }

                throw new CompilerException(
                    'Cannot use index type ' . $variableIndex->getType() . ' as offset',
                    $node
                );

            case 'string':
            case 'istring':
                return $this->boxStringOffset(
                    'assignString',
                    Name::addSlashes($exprIndex->getCode()),
                    $compilationContext
                );

            case 'double':
                return $this->boxStringOffset('assignDouble', $exprIndex->getCode(), $compilationContext);

            case 'bool':
                return $this->boxStringOffset('assignBool', $exprIndex->getCode(), $compilationContext);

            case 'null':
                return $this->boxStringOffset('assignNull', null, $compilationContext);
        }

        throw new CompilerException(
            'Cannot use index type ' . $exprIndex->getType() . ' as offset',
            $node
        );
    }

    /**
     * Boxes a non-integer offset into a temp zval so the runtime can coerce it
     * the way PHP does.
     *
     * @return array{suffix: string, code: string}
     */
    private function boxStringOffset(string $assign, ?string $value, CompilationContext $compilationContext): array
    {
        $temp = $compilationContext->symbolTable->getTempLocalVariableForWrite('variable', $compilationContext);

        if (null === $value) {
            $this->assignNull($temp, $compilationContext);
        } else {
            $this->{$assign}($temp, $value, $compilationContext);
        }

        return ['suffix' => '_zval', 'code' => $this->getVariableCode($temp)];
    }

    /**
     * Emits `let s[i] = value` for a declared string, PHP's `$s[$i] = $v`.
     *
     * The target must be a zval-backed string. A `string` parameter can also
     * be a bare `zend_string *` with a companion `_zv` zval, and separating or
     * extending the string would leave that pointer dangling. Being the target
     * of an offset write is enough to keep the compiler off that
     * representation today; the guard below turns a future regression into a
     * build error rather than a use-after-free.
     *
     * @throws CompilerException
     */
    public function updateStringOffset(
        Variable $symbolVariable,
        CompiledExpression $key,
        $value,
        CompilationContext $compilationContext,
        array $node
    ): void {
        if ($symbolVariable->isNativeString()) {
            throw new CompilerException(
                'Cannot write to an offset of the native string ' . $symbolVariable->getName(),
                $node
            );
        }

        $offset = $this->resolveStringOffset($key, $compilationContext, $node);

        $compilationContext->codePrinter->output(sprintf(
            'zephir_string_offset_write%s(%s, %s, %s);',
            $offset['suffix'],
            $this->getVariableCode($symbolVariable),
            $offset['code'],
            $this->resolveValue($value, $compilationContext, true)
        ));
        $compilationContext->emitExceptionCheck();
    }

    public function updateArray(
        Variable $symbolVariable,
        $key,
        $value,
        CompilationContext $compilationContext,
        $flags = null
    ): void {
        $value = $this->resolveValue($value, $compilationContext, true);
        if (!isset($flags)) {
            $flags = 'PH_COPY';
        }

        if ($key instanceof Variable) {
            switch ($key->getType()) {
                case 'string':
                case 'variable':
                case 'mixed':
                    $compilationContext->codePrinter->output(
                        'zephir_array_update_zval(' . $this->getVariableCode(
                            $symbolVariable
                        ) . ', ' . $this->getVariableCode($key) . ', ' . $value . ', ' . $flags . ');'
                    );
                    break;

                case 'int':
                case 'uint':
                case 'long':
                case 'ulong':
                    $compilationContext->codePrinter->output(
                        'zephir_array_update_long(' . $this->getVariableCode($symbolVariable) . ', ' . $key->getName(
                        ) . ', ' . $value . ', ' . $flags . ' ZEPHIR_DEBUG_PARAMS_DUMMY);'
                    );
                    break;

                default:
                    throw new CompilerException(
                        'updateArray: Found a variable with unsupported type ' . $key->getType()
                    );
            }
        } elseif ($key instanceof CompiledExpression) {
            switch ($key->getType()) {
                case 'string':
                    $compilationContext->codePrinter->output(
                        'zephir_array_update_key(' . $this->getVariableCode($symbolVariable) . ', '
                        . $this->internedString($key->getCode(), $compilationContext) . ', ' . $value . ', ' . $flags . ');'
                    );
                    break;

                case 'int':
                    $compilationContext->codePrinter->output(
                        'zephir_array_update_long(' . $this->getVariableCode($symbolVariable) . ', ' . $key->getCode(
                        ) . ', ' . $value . ', ' . $flags . ' ZEPHIR_DEBUG_PARAMS_DUMMY);'
                    );
                    break;

                case 'variable':
                    $this->updateArray(
                        $symbolVariable,
                        $compilationContext->symbolTable->getVariableForRead($key->getCode()),
                        $value,
                        $compilationContext,
                        $flags
                    );
                    break;

                default:
                    throw new CompilerException(
                        'updateArray: Found an expression with unsupported type ' . $key->getType()
                    );
            }
        } else {
            throw new CompilerException(
                'updateArray: Unsupported array key. Expected a variable or a '
                . 'compiled expression but got ' . get_debug_type($key)
            );
        }
    }

    /**
     * Assigns a property, PHP's ASSIGN_OBJ. The write may throw, for a
     * non-object, a typed or readonly property or a `__set()`, and the method
     * stops there as PHP does.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2808
     */
    public function updateProperty(Variable $variable, $property, $value, CompilationContext $context): void
    {
        $value = $this->resolveValue($value, $context);

        if ($property instanceof Variable) {
            $context->codePrinter->output(
                sprintf(
                    'zephir_update_property_zval_zval(%s, %s, %s);',
                    $this->getVariableCode($variable),
                    $this->getVariableCode($property),
                    $value
                )
            );
            $context->emitExceptionCheck();

            return;
        }

        /* Are we going to init default object property value? */
        if ($context->currentMethod && $context->currentMethod->isInitializer()) {
            $context->codePrinter->output(
                sprintf(
                    'zephir_update_property_zval_ex_fast(%s, %s, %s);',
                    $this->getVariableCode($variable),
                    $this->internedString((string) $property, $context),
                    $value
                )
            );
            $context->emitExceptionCheck();

            return;
        }

        /*
         * Cached write: the name made once for the process, cache_slot 0
         * (uncached) in Stage 1; Stage 2 threads a real inline-cache slot.
         */
        $nameSlot  = $this->internedPropertyName((string) $property, $context);
        $cacheSlot = $this->propertyCacheSlot($variable, (string) $property, $context);
        $context->codePrinter->output(
            sprintf('zephir_update_property_zval_cached(%s, %s, %d, %s);', $this->getVariableCode($variable), $nameSlot, $cacheSlot, $value)
        );
        $context->emitExceptionCheck();
    }

    /**
     * `o->x op= v`, PHP's ASSIGN_OBJ_OP: `$operatorFunction` is the engine's
     * operator, applied by the kernel to the property in place. `$property` is
     * the name written in the code, or the local holding a runtime name.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2808
     */
    public function assignPropertyOperator(
        Variable $variable,
        string | Variable $property,
        Variable | string $value,
        string $operatorFunction,
        CompilationContext $context
    ): void {
        $value = $this->resolveValue($value, $context);

        if ($property instanceof Variable) {
            $context->codePrinter->output(
                sprintf(
                    'zephir_property_assign_op_zval(%s, %s, %s, %s);',
                    $this->getVariableCode($variable),
                    $this->getVariableCode($property),
                    $value,
                    $operatorFunction
                )
            );
        } else {
            $context->codePrinter->output(
                sprintf(
                    'zephir_property_assign_op(%s, %s, %d, %s, %s);',
                    $this->getVariableCode($variable),
                    $this->internedPropertyName($property, $context),
                    $this->propertyCacheSlot($variable, $property, $context),
                    $value,
                    $operatorFunction
                )
            );
        }

        $context->emitExceptionCheck();
    }

    /**
     * `o->x++` and `o->x--`, PHP's PRE_INC_OBJ and PRE_DEC_OBJ.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2808
     */
    public function incrementProperty(
        Variable $variable,
        string $property,
        bool $increment,
        CompilationContext $context
    ): void {
        $context->codePrinter->output(
            sprintf(
                'zephir_property_incdec(%s, %s, %d, %d);',
                $this->getVariableCode($variable),
                $this->internedPropertyName($property, $context),
                $this->propertyCacheSlot($variable, $property, $context),
                $increment ? 1 : 0
            )
        );
        $context->emitExceptionCheck();
    }

    public function updateStaticProperty($classEntry, $property, $value, CompilationContext $context): void
    {
        $value = $this->resolveValue($value, $context);
        $context->codePrinter->output(
            sprintf(
                'zephir_update_static_property_cached(%s, %s, SL("%s"), %s, %s);',
                $classEntry,
                $this->staticPropertyScope($context),
                $property,
                $this->staticPropertyCacheSite($context),
                $value
            )
        );
        $context->emitExceptionCheck();
    }

    public function zvalOperator(
        $zvalOperator,
        Variable $expected,
        Variable $variableLeft,
        Variable $variableRight,
        CompilationContext $compilationContext
    ): void {
        $expected = $this->getVariableCode($expected);
        $op1      = $this->getVariableCode($variableLeft);
        $op2      = $this->getVariableCode($variableRight);

        $compilationContext->codePrinter->output($zvalOperator . '(' . $expected . ', ' . $op1 . ', ' . $op2 . ');');
        $compilationContext->emitExceptionCheck();
    }

    /**
     * Assign value to variable helper.
     */
    protected function assignHelper(
        string $macro,
        string $variableName,
        $value,
        CompilationContext $context,
        bool $useCodePrinter
    ): string {
        if ($value === null && $macro === 'ZVAL_STRING') {
            return '';
        }

        if ($value instanceof Variable) {
            $value = $value->getName();
        } else {
            $value = 'ZVAL_STRING' === $macro ? '"' . $value . '"' : $value;
        }

        $output = $macro . '(' . $variableName . ', ' . $value . ');';
        if ($useCodePrinter) {
            $context->codePrinter->output($output);
        }

        return $output;
    }

    protected function returnHelper(
        string $macro,
        $value,
        CompilationContext $context,
        $useCodePrinter,
        $doCopy = null
    ): string {
        if ($value instanceof Variable) {
            $value = $value->getName();
        } elseif ($macro === 'RETURN_MM_STRING' && !str_starts_with($value, 'ZEPHIR_GLOBAL')) {
            $value = '"' . $value . '"';
        }

        $copyStr = '';
        if (true === $doCopy) {
            $copyStr = ', 1';
        } elseif (false === $doCopy) {
            $copyStr = ', 0';
        } elseif (isset($doCopy)) {
            $copyStr = ', ' . $doCopy;
        }

        $output = $macro . '(' . $value . $copyStr . ');';
        if ($useCodePrinter) {
            $context->codePrinter->output($output);
        }

        return $output;
    }

    /**
     * Resolve expressions.
     *
     * @throws CompilerException
     */
    /**
     * An `l` index reaches zephir_array_update_multi() and friends through a
     * variadic slot, where the callee reads it back with `va_arg(ap,
     * zend_long)`. An argument passed as a plain C `int` (every integer
     * literal is one) therefore has its upper half read as whatever the ABI
     * left there: on Windows that produced keys like 140733193388033 instead
     * of 1. The cast makes the argument's type match the read on every ABI.
     *
     * A cast binds tighter than any binary operator, so this relies on the
     * offset's code being an atom or already parenthesised. Every producer
     * that reaches here satisfies that: integer literals and constants fold to
     * a single token, and ArithmeticalBaseOperator wraps its result in
     * parentheses.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2666
     */
    private function castMultiIndex(string $code): string
    {
        return '(zend_long) ' . $code;
    }

    private function resolveOffsetExprs(array $offsetExprs, CompilationContext $compilationContext): array
    {
        $keys         = '';
        $offsetItems  = [];
        $numberParams = 0;

        foreach ($offsetExprs as $offsetExpr) {
            if ('a' == $offsetExpr) {
                $keys .= 'a';
                ++$numberParams;
                continue;
            }

            switch ($offsetExpr->getType()) {
                case 'int':
                case 'uint':
                case 'long':
                case 'ulong':
                    $keys          .= 'l';
                    $offsetItems[] = $this->castMultiIndex($offsetExpr->getCode());
                    ++$numberParams;
                    break;

                /* A literal key made once for the process (#2794) */
                case 'string':
                    $keys          .= 'k';
                    $offsetItems[] = $this->internedString($offsetExpr->getCode(), $compilationContext);
                    ++$numberParams;
                    break;

                case 'variable':
                    $variableIndex = $compilationContext->symbolTable->getVariableForRead(
                        $offsetExpr->getCode(),
                        $compilationContext,
                    );

                    switch ($variableIndex->getType()) {
                        case 'int':
                        case 'uint':
                        case 'long':
                        case 'ulong':
                            $keys .= 'l';
                            /**
                             * A native integer local is the value itself, not
                             * a zval, so getVariableCode() would hand the
                             * variadic slot a `&name` pointer for `uint` and
                             * `ulong` (it only bypasses `int` and `long`).
                             */
                            $variableIndex->setUsed(true);
                            $offsetItems[] = $this->castMultiIndex($variableIndex->getName());
                            ++$numberParams;
                            break;
                        case 'string':
                        case 'variable':
                        case 'mixed':
                            $keys          .= 'z';
                            $offsetItems[] = $this->getVariableCode($variableIndex);
                            ++$numberParams;
                            break;
                        default:
                            throw new CompilerException(
                                sprintf('Variable: %s cannot be used as array index', $variableIndex->getType()),
                                $offsetExpr->getOriginal()
                            );
                    }
                    break;

                default:
                    throw new CompilerException(
                        sprintf('Value: %s cannot be used as array index', $offsetExpr->getType()),
                        $offsetExpr->getOriginal()
                    );
            }
        }

        return [$keys, $offsetItems, $numberParams];
    }
}
