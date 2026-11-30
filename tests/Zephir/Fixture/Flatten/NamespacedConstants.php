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

namespace Zephir\Test\Fixture\Flatten;

const LOCAL_LIMIT = 5;

/**
 * Declares constant defaults written without a leading backslash inside a
 * namespace.
 */
class NamespacedConstants
{
    public function accepts(int $a = LOCAL_LIMIT, int $b = PHP_INT_SIZE, int $c = \PHP_INT_SIZE): void
    {
        // Reflection fixture: only the signature is read.
    }
}
