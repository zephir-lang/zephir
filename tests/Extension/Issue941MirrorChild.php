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
 * stub/issue941child.zep in plain PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/941
 */
class Issue941MirrorChild extends Issue941Mirror
{
    public function sameNameElsewhere()
    {
        return parent::sameNameElsewhere();
    }
}
