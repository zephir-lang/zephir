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

namespace Zephir\Class\Definition\Reflection;

use function substr;

/**
 * Converts a reflected doc comment into the form the Zephir parser keeps: the
 * comment without its outer slashes, which the printer adds back.
 */
class DocBlockConverter
{
    /**
     * Returns the comment without its first and last character, or null when
     * there is none.
     *
     * @param string|false $comment the value of getDocComment()
     */
    public function convert(string|false $comment): ?string
    {
        if (false === $comment) {
            return null;
        }

        return substr($comment, 1, -1);
    }
}
