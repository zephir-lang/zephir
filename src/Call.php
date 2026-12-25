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
use ReflectionFunctionAbstract;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Method\Method;
use Zephir\Class\Method\Parameters;
use Zephir\Detectors\ReadDetector;
use Zephir\Detectors\ReferenceDetector;
use Zephir\Exception\CompilerException;
use Zephir\Expression\Closure;
use Zephir\Expression\EvaluationOrder;
use Zephir\Expression\Reference;
use Zephir\Types\Types;
use Zephir\Variable\Variable;

use function array_filter;
use function array_keys;
use function array_merge;
use function array_slice;
use function array_values;
use function count;
use function implode;
use function in_array;
use function is_array;
use function is_object;
use function ltrim;
use function preg_match;
use function sprintf;

/**
 * Base class for common functionality in functions/calls
 */
class Call
{
    /**
     * Argument expressions PHP evaluates without a side effect.
     */
    public const PURE_ARGUMENT_TYPES = [
        'null',
        'int',
        'integer',
        'long',
        'double',
        'bool',
        'string',
        'istring',
        'char',
        'empty-array',
        'variable',
    ];

    /**
     * Call expression.
     */
    protected ?Expression $expression = null;

    /**
     * Variables a call holds from before its arguments, released once it has
     * run, see holdAcrossArguments().
     *
     * @var Variable[]
     */
    protected array $heldVariables = [];

    protected bool $isExpecting = false;

    protected array $mustCheckForCopy = [];

    protected bool $mustInit = false;

    /**
     * @var mixed|null
     */
    protected $reflection;
    /**
     * The arguments, by the order written, that are passed by reference: the
     * callee is known and takes them so, or the call says `&x`. Known before
     * the arguments are resolved, because a subscript argument has to be
     * fetched differently for one.
     *
     * @var array<int, bool> whether the callee takes no value there
     */
    protected array $byReferenceArguments = [];

    /**
     * What passByReference() wrapped for the call, unwrapped once it is made:
     * a temporary, which lets go of the reference, or a variable of its own,
     * which keeps the value.
     *
     * @var list<array{0: Variable, 1: bool}>
     */
    private array $passedReferences = [];

    /**
     * The argument nodes, without the `&` of `f(&x)`.
     */
    private array $arguments = [];

    /**
     * The name of each argument in the order written, null for a positional
     * one.
     *
     * @var array<int, ?string>
     */
    protected array $argumentNames = [];

    /**
     * The array the named arguments are passed in, released after the call.
     */
    protected ?Variable $namedArguments = null;

    /**
     * Superglobals passed by reference, each with the temporary passed in its
     * place, see passSuperGlobalByReference().
     *
     * @var list<array{0: Variable, 1: Variable}>
     */
    private array $passedSuperGlobals = [];

    protected array $resolvedDynamicTypes = [];

    protected array $resolvedParams = [];

    protected array $resolvedTypes = [];

    protected ?Variable $symbolVariable = null;

    /**
     * Whether the call is emitted in a block of its own, whose
     * `zephir_call_flags` has it keep the reference it may return.
     */
    private bool $keepsReturnedReference = false;

    /**
     * Where the temporaries of the receiver, and after it those of the
     * arguments, start.
     *
     * @see Temporaries::mark()
     */
    private int $receiverMark  = 0;
    private int $argumentsMark = 0;

    /**
     * The variable the call puts its result in.
     */
    private ?Variable $result = null;

    /**
     * Whether a destructor may have thrown since the call returned.
     */
    private bool $hasReleasedTemporaries = false;

    protected array $temporalVariables = [];

    /**
     * Add the last-call-status flag to the current symbol table.
     */
    public function addCallStatusFlag(CompilationContext $compilationContext): void
    {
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
    }

    /**
     * Checks the last call status or make a label jump to the next catch block.
     *
     * Both zephir_check_call_status() and zephir_check_call_status_or_jump()
     * use ZEPHIR_MM_RESTORE() in their failure path, which requires
     * ZEPHIR_METHOD_GLOBALS_PTR to be declared. Force memory-grow so the
     * variable is always present.
     */
    public function addCallStatusOrJump(CompilationContext $compilationContext): void
    {
        $compilationContext->headersManager->add('kernel/fcall');
        $compilationContext->symbolTable->mustGrownStack(true);

        if ($compilationContext->insideTryCatch) {
            $compilationContext->codePrinter->output(
                'zephir_check_call_status_or_jump(try_end_' . $compilationContext->currentTryCatch . ');'
            );
        } else {
            $compilationContext->codePrinter->output('zephir_check_call_status();');
        }

        if ($this->hasReleasedTemporaries) {
            $this->hasReleasedTemporaries = false;
            $compilationContext->emitExceptionCheck();
        }
    }

    /**
     * The arguments whose evaluation can be observed: anything but a literal
     * or a variable, which PHP reads without a side effect.
     *
     * @return list<array>
     */
    public static function argumentsWithEffects(array $parameters): array
    {
        $arguments = [];
        foreach ($parameters as $parameter) {
            $argument = $parameter['parameter'] ?? null;
            if (!is_array($argument) || in_array($argument['type'], self::PURE_ARGUMENT_TYPES, true)) {
                continue;
            }

            $arguments[] = $argument;
        }

        return $arguments;
    }

    /**
     * Whether evaluating the arguments may assign the variable `$name`, or an
     * element of it: a `fetch` into it, and a call that takes either by
     * reference.
     */
    private static function argumentsMayAssign(array $node, string $name, KnownCallee $knownCallee): bool
    {
        $type = $node['type'] ?? null;

        if ('fetch' === $type && self::isVariableNamed($node['left'] ?? null, $name)) {
            return true;
        }

        if (in_array($type, ReferenceDetector::CALLS, true) && $knownCallee->mayAssignArgument($node, $name)) {
            return true;
        }

        foreach ($node as $child) {
            if (is_array($child) && self::argumentsMayAssign($child, $name, $knownCallee)) {
                return true;
            }
        }

        return false;
    }

    /**
     * Notes where the temporaries of the receiver start, and until
     * startArguments() those of the arguments.
     */
    protected function startCall(CompilationContext $context): void
    {
        $this->receiverMark = $this->argumentsMark = $context->symbolTable->temporaries()->mark();
    }

    protected function startArguments(CompilationContext $context): void
    {
        $this->argumentsMark = $context->symbolTable->temporaries()->mark();
    }

    /**
     * Emits the step that resolves a call before its arguments are evaluated:
     * `ZEPHIR_RESOLVE_<macro>(<target>)`, the counterpart of the call macro of
     * the same name, which throws PHP's Error for a call that cannot be made,
     * as PHP's INIT opcodes do before any argument runs. Only a call whose
     * arguments can be observed needs it.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2788
     */
    public function resolveBeforeArguments(string $macro, string $target, CompilationContext $context): void
    {
        $context->headersManager->add('kernel/fcall');
        $this->addCallStatusFlag($context);
        $context->codePrinter->output('ZEPHIR_RESOLVE_' . $macro . '(' . $target . ');');
        $this->addCallStatusOrJump($context);
    }

