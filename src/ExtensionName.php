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

namespace Zephir;

use function is_string;
use function preg_match;
use function sprintf;
use function str_replace;
use function strtolower;

/**
 * The name of the extension, apart from the namespace of its classes.
 *
 * PHP looks an extension up by its lower-case name and its own ext_skel.php
 * lower-cases the name it is given, so Zephir does the same. The name is what
 * `extension=`, `--enable-<name>`, `extension_loaded()` and the prefix of the
 * ini directives use. A hyphen is fine there but not in C or in a shell
 * variable, which is what symbol() is for.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1626
 */
final class ExtensionName
{
    private string $name;

    /**
     * @throws Exception
     */
    public function __construct(string $name)
    {
        $this->name = strtolower($name);

        if (1 !== preg_match('/^[a-z_][a-z0-9_-]*$/D', $this->name)) {
            throw new Exception(sprintf(
                'Invalid extension name "%s". It must start with a letter or an underscore, followed by letters, '
                . 'numbers, underscores or hyphens. Set "extension-name" in config.json.',
                $name
            ));
        }
    }

    /**
     * The configured `extension-name`, or the namespace when there is none.
     *
     * @throws Exception
     */
    public static function of(string $namespace, mixed $extensionName = null): self
    {
        if (is_string($extensionName) && '' !== $extensionName) {
            return new self($extensionName);
        }

        return new self(str_replace('\\', '_', $namespace));
    }

    /**
     * The name PHP knows the extension by, also the base name of its file.
     */
    public function name(): string
    {
        return $this->name;
    }

    /**
     * The name as it appears in C symbols, in the generated project files and
     * in the build system.
     */
    public function symbol(): string
    {
        return str_replace('-', '_', $this->name);
    }
}
