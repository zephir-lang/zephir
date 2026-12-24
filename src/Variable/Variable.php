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

namespace Zephir\Variable;

use ReflectionClass;
use Zephir\Branch;
use Zephir\BranchManager;
use Zephir\Class\Definition\Definition;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Exception\CompilerException;
use Zephir\TypeAwareInterface;

use function in_array;
use function is_string;

/**
 * This represents a variable in a symbol table
 */
class Variable implements TypeAwareInterface
{
    public const BRANCH_MAGIC     = '$$';
    public const VAR_RETURN_VALUE = 'return_value';
    public const VAR_THIS_POINTER = 'this_ptr';
    /**
     * Types that are a zval in the generated C, as opposed to a native local
     * such as `zend_long`. Only these carry the IS_UNDEF that reaches userland
     * as `UNKNOWN:0`, and only these take part in the memory frame.
     *
     * @see Backend::generateInitCode()
     * @see self::isComplexZval()
     */
    public const COMPLEX_ZVAL_TYPES = [
        'variable',
        'string',
        'array',
        'resource',
        'callable',
        'object',
        'mixed',
    ];
    protected Definition | ReflectionClass | null $associatedClass  = null;
    protected array                               $classTypes       = [];
    protected mixed                               $defaultInitValue = null;
    protected bool                                $doublePointer    = false;
    /**
     * Current dynamic type of the variable.
     *
     * @var array
     */
    protected array $dynamicTypes = ['unknown' => true];
    /**
     * @var Globals
     */
    protected Globals $globalsManager;
    /**
     * Temporal variables are marked as idle.
     */
    protected bool $idle = false;
    /**
     * Branch where the variable was initialized for the first time.
     */
    protected bool  $initBranch   = false;
    protected array $initBranches = [];
    /**
     * Whether the variable has received any assignment.
     */
    protected bool $initialized = false;
    protected bool $isExternal  = false;
    protected bool $localOnly   = false;

    /**
     * Whether some path can reach a read of this local before anything has
     * assigned it. Decided once, by DeclareStatement from the
     * DefiniteAssignmentPass, and read by both the emitter that adds the
     * initialization and the `conditional-initialization` warning, so the two
     * cannot disagree about which locals are affected.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2679
     */
    protected bool $readBeforeAssignment = false;

    /**
     * Whether the user wrote a declaration for this local and gave it no value,
     * as in `var x;` rather than `var x = 1;`.
     *
     * Provenance, not policy: it is set only by DeclareStatement, which is the
     * sole producer of a user-written declaration. That is what separates a
     * real local from the compiler's own symbols, several of which are created
     * with a bare addVariable() and written by raw codegen, so they carry no
     * mutation record while very much being written.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2654
     */
    protected bool $declaredWithoutValue = false;

