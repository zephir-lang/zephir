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

namespace Zephir\Class\Definition\Reflection;

use ReflectionClass;
use Throwable;
use Zephir\Class\Definition\Definition;
use Zephir\Compiler;

use function array_keys;
use function array_map;
use function class_exists;
use function interface_exists;
use function ltrim;
use function str_starts_with;
use function strlen;
use function strtolower;
use function substr;

/**
 * Whether one set of types (see SignatureTypes) is a subtype of another, as PHP's
 * inheritance rules read it: every value of the first is accepted by the second.
 *
 * A class relation is looked up in the extension first, then through reflection.
 * It is unknown, shown as null, when a class cannot be found anywhere.
 */
class TypeRelations
{
    private const CLASS_PREFIX = 'class:';

    public function __construct(private Compiler $compiler)
    {
    }

    /**
     * Whether every atom of $sub is accepted by $sup, or null when a class relation is unknown.
     * `static` stands for $static, the class that declares the method.
     *
     * @param array<string, string>|null $sub  null for no type
     * @param array<string, string>|null $sup  null for no type
     */
    public function isSubtype(?array $sub, ?array $sup, string $static): ?bool
    {
        $result = null === $sup || isset($sup[SignatureTypes::MIXED]);

        if (!$result && null !== $sub && !isset($sub[SignatureTypes::MIXED])) {
            $result = $this->isEveryAtomAccepted($sub, $sup, $static);
        }

        return $result;
    }

    /**
     * Whether the type accepts every atom, or null when a class relation is unknown and none is refused.
     *
     * @param array<string, string> $sub
     * @param array<string, string> $sup
     */
    private function isEveryAtomAccepted(array $sub, array $sup, string $static): ?bool
    {
        $unknown = false;

        foreach (array_keys($sub) as $atom) {
            $accepted = $this->isAccepted($atom, $sup, $static);

            if (false === $accepted) {
                return false;
            }

            $unknown = $unknown || null === $accepted;
        }

        return $unknown ? null : true;
    }

    /**
     * Whether the type accepts a value of the atom, or null when a class relation is unknown.
     *
     * @param array<string, string> $type
     */
    private function isAccepted(string $atom, array $type, string $static): ?bool
    {
        if (isset($type[$atom]) || ('false' === $atom && isset($type['bool']))) {
            return true;
        }

        if ('static' === $atom) {
            $atom = self::CLASS_PREFIX . strtolower($static);
        }

        if (!str_starts_with($atom, self::CLASS_PREFIX)) {
            return false;
        }

        return $this->isClassAccepted(substr($atom, strlen(self::CLASS_PREFIX)), $type);
    }

    /**
     * Whether the type accepts an instance of the class, or null when the class is unknown.
     *
     * @param array<string, string> $type
     */
    private function isClassAccepted(string $class, array $type): ?bool
    {
        if (isset($type['object']) || (isset($type['callable']) && 'closure' === $class)) {
            return true;
        }

        $unknown = false;

        foreach (array_keys($type) as $atom) {
            if (!str_starts_with($atom, self::CLASS_PREFIX)) {
                continue;
            }

            $related = $this->isClassSubtype($class, substr($atom, strlen(self::CLASS_PREFIX)));

            if (true === $related) {
                return true;
            }

            $unknown = $unknown || null === $related;
        }

        return $unknown ? null : false;
    }

    /**
     * Whether the class is the other one or inherits from it, or null when the class cannot be found.
     * Names are lower case.
     */
    private function isClassSubtype(string $child, string $parent): ?bool
    {
        if ($child === $parent) {
            return true;
        }

        $ancestors = $this->getAncestors($child, $complete);

        if (isset($ancestors[$parent])) {
            return true;
        }

        return $complete ? false : null;
    }

    /**
     * Returns the lower-case names of every class and interface the class inherits from. $complete tells
     * whether every one of them was found.
     *
     * @return array<string, true>
     */
    private function getAncestors(string $name, ?bool &$complete = null, array &$seen = []): array
    {
        $complete    = true;
        $seen[$name] = true;
        $names       = $this->getParentNames($name);

        if (null === $names) {
            $complete = false;

            return [];
        }

        $ancestors = [];

        foreach ($names as $parent) {
            $ancestors[$parent] = true;

            if (isset($seen[$parent])) {
                continue;
            }

            $ancestors += $this->getAncestors($parent, $found, $seen);
            $complete   = $complete && $found;
        }

        return $ancestors;
    }

    /**
     * Returns the lower-case names a class or interface extends and implements directly, or null when it
     * cannot be found. A definition of the extension answers for itself; reflection answers for the rest,
     * where one call gives the whole chain.
     *
     * @return list<string>|null
     */
    private function getParentNames(string $name): ?array
    {
        $definition = $this->compiler->getClassDefinition($name);

        if ($definition instanceof Definition) {
            return $this->getDefinitionParentNames($definition);
        }

        return $this->getReflectedParentNames($name);
    }

    /**
     * Returns the lower-case names a definition of the extension extends and implements directly.
     *
     * @return list<string>
     */
    private function getDefinitionParentNames(Definition $definition): array
    {
        $parents = $definition->getImplementedInterfaces();

        if (null !== $definition->getExtendsClass()) {
            $parents[] = $definition->getExtendsClass();
        }

        return array_map(static fn (string $parent): string => strtolower(ltrim($parent, '\\')), $parents);
    }

    /**
     * Returns the lower-case names a class or interface PHP declares extends and implements, the whole
     * chain in one call, or null when it cannot be found.
     *
     * @return list<string>|null
     */
    private function getReflectedParentNames(string $name): ?array
    {
        try {
            if (!class_exists($name) && !interface_exists($name)) {
                return null;
            }

            $class   = new ReflectionClass($name);
            $parents = $class->getInterfaceNames();

            for ($parent = $class->getParentClass(); false !== $parent; $parent = $parent->getParentClass()) {
                $parents[] = $parent->getName();
            }

            return array_map('strtolower', $parents);
        } catch (Throwable) {
            return null;
        }
    }
}
