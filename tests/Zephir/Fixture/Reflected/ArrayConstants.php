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
 * A userland class whose constants hold arrays.
 */
class ArrayConstants
{
    public const NONE = [];
    public const LIST = [1, 'two', 3.5];
    public const MAP = ['a' => 1, 'b' => [true, null]];
    public const SCALAR = 7;
}