    /**
     * Whether this local holds a PHP reference shared with a closure that
     * captured it with `use (&x)`. Every read and write goes through
     * Z_REFVAL_P(), so both scopes see one storage slot.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2652
     */
    protected bool $closureReference = false;
    /**
     * Whether this local is a static variable. It is a reference as well, and
     * holds what any call left in it, so what this body assigns says nothing
     * certain about its class.
     *
     * @see https://github.com/zephir-lang/zephir/issues/941
     */
    protected bool $staticVariable = false;
    /**
     * Whether this is a closure `use (...)` capture inside the closure body.
     *
     * A flag of its own: captures used to be recognised as `external` plus
     * `localOnly`, which made every in-place mutation reject them as local
     * only, and let any writer that clears `localOnly` turn one back into a
     * plain local that is never read off the carrier.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2736
     */
    protected bool $closureCapture = false;
    /**
     * Whether this temp already holds a PHP reference, because the kernel made
     * one when it fetched a subscript in write context. Wrapping it again with
     * ZEPHIR_MAKE_REF() would give a reference to a reference, and the matching
     * ZEPHIR_UNREF() would free a zend_reference the container still points at.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2682
     */
    protected bool $writeContextReference = false;
    /**
     * When true, the variable is a string parameter using native zend_string *
     * instead of zval. getType() still returns 'string' for compatibility.
     */
    protected bool $isNativeString = false;
    /**
     * When true, the native zend_string * parameter can be NULL (null default).
     * Used by ReturnStatement to emit a null guard before zend_string_copy().
     */
    protected bool $isNullableNativeString = false;
    /**
     * Compiled variable's name.
     */
    protected string $lowName       = '';
    protected bool   $memoryTracked = true;
    protected bool   $mustInitNull  = false;
    /**
     * AST node where the variable was originally declared or created.
     */
    protected ?array $node = null;
    /**
     * Number of mutations to the variable.
     */
    protected int $numberMutates = 0;
    /**
     * Initialization skips.
     */
    protected int $numberSkips = 0;
    /**
     * Number of times the variable has been read.
     */
    protected int $numberUses = 0;
    /**
     * Possible constant value assigned to the variable.
     */
    protected mixed $possibleValue = null;
    /**
     * Branch where the variable got its last possible value.
     */
    protected mixed $possibleValueBranch = null;
    protected bool  $readOnly            = false;
    /**
     * Reusable temporary variables?
     */
    protected bool $reusable = true;
    /**
     * Whether the variable is temporal or not.
     */
    protected bool $temporal = false;
    /**
     * Whether the variable was used or not.
     */
    protected bool $used = false;

    /**
     * Last AST node where the variable was used.
     */
    protected ?array $usedNode     = null;
    protected int    $variantInits = 0;

    /**
     * A `callable`, `object`, `resource` or `mixed` slot holds any zval, so
     * it is a `variable`: a `mixed` one failed every object operation (#2770).
     */
    public function __construct(protected string $type, protected string $name, protected ?Branch $branch = null)
    {
        $this->globalsManager = new Globals();
        $this->type           = in_array($type, ['callable', 'object', 'resource', 'mixed'], true) ? 'variable' : $type;
    }

    /**
     * Sets an automatic safe default init value according to its type.
     */
    public function enableDefaultAutoInitValue(): void
    {
        switch ($this->type) {
            case 'char':
            case 'uchar':
            case 'boolean':
            case 'bool':
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
            case 'double':
            case 'zephir_ce_guard':
                $this->defaultInitValue = 0;
                break;

            case 'variable':
            case 'string':
            case 'array':
                $this->defaultInitValue = null;
                $this->setDynamicTypes('null');
                $this->setMustInitNull(true);
                $this->setLocalOnly(false);
                break;

            default:
                throw new CompilerException(
                    'Cannot create an automatic safe default value for variable type: ' . $this->type
                );
        }
    }

    /**
     * Returns the class related to the variable.
     */
    public function getAssociatedClass(): Definition | ReflectionClass | null
    {
        return $this->associatedClass;
    }

    /**
     * Get the branch where the variable was declared.
     */
    public function getBranch(): ?Branch
    {
        return $this->branch;
    }

    /**
     * Returns the PHP classes associated to the variable.
     */
    public function getClassTypes(): array
    {
        return $this->classTypes;
    }

    /**
     * Returns the default init value.
     */
    public function getDefaultInitValue(): mixed
    {
        return $this->defaultInitValue;
    }

    /**
     * Returns the current dynamic type in a polymorphic variable.
     */
    public function getDynamicTypes(): array
    {
        return $this->dynamicTypes;
    }

    /**
     * Get init branch.
     */
    public function getInitBranch(): bool
    {
        return $this->initBranch;
    }

    /**
     * Get init marked branch.
     *
     * @return Branch[]
     */
    public function getInitBranches(): array
    {
        return $this->initBranches;
    }

    /**
     * Returns the last node where the variable was assigned or used.
     */
    public function getLastUsedNode(): ?array
    {
        return $this->usedNode;
    }

    /**
     * Returns variable's name.
     */
    public function getName(): string
    {
        return $this->lowName ?: $this->name;
    }

