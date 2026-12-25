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

use Zephir\Exception\CompilerException;
use Zephir\Passes\DefiniteAssignmentPass;
use Zephir\Passes\LocalContextPass;
use Zephir\Passes\NativeArrayPass;
use Zephir\Variable\Globals;
use Zephir\Variable\Temporaries;
use Zephir\Variable\Variable;

use function array_reverse;
use function count;
use function is_object;
use function strlen;
use function strpos;
use function substr;

/**
 * A symbol table stores all the variables defined in a method, their data types and default values.
 */
class SymbolTable
{
    protected array $branchTempVariables = [];

    protected array $branchVariables = [];

    protected Globals $globalsManager;

    protected ?DefiniteAssignmentPass $definiteAssignment = null;
    protected ?NativeArrayPass        $nativeArray        = null;
    protected ?LocalContextPass       $localContext       = null;

    protected bool $mustGrownStack = false;

    /**
     * Names of locals a closure in this method captures with `use (&x)`. They
     * have to be references from their first use, which is why the set is
     * collected before the body is compiled.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2652
     */
    protected array $closureReferences = [];

    protected int $tempVarCount = 0;

    private Temporaries $temporaries;

    public function __construct(protected CompilationContext $compilationContext)
    {
        $this->temporaries    = new Temporaries();
        $this->globalsManager = new Globals();

        /* The variables are registered in branch 1, which is the external branch */
        $this->branchVariables[1] = [];
        /* this_ptr */
        $thisVar = new Variable('variable', 'this', $compilationContext->branchManager->getCurrentBranch());
        $thisVar->setIsInitialized(true, $compilationContext);
        $thisVar->increaseUses();
        $thisVar->setReadOnly(true);
        $thisVar->setLowName('this_ptr');
        $thisVar->setDynamicTypes('object');
        $this->branchVariables[1]['this'] = $thisVar;

        $returnValue = new Variable('variable', 'return_value', $compilationContext->branchManager->getCurrentBranch());
        $returnValue->setIsInitialized(true, $compilationContext);
        $returnValue->increaseUses();
        $this->branchVariables[1]['return_value'] = $returnValue;

        $returnValue = new Variable(
            'variable',
            'return_value_ptr',
            $compilationContext->branchManager->getCurrentBranch()
        );
        $returnValue->setIsInitialized(true, $compilationContext);
        $returnValue->increaseUses();
        $this->branchVariables[1]['return_value_ptr'] = $returnValue;
    }

    /**
     * Adds a raw variable to the symbol table (root branch).
     */
    public function addRawVariable(Variable $variable): Variable
    {
        if (!isset($this->branchVariables[1])) {
            $this->branchVariables[1] = [];
        }
        $this->branchVariables[1][$variable->getName()] = $variable;

        return $variable;
    }

    /**
     * Creates a temporary variable.
     */
    public function addTemp(string $type, CompilationContext $context): Variable
    {
        $tempVar  = $this->getNextTempVar();
        $variable = $this->addVariable($type, '_' . $tempVar, $context);
        $variable->setIsInitialized(true, $context);
        $variable->setTemporal(true);
        $variable->setUsed(true);
        $variable->increaseUses();
        $variable->increaseMutates();

        return $variable;
    }

    /**
     * Adds a variable to the symbol table.
     */
    public function addVariable(
        string $type,
        string $name,
        CompilationContext $compilationContext
    ): Variable {
        $currentBranch = $compilationContext->branchManager->getCurrentBranch();
        $branchId      = $currentBranch->getUniqueId();
        if ($this->globalsManager->isSuperGlobal($name) || 'zephir_fcall_cache_entry' == $type) {
            $branchId = 1;
        }

        $varName = $name;
        if ($branchId > 1 && Branch::TYPE_ROOT != $currentBranch->getType()) {
            $varName = $name . Variable::BRANCH_MAGIC . $branchId;
        }

        $variable = new Variable($type, $varName, $currentBranch);
        $variable->setUsed(true);

        if (isset($this->closureReferences[$name])) {
            $variable->setIsClosureReference(true);
        }

        /**
         * Checks whether a variable can be optimized to be static or not
         */
        if ('variable' == $type && $this->localContext && $this->localContext->shouldBeLocal($name)) {
            $variable->setLocalOnly(true);
        }

        if (!isset($this->branchVariables[$branchId])) {
            $this->branchVariables[$branchId] = [];
        }

        $this->branchVariables[$branchId][$name] = $variable;

        return $variable;
    }

