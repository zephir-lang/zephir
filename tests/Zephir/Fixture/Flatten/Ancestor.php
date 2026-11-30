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
 * An interface with a method of its own, to be flattened as an ancestor.
 */
interface Ancestor
{
    public const INHERITED = 'ancestor';

    public function ping(): void;
}
