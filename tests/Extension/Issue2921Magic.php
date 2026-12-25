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
use Countable;

/**
 * Everything read from it replaces what its owner holds first.
 */
final class Issue2921Magic implements ArrayAccess, Countable
{
    public function __construct(private object $owner)
    {
    }

    public function __get(string $name): mixed
    {
        return $this->owner->change($name);
    }

    public function __toString(): string
    {
        return $this->owner->change('text');
    }

    public function count(): int
    {
        return $this->owner->change(0);
    }

    public function offsetExists(mixed $offset): bool
    {
        return $this->owner->change(true);
    }

    public function offsetGet(mixed $offset): mixed
    {
        return $this->owner->change($offset);
    }

    public function offsetSet(mixed $offset, mixed $value): void
    {
    }

    public function offsetUnset(mixed $offset): void
    {
    }
}
