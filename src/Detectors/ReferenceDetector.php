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

namespace Zephir\Detectors;

use Closure;
use Zephir\Call;

use function array_column;
use function array_filter;
use function array_keys;
use function in_array;
use function is_array;

/**
 * The locals of a scope that are bound to a PHP reference somewhere in it, so
 * that they are references from their first use: the operand of `&x`, a
 * variable `&` binds, what a `for &v in x` loops over, a `use (&x)` capture
 * and an argument a callee takes by reference.
 *
 * A closure body is a scope of its own: its locals, its parameters and any
 * closure nested inside it belong to its own `__invoke`. So a closure node
 * contributes its `use (...)` clause and nothing else.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 * @see https://github.com/zephir-lang/zephir/issues/2652
 * @see https://github.com/zephir-lang/zephir/issues/2668
 */
final class ReferenceDetector
{
    public const CALLS = ['fcall', 'mcall', 'scall', 'new'];

    /** What a loop by reference can start from, with members of it after. */
    private const LOOP_ROOTS = ['variable', 'static-property-access', 'fcall', 'mcall', 'scall'];

    private const MEMBERS = [
        'array-access',
        'property-access',
        'property-string-access',
        'property-dynamic-access',
    ];

    /**
     * @param null|Closure(array): array<int, true> $byReference The positions of the arguments the
     *                                                           callee of a call node takes by reference
     */
    public function __construct(private ?Closure $byReference = null)
    {
    }

    /**
     * @return list<string>
     */
    public function detect(array $statements): array
    {
        $names = [];
        $this->walk($statements, $names);

        return array_keys($names);
    }

    /**
     * Only the locals a closure captures with `use (&x)`.
     *
     * @return list<string>
     */
    public function detectCaptures(array $statements): array
    {
        $names = [];
        $this->walk($statements, $names);

        return array_keys(array_filter($names));
    }

    /**
     * The locals a reference may write: those that are references, and those a
     * reference to an element is taken of.
     *
     * @return list<string>
     */
    public function detectWritten(array $statements): array
    {
        $names = [];
        $this->walk($statements, $names, true);

        return array_keys($names);
    }

    /**
     * Whether a reference is taken anywhere in the statements.
     */
    public function takesReferences(array $node): bool
    {
        $type = $node['type'] ?? null;
        if ('closure' === $type || 'closure-arrow' === $type) {
            return [] !== array_filter(array_column($node['use'] ?? [], 'reference'));
        }

        if (
            'reference' === $type
            || ('for' === $type && !empty($node['reference']))
            || (in_array($type, self::CALLS, true)
                && !empty($node['parameters'])
                && null !== $this->byReference
                && [] !== ($this->byReference)($node))
        ) {
            return true;
        }

        foreach ($node as $child) {
            if (is_array($child) && $this->takesReferences($child)) {
                return true;
            }
        }

        return false;
    }

    /**
     * What a `for` loops over, `&x` where it writes the elements of `x`: as in
     * PHP, a variable or what is reached from one, or from a call. The elements
     * of any other value are only its own.
     */
    public static function loopSource(array $statement): array
    {
        if (empty($statement['reference'])) {
            return $statement['expr'];
        }

        $source = Call::withoutParentheses($statement['expr']);
        $root = $source;
        while (in_array($root['type'], self::MEMBERS, true)) {
            $root = $root['left'];
        }

        if (!Call::isReferenceable($source) || !in_array($root['type'], self::LOOP_ROOTS, true)) {
            return $source;
        }

        return [
            'type' => 'reference',
            'left' => $source,
            'file' => $source['file'] ?? null,
            'line' => $source['line'] ?? null,
            'char' => $source['char'] ?? null,
        ];
    }

    /**
     * @param array<string, bool> $names      whether a closure captures each
     * @param bool                $ofElements whether a reference to an element counts for its container
     */
    private function walk(array $node, array &$names, bool $ofElements = false): void
    {
        $type = $node['type'] ?? null;

        if ('closure' === $type || 'closure-arrow' === $type) {
            foreach ($node['use'] ?? [] as $capture) {
                if (!empty($capture['reference']) && isset($capture['name'])) {
                    $names[$capture['name']] = true;
                }
            }

            return;
        }

        if ('reference' === $type) {
            self::addOperand($node['left'], $names, $ofElements);
        }

        if ('variable' === ($node['assign-type'] ?? null) && 'reference' === ($node['expr']['type'] ?? null)) {
            $names[$node['variable']] ??= false;
        }

        if ('for' === $type && !empty($node['reference'])) {
            $names[$node['value']] ??= false;
            $node['expr'] = self::loopSource($node);
        }

        if (in_array($type, self::CALLS, true) && !empty($node['parameters']) && null !== $this->byReference) {
            foreach (($this->byReference)($node) as $position => $_) {
                $argument = $node['parameters'][$position]['parameter'] ?? null;
                if (is_array($argument)) {
                    self::addOperand(Call::withoutParentheses($argument), $names, $ofElements);
                }
            }
        }

        foreach ($node as $child) {
            if (is_array($child)) {
                $this->walk($child, $names, $ofElements);
            }
        }
    }

    /**
     * @param array<string, bool> $names
     */
    private static function addOperand(array $operand, array &$names, bool $ofElements): void
    {
        while ($ofElements && 'array-access' === $operand['type']) {
            $operand = Call::withoutParentheses($operand['left']);
        }

        if ('variable' === $operand['type']) {
            $names[$operand['value']] ??= false;
        }
    }
}
