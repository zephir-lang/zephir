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

namespace Zephir\Test\Fixture\Flatten\Lazy;

/**
 * A userland declaration no test loads, so only an autoloader lookup finds it.
 */
interface Unloaded
{
    public function never(): void;
}
