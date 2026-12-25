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
use Zephir\Detectors\ReadDetector;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression;
use Zephir\Expression\Builder\Operators\AssignVariableOperator;
use Zephir\Expression\Builder\Operators\BinaryOperator;
use Zephir\Expression\EvaluationOrder;
use Zephir\Operators\Other\CoalesceOperator;
use Zephir\Statements\Let\ArrayIndexOperator;
use Zephir\Statements\Let\AssignmentFactory;
use Zephir\Statements\Let\ExportSymbol;
use Zephir\Statements\Let\ExportSymbolString;
use Zephir\Statements\Let\PropertyOperator;
use Zephir\Statements\Let\ReferenceBinding;
use Zephir\Variable\Variable;

/**
 * Let statement is used to assign variables
 */
class LetStatement extends StatementAbstract
{
    /**
     * Assignments whose target is reached through one or more index
     * expressions, `a[i] = v`, `this->p[i][] = v`, `self::p[i] = v`.
     */
    private const INDEXED_ASSIGN_TYPES = [
        'array-index',
        'array-index-append',
        'object-property-array-index',
        'object-property-array-index-append',
        'static-property-array-index',
        'static-property-array-index-append',
    ];

    /**
     * The assignments to an element of a local.
     */
    private const ELEMENT_ASSIGN_TYPES = ['array-index', 'variable-append', 'array-index-append'];

    /**
     * The binary operator each compound assignment applies.
     */
    private const COMPOUND_OPERATORS = [
        AssignVariableOperator::OPERATOR_ADD                => BinaryOperator::OPERATOR_ADD,
        AssignVariableOperator::OPERATOR_SUB                => BinaryOperator::OPERATOR_SUB,
        AssignVariableOperator::OPERATOR_MUL                => BinaryOperator::OPERATOR_MUL,
        AssignVariableOperator::OPERATOR_DIV                => BinaryOperator::OPERATOR_DIV,
        AssignVariableOperator::OPERATOR_MOD                => BinaryOperator::OPERATOR_MOD,
        AssignVariableOperator::OPERATOR_CONCAT             => BinaryOperator::OPERATOR_CONCAT,
        AssignVariableOperator::OPERATOR_BITWISE_AND        => BinaryOperator::OPERATOR_BITWISE_AND,
        AssignVariableOperator::OPERATOR_BITWISE_OR         => BinaryOperator::OPERATOR_BITWISE_OR,
        AssignVariableOperator::OPERATOR_BITWISE_XOR        => BinaryOperator::OPERATOR_BITWISE_XOR,
        AssignVariableOperator::OPERATOR_BITWISE_SHIFTLEFT  => BinaryOperator::OPERATOR_BITWISE_SHIFT_LEFT,
        AssignVariableOperator::OPERATOR_BITWISE_SHIFTRIGHT => BinaryOperator::OPERATOR_BITWISE_SHIFT_RIGHT,
    ];

