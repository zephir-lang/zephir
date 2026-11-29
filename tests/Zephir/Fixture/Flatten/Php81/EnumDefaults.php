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

/**
 * Methods whose defaults reach an enum case through a constant.
 */
interface EnumDefaults
{
    public const E = Suit::Hearts;

    public function direct(Suit $s = Suit::Hearts): void;

    public function viaConstant(Suit $s = self::E): void;
}