    /**
     * Emits the check that the named argument just evaluated binds, before
     * the arguments after it run: PHP binds each named argument when it is
     * sent (zend_handle_named_arg()), so a name no parameter has, or one
     * naming a parameter an argument passed by position filled, throws
     * there. Only needed when an argument after it can be observed; otherwise
     * the call itself throws the same.
     *
     * @param array{0: string, 1: string} $namedBinding the call family of the
     *        *_NAMED call that follows, and its leading arguments
     *
     * @see https://github.com/zephir-lang/zephir/issues/2847
     */
    private function bindNamedArgument(
        array $namedBinding,
        int $positional,
        string $name,
        CompilationContext $context
    ): void {
        [$family, $target] = $namedBinding;

        $context->headersManager->add('kernel/fcall');
        $this->addCallStatusFlag($context);
        $context->codePrinter->output(
            'ZEPHIR_BIND_NAMED_' . $family . '(' . $target . ', ' . $positional . ', "' . $name . '");'
        );
        $this->addCallStatusOrJump($context);
    }

    /**
     * The variable a call reads once its arguments have run, held from before
     * them where they may change it: PHP holds the object, the method name or
     * the callable from the moment it looks the call up, so an argument that
     * assigns the variable changes nothing for the call. A variable a closure
     * of the method captures by reference may change in any call; any other
     * only through the arguments themselves (argumentsMayAssign()). `this`
     * never changes. Only a zval is held; a native variable is read when the
     * call is made.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2788
     */
    protected function holdAcrossArguments(Variable $variable, array $parameters, CompilationContext $context): Variable
    {
        if (
            'this' === $variable->getRealName()
            || !in_array($variable->getType(), ['variable', 'mixed', 'array', 'string'], true)
            || (!$variable->isClosureReference() && !self::argumentsMayAssign(
                $parameters,
                $variable->getRealName(),
                $context->currentMethod?->knownCallee($context) ?? new KnownCallee($context)
            ))
        ) {
            return $variable;
        }

        $held = $context->symbolTable->getTempVariableForWrite('variable', $context);
        $held->setDynamicTypes('variable');
        $context->backend->copyOnWrite($held, $variable, $context);
        $this->heldVariables[] = $held;

        return $held;
    }

    /**
     * Releases what the call held across its arguments as soon as it has run,
     * where PHP releases it.
     */
    protected function releaseHeldVariables(CompilationContext $context): void
    {
        foreach ($this->heldVariables as $held) {
            if ($context->symbolTable->temporaries()->isLive($held)) {
                $context->codePrinter->output('ZEPHIR_INIT_NVAR(' . $context->backend->getVariableCode($held) . ');');
            }
            $held->setIdle(true);
        }

        $this->heldVariables = [];
    }

    /**
     * The position of the last argument that may run code, -1 when there is
     * none. A literal or a variable runs none, nor does a read of a property
     * `this` declares and the calling code can reach, which never goes to
     * `__get()`.
     */
    private function lastArgumentRunningCode(array $parameters, CompilationContext $context): int
    {
        $last = -1;
        foreach ($parameters as $written => $parameter) {
            $argument = $parameter['parameter'] ?? null;
            if (
                is_array($argument)
                && [] !== self::argumentsWithEffects([$parameter])
                && !EvaluationOrder::readsDeclaredProperty($argument, $context)
            ) {
                $last = $written;
            }
        }

        return $last;
    }

    /**
     * An argument passing a variable the arguments after it may assign, held
     * in a variable of its own until the call has run.
     */
    private function holdArgument(
        CompiledExpression $argument,
        array $laterParameters,
        CompilationContext $context
    ): CompiledExpression {
        if ('variable' !== $argument->getType() || !$context->symbolTable->hasVariable($argument->getCode())) {
            return $argument;
        }

        $variable = $context->symbolTable->getVariable($argument->getCode());
        $held     = $this->holdAcrossArguments($variable, $laterParameters, $context);
        if ($held === $variable) {
            return $argument;
        }

        return new CompiledExpression('variable', $held->getName(), $argument->getOriginal());
    }

    private static function isVariableNamed(mixed $node, string $name): bool
    {
        return is_array($node) && 'variable' === ($node['type'] ?? null) && $name === ($node['value'] ?? null);
    }

    /**
     * Checks if temporary parameters must be copied or not.
     */
    public function checkTempParameters(CompilationContext $compilationContext): void
    {
        $compilationContext->headersManager->add('kernel/fcall');
        foreach ($this->getMustCheckForCopyVariables() as $checkVariable) {
            $compilationContext->codePrinter->output('zephir_check_temp_parameter(' . $checkVariable . ');');
        }
    }

    /**
     * Parameters to check if they must be copied.
     */
    public function getMustCheckForCopyVariables(): array
    {
        return $this->mustCheckForCopy;
    }

