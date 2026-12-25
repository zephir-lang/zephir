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

use Zephir\CompilationContext;
use Zephir\Exception\CompilerException;
use Zephir\Expression\Builder\BuilderFactory;
use Zephir\Expression\Builder\Operators\BinaryOperator;
use Zephir\StatementsBlock;
use Zephir\Traits\VariablesTrait;
use Zephir\Variable\Globals;

use function array_merge;
use function count;

/**
 * Try/Catch statement the same as in PHP
 */
class TryCatchStatement extends StatementAbstract
{
    use VariablesTrait;

    public function compile(CompilationContext $compilationContext): void
    {
        $codePrinter = $compilationContext->codePrinter;

        /**
         * The label id comes from a per-function counter, while the label a
         * pending exception jumps to follows nesting: once this `try` ends,
         * code still inside an enclosing `try` must jump to that one's end.
         */
        $enclosingTryCatch = $compilationContext->currentTryCatch;
        $currentTryCatch   = ++$compilationContext->tryCatchLabelId;

        ++$compilationContext->insideTryCatch;
        $compilationContext->currentTryCatch = $currentTryCatch;

        $codePrinter->outputBlankLine();
        $codePrinter->output('/* try_start_' . $currentTryCatch . ': */');
        $codePrinter->outputBlankLine();

        $temporaries = $compilationContext->symbolTable->temporaries();
        $mark        = $temporaries->mark();

        if (isset($this->statement['statements'])) {
            $st = new StatementsBlock($this->statement['statements']);
            $st->compile($compilationContext);
        }

        $codePrinter->outputBlankLine();
        $codePrinter->output('try_end_' . $currentTryCatch . ':');

        /**
         * If 'try' is the latest statement add a 'dummy' statement to avoid compilation errors
         */
        $codePrinter->outputBlankLine();

        --$compilationContext->insideTryCatch;
        $compilationContext->currentTryCatch = $enclosingTryCatch;

        if (isset($this->statement['catches'])) {
            /**
             * Check if there was an exception
             */
            $codePrinter->output('if (EG(exception)) {');
            $codePrinter->increaseLevel();
            $temporaries->releaseAll($mark, $compilationContext);

            $exc_var = $compilationContext->symbolTable->getTempVariableForWrite(
                'variable',
                $compilationContext,
                $compilationContext
            );
            $compilationContext->backend->copyOnWrite($exc_var, 'EG(exception)', $compilationContext);

            $exprBuilder = BuilderFactory::getInstance();
            $ifs         = [];

            foreach ($this->statement['catches'] as $catch) {
                if (isset($catch['variable']) && $this->bindsSuperGlobal($catch['variable']['value'], $compilationContext)) {
                    /**
                     * PHP binds `catch (E $_GET)` to a local of its own and
                     * leaves the superglobal as it is.
                     *
                     * @see https://github.com/zephir-lang/zephir/issues/2856
                     */
                    unset($catch['variable']);
                }

                if (isset($catch['variable'])) {
                    $variable = $compilationContext->symbolTable->getVariableForWrite(
                        $catch['variable']['value'],
                        $compilationContext,
                        $catch['variable']
                    );
                    $this->checkVariableReadOnly($catch['variable']['value'], $variable, $catch['variable']);
                    if ('variable' != $variable->getType()) {
                        throw new CompilerException(
                            'Only dynamic variables can be used to catch exceptions',
                            $catch['variable']
                        );
                    }
                } else {
                    $variable = $compilationContext->symbolTable->getTempVariableForWrite(
                        'variable',
                        $compilationContext,
                        $compilationContext
                    );
                }

                /**
                 * A reference is assigned as `let` assigns it.
                 *
                 * @see https://github.com/zephir-lang/zephir/issues/609
                 */
                $assignReferenceStmt = [];
                if ($compilationContext->symbolTable->isAliased($variable)) {
                    $variable              = $compilationContext->symbolTable->addTemp('variable', $compilationContext);
                    $assignReferenceStmt[] = $exprBuilder->statements()->let([
                        $exprBuilder->operators()->assignVariable(
                            $catch['variable']['value'],
                            $exprBuilder->variable($variable->getName())
                        ),
                    ]);
                }

                $assignExceptionVarStmt = $exprBuilder->statements()->rawC(
                    'ZEPHIR_CPY_WRT(' . $compilationContext->backend->getVariableCode($variable)
                    . ', &' . $exc_var->getName() . ');'
                );

                /**
                 * TODO:, use a builder here
                 */
                $variable->setIsInitialized(true, $compilationContext);
                $variable->setMustInitNull(true);
                /**
                 * The copy above puts the variable into the memory frame, so
                 * a later assignment must not do it again.
                 */
                $variable->increaseVariantIfNull();
                /**
                 * From here on it may hold the exception instead of an object
                 * of the class it was declared with or assigned before.
                 */
                $variable->overrideClassTypes([]);

                /**
                 * Check if any of the classes in the catch block match the thrown exception
                 */
                foreach ($catch['classes'] as $class) {
                    $ifs[] = $exprBuilder->statements()->ifX()
                                         ->setCondition(
                                             $exprBuilder->operators()->binary(
                                                 BinaryOperator::OPERATOR_INSTANCEOF,
                                                 $exprBuilder->variable($exc_var->getName()),
                                                 $exprBuilder->variable($class['value'])
                                             )
                                         )
                                         ->setStatements(
                                             $exprBuilder->statements()->block(
                                                 array_merge(
                                                     [
                                                         $exprBuilder->statements()->rawC('zend_clear_exception();'),
                                                         $assignExceptionVarStmt,
                                                     ],
                                                     $assignReferenceStmt,
                                                     $catch['statements'] ?? []
                                                 )
                                             )
                                         )
                    ;
                }
            }

            $primaryIf = $ifs[0];
            $lastIf    = $ifs[0];
            for ($i = 1; $i < count($ifs); ++$i) {
                $lastIf->setElseStatements($exprBuilder->statements()->block([$ifs[$i]]));
                $lastIf = $ifs[$i];
            }

            /**
             * An exception no catch matches keeps propagating, as in PHP.
             */
            $exitStatements = [];
            foreach ($compilationContext->exceptionExitLines() as $line) {
                $exitStatements[] = $exprBuilder->statements()->rawC($line);
            }
            if ([] !== $exitStatements) {
                $lastIf->setElseStatements($exprBuilder->statements()->block($exitStatements));
            }

            $ifStatement = new IfStatement($primaryIf->build());
            $ifStatement->compile($compilationContext);

            $codePrinter->decreaseLevel();
            $codePrinter->output('}');
        } else {
            $codePrinter->output('zend_clear_exception();');
        }
    }

    /**
     * Whether a catch variable names a superglobal rather than a local
     * declared with that name.
     */
    private function bindsSuperGlobal(string $name, CompilationContext $compilationContext): bool
    {
        if (!(new Globals())->isSuperGlobal($name)) {
            return false;
        }

        $symbolTable = $compilationContext->symbolTable;

        return !$symbolTable->hasVariable($name) || $symbolTable->getVariable($name)->isSuperGlobal();
    }
}
