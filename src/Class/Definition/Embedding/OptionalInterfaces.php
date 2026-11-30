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
use Throwable;
use Zephir\Compiler;
use Zephir\Config;

use function array_map;
use function class_exists;
use function in_array;
use function interface_exists;
use function ltrim;
use function strtolower;

/**
 * Decides whether a parent interface is left out of the definition that names it.
 *
 * A parent provided only by userland PHP is dropped when `extra.interface-parents`
 * is `drop`, and a parent that is absent at compile time is dropped when
 * `extra.optional-interfaces` lists it. An interface of the extension, a bundled
 * one and an interface another extension provides are always kept.
 */
class OptionalInterfaces
{
    public function __construct(private Config $config, private EmbedPolicy $policy)
    {
    }

    /**
     * Whether the definition leaves the parent out.
     */
    public function isDropped(Compiler $compiler, string $interface): bool
    {
        $listed = $this->isListed($interface);

        if ((!$listed && !$this->policy->isDropping()) || $this->isOwn($compiler, $interface)) {
            return false;
        }

        if (!$this->isDeclared($interface)) {
            return $listed;
        }

        return !$this->isInternal($interface) && $this->policy->isDropping();
    }

    /**
     * Whether the interface is written in Zephir: part of the extension or of an external dependency.
     */
    public function isOwn(Compiler $compiler, string $interface): bool
    {
        return $compiler->isInterface($interface) || $compiler->isClass($interface);
    }

    /**
     * Whether the name is on the `extra.optional-interfaces` list, whatever its case or leading backslash.
     */
    public function isListed(string $interface): bool
    {
        return in_array(strtolower(ltrim($interface, '\\')), $this->getListedNames(), true);
    }

    /**
     * Returns the names listed in `extra.optional-interfaces` without a leading
     * backslash and in lower case, so a name compares whatever its spelling.
     *
     * @return list<string>
     */
    public function getListedNames(): array
    {
        return array_map(
            static fn (string $name): string => strtolower(ltrim($name, '\\')),
            $this->config->get('optional-interfaces', 'extra')
        );
    }

    /**
     * Whether PHP declares the name or an autoloader can. A failing autoloader
     * counts as not finding it.
     */
    public function isDeclared(string $interface): bool
    {
        try {
            return interface_exists($interface) || class_exists($interface);
        } catch (Throwable) {
            return false;
        }
    }

    /**
     * Whether PHP or an extension other than the one being compiled provides the
     * interface, so its class entry exists while the extension starts.
     */
    public function isInternal(string $interface): bool
    {
        try {
            return $this->policy->isInternal(new ReflectionClass(ltrim($interface, '\\')));
        } catch (Throwable) {
            return false;
        }
    }
}
