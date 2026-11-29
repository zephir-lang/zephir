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
 * A userland abstract class a reflected class extends.
 */
abstract class Base
{
    public const BASE_LEVEL = 3;

    protected static $registry = [];

    public $label;

    abstract protected function build(array $options = []): array;

    public static function create(string ...$parts): static
    {
        return new static();
    }
}
