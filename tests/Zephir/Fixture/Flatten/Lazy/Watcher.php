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

use SplObserver;

/**
 * A userland declaration extending an SPL interface that a flattening test reads at compile time.
 */
interface Watcher extends SplObserver
{
    public function watch(): void;
}
