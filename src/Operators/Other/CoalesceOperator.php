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

namespace Zephir\Operators\Other;

use ReflectionException;
use Zephir\Builder\Statements\LetStatementBuilder;
use Zephir\Builder\StatementsBlockBuilder;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Detectors\ReadDetector;
use Zephir\Exception;
use Zephir\Expression;
use Zephir\Operators\AbstractOperator;
use Zephir\Statements\IfStatement;
use Zephir\Statements\Let\Variable as LetVariable;
use Zephir\Variable\Variable;

/**
 * `a ?? b`, as PHP's ZEND_COALESCE: `a` is read once and silently, as `isset`
 * reads it, and `b` runs only when that gives null.
 *
 * The result is built in a temporary, never in the variable it is assigned
 * to: `b` may read that variable, or throw and leave it as it was.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
class CoalesceOperator extends AbstractOperator
{
    /**
     * @throws Exception
     * @throws ReflectionException
     */
    public function compile(array $expression, CompilationContext $compilationContext): CompiledExpression
    {
        $result = $this->readSilently($expression['left'], $compilationContext);
        $name   = $result->getName();

        $ifStatement = new IfStatement([
            'type'       => 'if',
            'expr'       => $this->isNull($name, $expression),
            'statements' => (new StatementsBlockBuilder([
                new LetStatementBuilder(
                    ['assign-type' => 'variable', 'variable' => $name, 'operator' => 'assign']
                        + $this->position($expression),
                    $expression['right']
                ),
            ]))->get(),
        ]);
        $ifStatement->compile($compilationContext);

        /* The `if` handed the variable it tested back to the pool, but it holds the result */
        $result->setIdle(false);

        return new CompiledExpression('variable', $name, $expression);
    }

    /**
     * The value of an expression in a temporary of its own, null when a part
     * of it is missing: PHP's BP_VAR_IS.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function readSilently(array $expression, CompilationContext $compilationContext): Variable
    {
        $temp = $compilationContext->symbolTable->getTempVariableForWrite('variable', $compilationContext);
        $name = $temp->getName();

        $read = new Expression($expression);
        $read->setNoisy(false);
        $read->setReadOnly(true);
        $read->setExpectReturn(true, $temp);

        (new LetVariable())->assign(
            $name,
            $temp,
            $read->compile($compilationContext),
            new ReadDetector(),
            $compilationContext,
            ['operator' => 'assign', 'variable' => $name, 'expr' => $expression] + $this->position($expression)
        );

        return $temp;
    }

    /**
     * The node of `name === null`.
     */
    public function isNull(string $name, array $expression): array
    {
        $position = $this->position($expression);

        return [
            'type'  => 'identical',
            'left'  => ['type' => 'variable', 'value' => $name] + $position,
            'right' => ['type' => 'null'] + $position,
        ] + $position;
    }

    private function position(array $node): array
    {
        return array_intersect_key($node, ['file' => true, 'line' => true, 'char' => true]);
    }
}