    /**
     * Whether a local has to be initialised to null at its declaration because
     * it is read somewhere nothing has assigned it yet. Gathered by the
     * DefiniteAssignmentPass, which is not really part of the symbol table but
     * reaches DeclareStatement through it, as the local context does.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2679
     */
    public function requiresNullInitialization(string $variable): bool
    {
        /** A reference starts out as null. */
        if ($this->isClosureReference($variable)) {
            return false;
        }

        return $this->definiteAssignment?->requiresNullInitialization($variable) ?? false;
    }

    /**
     * Whether only `??`, `isset` and `empty` read this local where nothing may
     * have assigned it.
     *
     * @see DefiniteAssignmentPass::isOnlyReadSilently()
     */
    public function isOnlyReadSilently(string $variable): bool
    {
        return $this->definiteAssignment?->isOnlyReadSilently($variable) ?? false;
    }

    /**
     * Whether every value this local can hold is a native array. Gathered by
     * the NativeArrayPass, which reaches the emitters through the symbol table
     * as the local context does.
     *
     * Without the pass nothing is proven, which is the safe answer. A
     * reference is written under other names too, so it never is either.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2682
     */
    public function isProvenNativeArray(string $variable): bool
    {
        $name = $this->writtenName($variable);

        return !$this->isClosureReference($name) && ($this->nativeArray?->isProvenNativeArray($name) ?? false);
    }

    /**
     * Whether, besides, a subscript read of it may borrow instead of taking a
     * reference.
     *
     * @see https://github.com/zephir-lang/zephir/issues/609
     */
    public function ownsElements(string $variable): bool
    {
        return $this->isProvenNativeArray($variable)
            && $this->nativeArray->ownsElements($this->writtenName($variable));
    }

    /**
     * Returns the number of expected mutations for a variable.
     */
    public function getExpectedMutations(string $variable): int
    {
        if ($this->localContext) {
            return $this->localContext->getNumberOfMutations($this->writtenName($variable));
        }

        return 0;
    }

    /**
     * The passes key a local by the name the source writes. Callers often hold
     * the C name, which is `x$$N` for a local declared in a nested block.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2772
     */
    private function writtenName(string $name): string
    {
        $pos = strpos($name, Variable::BRANCH_MAGIC);

        return false === $pos ? $name : substr($name, 0, $pos);
    }

    /**
     * Returns the last line where any kind of call was performed within the method
     * This is not necessary related to the symbol table but this information is gathered
     * by the LocalContextPass.
     */
    public function getLastCallLine(): int
    {
        if ($this->localContext) {
            return $this->localContext->getLastCallLine();
        }

        return 0;
    }

    /**
     * Returns the last line where an 'unset' operation was made within the current method
     * This is not necessary related to the symbol table but this information is gathered
     * by the LocalContextPass.
     */
    public function getLastUnsetLine(): int
    {
        if ($this->localContext) {
            return $this->localContext->getLastUnsetLine();
        }

        return 0;
    }

    /**
     * Returns if the current symbol label must add a memory frame.
     */
    public function getMustGrownStack(): bool
    {
        return $this->mustGrownStack;
    }

    public function getNextTempVar(): int
    {
        return $this->tempVarCount++;
    }

    /**
     * Creates a temporary variable to be used in a write operation
     * the body of the variable is freed between iterations instead of
     * request a new full zval variable.
     */
    public function getTempComplexLiteralVariableForWrite($type, CompilationContext $context): Variable
    {
        $variable = $this->reuseTempVariable($type, 'heap-literal');
        if (is_object($variable)) {
            $variable->increaseUses();
            $variable->increaseMutates();
            if ('variable' == $type || 'string' == $type || 'array' == $type) {
                $variable->initComplexLiteralVariant($context);
            }

            return $variable;
        }

        $tempVar  = $this->getNextTempVar();
        $variable = $this->addVariable($type, '_' . $tempVar, $context);
        $variable->setIsInitialized(true, $context);
        $variable->increaseUses();
        $variable->increaseMutates();
        $variable->setTemporal(true);
        if ('variable' == $type || 'string' == $type || 'array' == $type) {
            $variable->initComplexLiteralVariant($context);
        }

        $this->registerTempVariable($type, 'heap-literal', $variable);

        return $variable;
    }

