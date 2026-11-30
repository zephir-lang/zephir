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

use Zephir\Test\Fixture\Flatten\Other;

/**
 * A class whose parameter defaults an object, which needs PHP 8.1.
 */
class ObjectDefault
{
    public function accepts(Other $a = new Other(), int $b = 1): void
    {
        // Reflection fixture: only the signature is read.
    }
}
