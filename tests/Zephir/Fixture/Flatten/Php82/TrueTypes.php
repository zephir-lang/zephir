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
 * Methods using the standalone true, false and null types, which need PHP 8.2.
 */
interface TrueTypes
{
    public function standaloneTrue(true $a): void;

    public function trueInUnion(string|true $a): void;

    public function returnsTrue(): true;

    public function standaloneNull(null $a): void;

    public function standaloneFalse(false $a): void;

    public function returnsNull(): null;
}