    /**
     * @throws ReflectionException
     * @throws Exception
     */
    public function compile(CompilationContext $compilationContext): void
    {
        $readDetector = new ReadDetector();
        $temporaries  = $compilationContext->symbolTable->temporaries();
        $mark         = $temporaries->mark();
        foreach ($this->statement['assignments'] as $assignment) {
            /** Those of the assignment before, which PHP frees before this one. */
            $temporaries->releaseAndCheck($mark, $compilationContext);

            if (AssignVariableOperator::OPERATOR_COALESCE === ($assignment['operator'] ?? null)) {
                $this->assignIfNull($assignment, $compilationContext);
                continue;
            }

            /**
             * Nested object-property assignments such as `let a->b->c = expr;`
             * are represented by the parser with a `property-access` assign-type
             * whose left-hand side is itself a property-access expression.
             * Resolve the inner object into a variable and rewrite the
             * assignment as a regular object-property assignment on it.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2532
             */
            if ('property-access' === $assignment['assign-type']) {
                $assignment = $this->resolveNestedObjectProperty($assignment, $compilationContext);
            }

            /**
             * Destructuring (`let [a, b] = expr;`) writes to several targets, so
             * it carries a `variables` list instead of a single `variable`.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2496
             */
            $variable = $assignment['variable'] ?? null;

            /**
             * Get the symbol from the symbol table if necessary
             */
            $symbolVariable = match ($assignment['assign-type']) {
                'static-property',
                'static-property-append',
                'static-property-array-index',
                'static-property-array-index-append',
                'destructure',
                'dynamic-variable-string'          => null,
                'array-index',
                'variable-append',
                'object-property',
                'array-index-append',
                'string-dynamic-object-property',
                'variable-dynamic-object-property' => $compilationContext->symbolTable->getVariableForUpdate(
                    $variable,
                    $compilationContext,
                    $assignment
                ),
                default                            => $compilationContext->symbolTable->getVariableForWrite(
                    $variable,
                    $compilationContext,
                    $assignment
                ),
            };

            if ('reference' === ($assignment['expr']['type'] ?? null)) {
                (new ReferenceBinding())->assign(
                    $this->evaluateIndexesFirst($assignment, $compilationContext),
                    $symbolVariable,
                    $compilationContext
                );
                continue;
            }

            if (
                $symbolVariable instanceof Variable
                && $symbolVariable->isSuperGlobal()
                && in_array($assignment['assign-type'], ['variable', 'incr', 'decr'], true)
            ) {
                $this->assignSuperGlobal($assignment, $symbolVariable, $compilationContext, $readDetector);
                continue;
            }

            if (
                $symbolVariable instanceof Variable
                && $compilationContext->symbolTable->isAliased($symbolVariable)
                && in_array($assignment['assign-type'], ['variable', 'incr', 'decr'], true)
            ) {
                $this->assignReference($assignment, $symbolVariable, $compilationContext, $readDetector);
                continue;
            }

            /**
             * Incr/Decr assignments don't require an expression
             */
            $resolvedExpr = null;
            if (isset($assignment['expr'])) {
                /**
                 * A compound assignment no handler applies in place becomes a
                 * read, PHP's operator and a plain assignment.
                 */
                $assignment = $this->replacePropertyCompoundAssign($assignment, $compilationContext);
                $assignment = $this->replaceAssignBitwiseOnDirect($assignment);
                $assignment = $this->replaceArithmeticAssignOnDirect($assignment, $symbolVariable);
                $assignment = $this->evaluateIndexesFirst($assignment, $compilationContext);
                $assignment = $this->copySelfFirst($assignment, $compilationContext);

                $expr = new Expression($assignment['expr']);

                if ($assignment['assign-type'] === 'variable') {
                    if (!$readDetector->detect($variable, $assignment['expr'])) {
                        if (!isset($assignment['operator']) || 'assign' === $assignment['operator']) {
                            $expr->setExpectReturn(true, $symbolVariable);
                        }
                    } else {
                        if (!isset($assignment['operator']) || 'assign' === $assignment['operator']) {
                            $expr->setExpectReturn(true);
                        }
                    }
                }

                if (in_array($assignment['expr']['type'], ['property-access', 'array-access', 'type-hint'])) {
                    $expr->setReadOnly(true);
                }

                $resolvedExpr = $expr->compile($compilationContext);
            }

            /**
             * The local of a superglobal borrows the global, so it is fetched
             * again right before a write into it, once the value and the
             * offsets that run code are evaluated.
             *
             * @see \Zephir\Backend\Backend::fetchGlobalForWrite()
             */
            if (
                $symbolVariable instanceof Variable
                && in_array($assignment['assign-type'], self::ELEMENT_ASSIGN_TYPES, true)
            ) {
                $compilationContext->backend->fetchGlobalForWrite($symbolVariable, $compilationContext);
            }

            /**
             * Process assignment using factory pattern
             */
            AssignmentFactory::process(
                $assignment,
                $symbolVariable,
                $resolvedExpr,
                $compilationContext,
                $readDetector
            );

            /**
             * The temporary `a ?? b` was built in would keep an array shared,
             * and the next write into the target would copy it.
             */
            if ('coalesce' === ($assignment['expr']['type'] ?? null)) {
                $this->releaseTemporary(
                    $compilationContext->symbolTable->getVariable($resolvedExpr->getCode()),
                    $compilationContext
                );
            }
        }
    }

