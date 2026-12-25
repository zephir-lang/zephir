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

use Exception;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Exception\CompilerException;
use Zephir\Expression\Reference;
use Zephir\Traits\VariablesTrait;
use Zephir\Variable\Variable as ZephirVariable;

/**
 * Updates object properties dynamically
 */
class ObjectDynamicProperty
{
    use VariablesTrait;

    /**
     * Compiles foo->{x} = {expr}.
     *
     * @throws CompilerException
     * @throws Exception
     */
    public function assign(
        string $variable,
        ZephirVariable $symbolVariable,
        CompiledExpression $resolvedExpr,
        CompilationContext $compilationContext,
        array $statement
    ): void {
        $propertyVariable = $this->checkTarget($variable, $symbolVariable, $compilationContext, $statement);
        $propertyName     = $statement['property'];
        $codePrinter = $compilationContext->codePrinter;
        $compilationContext->headersManager->add('kernel/object');

        $propertyVariableName = $compilationContext->symbolTable->getVariable($propertyName);

        /**
         * A compound assignment is PHP's ASSIGN_OBJ_OP.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2808
         */
        if (PropertyOperator::handles($statement)) {
            (new PropertyOperator())->assign(
                $symbolVariable,
                $propertyVariableName,
                $resolvedExpr,
                $compilationContext,
                $statement
            );

            return;
        }

        switch ($resolvedExpr->getType()) {
            case 'null':
                $compilationContext->backend->updateProperty(
                    $symbolVariable,
                    $propertyVariableName,
                    'null',
                    $compilationContext
                );
                break;

            case 'int':
            case 'long':
                $tempVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                    'variable',
                    $compilationContext
                );
                $compilationContext->backend->assignLong($tempVariable, $resolvedExpr->getCode(), $compilationContext);
                $compilationContext->backend->updateProperty(
                    $symbolVariable,
                    $propertyVariableName,
                    $tempVariable,
                    $compilationContext
                );
                break;

            // A char is a native numeric byte, stored as its integer value; see #1629.
            case 'char':
            case 'uchar':
                $tempVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                    'variable',
                    $compilationContext
                );
                $compilationContext->backend->assignLong(
                    $tempVariable,
                    $resolvedExpr->getCharCode(),
                    $compilationContext
                );
                $compilationContext->backend->updateProperty(
                    $symbolVariable,
                    $propertyVariableName,
                    $tempVariable,
                    $compilationContext
                );
                break;