    /**
     * Creates a temporary variable to be used in a write operation.
     */
    public function getTempLocalVariableForWrite($type, CompilationContext $context): Variable
    {
        $variable = $this->reuseTempVariable($type, 'stack');
        if (is_object($variable)) {
            $variable->increaseUses();
            $variable->increaseMutates();
            $variable->setLocalOnly(true);
            if ('variable' == $type || 'string' == $type || 'array' == $type) {
                $variable->initVariant($context);
            }

            return $variable;
        }

        $tempVar  = $this->getNextTempVar();
        $variable = $this->addVariable($type, '_' . $tempVar, $context);
        $variable->setIsInitialized(true, $context);
        $variable->increaseUses();
        $variable->increaseMutates();
        $variable->setLocalOnly(true);
        $variable->setTemporal(true);
        if ('variable' == $type || 'string' == $type || 'array' == $type) {
            $variable->initVariant($context);
        }

        $this->registerTempVariable($type, 'stack', $variable);

        return $variable;
    }

    /**
     * Creates a temporary variable to be used in a read-only operation within native-array-access and property-access
     * These kind of variables MUST not be tracked by the Zephir memory manager.
     */
    public function getTempNonTrackedUninitializedVariable(string $type, CompilationContext $context): Variable
    {
        $variable = $this->reuseTempVariable($type, 'non-tracked-uninitialized');
        if (is_object($variable)) {
            $variable->increaseUses();
            $variable->increaseMutates();

            return $variable;
        }

        $tempVar  = $this->getNextTempVar();
        $variable = $this->addVariable($type, '_' . $tempVar, $context);
        $variable->setIsInitialized(true, $context);
        $variable->setTemporal(true);
        $variable->setMemoryTracked(false);
        $variable->increaseUses();
        $variable->increaseMutates();

        $this->registerTempVariable($type, 'non-tracked-uninitialized', $variable);

        return $variable;
    }

    /**
     * Creates a temporary variable to be used to point to a heap variable
     * These kind of variables MUST not be tracked by the Zephir memory manager.
     */
    public function getTempNonTrackedVariable($type, CompilationContext $context, bool $initNonReferenced = false): Variable
    {
        $variable = $this->reuseTempVariable($type, 'non-tracked');

        if (is_object($variable)) {
            $variable->increaseUses();
            $variable->increaseMutates();
            if ($initNonReferenced) {
                $variable->initNonReferenced($context);
            }

            return $variable;
        }

        $tempVar  = $this->getNextTempVar();
        $variable = $this->addVariable($type, '_' . $tempVar, $context);
        $variable->setIsInitialized(true, $context);
        $variable->setTemporal(true);
        $variable->setMemoryTracked(false);
        $variable->increaseUses();
        $variable->increaseMutates();

        $this->registerTempVariable($type, 'non-tracked', $variable);

        if ($initNonReferenced) {
            $variable->initNonReferenced($context);
        }

        return $variable;
    }

    /**
     * Returns a temporal variable.
     */
    public function getTempVariable(string $type, CompilationContext $compilationContext): Variable
    {
        $tempVar  = $this->getNextTempVar();
        $variable = $this->addVariable($type, '_' . $tempVar, $compilationContext);
        $variable->setTemporal(true);

        return $variable;
    }

    /**
     * Creates a temporary variable to be used as intermediate variable of a read operation
     * Variables are automatically tracked by the memory manager.
     */
    public function getTempVariableForObserve($type, CompilationContext $context): Variable
    {
        $variable = $this->reuseTempVariable($type, 'observe');
        if (is_object($variable)) {
            $variable->increaseUses();
            $variable->increaseMutates();
            $variable->observeVariant($context);

            return $variable;
        }

        $tempVar  = $this->getNextTempVar();
        $variable = $this->addVariable($type, '_' . $tempVar, $context);
        $variable->setIsInitialized(true, $context);
        $variable->setTemporal(true);
        $variable->increaseUses();
        $variable->increaseMutates();
        $variable->observeVariant($context);

        $this->registerTempVariable($type, 'observe', $variable);

        return $variable;
    }