    /**
     * `let target ??= e`, as zend_compile_assign_coalesce() compiles it: the
     * target is read once, silently, and `target = e` runs only when that
     * gives null. An index is evaluated once for both.
     *
     * @throws Exception
     * @throws ReflectionException
     *
     * @see https://github.com/zephir-lang/zephir/issues/1824
     */
    private function assignIfNull(array $assignment, CompilationContext $compilationContext): void
    {
        if (isset($assignment['index-expr'])) {
            $assignment['index-expr'] = EvaluationOrder::runOffsets(
                $assignment['index-expr'],
                true,
                $compilationContext
            );
        }

        if ('variable-dynamic-object-property' === $assignment['assign-type']) {
            $assignment['property'] = $this->propertyNameOnce($assignment, $compilationContext);
        }

        $coalesce = new CoalesceOperator();
        $current  = $this->currentValue($assignment, $coalesce, $compilationContext);

        $assignment['operator'] = AssignVariableOperator::OPERATOR_ASSIGN;

        $ifStatement = new IfStatement([
            'type'       => 'if',
            'expr'       => $coalesce->isNull($current->getName(), $assignment),
            'statements' => [
                $this->astNode($assignment, ['type' => 'let', 'assignments' => [$assignment]]),
            ],
        ]);
        $ifStatement->compile($compilationContext);

        if ($current->isTemporal()) {
            $this->releaseTemporary($current, $compilationContext);
        }
    }

    /**
     * The variable to test for null: the target itself when it is a local
     * that can hold null, otherwise a temporary with the value it has.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    private function currentValue(
        array $assignment,
        CoalesceOperator $coalesce,
        CompilationContext $compilationContext
    ): Variable {
        $symbolTable = $compilationContext->symbolTable;

        if ('variable' === $assignment['assign-type']) {
            $variable = $symbolTable->getVariableForRead($assignment['variable'], $compilationContext, $assignment);
            if (in_array($variable->getType(), ['variable', 'mixed'], true)) {
                return $variable;
            }
        }

        $exportSymbol = match ($assignment['assign-type']) {
            'dynamic-variable'        => new ExportSymbol(),
            'dynamic-variable-string' => new ExportSymbolString(),
            default                   => null,
        };
        if (null === $exportSymbol) {
            return $coalesce->readSilently($this->targetExpression($assignment), $compilationContext);
        }

        $temp = $symbolTable->getTempVariableForObserve('variable', $compilationContext);
        $exportSymbol->read(
            $temp,
            'dynamic-variable' === $assignment['assign-type']
                ? $symbolTable->getVariableForRead($assignment['variable'], $compilationContext, $assignment)
                : null,
            $compilationContext,
            $assignment
        );

        return $temp;
    }

    /**
     * The expression that reads the target of an assignment.
     *
     * @throws CompilerException
     */
    private function targetExpression(array $assignment): array
    {
        $node = fn (string $type, array $left, array $right): array => $this->astNode(
            $assignment,
            ['type' => $type, 'left' => $left, 'right' => $right]
        );
        $name = fn (string $key, string $type = 'variable'): array => $this->astNode(
            $assignment,
            ['type' => $type, 'value' => $assignment[$key]]
        );

        $target = match ($assignment['assign-type']) {
            'variable',
            'array-index'                      => $name('variable'),
            'object-property',
            'object-property-array-index'      => $node('property-access', $name('variable'), $name('property')),
            'variable-dynamic-object-property' => $node('property-dynamic-access', $name('variable'), $name('property')),
            'string-dynamic-object-property'   => $node(
                'property-string-access',
                $name('variable'),
                $name('property', 'string')
            ),
            'property-access'                  => $node('property-access', $assignment['left'], $name('property')),
            'static-property',
            'static-property-array-index'      => $node('static-property-access', $name('variable'), $name('property')),
            default                            => throw new CompilerException('Cannot use [] for reading', $assignment),
        };

        foreach ($assignment['index-expr'] ?? [] as $index) {
            $target = $node('array-access', $target, $index);
        }

        return $target;
    }