    /**
     * Resolve parameters using zvals in the stack and without allocating memory for constants.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function getReadOnlyResolvedParams(
        array $parameters,
        CompilationContext $compilationContext,
        array $expression,
        ?array $namedBinding = null,
    ): array {
        $codePrinter = $compilationContext->codePrinter;
        $exprParams  = $this->getResolvedParamsAsExpr($parameters, $compilationContext, $expression, true, $namedBinding);

        $params       = [];
        $types        = [];
        $dynamicTypes = [];

        foreach ($exprParams as $compiledExpression) {
            $expression = $compiledExpression->getOriginal();
            switch ($compiledExpression->getType()) {
                case 'null':
                    $params[]       = $compilationContext->backend->resolveValue('null', $compilationContext);
                    $types[]        = 'null';
                    $dynamicTypes[] = 'null';
                    break;

                case 'int':
                case 'uint':
                case 'long':
                    $parameterVariable = $compilationContext->backend->getScalarTempVariable(
                        'variable',
                        $compilationContext
                    );
                    $compilationContext->backend->assignLong(
                        $parameterVariable,
                        $compiledExpression->getCode(),
                        $compilationContext
                    );
                    $this->temporalVariables[] = $parameterVariable;
                    $params[]                  = '&' . $parameterVariable->getName();
                    $types[]                   = $parameterVariable->getType();
                    $dynamicTypes[]            = $parameterVariable->getType();
                    break;

                case 'char':
                case 'uchar':
                case 'ulong':
                case 'string':
                case 'istring':
                    $parameterVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                        'variable',
                        $compilationContext,
                        $expression
                    );

                    $compilationContext->backend->assignString(
                        $parameterVariable,
                        Name::addSlashes($compiledExpression->getCode()),
                        $compilationContext
                    );

                    $this->temporalVariables[] = $parameterVariable;
                    $params[]                  = '&' . $parameterVariable->getName();
                    $types[]                   = $parameterVariable->getType();
                    $dynamicTypes[]            = $parameterVariable->getType();
                    break;

                case 'double':
                    $parameterVariable = $compilationContext->backend->getScalarTempVariable(
                        'variable',
                        $compilationContext
                    );
                    $codePrinter->output(
                        'ZVAL_DOUBLE(&' . $parameterVariable->getName() . ', ' . $compiledExpression->getCode() . ');'
                    );
                    $this->temporalVariables[] = $parameterVariable;
                    $params[]                  = '&' . $parameterVariable->getName();
                    $types[]                   = $parameterVariable->getType();
                    $dynamicTypes[]            = $parameterVariable->getType();
                    break;

                case 'bool':
                    $booleanCode = $compiledExpression->getBooleanCode();
                    if ('1' === $booleanCode || '0' === $booleanCode) {
                        $params[] = $compilationContext->backend->resolveValue(
                            '1' === $booleanCode ? 'true' : 'false',
                            $compilationContext
                        );
                    } else {
                        // A computed bool, such as a comparison, is boxed like any other scalar (#2771).
                        $parameterVariable = $compilationContext->backend->getScalarTempVariable(
                            'variable',
                            $compilationContext
                        );
                        $compilationContext->backend->assignBool(
                            $parameterVariable,
                            $booleanCode,
                            $compilationContext
                        );
                        $this->temporalVariables[] = $parameterVariable;
                        $params[]                  = '&' . $parameterVariable->getName();
                    }
                    $types[]        = 'bool';
                    $dynamicTypes[] = 'bool';
                    break;

                case 'array':
                    $parameterVariable = $compilationContext->symbolTable->getVariableForRead(
                        $compiledExpression->getCode(),
                        $compilationContext,
                        $expression
                    );
                    $params[]          = $compilationContext->backend->getVariableCode($parameterVariable);
                    $types[]           = $parameterVariable->getType();
                    $dynamicTypes[]    = $parameterVariable->getType();
                    break;

                case 'variable':
                    $parameterVariable = $compilationContext->symbolTable->getVariableForRead(
                        $compiledExpression->getCode(),
                        $compilationContext,
                        $expression
                    );
                    switch ($parameterVariable->getType()) {
                        case 'int':
                        case 'uint':
                        case 'long':
                        case 'ulong':
                            $parameterTempVariable = $compilationContext->backend->getScalarTempVariable(
                                'variable',
                                $compilationContext
                            );
                            $codePrinter->output(
                                'ZVAL_LONG(&' . $parameterTempVariable->getName() . ', ' . $compiledExpression->getCode(
                                ) . ');'
                            );
                            $params[]                  = '&' . $parameterTempVariable->getName();
                            $types[]                   = $parameterTempVariable->getType();
                            $dynamicTypes[]            = $parameterTempVariable->getType();
                            $this->temporalVariables[] = $parameterTempVariable;
                            break;

                        case 'char':
                        case 'uchar':
                            $parameterVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                                'variable',
                                $compilationContext,
                                $expression
                            );
                            $compilationContext->backend->assignChar(
                                $parameterVariable,
                                $compiledExpression->getCode(),
                                $compilationContext
                            );

                            $this->temporalVariables[] = $parameterVariable;
                            $params[]                  = '&' . $parameterVariable->getName();
                            $types[]                   = $parameterVariable->getType();
                            $dynamicTypes[]            = $parameterVariable->getType();
                            break;

                        case 'double':
                            $parameterTempVariable = $compilationContext->backend->getScalarTempVariable(
                                'variable',
                                $compilationContext
                            );
                            $codePrinter->output(
                                'ZVAL_DOUBLE(&' . $parameterTempVariable->getName(
                                ) . ', ' . $compiledExpression->getCode() . ');'
                            );
                            $params[]                  = '&' . $parameterTempVariable->getName();
                            $types[]                   = $parameterTempVariable->getType();
                            $dynamicTypes[]            = $parameterTempVariable->getType();
                            $this->temporalVariables[] = $parameterTempVariable;
                            break;

                        case 'bool':
                            $parameterTempVariable = $compilationContext->backend->getScalarTempVariable(
                                'variable',
                                $compilationContext
                            );
                            $compilationContext->backend->assignBool(
                                $parameterTempVariable,
                                '(' . $parameterVariable->getName() . ' ? 1 : 0)',
                                $compilationContext
                            );
                            $params[]       = $compilationContext->backend->getVariableCode($parameterTempVariable);
                            $dynamicTypes[] = $parameterTempVariable->getType();
                            $types[]        = $parameterTempVariable->getType();
                            break;

                        case 'string':
                        case 'variable':
                        case 'mixed':
                        case 'array':
                            $params[]       = $compilationContext->backend->getVariableCode($parameterVariable);
                            $dynamicTypes[] = $parameterVariable->getType();
                            $types[]        = $parameterVariable->getType();
                            break;

                        default:
                            throw CompilerException::cannotUseVariableTypeAs(
                                $parameterVariable,
                                'as parameter',
                                $expression
                            );
                    }
                    break;

                default:
                    throw CompilerException::cannotUseValueTypeAs(
                        $compiledExpression,
                        'parameter',
                        $expression
                    );
            }
        }

        $this->resolvedTypes        = $types;
        $this->resolvedDynamicTypes = $dynamicTypes;

        return $params;
    }

    /**
     * Return resolved parameter dynamic types.
     */
    public function getResolvedDynamicTypes(): array
    {
        return $this->resolvedDynamicTypes;
    }

    /**
     * Resolve parameters getting aware that the target function/method could retain or change
     * the parameters.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function getResolvedParams(
        array $parameters,
        CompilationContext $compilationContext,
        array $expression,
        ?array $namedBinding = null,
    ): array {
        $codePrinter = $compilationContext->codePrinter;
        $exprParams  = $this->getResolvedParamsAsExpr($parameters, $compilationContext, $expression, false, $namedBinding);

        $params       = [];
        $types        = [];
        $dynamicTypes = [];
        $mustCheck    = [];
        foreach ($exprParams as $compiledExpression) {
            $expression = $compiledExpression->getOriginal();
            switch ($compiledExpression->getType()) {
                case 'null':
                    $parameterVariable = $compilationContext->backend->getScalarTempVariable(
                        'variable',
                        $compilationContext
                    );
                    $params[]          = $compilationContext->backend->getVariableCode($parameterVariable);
                    $compilationContext->backend->assignNull($parameterVariable, $compilationContext);
                    $this->temporalVariables[] = $parameterVariable;
                    $types[]                   = $compiledExpression->getType();
                    $dynamicTypes[]            = $compiledExpression->getType();
                    break;

                case 'int':
                case 'uint':
                case 'long':
                    $parameterVariable = $compilationContext->backend->getScalarTempVariable(
                        'variable',
                        $compilationContext
                    );
                    $params[]          = $compilationContext->backend->getVariableCode($parameterVariable);
                    $compilationContext->backend->assignLong(
                        $parameterVariable,
                        $compiledExpression->getCode(),
                        $compilationContext
                    );
                    $this->temporalVariables[] = $parameterVariable;
                    $types[]                   = $compiledExpression->getType();
                    $dynamicTypes[]            = $compiledExpression->getType();
                    break;

                case 'double':
                    $parameterVariable = $compilationContext->backend->getScalarTempVariable(
                        'variable',
                        $compilationContext
                    );
                    $params[]          = $compilationContext->backend->getVariableCode($parameterVariable);
                    $compilationContext->backend->assignDouble(
                        $parameterVariable,
                        $compiledExpression->getCode(),
                        $compilationContext
                    );
                    $this->temporalVariables[] = $parameterVariable;
                    $types[]                   = $compiledExpression->getType();
                    break;

                case 'bool':
                    $value = $compiledExpression->getCode();
                    if ('true' == $value) {
                        $value = '1';
                    } elseif ('false' == $value) {
                        $value = '0';
                    }
                    $parameterVariable = $compilationContext->backend->getScalarTempVariable(
                        'variable',
                        $compilationContext
                    );
                    $params[]          = $compilationContext->backend->getVariableCode($parameterVariable);
                    $compilationContext->backend->assignBool($parameterVariable, $value, $compilationContext);

                    $this->temporalVariables[] = $parameterVariable;
                    $types[]                   = $compiledExpression->getType();
                    $dynamicTypes[]            = $compiledExpression->getType();
                    break;

                case 'char':
                case 'uchar':
                case 'ulong':
                case 'string':
                case 'istring':
                    $parameterVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                        'variable',
                        $compilationContext,
                        $expression
                    );

                    $compilationContext->backend->assignString(
                        $parameterVariable,
                        Name::addSlashes($compiledExpression->getCode()),
                        $compilationContext
                    );

                    $this->temporalVariables[] = $parameterVariable;
                    $params[]                  = $compilationContext->backend->getVariableCode($parameterVariable);
                    $types[]                   = $compiledExpression->getType();
                    $dynamicTypes[]            = $compiledExpression->getType();
                    break;

                case 'array':
                    $parameterVariable = $compilationContext->symbolTable->getVariableForRead(
                        $compiledExpression->getCode(),
                        $compilationContext,
                        $expression
                    );
                    $params[]          = $compilationContext->backend->getVariableCode($parameterVariable);
                    $types[]           = $compiledExpression->getType();
                    $dynamicTypes[]    = $compiledExpression->getType();
                    break;

                case 'variable':
                    $parameterVariable = $compilationContext->symbolTable->getVariableForRead(
                        $compiledExpression->getCode(),
                        $compilationContext,
                        $expression
                    );
                    switch ($parameterVariable->getType()) {
                        case 'int':
                        case 'uint':
                        case 'long':
                            /* ulong must be stored in string */
                        case 'ulong':
                            $parameterTempVariable = $compilationContext->backend->getScalarTempVariable(
                                'variable',
                                $compilationContext
                            );
                            $params[]              = $compilationContext->backend->getVariableCode(
                                $parameterTempVariable
                            );
                            $compilationContext->backend->assignLong(
                                $parameterTempVariable,
                                $parameterVariable,
                                $compilationContext
                            );
                            $this->temporalVariables[] = $parameterTempVariable;
                            $types[]                   = $parameterVariable->getType();
                            $dynamicTypes[]            = $parameterVariable->getType();
                            break;

