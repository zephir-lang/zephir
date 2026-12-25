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
use Zephir\Passes\MutateGathererPass;
use Zephir\Statements\StatementFactory;
use Zephir\Types\TypeRegistry;

use function array_pop;
use function count;
use function filter_var;
use function getenv;
use function in_array;
use function sprintf;

use const FILTER_VALIDATE_BOOLEAN;

/**
 * This represents a single basic block in Zephir.
 * A statements block is simply a container of instructions that execute sequentially.
 */
class StatementsBlock
{
    /**
     * Statement types that are not reported as unreachable code.
     *
     * A dead `break`/`continue` is a no-op and a `comment` is not code; PHP
     * warns about none of them.
     *
     * @see https://github.com/zephir-lang/zephir/issues/1704
     */
    private const SILENT_WHEN_UNREACHABLE = ['break', 'continue', 'comment'];

    protected bool $loop = false;
    protected bool $debug = false;
    protected ?array $lastStatement = null;
    protected ?MutateGathererPass $mutateGatherer = null;
    protected ?bool $unreachable = null;

    public function __construct(protected array $statements)
    {
        $debug = false;
        if (getenv('ZEPHIR_DEBUG')) {
            // Do not use this feature for typical use case.
            // Enabling debug mode using env var provided only for
            // testing purposes and may be removed in the future.
            // You SHOULD NOT rely on this possibility.
            $debug = getenv('ZEPHIR_DEBUG');
        }

        $this->debug = filter_var($debug, FILTER_VALIDATE_BOOLEAN);
    }

    /**
     * @param CompilationContext $compilationContext
     * @param bool               $unreachable
     * @param int                $branchType
     *
     * @return Branch
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function compile(
        CompilationContext $compilationContext,
        ?bool $unreachable = null,
        int $branchType = Branch::TYPE_UNKNOWN
    ): Branch {
        $compilationContext->codePrinter->increaseLevel();
        ++$compilationContext->currentBranch;

        /**
         * Create a new branch.
         */
        $currentBranch = new Branch();
        $currentBranch->setType($branchType);
        $currentBranch->setUnreachable($unreachable);

        /**
         * Activate branch in the branch manager
         */
        $compilationContext->branchManager->addBranch($currentBranch);

        $this->unreachable = $unreachable;

        $statements = $this->statements;

        /**
         * Reference the block if it belongs to a loop
         */
        if ($this->loop) {
            $compilationContext->cycleBlocks[] = $this;
        }

        $where = '';
        if ($compilationContext->classDefinition) {
            $where = sprintf(
                'in %s',
                $compilationContext->classDefinition->getCompleteName()
            );

            if ($compilationContext->currentMethod) {
                $where .= sprintf('::%s', $compilationContext->currentMethod->getDeclaredName());
            }
        }

