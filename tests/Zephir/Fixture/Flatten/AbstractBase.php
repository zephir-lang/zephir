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
 * An abstract class, whose abstract method keeps its keyword.
 */
abstract class AbstractBase
{
    abstract protected function build(int $a): string;

    public function describe(): string
    {
        return $this->build(1);
    }
}
