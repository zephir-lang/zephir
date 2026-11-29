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
use Zephir\Code\Printer;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Detectors\ForValueUseDetector;
use Zephir\Detectors\WriteDetector;
use Zephir\Detectors\YieldDetector;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression;
use Zephir\Expression\Builder\BuilderFactory;
use Zephir\FunctionCall;
use Zephir\Name;
use Zephir\Optimizers\EvalExpression;
use Zephir\StatementsBlock;
use Zephir\Variable\Globals;
use Zephir\Variable\Variable;

use function count;

class ForStatement extends StatementAbstract
{
    /**
     * @throws Exception
     * @throws ReflectionException
     */
    public function compile(CompilationContext $compilationContext): void
    {
        $this->bindSuperGlobals($compilationContext);

        $exprRaw = $this->statement['expr'];

        /*
         * TODO: implement optimizers here
         */
        /**
         * `range()` with named arguments is left to the engine, which binds
         * them; `iterator()` only exists in Zephir and has no names (#2824).
         */
        $named = 'fcall' === $exprRaw['type'] && FunctionCall::hasNamedArgument($exprRaw);
        if ($named && 'iterator' === $exprRaw['name']) {
            throw new CompilerException('Named arguments cannot be passed to the built-in function iterator()', $exprRaw);
        }

        if ('fcall' === $exprRaw['type'] && !$named) {
            if ('range' === $exprRaw['name']) {
                $status = $this->compileRange($exprRaw, $compilationContext);
                if (false !== $status) {
                    return;
                }
            }

            if ('iterator' === $exprRaw['name']) {
                $status = $this->compileIterator($exprRaw, $compilationContext);
                if (false !== $status) {
                    return;
                }
            }
        }

        /*
         * The `..` / `...` range operators desugar to `range(left, right)`. Route
         * them through the same integer counting-loop codegen as an explicit
         * `range()` call so `for i in 0..n` does not materialise an intermediate
         * array. If compileRange() bails (non-int-compatible bounds, e.g. char or
         * float ranges), fall through to the generic array path below. See #2433.
         */
        if ('irange' === $exprRaw['type'] || 'erange' === $exprRaw['type']) {
            $rangeExpr = [
                'type'       => 'fcall',
                'name'       => 'range',
                'parameters' => [
                    ['parameter' => $exprRaw['left']],
                    ['parameter' => $exprRaw['right']],
                ],
                'file'       => $this->statement['file'],
                'line'       => $this->statement['line'],
                'char'       => $this->statement['char'],
            ];

            $status = $this->compileRange($rangeExpr, $compilationContext);
            if (false !== $status) {
                return;
            }
        }

        $expr = new Expression($exprRaw);
        $expr->setReadOnly(true);
        $expression = $expr->compile($compilationContext);

        /**
         * Check for traversing a constant string
         */
        if ('string' === $expression->getType()) {
            $this->compileStringTraverse($expression, $compilationContext);

            return;
        }

        if ('variable' !== $expression->getType() && 'array' !== $expression->getType()) {
            throw new CompilerException('Unknown type: ' . $expression->getType(), $exprRaw);
        }

        $exprVariable = $compilationContext->symbolTable->getVariableForRead(
            $expression->getCode(),
            $compilationContext,
            $this->statement['expr'],
        );
        switch ($exprVariable->getType()) {
            case 'variable':
                /**
                 * A generator step resumes by jumping straight back into the
                 * loop, past anything computed ahead of it, so the alias below
                 * would be stale on the second pass. Traversing a dynamically
                 * typed string is not supported there; it keeps raising the
                 * not-iterable exception, as it always has.
                 */
                $exprVariable = $compilationContext->currentMethod?->isGeneratorStep()
                    ? $exprVariable
                    : $this->materializeDynamicString($exprVariable, $compilationContext);

                $this->compileHashTraverse($compilationContext, $exprVariable);
                break;

            case 'array':
                $this->compileHashTraverse($compilationContext, $exprVariable);
                break;

            case 'string':
                /**
                 * A `var` value takes the characters as 1-character strings,
                 * as it does from a `var` source (#2773).
                 */
                if ($this->hasDynamicValue($compilationContext)) {
                    $this->compileHashTraverse(
                        $compilationContext,
                        $compilationContext->currentMethod?->isGeneratorStep()
                            ? $exprVariable
                            : $this->materializeDynamicString($exprVariable, $compilationContext)
                    );
                    break;
                }

                $this->compileStringTraverse($expression, $compilationContext, $exprVariable);
                break;

            default:
                throw new CompilerException('Cannot traverse value type: ' . $exprVariable->getType(), $exprRaw);
        }
    }

