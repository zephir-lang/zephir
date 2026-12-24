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

use Zephir\CompilationContext;

use function array_key_last;
use function array_keys;
use function array_map;
use function array_slice;
use function array_unique;
use function array_values;
use function count;
use function implode;
use function in_array;
use function sprintf;

/**
 * The temporaries of a method that the memory frame owns, in the order the
 * compiler takes them.
 *
 * They live until the method ends, where PHP frees one as soon as it is used.
 * A copy of an array shows the difference once a temporary holds a reference
 * to one of its elements: the copy stays tied to the array. So a method that
 * takes references has them released where PHP frees them: after the call, the
 * condition or the statement they were made for.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
final class Temporaries
{
    private bool $isTracking = false;

    /**
     * @var list<Variable>
     */
    private array $taken = [];

    /**
     * The positions in `$taken` of those not released yet.
     *
     * @var array<int, true>
     */
    private array $live = [];

    /**
     * Without this, nothing is recorded and nothing released.
     */
    public function track(): void
    {
        $this->isTracking = true;
    }

    public function take(Variable $variable): void
    {
        if ($this->isTracking) {
            $this->live[count($this->taken)] = true;
            $this->taken[]                   = $variable;
        }
    }

    /**
     * Where the temporaries taken from now on start, for the release after.
     */
    public function mark(): int
    {
        return count($this->taken);
    }

    /**
     * Whether a temporary is still to be released, as each is where nothing is
     * recorded.
     */
    public function isLive(Variable $variable): bool
    {
        if (!$this->isTracking) {
            return true;
        }

        foreach (array_keys($this->live) as $position) {
            if ($variable === $this->taken[$position]) {
                return true;
            }
        }

        return false;
    }

    /**
     * Emits the release of what was taken since `$mark`, but for `$kept`, the
     * result of what they were made for. Returns whether there was any.
     *
     * One that was live at `$mark` and is only written again since, as the
     * result of `a ?? b` is for `b`, is left to what took it first.
     *
     * @param Variable[] $kept
     */
    public function release(int $mark, CompilationContext $context, array $kept = []): bool
    {
        $released = [];
        foreach (array_keys($this->live) as $position) {
            $variable = $this->taken[$position];
            if ($position < $mark) {
                $kept[] = $variable;
            } elseif (!in_array($variable, $kept, true)) {
                $released[] = $variable;
                unset($this->live[$position]);
            }
        }

        return $this->emit($released, $context);
    }

    /**
     * The same with a check for what a destructor throws.
     */
    public function releaseAndCheck(int $mark, CompilationContext $context, array $kept = []): void
    {
        if ($this->release($mark, $context, $kept)) {
            $context->emitExceptionCheck();
        }
    }

    /**
     * The same for the code a condition comes down to, which reads what is
     * released: it is evaluated first. Returns the code to use in its place.
     */
    public function releaseAfter(string $condition, int $mark, CompilationContext $context): string
    {
        if ([] === $this->live || array_key_last($this->live) < $mark) {
            return $condition;
        }

        $result = $context->symbolTable->getTempVariableForWrite('bool', $context)->getName();
        $context->codePrinter->output($result . ' = ' . $condition . ';');
        $this->releaseAndCheck($mark, $context);

        return $result;
    }

    /**
     * Emits the release of everything taken since `$mark`, wherever an
     * exception left the code between.
     */
    public function releaseAll(int $mark, CompilationContext $context): void
    {
        $this->emit(array_slice($this->taken, $mark), $context);
    }

    /**
     * @param Variable[] $variables
     */
    private function emit(array $variables, CompilationContext $context): bool
    {
        $codes = array_values(array_unique(array_map(
            static fn (Variable $variable): string => $context->backend->getVariableCode($variable),
            $variables
        )));
        if ([] === $codes) {
            return false;
        }

        $context->headersManager->add('kernel/reference');
        $context->codePrinter->output(
            sprintf('zephir_release_temporaries(%d, %s);', count($codes), implode(', ', $codes))
        );

        return true;
    }
}
