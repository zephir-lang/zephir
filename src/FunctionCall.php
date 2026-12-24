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

namespace Zephir;

use ReflectionException;
use ReflectionFunction;
use Zephir\Exception\CompilerException;
use Zephir\Optimizers\FunctionCall\CallUserFuncOptimizer;
use Zephir\Optimizers\OptimizerAbstract;
use Zephir\Traits\VariablesTrait;
use Zephir\Variable\Variable;

use function class_exists;
use function count;
use function file_exists;
use function function_exists;
use function implode;
use function is_array;
use function is_object;
use function preg_match;
use function sprintf;
use function str_contains;
use function str_replace;
use function strrpos;
use function strtolower;
use function substr;
use function version_compare;

use const DIRECTORY_SEPARATOR;
use const PHP_VERSION;

/**
 * Call functions. By default, functions are called in the PHP userland if an optimizer
 * was not found or there is not a user-handler for it
 */
class FunctionCall extends Call
{
    use VariablesTrait;

    /**
     * Function is called using a dynamic variable as method name.
     */
    public const CALL_DYNAMIC = 2;
    /**
     * Function is called using a dynamic string as method name.
     */
    public const CALL_DYNAMIC_STRING = 3;
    /**
     * Function is called using a normal method name.
     */
    public const CALL_NORMAL = 1;
    protected static $functionReflection   = [];
    protected static $optimizerDirectories = [];
    protected static $optimizers           = [];

    /**
     * Superglobals passed as positional by-reference arguments, each with the
     * temporary passed in its place, see Call::passSuperGlobalByReference().
     *
     * @var list<array{0: Variable, 1: Variable}>
     */
    private array $positionalSuperGlobals = [];

    /**
     * Appends an optimizer directory to the directory list.
     *
     * @param string $directory
     */
    public static function addOptimizerDir($directory): void
    {
        self::$optimizerDirectories[] = $directory;
    }

    /**
     * Compiles a function.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function compile(Expression $expr, CompilationContext $compilationContext)
    {
        $this->expression = $expr;
        $expression       = $expr->getExpression();

        return match ($expression['call-type']) {
            self::CALL_NORMAL  => $this->_callNormal($expression, $compilationContext),
            self::CALL_DYNAMIC => $this->callDynamic($expression, $compilationContext),
            default            => new CompiledExpression('null', null, $expression),
        };
    }

    /**
     * Checks if a function exists or is a built-in Zephir function.
     */
    public function functionExists(string $functionName, CompilationContext $context): bool
    {
        if (function_exists($functionName)) {
            return true;
        }
        if ($this->isBuiltInFunction($functionName)) {
            return true;
        }

        return $this->isUserlandZephirFunction($functionName, $context);
    }

    /**
     * Process the ReflectionFunction for the specified function name.
     */
    public function getReflector(string $funcName): ?ReflectionFunction
    {
        /**
         * Check if the optimizer is already cached
         */
        if (!isset(self::$functionReflection[$funcName])) {
            try {
                $reflectionFunction = new ReflectionFunction($funcName);
            } catch (ReflectionException) {
                $reflectionFunction = null;
            }
            self::$functionReflection[$funcName] = $reflectionFunction;
            $this->reflection                    = $reflectionFunction;

            return $reflectionFunction;
        }
        $reflectionFunction = self::$functionReflection[$funcName];
        $this->reflection   = $reflectionFunction;

        return $reflectionFunction;
    }

    /**
     * Checks whether a specialized optimizer exists for the function.
     *
     * Note this says nothing about whether the optimizer accepts a particular call:
     * an optimizer may decline call forms it does not handle (an unsupported arity,
     * for instance), in which case the call still falls back to a runtime call.
     *
     * @throws Exception
     */
    public function hasOptimizer(string $funcName): bool
    {
        return false !== $this->resolveOptimizer($funcName);
    }