    /**
     * Creates a temporary variable to be used as intermediate variable in a call operation
     * Variables are automatically tracked by the memory manager.
     */
    public function getTempVariableForObserveOrNullify(string $type, CompilationContext $context): Variable
    {
        $variable = $this->reuseTempVariable($type, 'observe-nullify');
        if (is_object($variable)) {
            $variable->increaseUses();
            $variable->increaseMutates();
            $variable->observeOrNullifyVariant($context);

            return $variable;
        }

        $tempVar  = $this->getNextTempVar();
        $variable = $this->addVariable($type, '_' . $tempVar, $context);
        $variable->setIsInitialized(true, $context);
        $variable->setTemporal(true);
        $variable->increaseUses();
        $variable->increaseMutates();
        $variable->observeOrNullifyVariant($context);

        $this->registerTempVariable($type, 'observe-nullify', $variable);

        return $variable;
    }

    /**
     * Creates a temporary variable to be used in a write operation.
     */
    public function getTempVariableForWrite(string $type, CompilationContext $context, $init = true): Variable
    {
        $variable = $this->reuseTempVariable($type, 'heap');
        if (is_object($variable)) {
            $variable->increaseUses();
            $variable->increaseMutates();
            if ($init && ('variable' == $type || 'string' == $type || 'array' == $type)) {
                $variable->initVariant($context);
            }

            return $variable;
        }

        $tempVar  = $this->getNextTempVar();
        $variable = $this->addVariable($type, '_' . $tempVar, $context);
        $variable->setIsInitialized(true, $context);
        $variable->setTemporal(true);
        $variable->increaseUses();
        $variable->increaseMutates();
        if ('variable' == $type || 'string' == $type || 'array' == $type) {
            $variable->initVariant($context);
        }

        $this->registerTempVariable($type, 'heap', $variable);

        return $variable;
    }

    /**
     * Returns a variable in the symbol table.
     */
    public function getVariable(string $name, ?CompilationContext $compilationContext = null): ?Variable
    {
        /* Check if the variable already is referencing a branch */
        $pos = strpos($name, Variable::BRANCH_MAGIC);
        if ($pos > -1) {
            $branchId = (int)substr($name, $pos + strlen(Variable::BRANCH_MAGIC));
            $name     = substr($name, 0, $pos);
        } else {
            $compilationContext = $compilationContext ?: $this->compilationContext;
            $branch             = $this->resolveVariableToBranch($name, $compilationContext);
            if (!$branch) {
                return null;
            }

            $branchId = $branch->getUniqueId();
        }

        if (!isset($this->branchVariables[$branchId]) || !isset($this->branchVariables[$branchId][$name])) {
            return null;
        }

        $variable = $this->branchVariables[$branchId][$name];
        $variable->setUsed(true);

        return $variable;
    }