    /**
     * Drops the value of a temporary nothing reads any more.
     */
    private function releaseTemporary(Variable $temp, CompilationContext $compilationContext): void
    {
        $temp->initVariant($compilationContext);
        $temp->setIdle(true);
    }

    /**
     * Resolves the inner object of a nested object-property assignment
     * (e.g. `let a->b->c = expr;`) into a temporary variable and rewrites
     * the assignment as a regular object-property assignment on it.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2532
     *
     * @throws Exception
     * @throws ReflectionException
     */
    protected function resolveNestedObjectProperty(
        array $assignment,
        CompilationContext $compilationContext
    ): array {
        $tempVariable = $compilationContext->symbolTable->getTempVariableForObserveOrNullify(
            'variable',
            $compilationContext
        );

        $leftExpression = new Expression($assignment['left']);
        $leftExpression->setReadOnly(false);
        $leftExpression->setExpectReturn(true, $tempVariable);
        $resolvedLeft = $leftExpression->compile($compilationContext);

        if ('variable' !== $resolvedLeft->getType()) {
            throw new CompilerException(
                'Cannot use expression: ' . $resolvedLeft->getType() . ' as an object',
                $assignment['left']
            );
        }

        $assignment['assign-type'] = 'object-property';
        $assignment['variable']    = $resolvedLeft->getCode();
        unset($assignment['left']);

        return $assignment;
    }

    /**
     * Prepares a compound assignment to a property, `this->p op= e`,
     * `self::p op= e`, `this->{n} op= e` or `this->{"p"} op= e`.
     *
     * PHP evaluates `e` before it fetches the property, so an `e` that runs
     * code, such as a call that changes the property, is evaluated first, into
     * a value of its own. A dynamic name held by a native local is converted
     * once into a string temporary; any other name is converted by the kernel,
     * as PHP converts it.
     *
     * The property keeps its operator: PropertyOperator applies it the way
     * PHP's ASSIGN_OBJ_OP and ASSIGN_STATIC_PROP_OP do, in place.
     *
     * @throws Exception
     * @throws ReflectionException
     *
     * @see https://github.com/zephir-lang/zephir/issues/2753
     * @see https://github.com/zephir-lang/zephir/issues/2797
     * @see https://github.com/zephir-lang/zephir/issues/2808
     */
    protected function replacePropertyCompoundAssign(array $assignment, CompilationContext $compilationContext): array
    {
        if (!PropertyOperator::handles($assignment)) {
            return $assignment;
        }

        if (!EvaluationOrder::isInPlace($assignment['expr'])) {
            $assignment['expr'] = EvaluationOrder::run($assignment['expr'], $compilationContext);
        }

        if ('variable-dynamic-object-property' === $assignment['assign-type']) {
            $assignment['property'] = $this->propertyNameOnce($assignment, $compilationContext);
        }

        return $assignment;
    }