    /**
     * Checks if the function is a built-in provided by Zephir.
     */
    public function isBuiltInFunction(string $functionName): bool
    {
        return match ($functionName) {
            'memstr',
            'get_class_ns',
            'get_ns_class',
            'camelize',
            'uncamelize',
            'starts_with',
            'ends_with',
            'prepare_virtual_path',
            'create_instance',
            'create_instance_params',
            'create_symbol_table',
            'globals_get',
            'globals_set',
            'merge_append',
            'get_class_lower' => true,
            default           => false,
        };
    }

    /**
     * Checks if the function is defined in Zephir code being compiled.
     *
     * A qualified name (`Stub\tagged`) is looked up in its own namespace, an
     * unqualified one in the global namespace and in the caller's.
     */
    public function isUserlandZephirFunction(string $functionName, CompilationContext $context): bool
    {
        $separator = strrpos($functionName, '\\');
        if (false !== $separator) {
            return $this->isDefinedFunction(
                substr($functionName, 0, $separator),
                substr($functionName, $separator + 1),
                $context
            );
        }

        return $this->isDefinedFunction('', $functionName, $context)
            || $this->isDefinedFunction($this->callerNamespace($context), $functionName, $context);
    }

    /**
     * @throws Exception
     * @throws ReflectionException
     */
    protected function callDynamic(array $expression, CompilationContext $compilationContext): CompiledExpression
    {
        $variable = $compilationContext->symbolTable->getVariableForRead(
            $expression['name'],
            $compilationContext,
            $expression
        );

        switch ($variable->getType()) {
            case 'variable':
            case 'string':
                break;

            default:
                throw new CompilerException(
                    'Variable type: ' . $variable->getType() . ' cannot be used as dynamic caller',
                    $expression['left']
                );
        }

        /**
         * PHP takes hold of the callable and checks it (ZEND_INIT_DYNAMIC_CALL)
         * before it evaluates the arguments: a value it cannot call throws
         * before any of them runs, and an argument that assigns the variable
         * changes nothing for the call.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2788
         */
        if ([] !== self::argumentsWithEffects($expression['parameters'] ?? [])) {
            $variable = $this->holdAcrossArguments($variable, $expression['parameters'], $compilationContext);
            $this->resolveBeforeArguments(
                'ZVAL_FUNCTION',
                $compilationContext->backend->getVariableCode($variable) . ', NULL, 0',
                $compilationContext
            );
        }

        /**
         * Resolve parameters
         */
        if (isset($expression['parameters'])) {
            $params = $this->getResolvedParams(
                $expression['parameters'],
                $compilationContext,
                $expression,
                ['ZVAL_FUNCTION', $compilationContext->backend->getVariableCode($variable)]
            );
        } else {
            $params = [];
        }

        [$params, $named] = $this->splitNamedArguments($params, $compilationContext);

        $codePrinter = $compilationContext->codePrinter;

        /**
         * Process the expected symbol to be returned
         */
        $this->processExpectedObservedReturn($compilationContext);

        /**
         * At this point the function will be called in the PHP userland.
         * PHP functions only return zvals, so we need to validate the target variable is also a zval.
         */
        $symbolVariable = $this->getSymbolVariable();
        if ($symbolVariable) {
            $this->checkNotVariable($symbolVariable, $expression);

            /**
             * We don't know the exact dynamic type returned by the method call
             */
            $symbolVariable->setDynamicTypes('undefined');
        }

        /**
         * Include fcall header
         */
        $compilationContext->headersManager->add('kernel/fcall');

        /**
         * Add the last call status to the current symbol table
         */
        $this->addCallStatusFlag($compilationContext);

        /**
         * Call functions must grow the stack
         */
        $compilationContext->symbolTable->mustGrownStack(true);

        if ($this->isExpectingReturn() && 'return_value' != $symbolVariable->getName() && $this->mustInitSymbolVariable()) {
            $symbolVariable->setMustInitNull(true);
            $symbolVariable->trackVariant($compilationContext);
        }

        $compilationContext->backend->callDynamicFunction(
            $this->isExpectingReturn() ? $symbolVariable : null,
            $variable,
            $compilationContext,
            $params,
            'NULL',
            0,
            $named
        );
        $this->releaseNamedArguments($compilationContext);
        $this->releaseHeldVariables($compilationContext);

        /**
         * Temporary variables must be copied if they have more than one reference
         */
        foreach ($this->getMustCheckForCopyVariables() as $checkVariable) {
            $codePrinter->output('zephir_check_temp_parameter(' . $checkVariable . ');');
        }

        $this->addCallStatusOrJump($compilationContext);

        /**
         * We can mark temporary variables generated as idle
         */
        foreach ($this->getTemporalVariables() as $tempVariable) {
            $tempVariable->setIdle(true);
        }

        if ($this->isExpectingReturn()) {
            return new CompiledExpression('variable', $symbolVariable->getRealName(), $expression);
        }

        return new CompiledExpression('null', null, $expression);
    }