    /**
     * Whether the loop assigns its value to a `var`.
     */
    private function hasDynamicValue(CompilationContext $compilationContext): bool
    {
        $name = $this->statement['value'] ?? '_';
        if ('_' === $name || !$compilationContext->symbolTable->hasVariable($name)) {
            return false;
        }

        return 'variable' === $compilationContext->symbolTable->getVariable($name)->getType();
    }

    /**
     * Lets a dynamically typed source hold a string.
     *
     * A declared `string` traverses its bytes, so a `var` holding one should
     * too, but only the runtime knows which it is. Materialising the bytes
     * into an array keeps the loop body emitted once: the alternative, a
     * second loop header with its own copy of the body, doubles the generated
     * code of every dynamic `for..in` in the project.
     *
     * @throws Exception
     */
    private function materializeDynamicString(
        Variable $exprVariable,
        CompilationContext $compilationContext
    ): Variable {
        $compilationContext->headersManager->add('kernel/string');

        $codePrinter = $compilationContext->codePrinter;
        $source      = $compilationContext->backend->getVariableCode($exprVariable);

        /**
         * The loop iterates through a pointer, so a non-string source is
         * aliased rather than copied. Taking a reference to it instead would
         * make the container shared, and a body that writes back to it -- the
         * `for key, _ in _SESSION { unset _SESSION[key]; }` idiom -- would
         * separate the array mid-iteration.
         */
        $iterable = $compilationContext->symbolTable->addTemp('variable', $compilationContext);
        $iterable->setIsDoublePointer(true);

        /**
         * `Backend::forStatement()` drops the array or the Iterator branch
         * when inference proves one unreachable. The alias has to carry the
         * source's inferred types across, plus the array the characters go
         * into, or every dynamic loop would grow a second branch it can never
         * enter. An unknown source keeps both branches, exactly as before.
         */
        $sourceTypes = $exprVariable->getDynamicTypes();

        if (!isset($sourceTypes['unknown'])) {
            $iterable->setDynamicTypes(array_merge(array_keys($sourceTypes), ['array']));
        }

        $codePrinter->output(sprintf('if (Z_TYPE_P(%s) == IS_STRING) {', $source));
        $codePrinter->increaseLevel();

        $characters = $compilationContext->symbolTable->getTempVariableForWrite('variable', $compilationContext);

        $codePrinter->output(sprintf(
            'zephir_string_to_char_array(%s, %s);',
            $compilationContext->backend->getVariableCode($characters),
            $source
        ));
        $codePrinter->output(sprintf(
            '%s = %s;',
            $iterable->getName(),
            $compilationContext->backend->getVariableCode($characters)
        ));
        $codePrinter->decreaseLevel();
        $codePrinter->output('} else {');
        $codePrinter->increaseLevel();
        $codePrinter->output(sprintf('%s = %s;', $iterable->getName(), $source));
        $codePrinter->decreaseLevel();
        $codePrinter->output('}');

        return $iterable;
    }

    /**
     * Compiles traversing of hash values.
     *
     * - Evaluated expression must be a zval
     * - A key must be a zval
     * - A value must be a zval
     */
    /**
     * `for k, _GET in a`: a superglobal key or value is assigned to the global
     * on each iteration, as PHP's foreach assigns `$_GET`. The loop writes a
     * temporary instead, and the body starts by assigning it with `let`, which
     * writes the global (the superglobal's local only borrows it).
     *
     * @see https://github.com/zephir-lang/zephir/issues/2856
     */
    private function bindSuperGlobals(CompilationContext $compilationContext): void
    {
        $globals     = new Globals();
        $symbolTable = $compilationContext->symbolTable;
        $where       = [
            'file' => $this->statement['file'] ?? null,
            'line' => $this->statement['line'] ?? null,
            'char' => $this->statement['char'] ?? null,
        ];
        $assignments = [];

        foreach (['key', 'value'] as $position) {
            $name = $this->statement[$position] ?? '_';
            if (!$globals->isSuperGlobal($name)) {
                continue;
            }

            /**
             * A local declared with the name is an ordinary variable.
             */
            if ($symbolTable->hasVariable($name) && !$symbolTable->getVariable($name)->isSuperGlobal()) {
                continue;
            }

            $temp = $symbolTable->addTemp('variable', $compilationContext);
            $temp->setDynamicTypes('undefined');
            $this->statement[$position] = $temp->getName();

            $assignments[] = $where + [
                'assign-type' => 'variable',
                'operator'    => 'assign',
                'variable'    => $name,
                'expr'        => $where + ['type' => 'variable', 'value' => $temp->getName()],
            ];
        }

        if ([] !== $assignments) {
            $this->statement['statements'] = array_merge(
                [$where + ['type' => 'let', 'assignments' => $assignments]],
                $this->statement['statements'] ?? []
            );
        }
    }

