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

namespace Extension;

/**
 * stub/issue1824base.zep in plain PHP.
 */
class Issue1824BaseMirror
{
    public const UP = 7;

    public static function inherited(int $p = self::UP * 2, $z = 9)
    {
        return [$p, $z];
    }
}