    /**
     * Renames the variable, e.g. a closure capture of a local declared in a
     * nested block (`x$$N`), which is a plain `x` inside the closure.
     */
    public function setName(string $name): void
    {
        $this->name = $name;
    }

    /**
     * Returns the number of mutations performed over the variable.
     */
    public function getNumberMutations(): int
    {
        return $this->numberMutates;
    }

    /**
     * Return the number of uses.
     */
    public function getNumberUses(): int
    {
        return $this->numberUses;
    }

    /**
     * Returns the original AST node where the variable was declared.
     */
    public function getOriginal(): array
    {
        if ($this->node) {
            return $this->node;
        }

        return ['file' => 'unknown', 'line' => 0, 'char' => 0];
    }

    /**
     * Returns the latest CompiledExpression assigned to a variable.
     */
    public function getPossibleValue(): mixed
    {
        return $this->possibleValue;
    }

    /**
     * Returns the branch where the variable was assigned for the last time.
     */
    public function getPossibleValueBranch(): ?Branch
    {
        return $this->possibleValueBranch;
    }

    /**
     * Returns variable's real name.
     */
    public function getRealName(): string
    {
        return $this->name;
    }

    /**
     * Get the number of initializations remaining to skip.
     */
    public function getSkipVariant(): int
    {
        return $this->numberSkips;
    }

    /**
     * Returns the type of variable.
     */
    public function getType(): string
    {
        return $this->type;
    }

    /**
     * Get the number of times the variable has been initialized.
     */
    public function getVariantInits(): int
    {
        return $this->variantInits;
    }

    /**
     * Checks if the variable has any of the passed dynamic.
     */
    public function hasAnyDynamicType(array | string $types): bool
    {
        if (is_string($types)) {
            $types = [$types];
        }

        foreach ($types as $type) {
            if (isset($this->dynamicTypes[$type])) {
                return true;
            }
        }

        return false;
    }

    /**
     * Check if the variable has at least one dynamic type to the ones passed in the list.
     */
    public function hasDifferentDynamicType(array $types): bool
    {
        $number = 0;
        foreach ($types as $type) {
            if (isset($this->dynamicTypes[$type])) {
                ++$number;
            }
        }

        return 0 === $number;
    }

    /**
     * Increase the number of mutations a variable may have.
     */
    public function increaseMutates(): void
    {
        ++$this->numberMutates;
    }

    /**
     * Increase the number of uses a variable may have.
     */
    public function increaseUses(): void
    {
        ++$this->numberUses;
    }

    /**
     * Increase the number of times the variable has been initialized.
     */
    public function increaseVariantIfNull(): void
    {
        ++$this->variantInits;
    }

    /**
     * Initializes a variant variable that is intended to have the special
     * behavior of only freed its body value instead of the full variable.
     */
    public function initComplexLiteralVariant(CompilationContext $compilationContext): void
    {
        if ($this->numberSkips) {
            --$this->numberSkips;

            return;
        }

        if (self::VAR_THIS_POINTER != $this->getName() && self::VAR_RETURN_VALUE != $this->getName()) {
            if (!$this->initBranch) {
                $this->initBranch = $compilationContext->currentBranch === 0;
            }

            $compilationContext->headersManager->add('kernel/memory');
            $compilationContext->symbolTable->mustGrownStack(true);
            if (!$this->isLocalOnly()) {
                if ($this->variantInits > 0 || $compilationContext->insideCycle) {
                    $this->mustInitNull = true;
                    $compilationContext->codePrinter->output('ZEPHIR_INIT_NVAR(&' . $this->getName() . ');');
                } else {
                    $compilationContext->backend->initVar($this, $compilationContext);
                }
            } else {
                if ($this->variantInits > 0 || $compilationContext->insideCycle) {
                    $this->mustInitNull = true;
                    $compilationContext->codePrinter->output('ZEPHIR_INIT_NVAR(&' . $this->getName() . ');');
                } else {
                    $compilationContext->codePrinter->output('ZEPHIR_INIT_VAR(&' . $this->getName() . ');');
                }
            }

            ++$this->variantInits;
            $this->recordTemporary($compilationContext);
        }
    }

