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

namespace Zephir\Config;

use Zephir\Config;
use Zephir\Exception;

use function array_filter;
use function array_values;
use function implode;
use function in_array;
use function is_array;
use function is_string;
use function json_encode;
use function preg_match;
use function sprintf;

/**
 * Rejects a value of the settings that decide how a parent interface is compiled:
 * `extra.interface-parents`, `extra.interface-parents-exclude`,
 * `extra.optional-interfaces` and `requires.optional-extensions`.
 */
class InterfaceSettingsValidator
{
    /**
     * The values of `extra.interface-parents`, which selects how a Zephir
     * interface extending a userland interface is compiled.
     */
    private const INTERFACE_PARENTS = ['none', 'flatten', 'embed', 'drop'];

    /**
     * What a name in `requires.optional-extensions` has to look like.
     */
    private const EXTENSION_NAME_PATTERN = '/^\w+$/';

    public function __construct(private Config $config)
    {
    }

    /**
     * Rejects the first of the settings whose value is not valid.
     *
     * @throws Exception
     */
    public function validate(): void
    {
        $isInvalidName = static fn ($name): bool => !is_string($name) || '' === $name;

        $this->validateInterfaceParents();
        $this->validateNameList(
            'extra.interface-parents-exclude',
            $this->config->get('interface-parents-exclude', 'extra'),
            'interface',
            $isInvalidName
        );
        $this->validateNameList(
            'extra.optional-interfaces',
            $this->config->get('optional-interfaces', 'extra'),
            'interface',
            $isInvalidName
        );
        $this->validateNameList(
            'requires.optional-extensions',
            $this->config->get('optional-extensions', 'requires'),
            'extension',
            static fn ($name): bool => !is_string($name) || 1 !== preg_match(self::EXTENSION_NAME_PATTERN, $name)
        );
    }

    /**
     * Rejects a value of `extra.interface-parents` that is not one of its
     * values, which includes the `true` a flag without a value is read as.
     *
     * @throws Exception
     */
    private function validateInterfaceParents(): void
    {
        $value = $this->config->get('interface-parents', 'extra');

        if (!in_array($value, self::INTERFACE_PARENTS, true)) {
            throw new Exception(
                sprintf(
                    'Invalid value %s for the extra.interface-parents setting (--interface-parents=<value>): '
                    . 'expected one of %s',
                    json_encode($value),
                    implode(', ', self::INTERFACE_PARENTS)
                )
            );
        }
    }

    /**
     * Rejects a value that is not a list of names, or holds a name $isInvalid refuses.
     *
     * @param callable $isInvalid whether one name is refused
     *
     * @throws Exception
     */
    private function validateNameList(string $setting, mixed $value, string $kind, callable $isInvalid): void
    {
        $isNameList = is_array($value)
            && $value === array_values($value)
            && [] === array_filter($value, $isInvalid);

        if (!$isNameList) {
            throw new Exception(
                sprintf(
                    'Invalid value %s for the %s setting: expected a list of %s names',
                    json_encode($value),
                    $setting,
                    $kind
                )
            );
        }
    }
}