    /**
     * @throws Exception
     * @throws ReflectionException
     */
    protected function _callNormal(array $expression, CompilationContext $compilationContext)
    {
        $resolvedName = $this->resolveFunctionName($expression['name'], $compilationContext);
        $funcName     = strtolower($resolvedName);

        if ('array' == $funcName) {
            throw new CompilerException("Cannot use 'array' as a function call", $expression);
        }

        /**
         * Try to optimize function calls using existing optimizers. They all
         * stand in for global functions, so a call that resolved to a
         * namespaced function, such as one shadowing `strtolower()`, is left
         * alone.
         */
        if (!str_contains($funcName, '\\')) {
            $compiledExpr = $this->optimize($funcName, $expression, $this, $compilationContext);
            if (is_object($compiledExpr)) {
                return $compiledExpr;
            }
        }

        $exists = $this->functionExists($funcName, $compilationContext);
        if (!$exists) {
            $compilationContext->logger->warning(
                sprintf('Function "%s" does not exist at compile time', $funcName),
                ['nonexistent-function', $expression]
            );
        }

        /**
         * Reaching this point means no optimizer handled the call, so it will be
         * dispatched by name through the Zend function table at runtime. Report it
         * as an optimization opportunity, once per function name.
         */
        $this->warnMissingOptimizer($funcName, $exists, $expression, $compilationContext);

        /**
         * Static variables can be passed using local variables saving memory if the function is read only
         */
        if ($exists) {
            $readOnly = $this->isReadOnly($funcName, $expression);
        } else {
            $readOnly = false;
        }

        /**
         * Which parameters the callee takes by reference has to be known
         * before the arguments are compiled, not only when markReferences()
         * wraps them: a subscript argument for one of those has to be fetched
         * as a borrowed pointer or the write never reaches the container.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2682
         */
        $this->byReferenceParameters = $this->byReferenceParameterPositions($funcName);

        /**
         * PHP looks a function up before it evaluates the arguments
         * (ZEND_INIT_FCALL_BY_NAME): one that does not exist throws before any
         * of them runs. A function known at compile time is taken to exist,
         * as the extension is built against it.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2788
         */
        if (!$exists && [] !== self::argumentsWithEffects($expression['parameters'] ?? [])) {
            $this->resolveBeforeArguments(
                'FUNCTION',
                '"' . str_replace('\\', '\\\\', $resolvedName) . '", NULL, 0',
                $compilationContext
            );
        }

        /**
         * Resolve parameters
         */
        if (isset($expression['parameters'])) {
            $namedBinding = ['FUNCTION', '"' . str_replace('\\', '\\\\', $resolvedName) . '"'];
            if ($readOnly) {
                $params = $this->getReadOnlyResolvedParams($expression['parameters'], $compilationContext, $expression, $namedBinding);
            } else {
                $params = $this->getResolvedParams($expression['parameters'], $compilationContext, $expression, $namedBinding);
            }
        } else {
            $params = [];
        }

        [$params, $named] = $this->splitNamedArguments($params, $compilationContext);

        /**
         * Some functions receive parameters as references
         * We mark those parameters temporary as references to properly pass them
         */
        $this->markReferences($funcName, $params, $compilationContext, $references, $expression);
        $codePrinter = $compilationContext->codePrinter;

        /**
         * Process the expected symbol to be returned
         */
        $this->processExpectedObservedReturn($compilationContext);

        /**
         * At this point the function will be called in the PHP userland.
         * PHP functions only return zvals, so we need to validate the target variable is also a zval.
         */
        $symbolVariable = $this->getSymbolVariable();
        if ($symbolVariable) {
            $this->checkNotVariable($symbolVariable, $expression);

            /**
             * We don't know the exact dynamic type returned by the method call
             */
            $symbolVariable->setDynamicTypes('undefined');
            $symbol = $compilationContext->backend->getVariableCode($symbolVariable);
        }

        /**
         * Include fcall header
         */
        $compilationContext->headersManager->add('kernel/fcall');

        /**
         * Call functions must grow the stack
         */
        $compilationContext->symbolTable->mustGrownStack(true);

        /**
         * Check if the function can have an inline cache.
         */
        $functionCache = $compilationContext->cacheManager->getFunctionCache();
        $cachePointer  = $functionCache->get($funcName, $compilationContext, $exists);

        /**
         * The lowered name resolves optimizers and the compile time lookups
         * above; the call itself carries the name as it was written, which is
         * the spelling PHP prints when the function turns out not to exist.
         * Its namespace separators are escaped for the C string literal, where
         * `\t` in `Stub\tagged` used to read as a tab (#2731).
         *
         * @see https://github.com/zephir-lang/zephir/issues/2715
         */
        $callName = str_replace('\\', '\\\\', $resolvedName);

        /**
         * Add the last call status to the current symbol table
         */
        $this->addCallStatusFlag($compilationContext);

        if (null !== $named) {
            /**
             * Named arguments go to the engine with no cache (#2824).
             */
            if ($this->isExpectingReturn() && 'return_value' != $symbolVariable->getName() && $this->mustInitSymbolVariable()) {
                $symbolVariable->setMustInitNull(true);
                $symbolVariable->trackVariant($compilationContext);
            }

            $compilationContext->backend->emitCall(
                $this->isExpectingReturn() ? $symbolVariable : null,
                'CALL_FUNCTION_NAMED',
                '"' . $callName . '", ' . $named . (count($params) ? ', ' . implode(', ', $params) : ''),
                $compilationContext
            );
        } elseif (!count($params)) {
            if ($this->isExpectingReturn()) {
                if ('return_value' == $symbolVariable->getName()) {
                    $codePrinter->output(
                        'ZEPHIR_RETURN_CALL_FUNCTION("' . $callName . '", ' . $cachePointer . ');'
                    );
                } else {
                    if ($this->mustInitSymbolVariable()) {
                        $symbolVariable->setMustInitNull(true);
                        $symbolVariable->trackVariant($compilationContext);
                    }
                    $codePrinter->output(
                        'ZEPHIR_CALL_FUNCTION(' . $symbol . ', "' . $callName . '", ' . $cachePointer . ');'
                    );
                }
            } else {
                $codePrinter->output('ZEPHIR_CALL_FUNCTION(NULL, "' . $callName . '", ' . $cachePointer . ');');
            }
        } else {
            if ($this->isExpectingReturn()) {
                if ('return_value' == $symbolVariable->getName()) {
                    $codePrinter->output(
                        strtr('ZEPHIR_RETURN_CALL_FUNCTION(":func", :pointer, :params);', [
                            ':func'    => $callName,
                            ':pointer' => $cachePointer,
                            ':params'  => implode(', ', $params),
                        ])
                    );
                } else {
                    if ($this->mustInitSymbolVariable()) {
                        $symbolVariable->setMustInitNull(true);
                        $symbolVariable->trackVariant($compilationContext);
                    }

                    $codePrinter->output(
                        strtr('ZEPHIR_CALL_FUNCTION(:symbol, ":func", :pointer, :params);', [
                            ':symbol'  => $symbol,
                            ':func'    => $callName,
                            ':pointer' => $cachePointer,
                            ':params'  => implode(', ', $params),
                        ])
                    );
                }
            } else {
                $codePrinter->output(
                    strtr('ZEPHIR_CALL_FUNCTION(NULL, ":func", :pointer, :params);', [
                        ':func'    => $callName,
                        ':pointer' => $cachePointer,
                        ':params'  => implode(', ', $params),
                    ])
                );
            }
        }

        $this->releaseNamedArguments($compilationContext);
        $this->releaseHeldVariables($compilationContext);

        /**
         * Temporary variables must be copied if they have more than one reference
         */
        foreach ($this->getMustCheckForCopyVariables() as $checkVariable) {
            $codePrinter->output('zephir_check_temp_parameter(' . $checkVariable . ');');
        }

        if (is_array($references)) {
            foreach ($references as $reference) {
                $variable = $compilationContext->symbolTable->getVariable($reference, $compilationContext);

                /**
                 * A write-context slot is the storage itself, so it is unwrapped
                 * again rather than released, and only when nothing else kept
                 * the reference. See ZEPHIR_UNREF_WRITE(). Everything else was
                 * wrapped unconditionally by ZEPHIR_MAKE_REF() and is unwrapped
                 * the same way.
                 */
                $unref = $variable->isWriteContextReference() && $variable->isDoublePointer()
                    ? 'ZEPHIR_UNREF_WRITE('
                    : 'ZEPHIR_UNREF(';

                $compilationContext->codePrinter->output(
                    $unref . $compilationContext->backend->getVariableCode($variable) . ');'
                );
            }
        }

        foreach ($this->positionalSuperGlobals as [$superGlobal, $temp]) {
            $compilationContext->backend->assignSuperGlobal($superGlobal, $temp, $compilationContext);
        }
        $this->positionalSuperGlobals = [];

        $this->addCallStatusOrJump($compilationContext);

        /**
         * We can mark temporary variables generated as idle
         */
        foreach ($this->getTemporalVariables() as $tempVariable) {
            $tempVariable->setIdle(true);
        }

        if ($this->isExpectingReturn()) {
            return new CompiledExpression('variable', $symbolVariable->getRealName(), $expression);
        }

        return new CompiledExpression('null', null, $expression);
    }