    /**
     * Allocate memory for variable and init it null val
     */
    public function initNonReferenced(CompilationContext $compilationContext): void
    {
        $compilationContext->codePrinter->output('ZVAL_UNDEF(&' . $this->getName() . ');');
    }

    /**
     * Initializes a variant variable.
     */
    public function initVariant(CompilationContext $compilationContext): void
    {
        if ($this->numberSkips) {
            --$this->numberSkips;

            return;
        }

        /**
         * Variables are allocated for the first time using ZEPHIR_INIT_VAR
         * the second, third, etc. times are allocated using ZEPHIR_INIT_NVAR
         * Variables initialized for the first time in a cycle are always initialized using ZEPHIR_INIT_NVAR
         */
        if ($this->closureReference) {
            /*
             * The reference is created once in the method prologue; re-running
             * ZEPHIR_INIT_VAR here would drop it and unshare the storage.
             *
             * The value it holds still has to be released before the next one
             * is written, or `let s = "a"; let s = "b";` frees nothing.
             * ZEPHIR_INIT_NVAR is exactly that release: the shared slot is
             * seeded with NULL rather than UNDEF, so it never takes the
             * observe branch and never registers the reference's inner zval
             * with the memory frame.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2652
             * @see https://github.com/zephir-lang/zephir/issues/2668
             */
            $compilationContext->headersManager->add('kernel/memory');
            $compilationContext->symbolTable->mustGrownStack(true);
            $compilationContext->codePrinter->output(
                'ZEPHIR_INIT_NVAR(' . $compilationContext->backend->getVariableCode($this) . ');'
            );

            return;
        }

        if (self::VAR_THIS_POINTER !== $this->getName() && self::VAR_RETURN_VALUE !== $this->getName()) {
            if (!$this->initBranch) {
                $this->initBranch = $compilationContext->currentBranch === 0;
            }

            $compilationContext->headersManager->add('kernel/memory');
            $compilationContext->symbolTable->mustGrownStack(true);

            if (!$this->isLocalOnly()) {
                if ($compilationContext->insideCycle) {
                    $this->mustInitNull = true;
                    $compilationContext->backend->initVar($this, $compilationContext, true, true);
                } else {
                    if ($this->variantInits > 0) {
                        /**
                         * The kernel has no ZEPHIR_INIT_BNVAR any more, so a
                         * re-initialization at the top level of a function is
                         * the same as anywhere else. #2825.
                         */
                        $this->mustInitNull = true;
                        $compilationContext->backend->initVar($this, $compilationContext, true, true);
                    } else {
                        $compilationContext->backend->initVar($this, $compilationContext);
                    }
                }
            } else {
                if ($this->variantInits > 0 || $compilationContext->insideCycle) {
                    $this->mustInitNull = true;
                    $compilationContext->codePrinter->output('ZEPHIR_INIT_NVAR(&' . $this->getName() . ');');
                } else {
                    $compilationContext->codePrinter->output('ZEPHIR_INIT_VAR(&' . $this->getName() . ');');
                }
            }

            ++$this->variantInits;
            $this->associatedClass = null;
            $this->recordTemporary($compilationContext);
        }
    }

    /**
     * Shortcut is type double?
     */
    public function isArray(): bool
    {
        return 'array' === $this->type;
    }

    /**
     * Shortcut is type bool?
     */
    public function isBoolean(): bool
    {
        return 'bool' === $this->type;
    }

    /**
     * Shortcut is type double?
     */
    public function isDouble(): bool
    {
        return 'double' === $this->type;
    }

    /**
     * Returns the variable.
     */
    public function isDoublePointer(): bool
    {
        return $this->doublePointer;
    }

    /**
     * Check if the variable is a parameter.
     */
    public function isExternal(): bool
    {
        return $this->isExternal;
    }

    /**
     * Checks if the variable is idle.
     */
    public function isIdle(): bool
    {
        return $this->idle;
    }

    /**
     * Check if the variable is initialized or not.
     */
    public function isInitialized(): bool
    {
        return $this->initialized;
    }

