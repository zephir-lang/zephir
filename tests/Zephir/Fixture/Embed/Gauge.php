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

namespace Zephir\Test\Fixture\Embed;

use Countable;

/**
 * A userland interface the stub extension reads at compile time and embeds.
 */
interface Gauge extends Countable
{
    public const UNIT = 'item';
    public const LIMIT = 10;

    /**
     * Measures a label and returns the reading.
     */
    public function measure(string $label, int $step = 1): int;

    /**
     * Describes the gauge.
     */
    public function describe(): string;

    /**
     * Returns a gauge of the same kind.
     */
    public function copy(): Gauge;

    /**
     * Clears every reading.
     */
    public function reset(): void;
}