    public function compileHashTraverse(
        CompilationContext $compilationContext,
        Variable $exprVariable
    ): void {
        /**
         * Initialize 'key' variable
         */
        if (isset($this->statement['key'])) {
            if ('_' != $this->statement['key']) {
                $keyVariable = $compilationContext->symbolTable->getVariableForWrite(
                    $this->statement['key'],
                    $compilationContext,
                    $this->statement['expr']
                );
                if ('variable' != $keyVariable->getType()) {
                    throw new CompilerException(
                        'Cannot use variable: '
                        . $this->statement['key']
                        . ' type: '
                        . $keyVariable->getType()
                        . ' as key in hash traversal',
                        $this->statement['expr']
                    );
                }
            } else {
                $keyVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                    'variable',
                    $compilationContext
                );
            }

            $keyVariable->setMustInitNull(true);
            $keyVariable->setIsInitialized(true, $compilationContext);
            $keyVariable->setDynamicTypes('undefined');
        }

        /**
         * Initialize 'value' variable
         */
        if (isset($this->statement['value'])) {
            if ('_' != $this->statement['value']) {
                $variable = $compilationContext->symbolTable->getVariableForWrite(
                    $this->statement['value'],
                    $compilationContext,
                    $this->statement['expr']
                );
                if ('variable' != $variable->getType()) {
                    throw new CompilerException(
                        'Cannot use variable: '
                        . $this->statement['value']
                        . ' type: '
                        . $variable->getType()
                        . ' as value in hash traversal',
                        $this->statement['expr']
                    );
                }
            } else {
                $variable = $compilationContext->symbolTable->getTempVariableForWrite('variable', $compilationContext);
            }

            $variable->setMustInitNull(true);
            $variable->setIsInitialized(true, $compilationContext);
            $variable->increaseVariantIfNull();
            $variable->setDynamicTypes('undefined');
        }

        /**
         * Variables are initialized in a different way inside cycle
         */
        ++$compilationContext->insideCycle;

        $duplicateHash = '0';
        $duplicateKey  = true;

        /**
         * We have to check if hashes are modified within the for's block.
         */
        $st = null;
        if (isset($this->statement['statements'])) {
            /**
             * Create the statements block here to obtain the last use line.
             */
            $st = new StatementsBlock($this->statement['statements']);

            $detector = new ForValueUseDetector();
            if ($detector->detect($exprVariable->getName(), $this->statement['statements'])) {
                $duplicateHash = '1';
            }

            /**
             * Detect if the key is modified or passed to an external scope
             */
            if (isset($this->statement['key'])) {
                if (!$keyVariable->isTemporal()) {
                    $detector->setDetectionFlags(WriteDetector::DETECT_ALL);
                    if ($detector->detect($keyVariable->getName(), $this->statement['statements'])) {
                        $duplicateKey = true;
                    }
                }
            }
        }

        $compilationContext->backend->forStatement(
            $exprVariable,
            isset($this->statement['key']) ? $keyVariable : null,
            isset($this->statement['value']) ? $variable : null,
            $duplicateKey,
            $duplicateHash,
            $this->statement,
            $st,
            $compilationContext
        );