    /**
     * The name of `this->{name}` as a value the kernel can convert: a `var`,
     * `mixed` or `string` local as it is, a native one converted once into a
     * string temporary.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    private function propertyNameOnce(array $assignment, CompilationContext $compilationContext): string
    {
        $name = $compilationContext->symbolTable->getVariableForRead(
            $assignment['property'],
            $compilationContext,
            $assignment
        );
        if (in_array($name->getType(), ['variable', 'mixed', 'string'], true)) {
            return $assignment['property'];
        }

        $cast = new Expression($this->astNode($assignment, [
            'type'  => 'cast',
            'left'  => 'string',
            'right' => $this->astNode($assignment, ['type' => 'variable', 'value' => $assignment['property']]),
        ]));

        return (string) $cast->compile($compilationContext)->getCode();
    }

    /**
     * Rewrites `x /= e` and `x %= e` as `x = x / e` and `x = x % e`, so
     * DivOperator and ModOperator produce the value PHP does, with its
     * TypeError and its zero divisor guard. A C `/=` or `%=` on a typed local
     * would raise SIGFPE for a zero divisor, and `%=` on a C double does not
     * compile.
     *
     * `+=`, `-=` and `*=` on a `var` or `mixed` local are rewritten the same
     * way, so a string, null, array or bool operand reaches PHP's own
     * operator: the direct forms rejected a string or bool operand and
     * ignored `null`. Typed number locals keep their native C forms. A
     * property is rewritten by replacePropertyCompoundAssign().
     *
     * @see https://github.com/zephir-lang/zephir/issues/2675
     * @see https://github.com/zephir-lang/zephir/issues/2676
     */
    protected function replaceArithmeticAssignOnDirect(array $assignment, ?Variable $symbolVariable): array
    {
        $binaryOperator = match ($assignment['operator'] ?? null) {
            AssignVariableOperator::OPERATOR_ADD => BinaryOperator::OPERATOR_ADD,
            AssignVariableOperator::OPERATOR_SUB => BinaryOperator::OPERATOR_SUB,
            AssignVariableOperator::OPERATOR_MUL => BinaryOperator::OPERATOR_MUL,
            AssignVariableOperator::OPERATOR_DIV => BinaryOperator::OPERATOR_DIV,
            AssignVariableOperator::OPERATOR_MOD => BinaryOperator::OPERATOR_MOD,
            default                              => null,
        };
        if (null === $binaryOperator) {
            return $assignment;
        }

        $isDivMod = in_array($binaryOperator, [BinaryOperator::OPERATOR_DIV, BinaryOperator::OPERATOR_MOD], true);
        $targets  = $isDivMod
            ? ['variable', 'mixed', 'int', 'uint', 'long', 'ulong', 'double']
            : ['variable', 'mixed'];
        $dividend = match ($assignment['assign-type']) {
            'variable' => in_array($symbolVariable?->getType(), $targets, true)
                ? $this->astNode($assignment, ['type' => 'variable', 'value' => $assignment['variable']])
                : null,
            default    => null,
        };

        if (null === $dividend) {
            return $assignment;
        }

        $assignment['expr']     = $this->astNode($assignment, [
            'type'  => $binaryOperator,
            'left'  => $dividend,
            'right' => $assignment['expr'],
        ]);
        $assignment['operator'] = AssignVariableOperator::OPERATOR_ASSIGN;

        return $assignment;
    }

    /**
     * Evaluates the index expressions of `x[i] = e` before `e`, as PHP does.
     *
     * PHP compiles every index operand before the right-hand side and delays
     * only the fetches themselves (`zend_delayed_compile_dim()`,
     * Zend/zend_compile.c), so in `a[k()] = v()` the key is computed first and
     * `a[this->n] = this->bump()` uses the counter before the bump. A plain
     * variable index is the exception: a CV operand is read when the element
     * is written, after the right-hand side, so it stays where it is, and so
     * do literals and constants, which nothing can change.
     *
     * Each such index is compiled here, ahead of the right-hand side, and its
     * node is replaced by one naming the value it produced, which the
     * assignment handler then reads without evaluating anything again. The
     * last index stays where it is when the right-hand side emits no code,
     * because nothing runs after it that could free what it borrows.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    protected function evaluateIndexesFirst(array $assignment, CompilationContext $compilationContext): array
    {
        if (in_array($assignment['assign-type'], self::INDEXED_ASSIGN_TYPES, true)) {
            $assignment['index-expr'] = EvaluationOrder::runOffsets(
                $assignment['index-expr'],
                !EvaluationOrder::isInPlace($assignment['expr']),
                $compilationContext
            );
        }

        return $assignment;
    }

    /**
     * `x[i] = x` stores the array as it is before the write, as PHP does
     * (`zend_is_assign_to_self()`, Zend/zend_compile.c), so the value is
     * copied first. Without the copy the array would contain itself.
     */
    private function copySelfFirst(array $assignment, CompilationContext $compilationContext): array
    {
        if (
            !in_array($assignment['assign-type'], self::ELEMENT_ASSIGN_TYPES, true)
            || 'variable' !== $assignment['expr']['type']
            || $assignment['expr']['value'] !== $assignment['variable']
        ) {
            return $assignment;
        }

        $symbolTable = $compilationContext->symbolTable;
        $variable    = $symbolTable->getVariableForRead($assignment['variable'], $compilationContext, $assignment);
        if (!in_array($variable->getType(), ['variable', 'array'], true)) {
            return $assignment;
        }

        $temp = $symbolTable->getTempVariableForWrite('variable', $compilationContext);
        $compilationContext->backend->copyOnWrite($temp, $variable, $compilationContext);
        $temp->setIsInitialized(true, $compilationContext);
        $temp->setDynamicTypes('undefined');

        $assignment['expr']['value'] = $temp->getName();

        return $assignment;
    }