        foreach ($statements as $statement) {
            /**
             * TODO: Generate GDB hints
             */
            if ($this->debug) {
                if (isset($statement['file'])) {
                    if ('declare' != $statement['type'] && 'comment' != $statement['type']) {
                        $compilationContext->codePrinter->outputNoIndent(
                            '#line ' . $statement['line'] . ' "' . $statement['file'] . '"'
                        );
                    }
                }
            }

            /**
             * Show warnings if code is generated when the 'unreachable state' is 'on'.
             *
             * A dead `break`/`continue` is a no-op, and is commonly written as
             * padding after a `return` inside a `switch` clause; a `comment` is
             * not code at all. PHP diagnoses none of the three, so neither do
             * we. Anything else after the dead jump is still reported, because
             * `break`/`continue` keep the unreachable state on.
             *
             * @see https://github.com/zephir-lang/zephir/issues/1704
             */
            if (true === $this->unreachable && !in_array($statement['type'], self::SILENT_WHEN_UNREACHABLE, true)) {
                switch ($statement['type']) {
                    case 'echo':
                        $compilationContext->logger->warning(
                            sprintf('Unreachable code %s', $where),
                            ['unreachable-code', $statement['expressions'][0]]
                        );
                        break;

                    case 'let':
                        $compilationContext->logger->warning(
                            sprintf('Unreachable code %s', $where),
                            ['unreachable-code', $statement['assignments'][0]]
                        );
                        break;

                    case 'fetch':
                    case 'fcall':
                    case 'mcall':
                    case 'scall':
                    case 'if':
                    case 'while':
                    case 'do-while':
                    case 'switch':
                    case 'for':
                    case 'return':
                    case 'c-block':
                        if (isset($statement['expr'])) {
                            $compilationContext->logger->warning(
                                sprintf('Unreachable code %s', $where),
                                ['unreachable-code', $statement['expr']]
                            );
                        } else {
                            $compilationContext->logger->warning(
                                sprintf('Unreachable code %s', $where),
                                ['unreachable-code', $statement]
                            );
                        }
                        break;

                    default:
                        $compilationContext->logger->warning(
                            sprintf('Unreachable code %s', $where),
                            ['unreachable-code', $statement]
                        );
                }
            }

            $temporaries = $compilationContext->symbolTable->temporaries();
            $mark        = $temporaries->mark();

            // Handle standard statements using factory pattern
            if (StatementFactory::isSupported($statement['type'])) {
                $statementInstance = StatementFactory::create($statement);
                $statementInstance->compile($compilationContext);

                // Mark unreachable for control flow statements
                if (in_array($statement['type'], ['return', 'break', 'continue', 'throw'], true)) {
                    $this->unreachable = true;
                } elseif ($statement['type'] === 'try-catch') {
                    $this->unreachable = false;
                }
            } else {
                // Handle special cases that don't fit the factory pattern
                switch ($statement['type']) {
                    case 'fetch':
                        /**
                         * The fetch and its exception check are emitted while
                         * compiling; the result left over is the bool temp
                         * holding "found", unused by a statement.
                         *
                         * @see https://github.com/zephir-lang/zephir/issues/2832
                         */
                        $expr = new Expression($statement['expr']);
                        $expr->setExpectReturn(false);
                        $expr->compile($compilationContext);
                        break;

                    case 'mcall':
                        $methodCall = new MethodCall();
                        $expr       = new Expression($statement['expr']);
                        $expr->setExpectReturn(false);
                        $methodCall->compile($expr, $compilationContext);
                        break;

                    case 'fcall':
                        $functionCall = new FunctionCall();
                        $expr         = new Expression($statement['expr']);
                        $expr->setExpectReturn(false);
                        $compiledExpression = $functionCall->compile($expr, $compilationContext);
                        // Use TypeRegistry instead of switch for type checking
                        if (TypeRegistry::isScalar($compiledExpression->getType())) {
                            $compilationContext->codePrinter->output($compiledExpression->getCode() . ';');
                        }
                        break;

                    case 'scall':
                        $methodCall = new StaticCall();
                        $expr       = new Expression($statement['expr']);
                        $expr->setExpectReturn(false);
                        $methodCall->compile($expr, $compilationContext);
                        break;

                    case 'cblock':
                        $compilationContext->codePrinter->output($statement['value']);
                        break;

                    case 'comment':
                    case 'empty':
                        break;

                    default:
                        throw new Exception('Unsupported statement: ' . $statement['type']);
                }
            }

            /** Nothing runs after a jump, and the memory frame releases what a method leaves. */
            if (!in_array($statement['type'], ['return', 'break', 'continue', 'throw'], true)) {
                $temporaries->releaseAndCheck($mark, $compilationContext);
            }

            if ('comment' != $statement['type']) {
                $this->lastStatement = $statement;
            }
        }

        /**
         * Reference the block if it belongs to a loop
         */
        if ($this->loop) {
            array_pop($compilationContext->cycleBlocks);
        }

        /**
         * Traverses temporal variables created in a specific branch
         * marking them as idle
         */
        $compilationContext->symbolTable->markTemporalVariablesIdle($compilationContext);

        $compilationContext->branchManager->removeBranch($currentBranch);

        --$compilationContext->currentBranch;
        $compilationContext->codePrinter->decreaseLevel();

        return $currentBranch;
    }

    /**
     * Returns the last statement executed.
     *
     * @return array|null
     */
    public function getLastStatement()
    {
        return $this->lastStatement;
    }

    /**
     * Returns the type of the last statement executed.
     */
    public function getLastStatementType(): string
    {
        return $this->lastStatement['type'];
    }

    /**
     * Create/Returns a mutate gatherer pass for this block.
     */
    public function getMutateGatherer(bool $pass = false): MutateGathererPass
    {
        if (!$this->mutateGatherer) {
            $this->mutateGatherer = new MutateGathererPass();
        }

        if ($pass) {
            $this->mutateGatherer->pass($this);
        }

        return $this->mutateGatherer;
    }

    /**
     * Returns the statements in the block.
     */
    public function getStatements(): array
    {
        return $this->statements;
    }

    /**
     * Checks whether the block is empty or not.
     */
    public function isEmpty(): bool
    {
        return 0 === count($this->statements);
    }

    /**
     * Sets whether the statements block belongs to a loop.
     */
    public function isLoop(bool $loop): static
    {
        $this->loop = $loop;

        return $this;
    }

    /**
     * Setter for statements.
     */
    public function setStatements(array $statements): void
    {
        $this->statements = $statements;
    }
}