    /**
     * This method gets the reflection of a function
     * to check if any of their parameters are passed by reference
     * Built-in functions rarely change the parameters if they aren't passed by reference.
     *
     * @throws CompilerException
     */
    protected function isReadOnly($funcName, array $expression): bool
    {
        if ($this->isBuiltInFunction($funcName)) {
            return false;
        }

        /**
         * These functions are supposed to be read-only, but they change parameters ref-count
         */
        switch ($funcName) {
            case 'min':
            case 'max':
            case 'array_fill':
            case 'array_pad':
            case 'call_user_func':
            case 'call_user_func_array':
                return false;
        }

        $reflector = $this->getReflector($funcName);
        if (!$reflector instanceof ReflectionFunction) {
            return false;
        }

        $messageFormat = "The number of parameters passed is lesser than the number of required parameters by '%s'";

        if (isset($expression['parameters'])) {
            /**
             * Check if the number of parameters.
             */
            $numberParameters = count($expression['parameters']);
            if (
                'unpack' == $funcName &&
                (
                    0 == version_compare(PHP_VERSION, '7.1.0') ||
                    0 == version_compare(PHP_VERSION, '7.1.1')
                )
            ) {
                if ($numberParameters < 2) {
                    throw new CompilerException(sprintf($messageFormat, $funcName), $expression);
                }
            } else {
                if ($numberParameters < $reflector->getNumberOfRequiredParameters()) {
                    throw new CompilerException(sprintf($messageFormat, $funcName), $expression);
                }
            }
        } else {
            if ($reflector->getNumberOfRequiredParameters() > 0) {
                throw new CompilerException(sprintf($messageFormat, $funcName), $expression);
            }
        }

        if ($reflector->getNumberOfParameters() > 0) {
            foreach ($reflector->getParameters() as $parameter) {
                if ($parameter->isPassedByReference()) {
                    return false;
                }
            }
        }

        return true;
    }

