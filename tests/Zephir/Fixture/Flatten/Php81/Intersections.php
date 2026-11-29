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

namespace Zephir\Test\Fixture\Flatten\Php81;

use Countable;
use Traversable;

/**
 * Interface using intersection and never types, which need PHP 8.1.
 */
interface Intersections
{
    public function accepts(Countable&Traversable $a): void;

    public function terminates(): never;
}
