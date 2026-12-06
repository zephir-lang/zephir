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

namespace Extension;

use ArrayAccess;
use ReturnTypeWillChange;

use function get_debug_type;
use function var_export;

/**
 * Records each offset an ArrayAccess handler is given, with its type.
 */
final class Issue2794Offsets implements ArrayAccess
{
    public array $log = [];

    public function offsetExists($offset): bool
    {
        $this->log[] = 'exists ' . get_debug_type($offset) . ' ' . var_export($offset, true);

        return 'missing' !== $offset;
    }

    #[ReturnTypeWillChange]
    public function offsetGet($offset)
    {
        $this->log[] = 'get ' . get_debug_type($offset) . ' ' . var_export($offset, true);

        return 'value';
    }

    public function offsetSet($offset, $value): void
    {
        $this->log[] = 'set ' . get_debug_type($offset) . ' ' . var_export($offset, true);
    }

    public function offsetUnset($offset): void
    {
        $this->log[] = 'unset ' . get_debug_type($offset) . ' ' . var_export($offset, true);
    }
}
