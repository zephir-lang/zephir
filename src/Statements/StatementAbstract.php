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
use Zephir\Optimizers\EvalExpression;
use Zephir\Traits\VariablesTrait;

abstract class StatementAbstract
{
    use VariablesTrait;

    protected ?EvalExpression $evalExpression;

    public function __construct(protected array $statement)
    {
    }

    /**
     * Compiles the statement.
     */
    abstract public function compile(CompilationContext $compilationContext);

    public function getEvalExpression(): ?EvalExpression
    {
        return $this->evalExpression;
    }

    /**
     * Refuses to declare a local whose name the block or a parameter has.
     */
    protected function assertNotDeclared(array $variable, CompilationContext $compilationContext): void
    {
        $name   = $variable['variable'];
        $branch = $compilationContext->branchManager->getCurrentBranch();

        if ($compilationContext->symbolTable->hasVariableInBranch($name, $branch)) {
            throw new CompilerException("Variable '" . $name . "' is already defined", $variable);
        }

        /**
         * Parameter symbols live in a synthetic EXTERNAL branch created
         * before the function body branch is opened, so the branch-scoped
         * check above misses them. Without this guard a `var x;` that
         * collides with a parameter named `x` silently overwrites the
         * parameter symbol (losing its isDoublePointer flag) and produces
         * uncompilable C — see https://github.com/zephir-lang/zephir/issues/2009.
         */
        foreach ($compilationContext->currentMethod?->getParameters()?->getParameters() ?? [] as $parameter) {
            if ($parameter['name'] === $name) {
                throw new CompilerException(
                    "Variable '" . $name . "' was already declared as a parameter of method '"
                    . $compilationContext->currentMethod->getDeclaredName() . "'",
                    $variable
                );
            }
        }
    }
}
