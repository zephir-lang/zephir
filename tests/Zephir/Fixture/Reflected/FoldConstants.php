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

namespace Zephir\Test\Fixture\Reflected;

/**
 * A class loaded into the compiling process, whose constants are folded into
 * Zephir code.
 */
class FoldConstants
{
    public const T = true;
    public const F = false;
    public const THIRD = 1 / 3;
    public const TWO = 2.0;
}