    /**
     * Positions of the parameters this function takes by reference.
     *
     * Mirrors the conditions markReferences() applies, so the two cannot
     * disagree about which argument is a reference.
     *
     * @return array<int, true>
     */
    protected function byReferenceParameterPositions(string $funcName): array
    {
        if ($this->isBuiltInFunction($funcName)) {
            return [];
        }

        $reflector = $this->getReflector($funcName);
        if (null === $reflector) {
            return [];
        }

        $positions = [];
        foreach ($reflector->getParameters() as $position => $parameter) {
            if ($parameter->isPassedByReference()) {
                $positions[$position] = true;
            }
        }

        return $positions;
    }

    /**
     * Once the function processes the parameters we should mark
     * specific parameters to be passed by reference.
     *
     * @param string             $funcName
     * @param array              $parameters
     * @param CompilationContext $compilationContext
     * @param array              $references
     * @param array              $expression
     */
    protected function markReferences(
        $funcName,
        &$parameters,
        CompilationContext $compilationContext,
        &$references,
        $expression
    ): void {
        if ($this->isBuiltInFunction($funcName)) {
            return;
        }

        $reflector = $this->getReflector($funcName);
        if ($reflector) {
            $numberParameters = count($parameters);
            if ($numberParameters > 0) {
                $n              = 1;
                $funcParameters = $reflector->getParameters();
                foreach ($funcParameters as $parameter) {
                    if ($numberParameters >= $n) {
                        if ($parameter->isPassedByReference()) {
                            /**
                             * The emitted argument, reduced to the name the
                             * symbol table knows. Kept local: writing it back
                             * would strip the `&` off the argument the call is
                             * built from.
                             */
                            $argument = $parameters[$n - 1];
                            /* TODO hack, fix this better */
                            if ('&' === $argument[0]) {
                                $argument = substr($argument, 1);
                            }

                            /**
                             * A `use (&x)` capture is already a zend_reference,
                             * and its arguments are emitted as the slot behind
                             * it. Pass the reference itself instead: the callee
                             * then writes into the slot the closure shares.
                             * Wrapping it again would nest a reference inside
                             * the shared one, and unwrapping it afterwards
                             * would tear the sharing down.
                             *
                             * A local declared in a nested block is `x$$N`.
                             *
                             * @see https://github.com/zephir-lang/zephir/issues/2668
                             * @see https://github.com/zephir-lang/zephir/issues/2772
                             */
                            if (preg_match('/^Z_REFVAL_P\(&([a-zA-Z0-9_$]+)\)$/', $argument, $slot)) {
                                $captured = $compilationContext->symbolTable->getVariable($slot[1]);
                                if ($captured) {
                                    $captured->increaseMutates();
                                    $captured->setDynamicTypes('undefined');
                                    $parameters[$n - 1] = '&' . $slot[1];
                                }

                                continue;
                            }

                            if (!preg_match('/^[a-zA-Z0-9$_]+$/', $argument)) {
                                $compilationContext->logger->warning(
                                    'Cannot mark complex expression as reference',
                                    ['invalid-reference', $expression]
                                );
                                continue;
                            }

                            /**
                             * The callee writes through the reference, so this is
                             * a write however much it reads like a read here.
                             * Without the record the variable looks
                             * never-assigned to the compiler.
                             *
                             * @see https://github.com/zephir-lang/zephir/issues/2654
                             */
                            $variable = $compilationContext->symbolTable->getVariable($argument);
                            if ($variable && $variable->isSuperGlobal()) {
                                $temp                         = $this->passSuperGlobalByReference(
                                    $variable,
                                    $compilationContext
                                );
                                $this->positionalSuperGlobals[] = [$variable, $temp];
                                $variable                     = $temp;
                                $argument                     = $temp->getName();
                                $parameters[$n - 1]           = $compilationContext->backend->getVariableCode($temp);
                            }

                            if ($variable) {
                                $variable->increaseMutates();
                                $variable->setDynamicTypes('undefined');
                                $referenceSymbol = $compilationContext->backend->getVariableCode($variable);

                                if ($variable->isWriteContextReference()) {
                                    /**
                                     * A subscript fetched in write context comes
                                     * back as a reference into a native array
                                     * container, and as the owned offsetGet()
                                     * result for an ArrayAccess one, so only the
                                     * second needs wrapping.
                                     *
                                     * Only a slot is registered for the unwrap.
                                     * A value fetched out of a container is not:
                                     * the reference there belongs to the
                                     * container as much as to the argument, and
                                     * ZVAL_UNREF() would efree what it is still
                                     * pointing at.
                                     *
                                     * @see https://github.com/zephir-lang/zephir/issues/2682
                                     * @see https://github.com/zephir-lang/zephir/issues/2691
                                     */
                                    $compilationContext->codePrinter->output(
                                        'ZEPHIR_MAKE_WRITE_REF(' . $referenceSymbol . ');'
                                    );

                                    if ($variable->isDoublePointer()) {
                                        $references[] = $argument;
                                    }
                                } else {
                                    $this->observeLocal($referenceSymbol, $compilationContext);
                                    $compilationContext->codePrinter->output(
                                        'ZEPHIR_MAKE_REF(' . $referenceSymbol . ');'
                                    );
                                    $references[] = $argument;
                                }
                            }
                        }
                    }
                    ++$n;
                }
            }
        }
    }

