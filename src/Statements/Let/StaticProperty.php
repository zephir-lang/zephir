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

namespace Zephir\Statements\Let;

use Zephir\Class\Visibility;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression\Reference;
use Zephir\Traits\VariablesTrait;
use Zephir\Variable\Variable;

use function in_array;
use function sprintf;

/**
 * Compiles an assignment to a static property, `X::p = e` and `X::p op= e`.
 *
 * A compound operator goes to PropertyOperator, which applies it in place as
 * PHP's ASSIGN_STATIC_PROP_OP does (#2797).
 */
class StaticProperty
{
    use VariablesTrait;

    /**
     * @throws CompilerException
     */
    public function assignStatic(
        string $className,
        string $property,
        CompiledExpression $resolvedExpr,
        CompilationContext $compilationContext,
        array $statement
    ): void {
        $classEntry = $this->classEntry($className, $property, $compilationContext, $statement);
        if (null === $classEntry) {
            return;
        }

        if (PropertyOperator::handles($statement)) {
            (new PropertyOperator())->assignStatic($classEntry, $property, $resolvedExpr, $compilationContext, $statement);

            return;
        }

        $operator = $statement['operator'] ?? 'assign';
        if ('assign' !== $operator) {
            throw new CompilerException("Operator '" . $operator . "' is not supported for a static property", $statement);
        }

        $this->assignValue($classEntry, $property, $resolvedExpr, $compilationContext, $statement);
    }

    /**
     * `X::p = &e`.
     *
     * @throws CompilerException
     *
     * @see https://github.com/zephir-lang/zephir/issues/609
     */
    public function bind(Reference $reference, CompilationContext $compilationContext, array $statement): void
    {
        $classEntry = $this->classEntry(
            $statement['variable'],
            $statement['property'],
            $compilationContext,
            $statement
        );

        if (null !== $classEntry) {
            $compilationContext->backend->bindStaticProperty(
                $classEntry,
                $statement['property'],
                $reference->take($statement['expr']['left'], $compilationContext),
                $compilationContext
            );
        }
    }

    /**
     * The C class entry `X::p` is assigned on, or null when the class is one
     * the code already throws PHP's Error for.
     *
     * @throws CompilerException
     */
    private function classEntry(
        string $className,
        string $property,
        CompilationContext $compilationContext,
        array $statement
    ): ?string {
        if (
            in_array($className, ['self', 'static', 'parent'], true)
            && null === $compilationContext->classScope($className, $statement)
        ) {
            return null;
        }

        $classDefinition = 'parent' === $className
            ? $compilationContext->parentClassDefinition('assign static property "' . $property . '"', $statement)
            : $compilationContext->classLookup($className, $statement);

        if (!$propertyDefinition = $classDefinition->getProperty($property)) {
            throw CompilerException::classDoesNotHaveProperty(
                $classDefinition->getCompleteName(),
                $property,
                $statement
            );
        }

        $this->checkAccessNonStaticProperty(
            $propertyDefinition,
            $classDefinition,
            $property,
            $statement
        );

        /**
         * @see https://github.com/zephir-lang/zephir/issues/2734
         */
        if (!Visibility::canAccessProperty($propertyDefinition, $compilationContext)) {
            throw new CompilerException(
                sprintf(
                    "Cannot access %s static property '%s::%s' out of its declaring context",
                    $propertyDefinition->isPrivate() ? 'private' : 'protected',
                    $classDefinition->getCompleteName(),
                    $property
                ),
                $statement
            );
        }

        $compilationContext->headersManager->add('kernel/object');

        try {
            return $classDefinition->getClassEntry($compilationContext);
        } catch (Exception $e) {
            throw new CompilerException($e->getMessage(), $statement, $e->getCode(), $e);
        }
    }

