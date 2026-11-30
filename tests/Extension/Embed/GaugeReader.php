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

namespace Extension\Embed;

use Zephir\Test\Fixture\Embed\Gauge;

/**
 * Takes the embedded fixture interface as a parameter type.
 */
final class GaugeReader
{
    /**
     * Reads a gauge once and returns the reading.
     */
    public function read(Gauge $gauge): int
    {
        return $gauge->measure('read');
    }
}