    /**
     * Tries to find specific a specialized optimizer for function calls.
     *
     * @param string             $funcName
     * @param array              $expression
     * @param Call               $call
     * @param CompilationContext $compilationContext
     *
     * @return bool|mixed
     *
     * @throws Exception
     */
    protected function optimize(string $funcName, array $expression, Call $call, CompilationContext $compilationContext)
    {
        $optimizer = $this->resolveOptimizer($funcName);
        if (!$optimizer) {
            return false;
        }

        /**
         * An optimizer reads its arguments by position, so a call naming them
         * is left to the engine, which binds them by name. A function only
         * Zephir provides has no parameter names to bind them to (#2824).
         */
        if (self::hasNamedArgument($expression) && !$optimizer instanceof CallUserFuncOptimizer) {
            if ($this->isBuiltInFunction($funcName) || !function_exists($funcName)) {
                throw new CompilerException(
                    'Named arguments cannot be passed to the built-in function ' . $funcName . '()',
                    $expression
                );
            }

            return false;
        }

        return $optimizer->optimize($expression, $call, $compilationContext);
    }

    /**
     * Whether the call passes any argument by name.
     */
    public static function hasNamedArgument(array $expression): bool
    {
        foreach ($expression['parameters'] ?? [] as $parameter) {
            if (isset($parameter['name'])) {
                return true;
            }
        }

        return false;
    }