        /**
         * Restore the cycle counter
         */
        --$compilationContext->insideCycle;
    }

    /**
     * Compiles a 'for' statement that use an 'iterator' as expression.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function compileIterator(array $exprRaw, CompilationContext $compilationContext): void
    {
        /**
         * A raw zend_object_iterator * cannot be saved across a generator
         * suspension; see issue #1849.
         */
        if (
            $compilationContext->currentMethod?->isGeneratorStep()
            && isset($this->statement['statements'])
            && (new YieldDetector())->detect($this->statement['statements'])
        ) {
            throw new CompilerException(
                "'yield' inside `for ... in iterator(...)` is not supported: the underlying "
                . 'zend_object_iterator cannot be suspended. Iterate the object directly '
                . '(`for x in obj`) or materialize it into an array first.',
                $this->statement
            );
        }

        $iteratorVariable = $compilationContext->symbolTable->getTempVariableForWrite(
            'zend_object_iterator',
            $compilationContext
        );
        $compilationContext->headersManager->add('kernel/iterator');
        $codePrinter = $compilationContext->codePrinter;

        /**
         * Resolve first parameter of iterator(p).
         */
        $expr = new Expression($exprRaw['parameters'][0]['parameter']);
        $expr->setReadOnly(false);
        $expression = $expr->compile($compilationContext);

        if ('variable' != $expression->getType()) {
            throw new CompilerException('Unknown type: ' . $expression->getType(), $exprRaw);
        }

        $exprVariable = $compilationContext->symbolTable->getVariableForRead(
            $expression->getCode(),
            $compilationContext,
            $this->statement['expr']
        );

        /**
         * Initialize 'key' variable
         */
        if (isset($this->statement['key'])) {
            if ('_' != $this->statement['key']) {
                $keyVariable = $compilationContext->symbolTable->getVariableForWrite(
                    $this->statement['key'],
                    $compilationContext,
                    $this->statement['expr']
                );
                if ('variable' != $keyVariable->getType()) {
                    throw new CompilerException(
                        'Cannot use variable: '
                        . $this->statement['key']
                        . ' type: '
                        . $keyVariable->getType()
                        . ' as key in hash traversal',
                        $this->statement['expr']
                    );
                }
            } else {
                /**
                 * Anonymous key variable.
                 */
                $keyVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                    'variable',
                    $compilationContext
                );
                $keyVariable->increaseUses();
            }

            $keyVariable->setMustInitNull(true);
            $keyVariable->setIsInitialized(true, $compilationContext);
            $keyVariable->setDynamicTypes('undefined');
        }

        /**
         * Initialize 'value' variable
         */
        if (isset($this->statement['value'])) {
            if ('_' != $this->statement['value']) {
                $variable = $compilationContext->symbolTable->getVariableForWrite(
                    $this->statement['value'],
                    $compilationContext,
                    $this->statement['expr']
                );
                if ('variable' != $variable->getType()) {
                    throw new CompilerException(
                        'Cannot use variable: '
                        . $this->statement['value']
                        . ' type: '
                        . $variable->getType()
                        . ' as value in hash traversal',
                        $this->statement['expr']
                    );
                }
            } else {
                /**
                 * Anonymous value variable.
                 */
                $variable = $compilationContext->symbolTable->getTempVariableForWrite('variable', $compilationContext);
                $variable->increaseUses();
            }

            $variable->setMustInitNull(true);
            $variable->setIsInitialized(true, $compilationContext);
            $variable->setDynamicTypes('undefined');
        }

        /**
         * Variables are initialized in a different way inside cycle
         */
        ++$compilationContext->insideCycle;

        $codePrinter->output(
            $iteratorVariable->getName() . ' = zephir_get_iterator(' . $compilationContext->backend->getVariableCode(
                $exprVariable
            ) . ');'
        );

        /*
         * zephir_get_iterator() returns NULL — after throwing a TypeError —
         * when the operand isn't an Iterator/IteratorAggregate. Guard every
         * subsequent funcs->* dereference; otherwise the segfault from
         * https://github.com/zephir-lang/zephir/issues/820 reappears.
         */
        $itName = $iteratorVariable->getName();
        $codePrinter->output('if (EXPECTED(' . $itName . ' != NULL)) {');
        $codePrinter->output("\t" . $itName . '->funcs->rewind(' . $itName . ');');
        $codePrinter->output(
            "\t"
            . 'for (;'
            . $itName
            . '->funcs->valid('
            . $itName
            . ') == SUCCESS && !EG(exception); '
            . $itName
            . '->funcs->move_forward('
            . $itName
            . ')) {'
        );

        if (isset($this->statement['key'])) {
            $compilationContext->symbolTable->mustGrownStack(true);
            $codePrinter->output(
                "\t"
                . 'ZEPHIR_GET_IMKEY('
                . $keyVariable->getName()
                . ', '
                . $iteratorVariable->getName()
                . ');'
            );
        }

        if (isset($this->statement['value'])) {
            $compilationContext->symbolTable->mustGrownStack(true);
            $codePrinter->increaseLevel();
            $codePrinter->output('{');
            $codePrinter->increaseLevel();
            $compilationContext->symbolTable->mustGrownStack(true);
            $compilationContext->codePrinter->output(
                'ZEPHIR_ITERATOR_COPY('
                . $compilationContext->backend->getVariableCode($variable)
                . ', '
                . $iteratorVariable->getName()
                . ');'
            );
            $codePrinter->decreaseLevel();
            $codePrinter->output('}');
            $codePrinter->decreaseLevel();
        }

        /**
         * Compile statements in the 'for' block
         */
        $this->compileStatementsForBlock($compilationContext, $codePrinter);

        $compilationContext->backend->destroyIterator($iteratorVariable, $compilationContext);

        /* Close `if (_it != NULL) {` opened before the rewind call. */
        $codePrinter->output('}');
    }

    /**
     * Compiles a for statement that use a 'range' as expression.
     *
     * @throws ReflectionException
     * @throws Exception
     */
    public function compileRange(array $exprRaw, CompilationContext $compilationContext): bool
    {
        if (!count($exprRaw['parameters'])) {
            return false;
        }

        if (count($exprRaw['parameters']) > 3) {
            return false;
        }

        $functionCall = new FunctionCall();
        $parameters   = $functionCall->getResolvedParamsAsExpr($exprRaw['parameters'], $compilationContext, $exprRaw);

        if (2 != count($parameters) && 3 != count($parameters)) {
            throw new CompilerException(
                'Wrong number of parameters',
                $this->statement['expr']
            );
        }

        if ('variable' != $parameters[0]->getType()) {
            if (!$parameters[0]->isIntCompatibleType()) {
                return false;
            }
        }

        if ('variable' != $parameters[1]->getType()) {
            if (!$parameters[1]->isIntCompatibleType()) {
                return false;
            }
        }

        $codePrinter = $compilationContext->codePrinter;
        $exprBuilder = BuilderFactory::getInstance();

        /**
         * Initialize 'key' variable
         */
        if (isset($this->statement['key'])) {
            /**
             * This variable is used to check if the loop is in its first iteration.
             */
            $keyVariable = $compilationContext->symbolTable->getTempVariableForWrite(
                'long',
                $compilationContext,
                $this->statement
            );
            $keyVariable->increaseUses();
        }

        /**
         * This variable is used to check if the loop is in its first iteration.
         */
        $flagVariable = $compilationContext->symbolTable->getTempVariableForWrite(
            'bool',
            $compilationContext,
            $this->statement
        );

        if ('variable' != $parameters[0]->getType()) {
            $tempVariable = $compilationContext->symbolTable->addTemp($parameters[0]->getType(), $compilationContext);
        } else {
            $rangeVariable = $compilationContext->symbolTable->getVariableForRead(
                $parameters[0]->getCode(),
                $compilationContext,
                $this->statement['expr']
            );
            $tempVariable  = $compilationContext->symbolTable->addTemp($rangeVariable->getType(), $compilationContext);
        }

        /**
         * Create a copy of the current value in the end of the range to avoid modify the range
         * inside the cycle
         */
        if ('variable' != $parameters[1]->getType()) {
            $upperBoundVariable = $compilationContext->symbolTable->getTempVariable(
                $parameters[1]->getType(),
                $compilationContext
            );
        } else {
            $rangeVariable      = $compilationContext->symbolTable->getVariableForRead(
                $parameters[1]->getCode(),
                $compilationContext,
                $this->statement['expr']
            );
            $upperBoundVariable = $compilationContext->symbolTable->getTempVariable(
                $rangeVariable->getType(),
                $compilationContext
            );
        }

        /**
         * Create an implicit 'let' operation to set the current value in the upper bound of the range.
         */
        $builderLet = $exprBuilder->statements()->let();
        $builderLet->setAssignments([
            $exprBuilder->operators()
                        ->assignVariable(
                            $upperBoundVariable->getName(),
                            $exprBuilder->literal($parameters[1]->getType(), $parameters[1]->getCode())
                                        ->setFile($this->statement['file'])
                                        ->setLine($this->statement['line'])
                                        ->setChar($this->statement['char'])
                        )
                        ->setFile($this->statement['file'])
                        ->setLine($this->statement['line'])
                        ->setChar($this->statement['char']),
        ]);

        $statement = new LetStatement($builderLet->build());
        $statement->compile($compilationContext);

        if ($this->statement['reverse']) {
            /**
             * Create an implicit 'let' operation for the initialize expression
             */
            $builderLet->setAssignments([
                $exprBuilder->operators()
                            ->assignVariable(
                                $tempVariable->getName(),
                                $exprBuilder->variable($upperBoundVariable->getName())
                                            ->setFile($this->statement['file'])
                                            ->setLine($this->statement['line'])
                                            ->setChar($this->statement['char'])
                            )
                            ->setFile($this->statement['file'])
                            ->setLine($this->statement['line'])
                            ->setChar($this->statement['char']),
            ]);
        } else {
            /**
             * Create an implicit 'let' operation for the initialize expression
             */
            $builderLet->setAssignments([
                $exprBuilder->operators()
                            ->assignVariable(
                                $tempVariable->getName(),
                                $exprBuilder->literal($parameters[0]->getType(), $parameters[0]->getCode())
                                            ->setFile($this->statement['file'])
                                            ->setLine($this->statement['line'])
                                            ->setChar($this->statement['char'])
                            )
                            ->setFile($this->statement['file'])
                            ->setLine($this->statement['line'])
                            ->setChar($this->statement['char']),
            ]);
        }

        $statement = new LetStatement($builderLet->build());
        $statement->compile($compilationContext);

        /**
         * Initialize 'key' variable
         */
        if (isset($this->statement['key'])) {
            $codePrinter->output($keyVariable->getName() . ' = 0;');
        }
        $codePrinter->output($flagVariable->getName() . ' = 0;');

        if ($this->statement['reverse']) {
            $conditionExpr = [
                'type'  => 'greater-equal',
                'left'  => ['type' => 'variable', 'value' => $tempVariable->getName()],
                'right' => ['type' => $parameters[0]->getType(), 'value' => $parameters[0]->getCode()],
            ];
        } else {
            $conditionExpr = [
                'type'  => 'less-equal',
                'left'  => ['type' => 'variable', 'value' => $tempVariable->getName()],
                'right' => ['type' => 'variable', 'value' => $upperBoundVariable->getName()],
            ];
        }

        $expr      = new EvalExpression();
        $condition = $expr->optimize($conditionExpr, $compilationContext);

        $codePrinter->output('if (' . $condition . ') {');
        $codePrinter->increaseLevel();

        /**
         * Inside a cycle
         */
        ++$compilationContext->insideCycle;

        $codePrinter->output('while (1) {');
        $codePrinter->increaseLevel();

        $codePrinter->output('if (' . $flagVariable->getName() . ') {');

        $codePrinter->increaseLevel();

        if (isset($this->statement['key'])) {
            $codePrinter->output($keyVariable->getName() . '++;');
        }

        if ($this->statement['reverse']) {
            if (!isset($parameters[2])) {
                $statement = new LetStatement([
                    'type'        => 'let',
                    'assignments' => [
                        [
                            'assign-type' => 'decr',
                            'variable'    => $tempVariable->getName(),
                            'file'        => $this->statement['file'],
                            'line'        => $this->statement['line'],
                            'char'        => $this->statement['char'],
                        ],
                    ],
                ]);
            } else {
                $statement = new LetStatement([
                    'type'        => 'let',
                    'assignments' => [
                        [
                            'assign-type' => 'variable',
                            'operator'    => 'sub-assign',
                            'variable'    => $tempVariable->getName(),
                            'expr'        => [
                                'type'  => $parameters[2]->getType(),
                                'value' => $parameters[2]->getCode(),
                                'file'  => $this->statement['file'],
                                'line'  => $this->statement['line'],
                                'char'  => $this->statement['char'],
                            ],
                            'file'        => $this->statement['file'],
                            'line'        => $this->statement['line'],
                            'char'        => $this->statement['char'],
                        ],
                    ],
                ]);
            }
        } else {
            if (!isset($parameters[2])) {
                $statement = new LetStatement([
                    'type'        => 'let',
                    'assignments' => [
                        [
                            'assign-type' => 'incr',
                            'variable'    => $tempVariable->getName(),
                            'file'        => $this->statement['file'],
                            'line'        => $this->statement['line'],
                            'char'        => $this->statement['char'],
                        ],
                    ],
                ]);
            } else {
                $statement = new LetStatement([
                    'type'        => 'let',
                    'assignments' => [
                        [
                            'assign-type' => 'variable',
                            'operator'    => 'add-assign',
                            'variable'    => $tempVariable->getName(),
                            'expr'        => [
                                'type'  => $parameters[2]->getType(),
                                'value' => $parameters[2]->getCode(),
                                'file'  => $this->statement['file'],
                                'line'  => $this->statement['line'],
                                'char'  => $this->statement['char'],
                            ],
                            'file'        => $this->statement['file'],
                            'line'        => $this->statement['line'],
                            'char'        => $this->statement['char'],
                        ],
                    ],
                ]);
            }
        }
        $statement->compile($compilationContext);

        /**
         * Multi-line conditions would need to be regenerated here.
         */
        $condition = $expr->optimize($conditionExpr, $compilationContext);
        $codePrinter->output('if (!(' . $condition . ')) {');
        $codePrinter->output("\t" . 'break;');
        $codePrinter->output('}');

        $codePrinter->decreaseLevel();

        $codePrinter->output('} else {');
        $codePrinter->output("\t" . $flagVariable->getName() . ' = 1;');
        $codePrinter->output('}');

        /**
         * Initialize 'key' variable
         */
        if (isset($this->statement['key'])) {
            /**
             * Check for anonymous variables
             */
            if ('_' != $this->statement['key']) {
                $keyVariableName = $this->statement['key'];
            } else {
                $keyVariableName = $keyVariable->getName();
            }

            /**
             * Create an implicit 'let' operation, TODO: use a builder.
             */
            $this->getLetStatement($keyVariableName, $keyVariable, $compilationContext);
        }

        /**
         * Initialize 'value' variable
         */
        if (isset($this->statement['value'])) {
            /**
             * Check for anonymous variables
             */
            if ('_' != $this->statement['value']) {
                $valueVariable = $this->statement['value'];
            } else {
                $valueVariable = $tempVariable->getName();
            }

            /**
             * Create an implicit 'let' operation, TODO: use a builder.
             */
            $this->getLetStatement($valueVariable, $tempVariable, $compilationContext);
        }

        $codePrinter->decreaseLevel();

        /**
         * Compile statements in the 'for' block
         */
        $this->compileStatementsForBlock($compilationContext, $codePrinter);
        $codePrinter->decreaseLevel();
        $codePrinter->output('}');

        return true;
    }

    /**
     * Compiles traversing of string values
     * - Evaluated expression must be a string
     * - Every key must be an integer or compatible
     * - Every value must be a char/integer or compatible.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function compileStringTraverse(
        CompiledExpression $expression,
        CompilationContext $compilationContext,
        ?Variable $exprVariable = null,
    ): void {
        $codePrinter = $compilationContext->codePrinter;

        /**
         * Initialize 'key' variable
         */
        if (isset($this->statement['key'])) {
            if ('_' != $this->statement['key']) {
                $keyVariable = $compilationContext->symbolTable->getVariableForWrite(
                    $this->statement['key'],
                    $compilationContext,
                    $this->statement['expr']
                );
                switch ($keyVariable->getType()) {
                    case 'int':
                    case 'uint':
                    case 'long':
                    case 'ulong':
                    case 'char':
                    case 'uchar':
                        break;
                    default:
                        throw new CompilerException(
                            'Cannot use variable: '
                            . $this->statement['key']
                            . ' type: '
                            . $keyVariable->getType()
                            . ' as key in string traversal',
                            $this->statement['expr']
                        );
                }
            } else {
                $keyVariable = $compilationContext->symbolTable->getTempVariableForWrite('int', $compilationContext);
                $keyVariable->increaseUses();
            }

            $keyVariable->setMustInitNull(true);
            $keyVariable->setIsInitialized(true, $compilationContext);
        }

        /**
         * Initialize 'value' variable
         */
        if (isset($this->statement['value'])) {
            if ('_' != $this->statement['value']) {
                $variable = $compilationContext->symbolTable->getVariableForWrite(
                    $this->statement['value'],
                    $compilationContext,
                    $this->statement['expr']
                );
                switch ($variable->getType()) {
                    case 'int':
                    case 'uint':
                    case 'long':
                    case 'ulong':
                    case 'char':
                    case 'uchar':
                        break;
                    default:
                        throw new CompilerException(
                            'Cannot use variable: '
                            . $this->statement['value']
                            . ' type: '
                            . $variable->getType()
                            . ' as value in string traversal',
                            $this->statement['expr']
                        );
                }
            } else {
                $variable = $compilationContext->symbolTable->getTempVariableForWrite('char', $compilationContext);
                $variable->increaseUses();
            }

            $variable->setMustInitNull(true);
            $variable->setIsInitialized(true, $compilationContext);
        }

        $tempVariable = $compilationContext->symbolTable->addTemp('long', $compilationContext);

        /**
         * Create a temporary value to store the constant string
         */
        if ('string' == $expression->getType()) {
            $constantVariable = $compilationContext->symbolTable->getTempLocalVariableForWrite(
                'variable',
                $compilationContext
            );

            $compilationContext->backend->assignString(
                $constantVariable,
                Name::addSlashes($expression->getCode()),
                $compilationContext,
            );

            $stringVariable = $constantVariable;
        } else {
            $stringVariable = $exprVariable;
        }

        $stringVariableCode = $compilationContext->backend->getVariableCode($stringVariable);
        if ($this->statement['reverse']) {
            $codePrinter->output(
                'for ('
                . $tempVariable->getName()
                . ' = (zend_long) Z_STRLEN_P('
                . $stringVariableCode
                . ') - 1; '
                . $tempVariable->getName()
                . ' >= 0; '
                . $tempVariable->getName()
                . '--) {'
            );
        } else {
            $codePrinter->output(
                'for ('
                . $tempVariable->getName()
                . ' = 0; '
                . $tempVariable->getName()
                . ' < Z_STRLEN_P('
                . $stringVariableCode
                . '); '
                . $tempVariable->getName()
                . '++) {'
            );
        }

        if (isset($this->statement['key'])) {
            $codePrinter->output(
                "\t"
                . $keyVariable->getName()
                . ' = '
                . $tempVariable->getName()
                . '; '
            );
        }

        $compilationContext->headersManager->add('kernel/operators');
        $codePrinter->output(
            "\t" . $variable->getName(
            ) . ' = ZEPHIR_STRING_OFFSET(' . $stringVariableCode . ', ' . $tempVariable->getName() . ');'
        );

        /**
         * Variables are initialized in a different way inside cycle
         */
        ++$compilationContext->insideCycle;

        /**
         * Compile statements in the 'for' block
         */
        $this->compileStatementsForBlock($compilationContext, $codePrinter);
    }

    /**
     * @throws Exception
     * @throws ReflectionException
     */
    private function compileStatementsForBlock(
        CompilationContext $compilationContext,
        ?Printer $codePrinter
    ): void {
        if (isset($this->statement['statements'])) {
            $st = new StatementsBlock($this->statement['statements']);
            $st->isLoop(true);
            if (isset($this->statement['key'])) {
                $st->getMutateGatherer()->increaseMutations($this->statement['key']);
            }
            $st->getMutateGatherer()->increaseMutations($this->statement['value']);
            $st->compile($compilationContext);
        }

        /**
         * Restore the cycle counter
         */
        --$compilationContext->insideCycle;

        $codePrinter->output('}');
    }

    /**
     * @throws Exception
     * @throws ReflectionException
     */
    private function getLetStatement(
        mixed $keyVariableName,
        Variable $keyVariable,
        CompilationContext $compilationContext
    ): void {
        $statement = new LetStatement([
            'type'        => 'let',
            'assignments' => [
                [
                    'assign-type' => 'variable',
                    'variable'    => $keyVariableName,
                    'operator'    => 'assign',
                    'expr'        => [
                        'type'  => 'variable',
                        'value' => $keyVariable->getName(),
                        'file'  => $this->statement['file'],
                        'line'  => $this->statement['line'],
                        'char'  => $this->statement['char'],
                    ],
                    'file'        => $this->statement['file'],
                    'line'        => $this->statement['line'],
                    'char'        => $this->statement['char'],
                ],
            ],
        ]);

        $statement->compile($compilationContext);
    }
}
