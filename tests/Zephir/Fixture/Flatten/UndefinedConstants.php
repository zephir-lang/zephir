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

/**
 * Declares defaults naming a constant and a class that do not exist.
 */
class UndefinedConstants
{
    public function accepts(int $a = UNDEFINED_FIXTURE_CONSTANT, int $b = \Missing\Fixture\Klass::FOO): void
    {
        // Reflection fixture: only the signature is read.
    }
}
