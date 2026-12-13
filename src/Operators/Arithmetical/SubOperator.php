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

namespace Zephir\Operators\Arithmetical;

/**
 * Generates an arithmetical operation according to the operands
 */
class SubOperator extends ArithmeticalBaseOperator
{
    protected string $operator         = '-';
    protected string $zvalOperator     = 'zephir_sub_function';
    protected string $zvalLongOperator = 'zephir_sub_zval_long';
    protected string $longZvalOperator = 'zephir_sub_long_zval';
}