    /**
     * Return a variable in the symbol table, it will be used for a read operation.
     *
     * @throws CompilerException
     */
    public function getVariableForRead(string $name, ?CompilationContext $compilationContext = null, ?array $statement = null): Variable|bool
    {
        /**
         * Validate that 'this' cannot be used in a static function
         */
        if ('this' == $name || 'this_ptr' == $name) {
            if ($compilationContext->staticContext) {
                throw new CompilerException("Cannot use variable 'this' in static context", $statement);
            }
        }

        /**
         * Create superglobals just in time
         */
        if ($this->globalsManager->isSuperGlobal($name)) {
            if (!$this->hasVariable($name)) {
                /**
                 * TODO: injecting globals, initialize to null and check first?
                 */
                $variable = new Variable('variable', $name, $compilationContext->branchManager->getCurrentBranch());
                $variable->setIsInitialized(true, $compilationContext);
                $variable->setDynamicTypes('array');
                $variable->setIsExternal(true);
                $this->addRawVariable($variable);
            } else {
                $variable = $this->getVariable($name);
            }
            $variable->increaseUses();

            return $variable;
        }

        if (!$this->hasVariable($name)) {
            throw new CompilerException("Cannot read variable '" . $name . "' because it wasn't declared", $statement);
        }

        $variable = $this->getVariable($name);
        if (!$variable->isInitialized()) {
            /* DON'T REMOVE THIS!! */
            throw new CompilerException(
                "Variable '" . $name . "' cannot be read because it's not initialized",
                $statement
            );
        }

        $variable->increaseUses();

        /**
         * Analise branches to detect possible initialization of variables in conditional branches
         */
        if (!$variable->isTemporal() && !$variable->getSkipVariant()) {
            if ('return_value' != $name && 'this' != $name) {
                if (is_object($compilationContext) && is_object($compilationContext->branchManager)) {
                    if ($compilationContext->config->get('check-invalid-reads', 'optimizations')) {
                        switch ($variable->getType()) {
                            case 'variable':
                            case 'string':
                            case 'array':
                            case 'mixed':
                                if (!$variable->isLocalOnly()) {
                                    $variable->setMustInitNull(true);
                                }
                                break;
                        }
                    }

                    $initBranches = $variable->getInitBranches();

                    $currentBranch = $compilationContext->branchManager->getCurrentBranch();
                    $branches      = array_reverse($initBranches);

                    if (1 == count($branches)) {
                        if (Branch::TYPE_CONDITIONAL_TRUE == $branches[0]->getType()) {
                            if (true === $branches[0]->isUnreachable()) {
                                throw new CompilerException(
                                    'Initialization of variable "' . $name . '" depends on unreachable branch, consider initialize it at its declaration',
                                    $statement
                                );
                            }
                        } else {
                            if (Branch::TYPE_CONDITIONAL_FALSE == $branches[0]->getType()) {
                                if (false === $branches[0]->isUnreachable()) {
                                    throw new CompilerException(
                                        'Initialization of variable "' . $name . '" depends on unreachable branch, consider initialize at its declaration',
                                        $statement
                                    );
                                }
                            }
                        }

                        $tempBranch = $branches[0]->getParentBranch();
                        while ($tempBranch) {
                            if (Branch::TYPE_CONDITIONAL_TRUE == $tempBranch->getType()) {
                                if (true === $tempBranch->isUnreachable()) {
                                    throw new CompilerException(
                                        'Initialization of variable "' . $name . '" depends on unreachable branch, consider initialize it at its declaration',
                                        $statement
                                    );
                                }
                            }

                            $tempBranch = $tempBranch->getParentBranch();
                        }
                    }

                    $found = false;
                    foreach ($branches as $branch) {
                        /*
                         * Variable was initialized in the same current branch
                         */
                        if ($branch === $currentBranch) {
                            $found = true;
                            break;
                        }

                        /*
                         * 'root' and 'external' branches are safe branches
                         */
                        if (Branch::TYPE_ROOT == $branch->getType() || Branch::TYPE_EXTERNAL == $branch->getType()) {
                            $found = true;
                            break;
                        }
                    }

                    if (!$found) {
                        /**
                         * Check if last assignment
                         * Variable was initialized in a sub-branch, and it's being used in a parent branch.
                         *
                         * This used to also raise `conditional-initialization`, but it could only
                         * see a variable assigned exactly once, in a branch deeper than the read.
                         * The warning now comes from Method::compile(), off the same
                         * definite-assignment decision that adds the initialization, which covers
                         * the shapes this misses: several conditional writes, a loop or `try` that
                         * may not run, a `switch` with no `default`, and a read before the only
                         * write.
                         *
                         * @see Variable::isReadBeforeAssignment()
                         * @see https://github.com/zephir-lang/zephir/issues/2679
                         */
                        $possibleBadAssignment = $currentBranch->getLevel() < $branches[0]->getLevel();
                        if ($possibleBadAssignment && count($branches) === 1) {
                            /**
                             * Variable is assigned just once, and it's assigned in a conditional branch
                             */
                            if (Branch::TYPE_CONDITIONAL_TRUE == $branches[0]->getType()) {
                                $evalExpression = $branches[0]->getRelatedStatement()->getEvalExpression();

                                if (true === $evalExpression->isUnreachable()) {
                                    throw new CompilerException(
                                        "Variable '" . $name . "' was assigned for the first time in conditional branch, consider initialize it at its declaration",
                                        $statement
                                    );
                                } else {
                                    $variable->enableDefaultAutoInitValue();
                                }
                            } else {
                                if (Branch::TYPE_CONDITIONAL_FALSE == $branches[0]->getType()) {
                                    $evalExpression = $branches[0]->getRelatedStatement()->getEvalExpression();

                                    if (true === $evalExpression->isUnreachableElse()) {
                                        throw new CompilerException(
                                            "Variable '" . $name . "' was assigned for the first time in conditional branch, consider initialize it at its declaration",
                                            $statement
                                        );
                                    } else {
                                        $variable->enableDefaultAutoInitValue();
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        /*
         * Saves the latest place where the variable was used
         */
        $variable->setUsed(true, $statement);

        return $variable;
    }

    /**
     * Return a variable in the symbol table, it will be used for a mutating operation
     * This method implies mutation of one of the members of the variable but no the variables itself.
     */
    public function getVariableForUpdate(string $name, CompilationContext $compilationContext, ?array $statement = null)
    {
        /**
         * Create superglobals just in time
         */
        if ($this->globalsManager->isSuperGlobal($name)) {
            if (!$this->hasVariable($name)) {
                /**
                 * TODO:, injecting globals, initialize to null and check first?
                 */
                $superVar = new Variable('variable', $name, $compilationContext->branchManager->getCurrentBranch());
                $superVar->setIsInitialized(true, $compilationContext);
                $superVar->setDynamicTypes('array');
                $superVar->increaseMutates();
                $superVar->increaseUses();
                $superVar->setIsExternal(true);
                $superVar->setUsed(true, $statement);
                $this->addRawVariable($superVar);

                return $superVar;
            }
        }

        if (!$this->hasVariable($name)) {
            throw new CompilerException("Cannot mutate variable '" . $name . "' because it wasn't defined", $statement);
        }

        $variable = $this->getVariable($name);
        $variable->increaseUses();
        $variable->increaseMutates();

        /**
         * Saves the last place where the variable was mutated
         * We discard mutations inside loops because iterations could use the value
         * and Zephir only provides top-down compilation
         */
        $variable->setUsed(true, $statement);

        return $variable;
    }

    /**
     * Return a variable in the symbol table, it will be used for a write operation
     * Some variables aren't writable themselves but their members do.
     *
     * @throws CompilerException
     */
    public function getVariableForWrite(string $name, CompilationContext $compilationContext, ?array $statement = null): Variable|bool
    {
        /**
         * Create superglobals just in time
         */
        if ($this->globalsManager->isSuperGlobal($name)) {
            if (!$this->hasVariable($name)) {
                /**
                 * TODO:, injecting globals, initialize to null and check first?
                 */
                $superVar = new Variable('variable', $name, $compilationContext->branchManager->getCurrentBranch());
                $superVar->setIsInitialized(true, $compilationContext);
                $superVar->setDynamicTypes('array');
                $superVar->increaseMutates();
                $superVar->increaseUses();
                $superVar->setIsExternal(true);
                $superVar->setUsed(true, $statement);
                $this->addRawVariable($superVar);

                return $superVar;
            }
        }

        if (!$this->hasVariable($name)) {
            throw new CompilerException("Cannot mutate variable '" . $name . "' because it wasn't defined", $statement);
        }

        $variable = $this->getVariable($name);
        $variable->increaseUses();
        $variable->increaseMutates();

        /**
         * Saves the last place where the variable was mutated
         * We discard mutations inside loops because iterations could use the value
         * and Zephir only provides top-down compilation
         */
        if (!$compilationContext->insideCycle) {
            $variable->setUsed(false, $statement);
        } else {
            $variable->setUsed(true, $statement);
        }

        return $variable;
    }

    /**
     * Returns all the variables defined in the symbol table.
     *
     * @return Variable[]
     */
    public function getVariables(): array
    {
        $ret = [];
        foreach ($this->branchVariables as $vars) {
            foreach ($vars as $var) {
                $ret[$var->getName()] = $var;
            }
        }

        return $ret;
    }

    /**
     * Check if a variable is declared in the current symbol table.
     */
    public function hasVariable(string $name, ?CompilationContext $compilationContext = null): bool
    {
        return null !== $this->getVariable($name, $compilationContext ?: $this->compilationContext);
    }

    public function hasVariableInBranch(
        $name,
        Branch $compareBranch,
        ?CompilationContext $compilationContext = null
    ): bool {
        $branch = $this->resolveVariableToBranch($name, $compilationContext ?: $this->compilationContext);

        return $branch instanceof Branch && $branch === $compareBranch;
    }

    /**
     * Traverses temporal variables created in a specific branch
     * marking them as idle.
     */
    public function markTemporalVariablesIdle(CompilationContext $compilationContext): void
    {
        $branchId = $compilationContext->branchManager->getCurrentBranchId();
        if (!isset($this->branchTempVariables[$branchId])) {
            return;
        }

        foreach ($this->branchTempVariables[$branchId] as $typeVariables) {
            foreach ($typeVariables as $variables) {
                foreach ($variables as $variable) {
                    $pos           = strpos($variable->getName(), Variable::BRANCH_MAGIC);
                    $otherBranchId = 1;
                    if ($pos > -1) {
                        $otherBranchId = (int)substr($variable->getName(), $pos + strlen(Variable::BRANCH_MAGIC));
                    }
                    if ($branchId == $otherBranchId) {
                        $variable->setIdle(true);
                    }
                }
            }
        }
    }

    /**
     * The temporaries the memory frame owns, for those released before it.
     */
    public function temporaries(): Temporaries
    {
        return $this->temporaries;
    }

    /**
     * Records which locals of the scope are references.
     *
     * @param string[] $names
     */
    public function setClosureReferences(array $names): void
    {
        $this->closureReferences = array_fill_keys($names, true);
    }

    public function isClosureReference(string $name): bool
    {
        return isset($this->closureReferences[$name]);
    }

    /**
     * Whether another name may hold the same reference as the variable, unlike
     * a `static` one nothing takes a reference to.
     */
    public function isAliased(Variable $variable): bool
    {
        return $variable->isClosureReference()
            && (
                !$variable->isStaticVariable()
                || $this->isClosureReference($this->writtenName($variable->getName()))
            );
    }

    public function mustGrownStack(bool $mustGrownStack): void
    {
        $this->mustGrownStack = $mustGrownStack;
    }

    public function resolveVariableToBranch($name, CompilationContext $compilationContext): ?Branch
    {
        $currentBranch = $compilationContext->branchManager->getCurrentBranch();

        do {
            $currentId = $currentBranch->getUniqueId();
            if (isset($this->branchVariables[$currentId][$name])) {
                return $currentBranch;
            }
            $currentBranch = $currentBranch->getParentBranch();
        } while (null != $currentBranch);

        return null;
    }

    /**
     * Sets the definite-assignment information.
     */
    public function setDefiniteAssignment(DefiniteAssignmentPass $definiteAssignment): void
    {
        $this->definiteAssignment = $definiteAssignment;
    }

    /**
     * Sets the native-array information.
     */
    public function setNativeArray(NativeArrayPass $nativeArray): void
    {
        $this->nativeArray = $nativeArray;
    }

    /**
     * Sets the local context information.
     */
    public function setLocalContext(LocalContextPass $localContext): void
    {
        $this->localContext = $localContext;
    }

    /**
     * Register a variable as temporal.
     */
    protected function registerTempVariable(
        string $type,
        string $location,
        Variable $variable,
        ?CompilationContext $compilationContext = null,
    ): void {
        $compilationContext = $compilationContext ?: $this->compilationContext;
        $branchId           = $compilationContext->branchManager->getCurrentBranchId();

        if (!isset($this->branchTempVariables[$branchId][$location][$type])) {
            $this->branchTempVariables[$branchId][$location][$type] = [];
        }
        $this->branchTempVariables[$branchId][$location][$type][] = $variable;
    }

    /**
     * Reuse variables marked as idle after leave a branch.
     */
    protected function reuseTempVariable(
        string $type,
        string $location,
        ?CompilationContext $compilationContext = null,
    ): ?Variable {
        $compilationContext = $compilationContext ?: $this->compilationContext;
        $branchId           = $compilationContext->branchManager->getCurrentBranchId();

        if (isset($this->branchTempVariables[$branchId][$location][$type])) {
            foreach ($this->branchTempVariables[$branchId][$location][$type] as $variable) {
                /**
                 * An untracked temp a caller later initialized or observed is
                 * tracked by the memory frame. Handed out as untracked again,
                 * it would take a borrowed value the frame then releases at the
                 * end of the method.
                 *
                 * @see https://github.com/zephir-lang/zephir/issues/2805
                 */
                if ('non-tracked' === $location && $variable->getVariantInits() > 0) {
                    continue;
                }

                if (!$variable->isDoublePointer() && $variable->isIdle()) {
                    $variable->setIdle(false);

                    /**
                     * Whether the kernel already made the slot a reference is
                     * true of one fetch, not of the slot. Left set, the next
                     * by-reference argument to land in this temp would be
                     * wrapped conditionally and never unwrapped, so the caller
                     * would read an IS_REFERENCE back out of it.
                     *
                     * @see https://github.com/zephir-lang/zephir/issues/2691
                     */
                    $variable->setIsWriteContextReference(false);

                    return $variable;
                }
            }
        }

        return null;
    }
}