    /**
     * Shortcut is type int?
     */
    public function isInt(): bool
    {
        return 'int' === $this->type;
    }

    /**
     * Checks if the variable is local-only scoped.
     */
    public function isLocalOnly(): bool
    {
        return $this->localOnly;
    }

    /**
     * Whether this local holds a PHP reference shared with a closure that
     * captured it with `use (&x)`.
     */
    public function isClosureReference(): bool
    {
        return $this->closureReference;
    }

    public function setIsClosureReference(bool $closureReference): void
    {
        $this->closureReference = $closureReference;
    }

    public function isStaticVariable(): bool
    {
        return $this->staticVariable;
    }

    public function setIsStaticVariable(): void
    {
        $this->staticVariable   = true;
        $this->closureReference = true;
        $this->setDynamicTypes('undefined');
    }

    /**
     * Whether the kernel already made this temp a PHP reference, fetching a
     * subscript in write context.
     */
    public function isWriteContextReference(): bool
    {
        return $this->writeContextReference;
    }

    public function setIsWriteContextReference(bool $writeContextReference): void
    {
        $this->writeContextReference = $writeContextReference;
    }

    /**
     * Whether this is a closure `use (...)` capture: a local seeded from the
     * closure's capture carrier at the top of `__invoke` rather than declared
     * or assigned by the body.
     */
    public function isClosureCapture(): bool
    {
        return $this->closureCapture;
    }

    public function setIsClosureCapture(bool $closureCapture): void
    {
        $this->closureCapture = $closureCapture;
    }

    /**
     * Whether the user declared this local and gave it no value.
     */
    public function isDeclaredWithoutValue(): bool
    {
        return $this->declaredWithoutValue;
    }

    public function setDeclaredWithoutValue(bool $declaredWithoutValue): void
    {
        $this->declaredWithoutValue = $declaredWithoutValue;
    }

    /**
     * Checks if the variable is tracked by the memory manager.
     */
    public function isMemoryTracked(): bool
    {
        return $this->memoryTracked;
    }

    /**
     * Shortcut is type mixed?
     */
    public function isMixed(): bool
    {
        return 'mixed' === $this->type;
    }

    /**
     * Whether the user declared this local without a value and nothing ever
     * wrote to it, so every read of it sees whatever the declaration left
     * behind.
     *
     * IS_UNDEF at declaration is load-bearing, which is why this is deliberately
     * narrow. The memory frame registers a zval lazily: ZEPHIR_INIT_NVAR,
     * ZEPHIR_CPY_WRT, ZEPHIR_OBS_NVAR, ZEPHIR_OBS_COPY_OR_DUP and
     * ZEPHIR_GEN_RESTORE_ZVAL all call zephir_memory_observe() only while the
     * target is still undefined. A variable any of those reach has to keep
     * IS_UNDEF or the value it later holds is never freed. With no writes at all
     * there is nothing to free, because IS_NULL is not refcounted.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2654
     */
    public function isNeverAssigned(): bool
    {
        return $this->declaredWithoutValue
            && 0 === $this->numberMutates
            && 0 === $this->variantInits
            // Covers parameters, superglobals and closure captures.
            && !$this->isExternal
            && !$this->temporal
            && !$this->closureReference;
    }

    /**
     * Whether some path can reach a read of this local before anything has
     * assigned it.
     */
    public function isReadBeforeAssignment(): bool
    {
        return $this->readBeforeAssignment;
    }

    public function setReadBeforeAssignment(bool $readBeforeAssignment): void
    {
        $this->readBeforeAssignment = $readBeforeAssignment;
    }

    /**
     * Whether this variable is a zval in the generated C rather than a native
     * local, and so takes part in the memory frame.
     */
    public function isComplexZval(): bool
    {
        return in_array($this->type, self::COMPLEX_ZVAL_TYPES, true);
    }

    /**
     * Shortcut is type variable or string?
     */
    public function isNotVariable(): bool
    {
        return !$this->isVariable();
    }

