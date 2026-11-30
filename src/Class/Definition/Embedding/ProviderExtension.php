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
use ReflectionExtension;

use function array_map;
use function in_array;
use function ltrim;
use function strtolower;

use const PHP_VERSION;

/**
 * Finds the extension that provides an interface, for the requirements of the
 * extension that uses it.
 */
class ProviderExtension
{
    /**
     * Bundled extensions that report a version of their own, not the one of PHP.
     */
    private const BUNDLED_EXCEPTIONS = ['dom', 'mysqlnd', 'zip'];

    /**
     * Returns the extension that provides the internal interface, when it is not
     * a bundled extension and the requirements do not list it.
     *
     * @param list<string> $required the names in `requires.extensions`
     */
    public function getUnrequiredProvider(string $interface, array $required): ?string
    {
        try {
            $extension = (new ReflectionClass(ltrim($interface, '\\')))->getExtensionName();
        } catch (ReflectionException) {
            return null;
        }

        if (false === $extension || $this->isBundled($extension)) {
            return null;
        }

        $required = array_map('strtolower', $required);

        return in_array(strtolower($extension), $required, true) ? null : $extension;
    }

    /**
     * Whether the extension ships with PHP. A bundled extension reports the
     * version of PHP as its own, which one built from another source does not;
     * the few that report another version are listed.
     */
    public function isBundled(string $extension): bool
    {
        if (in_array(strtolower($extension), self::BUNDLED_EXCEPTIONS, true)) {
            return true;
        }

        try {
            return PHP_VERSION === (new ReflectionExtension($extension))->getVersion();
        } catch (ReflectionException) {
            return false;
        }
    }
}
