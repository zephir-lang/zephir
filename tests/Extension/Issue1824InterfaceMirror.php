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
 * stub/issue1824interface.zep in plain PHP.
 */
interface Issue1824InterfaceMirror
{
    public const FROM = 'interface';

    public function viaInterface(string $p = self::FROM . '!', $z = 9);
}
