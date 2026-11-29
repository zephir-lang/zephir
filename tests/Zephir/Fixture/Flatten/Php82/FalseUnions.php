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

namespace Zephir\Test\Fixture\Flatten\Php82;

/**
 * Unions with false, which need PHP 8.2 when null is the other member.
 */
interface FalseUnions
{
    public function falseOrNull(): false|null;

    public function falseOrNullParameter(false|null $a): void;

    public function stringOrFalse(string|false $a): string|false;
}
