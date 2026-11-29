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
 * A userland class whose constants hold floats with no literal form.
 */
class FloatConstants
{
    public const INF_C = INF;
    public const NEG_INF_C = -INF;
    public const NAN_C = NAN;
}