    /**
     * Reports a call that falls back to a runtime PHP function call.
     *
     * Deliberately not gated on whether an optimizer *file* exists: an optimizer may
     * decline call forms it does not handle, and those calls are precisely the ones a
     * reader cannot spot in the source. Any call reaching here has already failed to
     * be optimized, whatever the reason.
     *
     * @throws Exception
     */
    private function warnMissingOptimizer(
        string $funcName,
        bool $exists,
        array $expression,
        CompilationContext $compilationContext,
    ): void {
        $compiler = $compilationContext->compiler;

        // A function that does not exist is already reported as nonexistent-function,
        // and a Zephir built-in is never dispatched through the function table.
        if (null === $compiler || !$exists || $this->isBuiltInFunction($funcName)) {
            return;
        }

        // Functions written in Zephir are compiled into the extension; no optimizer
        // can exist for them.
        if ($this->isUserlandZephirFunction($funcName, $compilationContext)) {
            return;
        }

        if (isset($compiler->reportedMissingOptimizers[$funcName])) {
            return;
        }

        $compiler->reportedMissingOptimizers[$funcName] = true;

        $message = $this->hasOptimizer($funcName)
            ? 'Call to "%s" is not optimized: its optimizer does not handle this call form, '
              . 'so the call is dispatched through the Zend function table at runtime'
            : 'Function "%s" has no Zephir optimizer, so the call is dispatched through '
              . 'the Zend function table at runtime';

        $compilationContext->logger->warning(
            sprintf($message, $funcName),
            ['missing-optimizer', $expression]
        );
    }

