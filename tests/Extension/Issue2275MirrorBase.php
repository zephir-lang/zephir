<?php

/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view
 * the LICENSE file that was distributed with this source code.
 */

/*
 * Written without `strict_types`, like the calls a Zephir method makes.
 */

namespace Extension;

/**
 * Stub\Issue2275Base written in PHP.
 */
class Issue2275MirrorBase
{
    public static function visible(): string
    {
        return 'base';
    }

    public function baseCallable(callable $a)
    {
        return $a;
    }
}
