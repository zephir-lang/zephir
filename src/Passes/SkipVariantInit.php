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

namespace Zephir\Passes;

use Zephir\StatementsBlock;

use function count;
use function in_array;
use function is_array;
use function is_string;

/**
 * In 'if'/'else' statements sometimes dynamical variables are initialized in every branch
 *
 * The caller resets such a variable once, before the statement, so a branch
 * must not read the value the variable had: neither before it assigns the
 * variable nor in the assigned expression, as `let x = x . "a";` does.
 */
class SkipVariantInit
{
    protected array $branches = [];

    protected array $variablesToSkip = [];

    /**
     * Variables the current branch has read so far, by name.
     *
     * @var array<string, true>
     */
    private array $read = [];

    /**
     * Returns a list of variables that are initialized in every analyzed branch.
     */
    public function getVariables(): array
    {
        $variableStats = [];

        foreach ($this->variablesToSkip as $variables) {
            foreach ($variables as $variable => $one) {
                if (!isset($variableStats[$variable])) {
                    $variableStats[$variable] = 1;
                } else {
                    ++$variableStats[$variable];
                }
            }
        }

        $variables      = [];
        $numberBranches = count($this->branches);
        foreach ($variableStats as $variable => $number) {
            if ($number == $numberBranches) {
                $variables[] = $variable;
            }
        }

        return $variables;
    }

    /**
     * Do the compilation pass.
     */
    public function pass(int $branchNumber, StatementsBlock $block): void
    {
        $this->passStatementBlock($branchNumber, $block->getStatements());
        $this->branches[$branchNumber] = 0;
    }

    /**
     * Check assignment types for possible skip.
     */
    public function passLetStatement(int $branchNumber, array $statement): void
    {
        $skipTypes = [
            'variable',
            'array-access',
            'property-access',
            'static-property-access',
            'coalesce',
            'fcall',
            'mcall',
            'scall',
        ];

        foreach ($statement['assignments'] as $assignment) {
            if ($assignment['assign-type'] !== 'variable' || $assignment['operator'] !== 'assign') {
                $this->collectReads($assignment);
                continue;
            }

            $this->collectReads($assignment['expr']);
            if (isset($this->read[$assignment['variable']])) {
                continue;
            }

            if (in_array($assignment['expr']['type'], $skipTypes, true)) {
                continue;
            }

            $this->variablesToSkip[$branchNumber][$assignment['variable']] = 1;
        }
    }

    public function passStatementBlock($branchNumber, array $statements): void
    {
        $this->read = [];

        foreach ($statements as $statement) {
            if (!isset($statement['type'])) {
                continue;
            }

            if ($statement['type'] === 'let') {
                $this->passLetStatement($branchNumber, $statement);
                continue;
            }

            $this->collectReads($statement);
        }
    }

    public function setVariablesToSkip(int $branchNumber, array $variablesToSkip): void
    {
        $this->variablesToSkip[$branchNumber] = $variablesToSkip;
    }

    /**
     * Records every variable the node names: a value, the target of a nested
     * assignment or a closure's capture. The member of `o->name` or `X::name`
     * is a `variable` node too, but names no variable.
     */
    private function collectReads(array $node): void
    {
        $type = $node['type'] ?? null;
        if (in_array($type, ['property-access', 'static-property-access', 'static-constant-access'], true)) {
            unset($node['right']);
        }

        $names = ['variable' === $type ? $node['value'] ?? null : null, $node['variable'] ?? null, $node['name'] ?? null];
        foreach ($names as $name) {
            if (is_string($name)) {
                $this->read[$name] = true;
            }
        }

        foreach ($node as $child) {
            if (is_array($child)) {
                $this->collectReads($child);
            }
        }
    }
}