    /**
     * Shortcut is type variable or array?
     */
    public function isNotVariableAndArray(): bool
    {
        return !$this->isVariable() && !$this->isArray();
    }

    /**
     * Shortcut is type variable or mixed or string?
     */
    public function isNotVariableAndMixedAndString(): bool
    {
        return !$this->isVariable() && !$this->isMixed() && !$this->isString();
    }

    /**
     * Shortcut is type variable or string?
     */
    public function isNotVariableAndString(): bool
    {
        return !$this->isVariable() && !$this->isString();
    }

    /**
     * Returns if the variable is read only.
     */
    public function isReadOnly(): bool
    {
        return $this->readOnly;
    }

    /**
     * Checks if the temporary variable is reusable.
     */
    public function isReusable(): bool
    {
        return $this->reusable;
    }

    /**
     * Shortcut is type string?
     */
    public function isString(): bool
    {
        return 'string' === $this->type;
    }

    /**
     * Returns whether this is a native zend_string * parameter.
     */
    public function isNativeString(): bool
    {
        return $this->isNativeString;
    }

    /**
     * Marks this variable as a native zend_string * parameter.
     */
    public function setIsNativeString(bool $isNativeString): void
    {
        $this->isNativeString = $isNativeString;
    }

    /**
     * Returns whether this native zend_string * can be NULL (null-default param).
     */
    public function isNullableNativeString(): bool
    {
        return $this->isNullableNativeString;
    }

    /**
     * Marks this native zend_string * as nullable (null-default param).
     */
    public function setIsNullableNativeString(bool $nullable): void
    {
        $this->isNullableNativeString = $nullable;
    }

    /**
     * Checks if a variable is a super global.
     */
    public function isSuperGlobal(): bool
    {
        return $this->isExternal && $this->globalsManager->isSuperGlobal($this->name);
    }

    /**
     * Returns whether the variable is temporal or not.
     */
    public function isTemporal(): bool
    {
        return $this->temporal;
    }

    /**
     * Checks whether the last value assigned was used.
     */
    public function isUsed(): bool
    {
        return $this->used;
    }

    /**
     * Shortcut is type variable?
     */
    public function isVariable(): bool
    {
        return 'variable' === $this->type;
    }

    /**
     * Get if the variable must be initialized to null.
     */
    public function mustInitNull(): bool
    {
        return $this->mustInitNull;
    }

    /**
     * Observes a variable in the memory frame without initialization or nullify
     * an existing allocated variable.
     */
    public function observeOrNullifyVariant(CompilationContext $compilationContext): void
    {
        if ($this->numberSkips) {
            --$this->numberSkips;

            return;
        }

        if (in_array($this->getName(), [self::VAR_THIS_POINTER, self::VAR_RETURN_VALUE], true)) {
            return;
        }

        if (!$this->initBranch) {
            $this->initBranch = $compilationContext->currentBranch === 0;
        }

        $compilationContext->headersManager->add('kernel/memory');
        $compilationContext->symbolTable->mustGrownStack(true);
        if ($this->variantInits > 0 || $compilationContext->insideCycle) {
            $this->mustInitNull = true;
        }

        ++$this->variantInits;
        $this->setMustInitNull(true);
        $this->recordTemporary($compilationContext);
    }