                        case 'double':
                            $parameterTempVariable = $compilationContext->backend->getScalarTempVariable(
                                'variable',
                                $compilationContext
                            );
                            $compilationContext->backend->assignDouble(
                                $parameterTempVariable,
                                $parameterVariable,
                                $compilationContext
                            );
                            $params[]                  = $compilationContext->backend->getVariableCode(
                                $parameterTempVariable
                            );
                            $this->temporalVariables[] = $parameterTempVariable;
                            $types[]                   = $parameterVariable->getType();
                            $dynamicTypes[]            = $parameterVariable->getType();
                            break;

                        case 'char':
                        case 'uchar':
                            $parameterTempVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                                'variable',
                                $compilationContext,
                                $expression
                            );
                            // A C char is a single byte; wrap it into a length-1 zend_string
                            // so the call site receives a zval and the callee can re-extract
                            // the byte via zephir_get_charval().
                            $compilationContext->backend->assignChar(
                                $parameterTempVariable,
                                $parameterVariable,
                                $compilationContext
                            );

                            $this->temporalVariables[] = $parameterTempVariable;
                            $params[]                  = '&' . $parameterTempVariable->getName();
                            $types[]                   = $parameterVariable->getType();
                            $dynamicTypes[]            = $parameterVariable->getType();
                            break;

                        case 'bool':
                            $tempVariable = $compilationContext->backend->getScalarTempVariable(
                                'variable',
                                $compilationContext
                            );
                            $codePrinter->output('if (' . $parameterVariable->getName() . ') {');
                            $codePrinter->increaseLevel();
                            $compilationContext->backend->assignBool($tempVariable, '1', $compilationContext);
                            $codePrinter->decreaseLevel();
                            $codePrinter->output('} else {');
                            $codePrinter->increaseLevel();
                            $compilationContext->backend->assignBool($tempVariable, '0', $compilationContext);
                            $codePrinter->decreaseLevel();
                            $codePrinter->output('}');
                            $params[]       = $compilationContext->backend->getVariableCode($tempVariable);
                            $types[]        = $parameterVariable->getType();
                            $dynamicTypes[] = $parameterVariable->getType();
                            break;

                        case 'string':
                        case 'array':
                            $params[]       = $compilationContext->backend->getVariableCode($parameterVariable);
                            $types[]        = $parameterVariable->getType();
                            $dynamicTypes[] = $parameterVariable->getType();
                            break;

                        case 'variable':
                        case 'mixed':
                            $params[]     = $compilationContext->backend->getVariableCode($parameterVariable);
                            $types[]      = $parameterVariable->getType();
                            $dynamicTypes = array_merge(
                                $dynamicTypes,
                                array_keys($parameterVariable->getDynamicTypes())
                            );
                            break;

                        default:
                            throw CompilerException::cannotUseVariableTypeAs(
                                $parameterVariable,
                                'as parameter',
                                $expression
                            );
                    }
                    break;

                default:
                    throw CompilerException::cannotUseValueTypeAs(
                        $compiledExpression,
                        'parameter',
                        $expression
                    );
            }
        }

        $this->resolvedTypes        = $types;
        $this->resolvedDynamicTypes = $dynamicTypes;
        $this->mustCheckForCopy     = $mustCheck;

        return $params;
    }

    /**
     * Resolves parameters.
     *
     * `$namedBinding` is the call family and leading arguments of the *_NAMED
     * call the arguments go to, see bindNamedArgument().
     *
     * @param array{0: string, 1: string}|null $namedBinding
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function getResolvedParamsAsExpr(
        array $parameters,
        CompilationContext $compilationContext,
        array $expression,
        bool $readOnly = false,
        ?array $namedBinding = null
    ): ?array {
        if ($this->resolvedParams) {
            return $this->resolvedParams;
        }

        $parameters          = self::withoutReferenceOperators(array_values($parameters));
        $this->arguments     = $parameters;
        $this->argumentNames = $this->checkArgumentNames($parameters);
        $lastRunningCode     = $this->lastArgumentRunningCode($parameters, $compilationContext);
        $positional          = count(array_filter($this->argumentNames, 'is_null'));

        $params = [];
        foreach ($parameters as $written => $parameter) {
            $name        = $this->argumentNames[$written];
            $byReference = isset($this->byReferenceArguments[$written]);

            /**
             * PHP passes each argument as it was when evaluated: a later
             * argument that drops what an earlier one read, or assigns the
             * variable it passed, changes nothing for it. So an argument
             * followed by one that may run code never borrows, and a variable
             * the later ones may assign is held (#2788).
             */
            $followedByEffects = $written < $lastRunningCode;

            if (is_array($parameter['parameter'])) {
                $paramExpr = new Expression($parameter['parameter']);

                switch ($parameter['parameter']['type']) {
                    case 'property-access':
                    case 'array-access':
                    case 'static-property-access':
                        $paramExpr->setReadOnly(!$followedByEffects);
                        /**
                         * A by-reference parameter is written by the callee, so
                         * the fetch runs in write context and the element itself
                         * becomes a reference, exactly as PHP does it. Never a
                         * borrow, whatever the container is.
                         *
                         * @see \Zephir\Expression::setByReference()
                         */
                        $paramExpr->setByReference($byReference);
                        break;

                    case 'property-string-access':
                    case 'property-dynamic-access':
                        /**
                         * A property named at runtime reaches the same write
                         * context. Its read is left as it was: unlike the three
                         * above it never borrowed, so forcing read-only here
                         * would be a change with nothing behind it.
                         *
                         * @see \Zephir\Expression::setByReference()
                         */
                        $paramExpr->setReadOnly($readOnly && !$followedByEffects);
                        $paramExpr->setByReference($byReference);
                        break;

                    case 'fcall':
                    case 'mcall':
                    case 'scall':
                        $paramExpr->setReadOnly($readOnly);
                        $paramExpr->setByReference($byReference);
                        break;

                    default:
                        $paramExpr->setReadOnly($readOnly);
                        break;
                }

                $compiled = $paramExpr->compile($compilationContext);
                if ($followedByEffects && !$byReference) {
                    $compiled = $this->holdArgument(
                        EvaluationOrder::own($compiled, $compilationContext),
                        array_slice($parameters, $written + 1),
                        $compilationContext
                    );
                }

                $compiled = EvaluationOrder::settle(
                    $compiled,
                    $parameter['parameter'],
                    self::argumentsWithEffects(array_slice($parameters, $written + 1)),
                    $compilationContext
                );

                $params[] = $compiled;

                if (null !== $name && $followedByEffects && null !== $namedBinding) {
                    $this->bindNamedArgument($namedBinding, $positional, $name, $compilationContext);
                }

                continue;
            }

            if ($parameter['parameter'] instanceof CompiledExpression) {
                $params[] = $parameter['parameter'];
                continue;
            }

            throw new CompilerException('Invalid expression ', $expression);
        }

        $this->resolvedParams = $params;

        return $this->resolvedParams;
    }

    /**
     * Whether any argument of the call is passed by name.
     */
    public function hasNamedArguments(): bool
    {
        return [] !== array_filter($this->argumentNames, 'is_string');
    }

    /**
     * The argument names, in the order written, null for a positional one.
     *
     * @return array<int, ?string>
     */
    public function getArgumentNames(): array
    {
        return $this->argumentNames;
    }

    /**
     * Splits resolved arguments into the positional ones and an array of the
     * named ones, which the engine binds by the parameter names of the method
     * or function actually called, as PHP does. Returns the positional ones and
     * the C expression of that array's HashTable, or null without names.
     *
     * An argument passed by reference stays the reference it is made, see
     * passByReference().
     *
     * @param string[] $params as resolved, in the order written
     *
     * @return array{0: string[], 1: ?string}
     *
     * @see https://github.com/zephir-lang/zephir/issues/2824
     */
    public function splitNamedArguments(array $params, CompilationContext $compilationContext): array
    {
        if (!$this->hasNamedArguments()) {
            return [$params, null];
        }

        $positional = [];
        $named      = [];
        foreach ($params as $written => $code) {
            $name = $this->argumentNames[$written];
            if (null === $name) {
                $positional[] = $code;
                continue;
            }

            $named[$name] = [$code, isset($this->byReferenceArguments[$written])];
        }

        $this->resolvedTypes        = array_slice($this->resolvedTypes, 0, count($positional));
        $this->resolvedDynamicTypes = array_slice($this->resolvedDynamicTypes, 0, count($positional));

        $compilationContext->headersManager->add('kernel/array');

        $backend = $compilationContext->backend;
        $array   = $compilationContext->symbolTable->getTempVariableForWrite('variable', $compilationContext);
        $backend->initArray($array, $compilationContext, count($named));

        /**
         * An assignment would store a reference's value; the entry for a
         * by-reference parameter has to be the reference itself.
         */
        $arrayCode = $backend->getVariableCode($array);
        foreach ($named as $name => [$code, $byReference]) {
            $compilationContext->codePrinter->output(
                $byReference
                    ? 'Z_TRY_ADDREF_P(' . $code . '); zend_hash_update(Z_ARRVAL_P(' . $arrayCode . '), '
                        . $backend->internedString((string) $name, $compilationContext) . ', ' . $code . ');'
                    : 'zephir_array_update_key(' . $arrayCode . ', '
                        . $backend->internedString((string) $name, $compilationContext) . ', ' . $code . ', PH_COPY);'
            );
        }

        $this->namedArguments      = $array;
        $this->temporalVariables[] = $array;

        return [$positional, 'Z_ARRVAL_P(' . $arrayCode . ')'];
    }

    /**
     * Has the call about to be emitted leave the reference it may return in its
     * result, where `let x = &f()` and its like bind it. releaseArguments()
     * ends that.
     *
     * @see https://github.com/zephir-lang/zephir/issues/609
     */
    protected function keepReturnedReference(?Variable $result, CompilationContext $compilationContext): void
    {
        $this->result = $result;
        if (null === $result || !$this->expression->isByReference()) {
            return;
        }

        $this->keepsReturnedReference = true;
        $codePrinter                  = $compilationContext->codePrinter;
        $codePrinter->output('{');
        $codePrinter->increaseLevel();
        $codePrinter->output('enum { zephir_call_flags = ZEPHIR_KEEP_REFERENCE };');
    }

    /**
     * Releases what passByReference() and splitNamedArguments() made for the
     * call, once it is made, as PHP frees the arguments when the call returns:
     * the array first, so a variable made a reference for the callee is the
     * reference's only holder again when it is unwrapped.
     *
     * In a method that takes references the other temporaries of the arguments
     * and then those of the receiver go too, all but the result.
     */
    public function releaseArguments(CompilationContext $compilationContext, ?Variable $result = null): void
    {
        $codePrinter = $compilationContext->codePrinter;
        if ($this->keepsReturnedReference) {
            $codePrinter->decreaseLevel();
            $codePrinter->output('}');
            $this->keepsReturnedReference = false;
        }

        $temporaries = $compilationContext->symbolTable->temporaries();
        $kept        = array_merge([$result ?? $this->result], array_column($this->passedSuperGlobals, 1));
        foreach ([$this->argumentsMark, $this->receiverMark] as $mark) {
            if ($temporaries->release($mark, $compilationContext, $kept)) {
                $this->hasReleasedTemporaries = true;
            }
        }

        if (null !== $this->namedArguments && $temporaries->isLive($this->namedArguments)) {
            $codePrinter->output(
                'ZEPHIR_INIT_NVAR(' . $compilationContext->backend->getVariableCode($this->namedArguments) . ');'
            );
        }
        $this->namedArguments = null;

        foreach ($this->passedReferences as [$variable, $keepsValue]) {
            $code = $compilationContext->backend->getVariableCode($variable);
            if ($keepsValue) {
                $codePrinter->output('ZEPHIR_UNREF(' . $code . ');');
            } elseif ($temporaries->isLive($variable)) {
                $codePrinter->output('zephir_reference_release(' . $code . ');');
            }
        }
        $this->passedReferences = [];

        foreach ($this->passedSuperGlobals as [$superGlobal, $temp]) {
            $compilationContext->backend->assignSuperGlobal($superGlobal, $temp, $compilationContext);
        }
        $this->passedSuperGlobals = [];
    }

    /**
     * A superglobal passed by reference: the local only borrows the global
     * (see Backend::assignSuperGlobal()), so a temporary copy of it is passed
     * instead, and the caller assigns the temporary to the global once the
     * call has written it and it is no longer a reference.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2856
     */
    protected function passSuperGlobalByReference(Variable $superGlobal, CompilationContext $compilationContext): Variable
    {
        $temp = $compilationContext->symbolTable->getTempVariableForWrite('variable', $compilationContext);
        $compilationContext->backend->copyOnWrite($temp, $superGlobal, $compilationContext);
        $temp->increaseMutates();
        $temp->setDynamicTypes('undefined');

        return $temp;
    }

    /**
     * Return resolved parameter types.
     */
    public function getResolvedTypes(): array
    {
        return $this->resolvedTypes;
    }

    /**
     * The run-time conditions under which the C copy of $method
     * (`internal-call-transformation`) gives, for these arguments, what PHP's
     * call gives. Null when the copy cannot take this call at all.
     *
     * The copy converts its arguments itself, where PHP's call parses them:
     * the two agree only when an argument already has the type the parsing
     * accepts as it is. Any other argument makes PHP's call, so a TypeError,
     * a conversion or a deprecation is PHP's own. An argument the compiler
     * built from a native value needs no check.
     *
     * @param list<string> $params The compiled arguments, in call order.
     *
     * @return list<string>|null
     *
     * @see https://github.com/zephir-lang/zephir/issues/2791
     */
    protected function twinArgumentChecks(Method $method, array $params, CompilationContext $compilationContext): ?array
    {
        $declared = $method->getParameters() instanceof Parameters
            ? array_values($method->getParameters()->getParameters())
            : [];

        if (count($params) > count($declared) || count($params) < $method->getNumberOfRequiredParameters()) {
            return null;
        }

        $resolvedTypes = $this->getResolvedTypes();
        $checks        = [];
        foreach (array_values($params) as $position => $param) {
            $check = $this->twinArgumentCheck(
                $method,
                $declared[$position],
                $param,
                $resolvedTypes[$position] ?? null,
                $compilationContext
            );

            if (false === $check) {
                return null;
            }

            if ('' !== $check) {
                $checks[] = $check;
            }
        }

        return $checks;
    }

    /**
     * Emits a call to an internal method or to a method's C copy: `$target`
     * is `<object>, <declaring class entry>` for an instance call and
     * `<declaring class entry>, <called class entry>` for a static one. An
     * argument left out of an optional parameter is passed as ZEPHIR_NO_ARG.
     *
     * @param list<string> $params
     */
    protected function emitInternalMethodCall(
        Method $method,
        bool $static,
        string $target,
        array $params,
        ?Variable $symbolVariable,
        bool $isExpecting,
        CompilationContext $compilationContext
    ): void {
        if (!$method->isVariadic()) {
            while (count($params) < $method->getNumberOfParameters()) {
                $params[] = 'ZEPHIR_NO_ARG';
            }
        }

        $paramCount   = count($params);
        $paramsStr    = $paramCount ? ', ' . implode(', ', $params) : '';
        $fcallManager = $compilationContext->backend->getFcallManager();
        $references   = array_keys(array_filter(
            array_values($method->getParameters()?->getParameters() ?? []),
            static fn (array $parameter) => !empty($parameter['reference'])
        ));
        $call         = $target . ', ' . $method->getInternalName() . $paramsStr;

        if (!$isExpecting) {
            $call = $fcallManager->getMacro($static, 0, $paramCount, $references) . '(' . $call;
        } elseif ('return_value' === $symbolVariable->getName()) {
            $call = $fcallManager->getMacro($static, 1, $paramCount, $references) . '(' . $call;
        } else {
            $call = $fcallManager->getMacro($static, 2, $paramCount, $references)
                . '(' . $compilationContext->backend->getVariableCode($symbolVariable) . ', ' . $call;
        }

        $compilationContext->codePrinter->output($call . ');');
    }

    /**
     * Emits `if (<conditions>) { <direct> } else { <call> }`: the C copy of a
     * method where it gives what PHP's call gives, PHP's call otherwise.
     *
     * @param list<string> $conditions
     *
     * @see https://github.com/zephir-lang/zephir/issues/2791
     */
    protected function emitGuardedDirectCall(
        array $conditions,
        callable $direct,
        callable $call,
        CompilationContext $compilationContext
    ): void {
        $codePrinter = $compilationContext->codePrinter;

        $codePrinter->output('if (' . implode(' && ', $conditions) . ') {');
        $codePrinter->increaseLevel();
        $direct();
        $codePrinter->decreaseLevel();
        $codePrinter->output('} else {');
        $codePrinter->increaseLevel();
        $call();
        $codePrinter->decreaseLevel();
        $codePrinter->output('}');
    }

    /**
     * One argument's condition: '' when it needs none, false when the copy
     * cannot take it (a union type, or a class the extension does not
     * compile, whose class entry is not at hand).
     */
    private function twinArgumentCheck(
        Method $method,
        array $parameter,
        string $param,
        ?string $resolvedType,
        CompilationContext $compilationContext
    ): string|false {
        if (!empty($parameter['data-types'])) {
            return false;
        }

        $nullable = 'null' === ($parameter['default']['type'] ?? null);
        if ($nullable && 'null' === $resolvedType) {
            return '';
        }

        $types = match ($parameter['data-type'] ?? Types::T_VARIABLE) {
            'int', 'uint', 'long', 'ulong' => in_array($resolvedType, ['int', 'uint', 'long'], true) ? [] : ['IS_LONG'],
            'double'   => in_array($resolvedType, ['double', 'int', 'uint', 'long'], true) ? [] : ['IS_DOUBLE', 'IS_LONG'],
            'bool'     => 'bool' === $resolvedType ? [] : ['IS_TRUE', 'IS_FALSE'],
            'string'   => ['IS_STRING'],
            'array'    => ['IS_ARRAY'],
            'object'   => ['IS_OBJECT'],
            'resource' => ['IS_RESOURCE'],
            default    => [],
        };

        if (isset($parameter['cast'])) {
            $classEntry = $this->twinParameterClassEntry($method, $parameter['cast']['value'], $compilationContext);
            if (null === $classEntry) {
                return false;
            }

            $instance = sprintf(
                '(Z_TYPE_P(%s) == IS_OBJECT && instanceof_function(Z_OBJCE_P(%s), %s))',
                $param,
                $param,
                $classEntry
            );

            return $nullable ? '(' . $instance . ' || Z_TYPE_P(' . $param . ') == IS_NULL)' : $instance;
        }

        /**
         * PHP judges a callable from inside the method that takes it, which the
         * call site cannot do. A closure is callable from everywhere.
         */
        if ('callable' === ($parameter['data-type'] ?? null)) {
            $closure = sprintf('(Z_TYPE_P(%1$s) == IS_OBJECT && Z_OBJCE_P(%1$s) == zend_ce_closure)', $param);

            return $nullable ? '(' . $closure . ' || Z_TYPE_P(' . $param . ') == IS_NULL)' : $closure;
        }

        if ([] === $types) {
            return '';
        }

        if ($nullable) {
            $types[] = 'IS_NULL';
        }

        $alternatives = [];
        foreach ($types as $type) {
            $alternatives[] = 'Z_TYPE_P(' . $param . ') == ' . $type;
        }

        return 1 === count($alternatives) ? $alternatives[0] : '(' . implode(' || ', $alternatives) . ')';
    }

    /**
     * The class entry of a class a parameter is declared with, resolved where
     * the method is written; null unless the extension compiles that class.
     */
    private function twinParameterClassEntry(
        Method $method,
        string $className,
        CompilationContext $compilationContext
    ): ?string {
        if (null !== $method->getDeclaringTrait()) {
            return null;
        }

        $declaring = $method->getClassDefinition();
        $fullName  = Name::fetchFQN($className, $declaring->getNamespace(), $declaring->getAliasManager());
        $compiler  = $compilationContext->compiler;

        if (!$compiler->isClass($fullName) && !$compiler->isInterface($fullName)) {
            return null;
        }

        $definition = $compiler->getClassDefinition($fullName);

        return $definition instanceof Definition ? $definition->getClassEntry($compilationContext) : null;
    }

    /**
     * Returns the symbol variable that must be returned by the call.
     */
    public function getSymbolVariable(bool $useTemp = false, ?CompilationContext $compilationContext = null): ?Variable
    {
        $symbolVariable = $this->symbolVariable;

        if ($useTemp && !is_object($symbolVariable)) {
            return $compilationContext->symbolTable->getTempVariableForWrite('variable', $compilationContext);
        }

        return $symbolVariable;
    }

    /**
     * Returns the temporal variables generated during the parameter resolving.
     *
     * @return Variable[]
     */
    public function getTemporalVariables(): array
    {
        return $this->temporalVariables;
    }

    /**
     * Check if an external expression is expecting the call return a value.
     */
    public function isExpectingReturn(): bool
    {
        return $this->isExpecting;
    }

    /**
     * Returns if the symbol to be returned by the call must be initialized.
     */
    public function mustInitSymbolVariable(): bool
    {
        return $this->mustInit;
    }

    /**
     * Processes the symbol variable that will be used to return
     * the result of the symbol call.
     */
    public function processExpectedObservedReturn(CompilationContext $compilationContext): void
    {
        $expr       = $this->expression;
        $expression = $expr->getExpression();

        /**
         * Create temporary variable if needed.
         */
        $mustInit       = false;
        $symbolVariable = null;
        $isExpecting    = $expr->isExpectingReturn();
        if ($isExpecting) {
            $symbolVariable = $expr->getExpectingVariable();
            if (is_object($symbolVariable)) {
                $readDetector = new ReadDetector();
                if ($readDetector->detect($symbolVariable->getName(), $expression)) {
                    $symbolVariable = $compilationContext->symbolTable->getTempVariableForObserveOrNullify(
                        'variable',
                        $compilationContext
                    );
                } else {
                    $mustInit = true;
                }
            } else {
                $symbolVariable = $compilationContext->symbolTable->getTempVariableForObserveOrNullify(
                    'variable',
                    $compilationContext
                );
            }
        }

        $this->mustInit       = $mustInit;
        $this->symbolVariable = $symbolVariable;
        $this->isExpecting    = $isExpecting;
    }

    /**
     * Processes the symbol variable that will be used to return
     * the result of the symbol call.
     */
    public function processExpectedReturn(CompilationContext $compilationContext): void
    {
        $expression = $this->expression->getExpression();

        /**
         * Create temporary variable if needed.
         */
        $symbolVariable = null;
        $isExpecting    = $this->expression->isExpectingReturn();
        if ($isExpecting) {
            $symbolVariable = $this->expression->getExpectingVariable();
            if (is_object($symbolVariable)) {
                $readDetector = new ReadDetector();
                if ($readDetector->detect($symbolVariable->getName(), $expression)) {
                    $symbolVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                        'variable',
                        $compilationContext,
                        $expression
                    );
                } else {
                    $this->mustInit = true;
                }
            } else {
                $symbolVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                    'variable',
                    $compilationContext,
                    $expression
                );
            }
        }

        $this->symbolVariable = $symbolVariable;
        $this->isExpecting    = $isExpecting;
    }

    /**
     * The rules for named arguments that hold whatever is called: PHP's
     * compile time rule that no positional argument follows a named one, and
     * Zephir's refusal of a name written twice. `new` of a class without a
     * constructor, such as stdClass, has no other.
     *
     * @return array<int, ?string> the argument names, null for a positional one
     */
    public static function checkArgumentOrder(array $parameters): array
    {
        $names = [];
        $seen  = [];
        foreach (array_values($parameters) as $parameter) {
            $name = $parameter['name'] ?? null;
            if (null === $name) {
                if ([] !== $seen) {
                    throw new CompilerException('Cannot use positional argument after named argument', $parameter);
                }

                $names[] = null;
                continue;
            }

            if (isset($seen[$name])) {
                throw new CompilerException(
                    'Named parameter $' . $name . ' overwrites previous argument',
                    $parameter['parameter']
                );
            }

            $seen[$name] = true;
            $names[]     = $name;
        }

        return $names;
    }

    /**
     * The rules of checkArgumentOrder(), plus the parameter names of a callee
     * known at compile time unless it collects extra names in a variadic
     * parameter.
     *
     * @return array<int, ?string>
     */
    private function checkArgumentNames(array $parameters): array
    {
        $names     = self::checkArgumentOrder($parameters);
        $positions = null;
        foreach ($parameters as $written => $parameter) {
            $name = $names[$written];
            if (null === $name) {
                continue;
            }

            $positions ??= $this->calleeParameterPositions();
            if ($this->reflection && !$this->isVariadicCallee() && !isset($positions[$name])) {
                throw new CompilerException(
                    'Named parameter "'
                    . $name
                    . '" is not a valid parameter name, available: '
                    . implode(', ', array_keys($positions)),
                    $parameter['parameter']
                );
            }
        }

        return $names;
    }

    /**
     * The known callee's parameter positions by name.
     *
     * @return array<string, int>
     */
    private function calleeParameterPositions(): array
    {
        $positions = [];
        foreach ($this->reflection?->getParameters() ?? [] as $position => $parameter) {
            $positions[is_object($parameter) ? $parameter->getName() : $parameter['name']] = $position;
        }

        return $positions;
    }

    /**
     * Declares which arguments a call the compiler emits itself writes
     * through, as a PHP function's by-reference parameters are, so that a
     * property or element argument for one is fetched as its slot. It has to
     * run before the arguments are resolved.
     *
     * @param array<int, true> $positions
     *
     * @see https://github.com/zephir-lang/zephir/issues/2795
     */
    public function setByReferenceArguments(array $positions): void
    {
        $this->byReferenceArguments = $positions;
    }

    /**
     * Says which method or function the call reaches, or that only the run
     * time knows, before its arguments are resolved.
     *
     * An argument for a by-reference parameter is written by the callee, so it
     * has to be a variable, a property, an element or a call, which may return
     * a reference. PHP's own functions and methods are left to tell the caller
     * at run time, as they do in PHP.
     *
     * @throws CompilerException
     *
     * @see https://github.com/zephir-lang/zephir/issues/609
     */
    protected function setCallee(Method | ReflectionFunctionAbstract | null $callee, array $parameters): void
    {
        $this->byReferenceArguments = KnownCallee::byReferencePositions($callee, $parameters);

        foreach (array_values($parameters) as $written => $parameter) {
            $argument = $parameter['parameter'] ?? null;
            if (!is_array($argument)) {
                /** Compiled already, by the code that made the call. */
                continue;
            }

            $argument = self::withoutParentheses($argument);
            $explicit = 'reference' === $argument['type'];

            if ($explicit) {
                $argument = self::withoutParentheses($argument['left']);
                if (null !== $callee && !isset($this->byReferenceArguments[$written])) {
                    throw new CompilerException(
                        sprintf('%s(): Argument #%d is not taken by reference', self::nameOf($callee), $written + 1),
                        $parameter['parameter']
                    );
                }

                $this->byReferenceArguments[$written] = true;
            }

            $isZephir = $callee instanceof Method && !$callee->isBundled();
            if (
                isset($this->byReferenceArguments[$written])
                && ($explicit || $isZephir)
                && !self::isReferenceable($argument)
                && ($explicit || !Reference::isCall($argument))
            ) {
                throw new CompilerException(
                    null === $callee
                        ? 'Only variables, properties and array elements can be passed by reference'
                        : sprintf(
                            '%s(): Argument #%d could not be passed by reference',
                            self::nameOf($callee),
                            $written + 1
                        ),
                    $argument
                );
            }
        }
    }

    /**
     * Makes references of the resolved arguments the callee takes by
     * reference, and hands over the reference itself for a variable that is
     * one already. A callee known only at run time gets the reference of such
     * a variable too: the engine reads through it when the parameter takes a
     * value.
     *
     * What is wrapped for the call only is unwrapped by releaseArguments().
     *
     * @param string[] $params as resolved, in the order written
     *
     * @return string[]
     */
    protected function passReferences(array $params, bool $calleeIsKnown, CompilationContext $context): array
    {
        foreach ($params as $written => $code) {
            $isReference = 1 === preg_match('/^Z_REFVAL_P\\(&([a-zA-Z0-9_$]+)\\)$/', $code, $slot);
            if (!isset($this->byReferenceArguments[$written])) {
                if ($calleeIsKnown || !$isReference) {
                    continue;
                }

                $this->byReferenceArguments[$written] = true;
            }

            /**
             * A variable that is a reference already, a `use (&x)` capture for
             * one: wrapping it again would nest a reference inside the shared
             * one, and unwrapping it afterwards would tear the sharing down.
             * A local declared in a nested block is `x$$N`.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2668
             * @see https://github.com/zephir-lang/zephir/issues/2772
             */
            if ($isReference) {
                $variable = $context->symbolTable->getVariable($slot[1]);
                $variable->increaseMutates();
                $variable->setDynamicTypes('undefined');
                $params[$written] = '&' . $slot[1];

                continue;
            }

            $argument = $this->arguments[$written]['parameter'];
            if ($argument instanceof CompiledExpression) {
                /** `x->push(1)`: a method of a built-in type passes `x` compiled already. */
                $argument = ['type' => $argument->getType(), 'value' => $argument->getCode()]
                    + (array) $argument->getOriginal();
            }

            $params[$written] = $this->passByReference(
                $code,
                $argument,
                !$this->byReferenceArguments[$written],
                $context
            );
        }

        return $params;
    }

    /**
     * Makes a reference of one argument for the length of the call. PHP says
     * nothing of a call that gives none where the callee takes a value too.
     */
    private function passByReference(
        string $code,
        array $argument,
        bool $takesValue,
        CompilationContext $context
    ): string {
        $name     = ltrim($code, '&');
        $variable = preg_match('/^[a-zA-Z0-9$_]+$/', $name) ? $context->symbolTable->getVariable($name) : null;
        $written  = 'variable' === $argument['type'] ? $context->symbolTable->getVariable($argument['value']) : null;
        if (null !== $variable && $variable->isTemporal() && Reference::isCall($argument)) {
            $context->headersManager->add('kernel/reference');
            $this->passedReferences[] = [$variable, false];
            if ($takesValue) {
                $context->codePrinter->output('ZEPHIR_MAKE_WRITE_REF(' . $code . ');');
            } else {
                $context->codePrinter->output('zephir_reference_pass_result(' . $code . ');');
                $context->emitExceptionCheck();
            }

            return $code;
        }

        $isValue = null === $variable
            || !self::isReferenceable($argument)
            || (null !== $written && in_array($written->getType(), Closure::SCALAR_CAPTURE_TYPES, true));
        if ($isValue) {
            $context->logger->warning(
                'variable' === $argument['type']
                    ? sprintf(
                        "The value of '%s' is passed where the callee takes a reference, write '&%s' to pass the variable",
                        $argument['value'],
                        $argument['value']
                    )
                    : 'Cannot mark complex expression as reference',
                ['invalid-reference', $argument]
            );

            /**
             * PHP does not compile `f(null)` here. The callee writes a temp
             * that is a reference, so that the engine has nothing to say.
             */
            if (true !== $variable?->isTemporal()) {
                return $code;
            }

            $context->headersManager->add('kernel/reference');
            $context->codePrinter->output('ZEPHIR_MAKE_REF(' . $code . ');');
            $this->passedReferences[] = [$variable, false];

            return $code;
        }

        if ($variable->isSuperGlobal()) {
            $temp                       = $this->passSuperGlobalByReference($variable, $context);
            $this->passedSuperGlobals[] = [$variable, $temp];
            $variable                   = $temp;
        }

        /**
         * The callee writes through the reference, so this is a write however
         * much it reads like a read here. Without the record the variable
         * looks never-assigned to the compiler.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2654
         */
        $variable->increaseMutates();
        $variable->setDynamicTypes('undefined');
        $code = $context->backend->getVariableCode($variable);

        /**
         * A property and an element were made references where they are, and
         * the argument is a temp that holds them. It lets go once the callee
         * is done, as PHP frees an argument, so that the property or the
         * element is not shared any longer when its container is copied. Only
         * what an ArrayAccess object returned by value has to be wrapped.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2682
         * @see https://github.com/zephir-lang/zephir/issues/2691
         */
        if ($variable->isWriteContextReference()) {
            $context->headersManager->add('kernel/reference');
            $context->codePrinter->output('ZEPHIR_MAKE_WRITE_REF(' . $code . ');');
            $this->passedReferences[] = [$variable, false];

            return $code;
        }

        $context->backend->observeLocal($variable, $context);
        $context->codePrinter->output('ZEPHIR_MAKE_REF(' . $code . ');');
        $this->passedReferences[] = [$variable, true];

        return $code;
    }

    /**
     * Whether an argument names storage a reference can be taken of.
     */
    public static function isReferenceable(array $node): bool
    {
        return match ($node['type']) {
            'variable'                => 'this' !== $node['value'],
            'array-access',
            'property-access',
            'property-string-access',
            'property-dynamic-access',
            'static-property-access'  => true,
            default                   => false,
        };
    }

    /**
     * `(x)` is the variable `x` to PHP, which passes it by reference too.
     */
    public static function withoutParentheses(array $node): array
    {
        while ('list' === $node['type']) {
            $node = $node['left'];
        }

        return $node;
    }

    /**
     * The arguments without the `&` a call may write before one, which
     * setCallee() has taken note of, and without parentheses around them.
     */
    public static function withoutReferenceOperators(array $parameters): array
    {
        foreach ($parameters as $written => $parameter) {
            if (!is_array($parameter['parameter'])) {
                continue;
            }

            $argument = self::withoutParentheses($parameter['parameter']);
            if ('reference' === $argument['type']) {
                $argument = self::withoutParentheses($argument['left']);
            }

            $parameters[$written]['parameter'] = $argument;
        }

        return $parameters;
    }

    private static function nameOf(Method | ReflectionFunctionAbstract $callee): string
    {
        if ($callee instanceof Method) {
            $class = $callee->getClassDefinition()?->getCompleteName();

            return (null === $class ? '' : $class . '::') . $callee->getDeclaredName();
        }

        return $callee->getName();
    }

    private function isVariadicCallee(): bool
    {
        return (bool) $this->reflection?->isVariadic();
    }
}
