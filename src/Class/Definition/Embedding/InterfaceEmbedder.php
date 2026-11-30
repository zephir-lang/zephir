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

namespace Zephir\Class\Definition\Embedding;

use ReflectionClass;
use ReflectionException;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\Reflection\InterfaceFlattener;
use Zephir\Compiler;
use Zephir\Exception\CompilerException;

use function array_filter;
use function array_values;
use function ltrim;
use function strrpos;
use function substr;

/**
 * Builds the copy of a userland interface the extension carries and registers
 * it with the compiler, the interfaces it extends first.
 *
 * The copy is named as the source writes the interface. Its definition lives in
 * a namespace of the extension, so every C symbol it produces carries the name
 * of the extension.
 */
class InterfaceEmbedder
{
    public function __construct(private Compiler $compiler, private EmbedPolicy $policy)
    {
    }

    /**
     * Returns the copy of the interface and of its userland ancestors, building
     * what was not built yet.
     *
     * @throws CompilerException
     * @throws ReflectionException
     */
    public function embed(string $interface): Definition
    {
        $name     = ltrim($interface, '\\');
        $embedded = $this->compiler->getEmbeddedInterface($name);

        if (null !== $embedded) {
            return $embedded;
        }

        $class      = new ReflectionClass($name);
        $definition = $this->createDefinition($name);

        (new InterfaceFlattener($definition, $this->policy))->copyDeclared($name);
        $this->link($definition, $class);
        $this->compiler->addEmbeddedInterface($name, $definition);

        return $definition;
    }

    /**
     * Creates the empty definition, in the namespace that prefixes its symbols.
     */
    private function createDefinition(string $name): Definition
    {
        $position = strrpos($name, '\\');
        $short    = false === $position ? $name : substr($name, $position + 1);
        $path     = false === $position ? '' : substr($name, 0, $position);

        $definition = new Definition(
            $this->policy->getExtensionName() . '\\Embedded' . ('' === $path ? '' : '\\' . $path),
            $short
        );
        $definition->setType(Definition::TYPE_INTERFACE);
        $definition->setEmbeddedName($name);

        return $definition;
    }

    /**
     * Makes the definition extend the direct parents of the interface: the
     * userland ones are embedded first, or flattened into it when they are on
     * the exclusion list, the internal ones are kept as they are.
     *
     * @throws CompilerException
     * @throws ReflectionException
     */
    private function link(Definition $definition, ReflectionClass $class): void
    {
        $flattener   = new InterfaceFlattener($definition, $this->policy);
        $definitions = [];

        foreach ($this->getDirectParents($class) as $parent) {
            $name = $parent->getName();

            if (!$this->policy->isInternal($parent) && $this->policy->isExcluded($name)) {
                foreach ($flattener->flatten($name) as $ancestor) {
                    $definition->addImplementedInterface($ancestor);
                    $definitions[$ancestor] = $this->compiler->getInternalClassDefinition($ancestor);
                }

                continue;
            }

            $definition->addImplementedInterface($name);
            $definitions[$name] = $this->policy->isInternal($parent)
                ? $this->compiler->getInternalClassDefinition($name)
                : $this->embed($name);
        }

        $definition->setImplementedInterfaceDefinitions($definitions);
    }

    /**
     * Returns the interfaces the interface extends that none of its other
     * interfaces extends.
     *
     * @return list<ReflectionClass>
     */
    private function getDirectParents(ReflectionClass $class): array
    {
        $interfaces = $class->getInterfaces();

        return array_values(array_filter(
            $interfaces,
            static function (ReflectionClass $candidate) use ($interfaces): bool {
                foreach ($interfaces as $other) {
                    if (
                        $other->getName() !== $candidate->getName()
                        && $other->implementsInterface($candidate->getName())
                    ) {
                        return false;
                    }
                }

                return true;
            }
        ));
    }
}