    /**
     * The function a call names, resolved the way PHP resolves it.
     *
     * `\A\b` names `A\b`, and `A\b` is relative to the use aliases or the
     * current namespace. An unqualified name is the current namespace's
     * function when this extension defines one, and the global function
     * otherwise. Every form used to be called by its bare spelling, which
     * reached the global function table and failed (#2731).
     *
     * PHP picks that last fallback at run time, so a namespaced function
     * defined outside the extension is not seen here.
     */
    private function resolveFunctionName(string $name, CompilationContext $context): string
    {
        $namespace = $this->callerNamespace($context);

        if (str_contains($name, '\\')) {
            return Name::fetchFQN($name, $namespace, $context->currentAliasManager());
        }

        if ('' !== $namespace && $this->isDefinedFunction($namespace, $name, $context)) {
            return $namespace . '\\' . $name;
        }

        return $name;
    }

    /**
     * The namespace an unqualified call resolves against. A global function
     * is declared before the namespace statement, so its body is in none.
     */
    private function callerNamespace(CompilationContext $context): string
    {
        $current = $context->currentMethod;

        if ($current instanceof FunctionDefinition) {
            return $current->isGlobal() ? '' : $current->getNamespace();
        }

        return isset($context->classDefinition) ? $context->currentNamespace() : '';
    }

    /**
     * Whether this extension defines `<namespace>\<name>`, keyed the way
     * Compiler::addFunction() registers it.
     */
    private function isDefinedFunction(string $namespace, string $name, CompilationContext $context): bool
    {
        $key = strtolower('f_' . str_replace('\\', '_', $namespace) . '_' . $name);

        return isset($context->compiler->functionDefinitions[$key]);
    }

    /**
     * Finds the specialized optimizer for a function, if one exists.
     *
     * Resolution is by filename convention only: `Name::camelize($funcName) . 'Optimizer.php'`
     * in any registered optimizer directory.
     *
     * @throws Exception
     */
    private function resolveOptimizer(string $funcName): OptimizerAbstract|false
    {
        if (isset(self::$optimizers[$funcName])) {
            return self::$optimizers[$funcName];
        }

        $optimizer            = false;
        $camelizeFunctionName = Name::camelize($funcName);

        /**
         * Check every optimizer directory for an optimizer
         */
        foreach (self::$optimizerDirectories as $directory) {
            $path      = $directory . DIRECTORY_SEPARATOR . $camelizeFunctionName . 'Optimizer.php';
            $className = 'Zephir\Optimizers\FunctionCall\\' . $camelizeFunctionName . 'Optimizer';

            if (file_exists($path)) {
                if (!class_exists($className, false)) {
                    require_once $path;
                }

                if (!class_exists($className, false)) {
                    throw new Exception("Class {$className} cannot be loaded");
                }

                $optimizer = new $className();

                if (!($optimizer instanceof OptimizerAbstract)) {
                    throw new Exception("Class {$className} must be instance of OptimizerAbstract");
                }

                break;
            }
        }

        /**
         * Optimizer directories are registered inside Compiler::generate(), so a lookup
         * can happen before any directory is known. Caching that miss would hide every
         * optimizer for the rest of the process.
         */
        if ([] !== self::$optimizerDirectories) {
            self::$optimizers[$funcName] = $optimizer;
        }

        return $optimizer;
    }
}
