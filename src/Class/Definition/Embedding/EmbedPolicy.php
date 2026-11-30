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
use Zephir\Class\Definition\Definition;
use Zephir\Config;

use function interface_exists;
use function ltrim;
use function strtolower;

/**
 * Settings of `extra.interface-parents` that decide how a userland parent
 * interface is provided.
 */
class EmbedPolicy
{
    /** The parent is not a userland interface, or embedding is off. */
    public const NONE = 'none';

    /** The extension carries a copy of the parent and links to it. */
    public const EMBED = 'embed';

    /** The parent is on the exclusion list, so its methods are copied into the interface. */
    public const FLATTEN = 'flatten';

    /** The parent is on the exclusion list, which a class cannot do without a link. */
    public const REJECT = 'reject';

    public function __construct(private Config $config)
    {
    }

    /**
     * Decides how the definition refers to the interface it extends or implements.
     */
    public function getStrategy(Definition $definition, string $interface): string
    {
        if (!$this->isEnabled() || !$this->isUserland($interface)) {
            return self::NONE;
        }

        if (!$this->isExcluded($interface)) {
            return self::EMBED;
        }

        return $definition->isInterface() ? self::FLATTEN : self::REJECT;
    }

    /**
     * Whether userland parent interfaces are embedded, which `extra.interface-parents` selects.
     */
    public function isEnabled(): bool
    {
        return 'embed' === $this->config->get('interface-parents', 'extra');
    }

    /**
     * Whether userland parent interfaces are removed from the definition, which
     * `extra.interface-parents` selects.
     */
    public function isDropping(): bool
    {
        return 'drop' === $this->config->get('interface-parents', 'extra');
    }

    /**
     * Whether the interface is on the list of names that fall back to being flattened.
     */
    public function isExcluded(string $interface): bool
    {
        $name = strtolower(ltrim($interface, '\\'));

        foreach ($this->config->get('interface-parents-exclude', 'extra') as $excluded) {
            if (strtolower(ltrim($excluded, '\\')) === $name) {
                return true;
            }
        }

        return false;
    }

    /**
     * Whether an autoloader can declare the interface and no other extension does, so
     * its class entry does not exist while the extension starts. A failing
     * autoloader counts as not finding it.
     */
    public function isUserland(string $interface): bool
    {
        try {
            return interface_exists($interface) && !$this->isInternal(new ReflectionClass(ltrim($interface, '\\')));
        } catch (Throwable) {
            return false;
        }
    }

    /**
     * Whether the class is provided by PHP or by an extension other than the one
     * being compiled. A class the extension itself registered, which a build of
     * the project that is already loaded makes visible, counts as userland.
     */
    public function isInternal(ReflectionClass $class): bool
    {
        return $class->isInternal()
            && strtolower((string) $class->getExtensionName()) !== strtolower($this->config->getExtensionFileName());
    }

    /**
     * Returns the name the extension registers, which prefixes the C symbols of
     * its embedded interfaces.
     */
    public function getExtensionName(): string
    {
        return strtolower((string) $this->config->get('namespace'));
    }
}