    /**
     * Observes a variable in the memory frame without initialization.
     */
    public function observeVariant(CompilationContext $compilationContext): void
    {
        if ($this->numberSkips) {
            --$this->numberSkips;

            return;
        }

        $name = $this->getName();
        if (self::VAR_THIS_POINTER != $name && self::VAR_RETURN_VALUE != $name) {
            if (!$this->initBranch) {
                $this->initBranch = $compilationContext->currentBranch === 0;
            }

            $compilationContext->headersManager->add('kernel/memory');
            $compilationContext->symbolTable->mustGrownStack(true);
            $symbol = $compilationContext->backend->getVariableCode($this);

            /*
             * The shared slot behind a `use (&x)` capture is seeded with NULL
             * and owned by the reference, so it must be released before the
             * next value is copied in and must never be handed to the memory
             * frame - registering it there would free it a second time when
             * the frame is restored. ZEPHIR_OBS_NVAR is the release half on
             * its own: the slot is never IS_UNDEF, so it cannot reach the
             * observe branch.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2652
             * @see https://github.com/zephir-lang/zephir/issues/2668
             */
            if ($this->closureReference) {
                $compilationContext->codePrinter->output('ZEPHIR_OBS_NVAR(' . $symbol . ');');

                return;
            }

            if ($this->variantInits > 0 || $compilationContext->insideCycle) {
                $this->mustInitNull = true;
                $compilationContext->codePrinter->output('ZEPHIR_OBS_NVAR(' . $symbol . ');');
            } else {
                $compilationContext->codePrinter->output('zephir_memory_observe(' . $symbol . ');');
            }

            ++$this->variantInits;
            $this->recordTemporary($compilationContext);
        }
    }

    /**
     * Separates variables before being updated.
     */
    public function separate(CompilationContext $compilationContext): void
    {
        if (!in_array($this->getName(), [self::VAR_THIS_POINTER, self::VAR_RETURN_VALUE], true)) {
            $compilationContext->codePrinter->output(
                'SEPARATE_ZVAL(' . $compilationContext->backend->getVariableCode($this) . ');'
            );
        }
    }

    /**
     * Sets the PHP class related to variable.
     */
    public function setAssociatedClass(ReflectionClass | Definition $associatedClass): void
    {
        $this->associatedClass = $associatedClass;
    }

    /**
     * Sets the PHP class related to variable.
     */
    public function setClassTypes(array | string $classTypes): void
    {
        if ($this->staticVariable) {
            return;
        }

        if (is_string($classTypes)) {
            if (!in_array($classTypes, $this->classTypes)) {
                $this->classTypes[] = $classTypes;
            }

            return;
        }

        foreach ($classTypes as $classType) {
            if (!in_array($classType, $this->classTypes)) {
                $this->classTypes[] = $classType;
            }
        }
    }

    /**
     * Overwrites the PHP classes related to the variable.
     *
     * Unlike setClassTypes() this replaces the whole list. It is used by
     * instanceof flow narrowing to scope a narrowed type to a branch and to
     * restore the original list afterwards.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2565
     */
    public function overrideClassTypes(array $classTypes): void
    {
        $this->classTypes = $classTypes;
    }

    /**
     * Sets the default init value.
     */
    public function setDefaultInitValue(mixed $value): void
    {
        $this->defaultInitValue = $value;
    }

    /**
     * Sets the current dynamic type in a polymorphic variable.
     */
    public function setDynamicTypes(array | string $types): void
    {
        unset($this->dynamicTypes['unknown']);

        if (is_string($types)) {
            $types = [$types];
        }

        foreach ($types as $type) {
            if (!isset($this->dynamicTypes[$type])) {
                $this->dynamicTypes[$type] = true;
            }
        }
    }

    /**
     * Once a temporal variable is unused in a specific branch it is marked as idle.
     */
    public function setIdle(bool $idle): void
    {
        $this->idle = false;

        if ($this->reusable) {
            $this->classTypes   = [];
            $this->dynamicTypes = ['unknown' => true];
            $this->idle         = $idle;
        }
    }

    /**
     * Marks the variable to be defined as a double pointer.
     */
    public function setIsDoublePointer(bool $doublePointer): void
    {
        $this->doublePointer = $doublePointer;
    }

    /**
     * Set if the symbol is a parameter of the method or not.
     */
    public function setIsExternal(bool $isExternal): void
    {
        $this->isExternal   = $isExternal;
        $this->variantInits = 1;
    }

    /**
     * Sets if the variable is initialized
     * This allow to throw an exception if the variable is being read without prior initialization.
     */
    public function setIsInitialized(bool $initialized, CompilationContext $compilationContext): void
    {
        $this->initialized = $initialized;

        if (!$initialized || !$compilationContext->branchManager instanceof BranchManager) {
            return;
        }

        $currentBranch = $compilationContext->branchManager->getCurrentBranch();

        if ($currentBranch instanceof Branch) {
            $this->initBranches[] = $currentBranch;
        }
    }

