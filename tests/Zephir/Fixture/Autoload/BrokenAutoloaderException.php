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

namespace Zephir\Test\Fixture\Autoload;

use RuntimeException;

/**
 * Thrown by a test autoloader that stands in for one that fails while it looks a class up.
 */
final class BrokenAutoloaderException extends RuntimeException
{
}
