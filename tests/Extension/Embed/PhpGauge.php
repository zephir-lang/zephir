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
 * A userland implementer of the embedded fixture interface.
 */
final class PhpGauge implements Gauge
{
    private int $readings = 0;

    public function count(): int
    {
        return $this->readings;
    }

    public function measure(string $label, int $step = 1): int
    {
        $this->readings += $step;

        return $this->readings;
    }

    public function describe(): string
    {
        return 'php';
    }

    public function copy(): Gauge
    {
        return $this;
    }

    public function reset(): void
    {
        $this->readings = 0;
    }
}