    /**
     * Sets if the variable is local-only scoped.
     */
    public function setLocalOnly(bool $localOnly): void
    {
        $this->localOnly = $localOnly;
    }

    /**
     * Sets the compiled variable's name.
     */
    public function setLowName(string $lowName): void
    {
        $this->lowName = $lowName;
    }

    /**
     * Sets if the variable is not tracked by the memory manager.
     */
    public function setMemoryTracked(bool $memoryTracked): void
    {
        $this->memoryTracked = $memoryTracked;
    }

    /**
     * Set if the variable must be initialized to null.
     */
    public function setMustInitNull(bool $mustInitNull): void
    {
        $this->mustInitNull = $mustInitNull;
    }

    /**
     * Set the original AST node where the variable was declared.
     */
    public function setOriginal(array $node): void
    {
        $this->node = $node;
    }

    /**
     * Sets the latest CompiledExpression assigned to a variable.
     */
    public function setPossibleValue(
        CompiledExpression $possibleValue,
        CompilationContext $compilationContext,
    ): void {
        $this->possibleValue       = $possibleValue;
        $this->possibleValueBranch = $compilationContext->branchManager->getCurrentBranch();
    }

    /**
     * Sets if the variable is read only.
     */
    public function setReadOnly(bool $readOnly): void
    {
        $this->readOnly = $readOnly;
    }

    /**
     * Some temporary variables can't be reused.
     */
    public function setReusable(bool $reusable): void
    {
        $this->reusable = $reusable;
    }

    /**
     * Sets whether the variable is temporal or not.
     */
    public function setTemporal(bool $temporal): void
    {
        $this->temporal = $temporal;
    }

    /**
     * Sets the type of variable.
     *
     * @psalm-suppress PossiblyUnusedMethod
     */
    public function setType(string $type): void
    {
        $this->type = $type;
    }

    /**
     * Sets the latest node where a variable was used.
     */
    public function setUsed(bool $used, ?array $node = null): void
    {
        $this->used     = $used;
        $this->usedNode = $node;
    }

    /**
     * Skips variable initialization.
     */
    public function skipInitVariant(int $numberSkips): void
    {
        $this->numberSkips += $numberSkips;
    }

    /**
     * Tells the compiler a generated code will track the variable.
     */
    public function trackVariant(CompilationContext $compilationContext): void
    {
        if ($this->numberSkips) {
            --$this->numberSkips;

            return;
        }

        /**
         * Variables are allocated for the first time using ZEPHIR_INIT_VAR
         * the second, third, etc. times are allocated using ZEPHIR_INIT_NVAR
         * Variables initialized for the first time in a cycle are always initialized using ZEPHIR_INIT_NVAR
         */
        if (self::VAR_THIS_POINTER !== $this->getName() && self::VAR_RETURN_VALUE !== $this->getName()) {
            if (!$this->initBranch) {
                $this->initBranch = $compilationContext->currentBranch === 0;
            }

            if (!$this->isLocalOnly()) {
                $compilationContext->symbolTable->mustGrownStack(true);
                if ($compilationContext->insideCycle) {
                    $this->mustInitNull = true;
                } else {
                    if ($this->variantInits > 0) {
                        if (!$this->initBranch) {
                            $this->mustInitNull = true;
                        }
                    }
                }
            } else {
                if ($this->variantInits > 0 || $compilationContext->insideCycle) {
                    $this->mustInitNull = true;
                }
            }

            ++$this->variantInits;
            $this->recordTemporary($compilationContext);
        }
    }

    /**
     * Records a temporary that is in the memory frame, see Temporaries.
     */
    private function recordTemporary(CompilationContext $compilationContext): void
    {
        if ($this->temporal && !$this->isLocalOnly()) {
            $compilationContext->symbolTable->temporaries()->take($this);
        }
    }
}
