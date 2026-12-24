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

use Zephir\Exception\CompilerException;

use function is_array;
use function sprintf;

/**
 * Finds the static variables (`static n = 0;`) a function body declares, in
 * any block of it. A closure written in the body is a function of its own, so
 * its static variables are not among them.
 *
 * @see https://github.com/zephir-lang/zephir/issues/941
 */
final class StaticVariableDetector
{
    /**
     * @param array<int, array<string, mixed>> $statements
     *
     * @return array<string, array<string, mixed>> the declarations by name, in order
     *
     * @throws CompilerException for a name PHP does not accept
     */
    public function detect(array $statements): array
    {
        $found = [];
        foreach ($this->declarations($statements) as $variable) {
            $name = $variable['variable'];

            if ('this' === $name) {
                throw new CompilerException('Cannot use $this as static variable', $variable);
            }

            if (isset($found[$name])) {
                throw self::duplicate($name, $variable);
            }

            $found[$name] = $variable;
        }

        return $found;
    }

    public static function duplicate(string $name, array $node): CompilerException
    {
        return new CompilerException(
            sprintf('Duplicate declaration of static variable $%s', $name),
            $node
        );
    }

    /**
     * @return list<array<string, mixed>>
     */
    private function declarations(array $node): array
    {
        $type = $node['type'] ?? null;

        if ('static' === $type) {
            return $node['variables'];
        }

        if ('closure' === $type || 'closure-arrow' === $type) {
            return [];
        }

        $declarations = [];
        foreach ($node as $child) {
            if (is_array($child)) {
                $declarations = [...$declarations, ...$this->declarations($child)];
            }
        }

        return $declarations;
    }
}