    /**
     * Copies the source position of the statement onto a synthesized node, so
     * a diagnostic about it points at the original `/=` or `%=`.
     */
    /**
     * `let <superglobal> = e`, `let <superglobal> op= e`, `let <superglobal>++`
     * and `let <superglobal>--`, as PHP assigns `$_GET`.
     *
     * The local of a superglobal only borrows the global's value, so it is
     * never written: the new value is built in a temporary and assigned to the
     * global (see Backend::assignSuperGlobal()). A compound operator applies to
     * the value the global has once `e` ran, as ASSIGN_OP does, so an `e` that
     * runs code is evaluated first and the global fetched again, since that
     * code may have replaced it.
     *
     * @throws Exception
     * @throws ReflectionException
     *
     * @see https://github.com/zephir-lang/zephir/issues/2856
     */
    private function assignSuperGlobal(
        array $assignment,
        Variable $superGlobal,
        CompilationContext $compilationContext,
        ReadDetector $readDetector
    ): void {
        $backend = $compilationContext->backend;
        $temp    = $compilationContext->symbolTable->getTempVariableForWrite('variable', $compilationContext);

        $assignment['variable'] = $temp->getName();

        if ('variable' !== $assignment['assign-type']) {
            $backend->copyOnWrite($temp, $superGlobal, $compilationContext);
            $temp->setIsInitialized(true, $compilationContext);
            $temp->setDynamicTypes('undefined');
            AssignmentFactory::process($assignment, $temp, null, $compilationContext, $readDetector);
            $backend->assignSuperGlobal($superGlobal, $temp, $compilationContext);

            return;
        }

        $operator = $assignment['operator'] ?? AssignVariableOperator::OPERATOR_ASSIGN;
        if (isset(self::COMPOUND_OPERATORS[$operator])) {
            $right = $assignment['expr'];
            if (!EvaluationOrder::isInPlace($right)) {
                $right = EvaluationOrder::run($right, $compilationContext);
                $backend->fetchGlobal($superGlobal, $compilationContext);
            }

            $assignment['expr'] = $this->astNode($assignment, [
                'type'  => self::COMPOUND_OPERATORS[$operator],
                'left'  => $this->astNode($assignment, ['type' => 'variable', 'value' => $superGlobal->getName()]),
                'right' => $right,
            ]);
        }

        $assignment['operator'] = AssignVariableOperator::OPERATOR_ASSIGN;

        $expression = new Expression($assignment['expr']);
        $expression->setExpectReturn(true, $temp);

        AssignmentFactory::process(
            $assignment,
            $temp,
            $expression->compile($compilationContext),
            $compilationContext,
            $readDetector
        );
        $backend->assignSuperGlobal($superGlobal, $temp, $compilationContext);
    }

