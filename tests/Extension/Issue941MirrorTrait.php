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
 * stub/issue941trait.zep in plain PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/941
 */
trait Issue941MirrorTrait
{
    public function traitCounter()
    {
        static $n = 0;

        $n++;

        return $n;
    }

    public static function traitStatic()
    {
        static $n = 0;

        $n++;

        return $n;
    }

    public function traitGenerator()
    {
        static $n = 0;

        $n++;
        yield $n;

        $n++;
        yield $n;
    }

    public function traitClosure()
    {
        return function () {
            static $n = 0;

            $n++;

            return $n;
        };
    }
}