    /**
     * `X::p = e`: the value as a zval the kernel assigns.
     *
     * @throws CompilerException
     */
    private function assignValue(
        string $classEntry,
        string $property,
        CompiledExpression $resolvedExpr,
        CompilationContext $compilationContext,
        array $statement
    ): void {
        $backend     = $compilationContext->backend;
        $codePrinter = $compilationContext->codePrinter;

        switch ($resolvedExpr->getType()) {
            case 'null':
                $backend->updateStaticProperty($classEntry, $property, 'null', $compilationContext);
                break;

            case 'int':
            case 'uint':
            case 'long':
                $tempVariable = $this->temp($compilationContext);
                $backend->assignLong($tempVariable, $resolvedExpr->getBooleanCode(), $compilationContext);
                $backend->updateStaticProperty($classEntry, $property, $tempVariable, $compilationContext);
                $this->checkVariableTemporal($tempVariable);
                break;

            case 'char':
            case 'uchar':
                $tempVariable = $this->temp($compilationContext);
                $backend->assignLong($tempVariable, $resolvedExpr->getCharCode(), $compilationContext);
                $backend->updateStaticProperty($classEntry, $property, $tempVariable, $compilationContext);
                $this->checkVariableTemporal($tempVariable);
                break;

            case 'double':
                $tempVariable = $this->temp($compilationContext);
                $backend->assignDouble($tempVariable, $resolvedExpr->getCode(), $compilationContext);
                $backend->updateStaticProperty($classEntry, $property, $tempVariable, $compilationContext);
                $this->checkVariableTemporal($tempVariable);
                break;

            case 'string':
                $tempVariable = $this->temp($compilationContext);
                $tempVariable->initVariant($compilationContext);

                if ($resolvedExpr->getCode()) {
                    $backend->assignString($tempVariable, $resolvedExpr->getCode(), $compilationContext);
                } else {
                    // ZVAL_EMPTY_STRING expects a zval *; use the variable code
                    // (&_0) rather than the bare name (_0). See #2409.
                    $codePrinter->output('ZVAL_EMPTY_STRING(' . $backend->getVariableCode($tempVariable) . ');');
                }

                $this->checkVariableTemporal($tempVariable);
                $backend->updateStaticProperty($classEntry, $property, $tempVariable, $compilationContext);
                break;

            case 'bool':
                $booleanCode = $resolvedExpr->getBooleanCode();
                if ('1' == $booleanCode) {
                    $backend->updateStaticProperty($classEntry, $property, 'true', $compilationContext);
                } elseif ('0' == $booleanCode) {
                    $backend->updateStaticProperty($classEntry, $property, 'false', $compilationContext);
                } else {
                    $codePrinter->output('if (' . $booleanCode . ') {');
                    $codePrinter->increaseLevel();
                    $backend->updateStaticProperty($classEntry, $property, 'true', $compilationContext);
                    $codePrinter->decreaseLevel();
                    $codePrinter->output('} else {');
                    $codePrinter->increaseLevel();
                    $backend->updateStaticProperty($classEntry, $property, 'false', $compilationContext);
                    $codePrinter->decreaseLevel();
                    $codePrinter->output('}');
                }
                break;

            case 'empty-array':
                $tempVariable = $this->temp($compilationContext);
                $backend->initArray($tempVariable, $compilationContext);
                $backend->updateStaticProperty($classEntry, $property, $tempVariable, $compilationContext);
                $this->checkVariableTemporal($tempVariable);
                break;

            case 'array':
                $backend->updateStaticProperty($classEntry, $property, $resolvedExpr, $compilationContext);
                break;

            case 'variable':
                $this->assignVariable($classEntry, $property, $resolvedExpr, $compilationContext, $statement);
                break;

            default:
                throw new CompilerException('Unknown type ' . $resolvedExpr->getType(), $statement);
        }
    }

    /**
     * `X::p = v` for a local `v`: a native one is boxed first.
     *
     * @throws CompilerException
     */
    private function assignVariable(
        string $classEntry,
        string $property,
        CompiledExpression $resolvedExpr,
        CompilationContext $compilationContext,
        array $statement
    ): void {
        $backend  = $compilationContext->backend;
        $variable = $compilationContext->symbolTable->getVariableForRead(
            $resolvedExpr->getCode(),
            $compilationContext,
            $statement
        );

        switch ($variable->getType()) {
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
            case 'char':
            case 'uchar':
                $tempVariable = $this->temp($compilationContext);
                $backend->assignLong($tempVariable, $variable, $compilationContext);
                $backend->updateStaticProperty($classEntry, $property, $tempVariable, $compilationContext);
                $this->checkVariableTemporal($tempVariable);
                break;

            case 'double':
                $tempVariable = $this->temp($compilationContext);
                $backend->assignDouble($tempVariable, $variable, $compilationContext);
                $backend->updateStaticProperty($classEntry, $property, $tempVariable, $compilationContext);
                $this->checkVariableTemporal($tempVariable);
                break;

            case 'bool':
                $tempVariable = $this->temp($compilationContext);
                $backend->assignBool($tempVariable, $variable, $compilationContext);
                $backend->updateStaticProperty($classEntry, $property, $tempVariable, $compilationContext);
                $this->checkVariableTemporal($tempVariable);
                break;

            case 'string':
            case 'variable':
            case 'array':
                $backend->updateStaticProperty($classEntry, $property, $variable, $compilationContext);
                $this->checkVariableTemporal($variable);
                break;

            default:
                throw new CompilerException('Unknown type ' . $variable->getType(), $statement);
        }
    }

    private function temp(CompilationContext $compilationContext): Variable
    {
        return $compilationContext->symbolTable->getTempNonTrackedVariable('variable', $compilationContext, true);
    }
}
