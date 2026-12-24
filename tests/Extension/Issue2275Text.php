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

/**
 * Converts to a string and answers every method name.
 */
final class Issue2275Text
{
    public function __toString(): string
    {
        return 'text';
    }

    public function __call(string $name, array $arguments): string
    {
        return $name;
    }

    public static function __callStatic(string $name, array $arguments): string
    {
        return $name;
    }
}