            case 'string':
                $tempVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                    'variable',
                    $compilationContext
                );
                $compilationContext->backend->assignString(
                    $tempVariable,
                    $resolvedExpr->getCode(),
                    $compilationContext
                );
                $compilationContext->backend->updateProperty(
                    $symbolVariable,
                    $propertyVariableName,
                    $tempVariable,
                    $compilationContext
                );
                break;

            case 'bool':
                if ('1' == $resolvedExpr->getBooleanCode()) {
                    $compilationContext->backend->updateProperty(
                        $symbolVariable,
                        $propertyVariableName,
                        'true',
                        $compilationContext
                    );
                } elseif ('0' == $resolvedExpr->getBooleanCode()) {
                    $compilationContext->backend->updateProperty(
                        $symbolVariable,
                        $propertyVariableName,
                        'false',
                        $compilationContext
                    );
                } else {
                    // Non-constant boolean expression: branch at runtime.
                    $codePrinter->output('if (' . $resolvedExpr->getBooleanCode() . ') {');
                    $codePrinter->increaseLevel();
                    $compilationContext->backend->updateProperty(
                        $symbolVariable,
                        $propertyVariableName,
                        'true',
                        $compilationContext
                    );
                    $codePrinter->decreaseLevel();
                    $codePrinter->output('} else {');
                    $codePrinter->increaseLevel();
                    $compilationContext->backend->updateProperty(
                        $symbolVariable,
                        $propertyVariableName,
                        'false',
                        $compilationContext
                    );
                    $codePrinter->decreaseLevel();
                    $codePrinter->output('}');
                }
                break;

            case 'empty-array':
                $tempVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                    'variable',
                    $compilationContext
                );
                $codePrinter->output('array_init(' . $tempVariable->getName() . ');');
                $compilationContext->backend->updateProperty(
                    $symbolVariable,
                    $propertyVariableName,
                    $tempVariable,
                    $compilationContext
                );
                break;

            case 'array':
                $variableVariable = $compilationContext->symbolTable->getVariableForRead(
                    $resolvedExpr->getCode(),
                    $compilationContext,
                    $statement
                );
                $compilationContext->backend->updateProperty(
                    $symbolVariable,
                    $propertyVariableName,
                    $variableVariable,
                    $compilationContext
                );
                break;

            case 'variable':
                $variableVariable = $compilationContext->symbolTable->getVariableForRead(
                    $resolvedExpr->getCode(),
                    $compilationContext,
                    $statement
                );
                switch ($variableVariable->getType()) {
                    case 'int':
                    case 'uint':
                    case 'long':
                    case 'ulong':
                    case 'char':
                    case 'uchar':
                        $tempVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                            'variable',
                            $compilationContext
                        );
                        $compilationContext->backend->assignLong($tempVariable, $variableVariable, $compilationContext);
                        $compilationContext->backend->updateProperty(
                            $symbolVariable,
                            $propertyVariableName,
                            $tempVariable,
                            $compilationContext
                        );
                        break;

                    case 'bool':
                        $tempVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                            'variable',
                            $compilationContext
                        );
                        $compilationContext->backend->assignBool($tempVariable, $variableVariable, $compilationContext);
                        $compilationContext->backend->updateProperty(
                            $symbolVariable,
                            $propertyVariableName,
                            $tempVariable,
                            $compilationContext
                        );
                        break;

                    case 'string':
                    case 'variable':
                    case 'array':
                    case 'mixed':
                        $compilationContext->backend->updateProperty(
                            $symbolVariable,
                            $propertyVariable,
                            $resolvedExpr,
                            $compilationContext
                        );

                        $this->checkVariableTemporal($symbolVariable);
                        break;

                    default:
                        throw new CompilerException('Unknown type ' . $variableVariable->getType(), $statement);
                }
                break;

            default:
                throw new CompilerException('Unknown type ' . $resolvedExpr->getType(), $statement);
        }
    }

    /**
     * Compiles foo->{x} = &{expr}.
     *
     * @see https://github.com/zephir-lang/zephir/issues/609
     */
    public function bind(
        ZephirVariable $object,
        Reference $reference,
        CompilationContext $context,
        array $statement
    ): void {
        $property = $this->checkTarget($statement['variable'], $object, $context, $statement);

        $context->backend->bindProperty(
            $object,
            $property,
            $reference->take($statement['expr']['left'], $context),
            $context
        );
    }

    /**
     * What the code already tells about the object and the name, which it
     * returns.
     *
     * @throws CompilerException
     */
    private function checkTarget(
        string $variable,
        ZephirVariable $symbolVariable,
        CompilationContext $compilationContext,
        array $statement
    ): ZephirVariable {
        $this->checkVariableInitialized($variable, $symbolVariable, $statement);

        if (!$symbolVariable->isVariable()) {
            throw new CompilerException(
                "Variable type '" . $symbolVariable->getType() . "' cannot be used as object",
                $statement
            );
        }

        $propertyName = $statement['property'];

        $propertyVariable = $compilationContext->symbolTable->getVariableForRead(
            $propertyName,
            $compilationContext,
            $statement
        );
        if ($propertyVariable->isNotVariableAndMixedAndString()) {
            throw new CompilerException(
                "Cannot use variable type '" . $propertyVariable->getType() . "' to update object property",
                $statement
            );
        }

        if (!$symbolVariable->isInitialized()) {
            throw new CompilerException(
                "Cannot mutate static property '" . $compilationContext->classDefinition->getCompleteName(
                ) . '::' . $propertyName . "' because it is not initialized",
                $statement
            );
        }

        if (!$symbolVariable->isVariable()) {
            throw CompilerException::cannotUseVariableTypeAs(
                $symbolVariable,
                'as an object',
                $statement
            );
        }

        if ($symbolVariable->hasAnyDynamicType('unknown')) {
            throw CompilerException::cannotUseNonInitializedVariableAsObject($statement);
        }

        /**
         * Trying to use a non-object dynamic variable as object
         */
        if ($symbolVariable->hasDifferentDynamicType(['undefined', 'object', 'null'])) {
            $compilationContext->logger->warning(
                'Possible attempt to update property on non-object dynamic property',
                ['non-valid-objectupdate', $statement]
            );
        }

        return $propertyVariable;
    }
}
