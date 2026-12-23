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
use Zephir\Branch;
use Zephir\CompilationContext;
use Zephir\Exception;
use Zephir\StatementsBlock;

use function sprintf;

/**
 * `static n = 0;` binds a local to a value that outlives the call.
 *
 * The local is a PHP reference, as one captured with `use (&n)` is, and the
 * kernel keeps the same reference in a slot. The initial value is computed by
 * the first call that reaches the statement.
 *
 * @see https://github.com/zephir-lang/zephir/issues/941
 */
class StaticStatement extends StatementAbstract
{
    /**
     * @throws ReflectionException
     * @throws Exception
     */
    public function compile(CompilationContext $compilationContext): void
    {
        $compilationContext->headersManager->add('kernel/static');
        $compilationContext->symbolTable->mustGrownStack(true);

        foreach ($this->statement['variables'] as $variable) {
            $this->compileVariable($variable, $compilationContext);
        }
    }

    private function compileVariable(array $variable, CompilationContext $compilationContext): void
    {
        $name        = $variable['variable'];
        $codePrinter = $compilationContext->codePrinter;

        $this->assertNotDeclared($variable, $compilationContext);

        $symbolVariable = $compilationContext->symbolTable->addVariable('variable', $name, $compilationContext);
        $symbolVariable->setOriginal($variable);
        $symbolVariable->setIsInitialized(true, $compilationContext);
        $symbolVariable->setLocalOnly(false);
        $symbolVariable->setMustInitNull(true);
        $symbolVariable->setIsStaticVariable();
        $symbolVariable->increaseUses();

        $slot  = $compilationContext->currentMethod->staticVariableSlot($name);
        $local = '&' . $symbolVariable->getName();

        /**
         * The address of a variable of its own identifies the statement. It is
         * not `const`, so no linker merges two of them. The braces are for a
         * `case` label, which cannot be followed by a declaration.
         */
        $codePrinter->output('{');
        $codePrinter->increaseLevel();
        if (null === $slot) {
            $method = $compilationContext->currentMethod;

            /** The frame an `internal` method gets is its caller's; a generator step has one of its own. */
            $slot = sprintf(
                'zephir_static_slot(%s, &zephir_static_site)',
                $method->isInternal() && !$method->isGeneratorStep() ? 'NULL' : 'execute_data->func'
            );
            $codePrinter->output('static char zephir_static_site;');
        }

        $codePrinter->output(sprintf('if (!zephir_static_bind(%s, %s)) {', $local, $slot));
        $this->compileInitialValue($variable, $compilationContext);
        $codePrinter->increaseLevel();
        $codePrinter->output(sprintf('zephir_static_init(%s, %s);', $local, $slot));
        $codePrinter->decreaseLevel();
        $codePrinter->output('}');
        $codePrinter->decreaseLevel();
        $codePrinter->output('}');
    }

    /**
     * Compiles the initial value as `let` in an `if` block, which it is.
     */
    private function compileInitialValue(array $variable, CompilationContext $compilationContext): void
    {
        if (!isset($variable['expr'])) {
            return;
        }

        $let = [
            'type'        => 'let',
            'assignments' => [
                [
                    'assign-type' => 'variable',
                    'operator'    => 'assign',
                    'variable'    => $variable['variable'],
                    'expr'        => $variable['expr'],
                    'file'        => $variable['file'],
                    'line'        => $variable['line'],
                    'char'        => $variable['char'],
                ],
            ],
            'file'        => $variable['file'],
            'line'        => $variable['line'],
            'char'        => $variable['char'],
        ];

        (new StatementsBlock([$let]))->compile($compilationContext, false, Branch::TYPE_CONDITIONAL_TRUE);
    }
}