    /**
     * `let x = e`, `let x op= e`, `let x++` and `let x--` for an `x` that is a
     * reference.
     *
     * The value is built in a temporary, because `e` may read it under another
     * name, and assigned by the kernel, because the reference may be one to a
     * typed property.
     *
     * @throws Exception
     * @throws ReflectionException
     *
     * @see https://github.com/zephir-lang/zephir/issues/609
     */
    private function assignReference(
        array $assignment,
        Variable $reference,
        CompilationContext $compilationContext,
        ReadDetector $readDetector
    ): void {
        $backend = $compilationContext->backend;

        $this->checkVariableReadOnly($assignment['variable'], $reference, $assignment);
        $reference->setIsInitialized(true, $compilationContext);
        $reference->setDynamicTypes('undefined');

        if ('variable' !== $assignment['assign-type']) {
            $backend->incrementReference($reference, 'incr' === $assignment['assign-type'], $compilationContext);

            return;
        }

        $operator   = $assignment['operator'] ?? AssignVariableOperator::OPERATOR_ASSIGN;
        $expression = new Expression($assignment['expr']);

        if (isset(ArrayIndexOperator::OPERATOR_FUNCTIONS[$operator])) {
            (new ArrayIndexOperator())->assignToReference(
                $reference,
                $expression->compile($compilationContext),
                $operator,
                $compilationContext
            );

            return;
        }

        $temp = $compilationContext->symbolTable->getTempVariableForWrite('variable', $compilationContext);
        $expression->setExpectReturn(true, $temp);

        $assignment['variable'] = $temp->getName();
        AssignmentFactory::process(
            $assignment,
            $temp,
            $expression->compile($compilationContext),
            $compilationContext,
            $readDetector
        );
        $backend->assignReference($reference, $temp, $compilationContext);
    }

    private function astNode(array $assignment, array $node): array
    {
        foreach (['file', 'line', 'char'] as $position) {
            if (isset($assignment[$position])) {
                $node[$position] = $assignment[$position];
            }
        }

        return $node;
    }

    /**
     * @throws CompilerException
     */
    protected function replaceAssignBitwiseOnDirect(array $assignment): array
    {
        switch ($assignment['operator']) {
            case AssignVariableOperator::OPERATOR_BITWISE_AND:
                $operator = BinaryOperator::OPERATOR_BITWISE_AND;
                break;

            case AssignVariableOperator::OPERATOR_BITWISE_OR:
                $operator = BinaryOperator::OPERATOR_BITWISE_OR;
                break;

            case AssignVariableOperator::OPERATOR_BITWISE_XOR:
                $operator = BinaryOperator::OPERATOR_BITWISE_XOR;
                break;

            case AssignVariableOperator::OPERATOR_BITWISE_SHIFTLEFT:
                $operator = BinaryOperator::OPERATOR_BITWISE_SHIFT_LEFT;
                break;

            case AssignVariableOperator::OPERATOR_BITWISE_SHIFTRIGHT:
                $operator = BinaryOperator::OPERATOR_BITWISE_SHIFT_RIGHT;
                break;

            default:
                return $assignment;
        }

        /**
         * An array element is read and written in place by the kernel.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2747
         */
        if (ArrayIndexOperator::handles($assignment)) {
            return $assignment;
        }

        /**
         * And a property, as PHP's ASSIGN_OBJ_OP.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2808
         */
        if (PropertyOperator::handles($assignment)) {
            return $assignment;
        }

        /**
         * So is a dynamic variable, `let {name} <<= 2`.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2710
         */
        if (in_array($assignment['assign-type'], ['dynamic-variable', 'dynamic-variable-string'], true)) {
            return $assignment;
        }

        if ('variable' !== $assignment['assign-type']) {
            throw new CompilerException(
                "Operator '" . $assignment['operator'] . "' is not supported assign-type: " . $assignment['assign-type']
            );
        }

        $assignment['expr']     = $this->astNode($assignment, [
            'type'                => $operator,
            'left'                => $this->astNode($assignment, ['type' => 'variable', 'value' => $assignment['variable']]),
            'right'               => $assignment['expr'],
            'compound-assignment' => true,
        ]);
        $assignment['operator'] = AssignVariableOperator::OPERATOR_ASSIGN;

        return $assignment;
    }
}
