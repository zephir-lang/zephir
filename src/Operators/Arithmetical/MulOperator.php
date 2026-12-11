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
class MulOperator extends ArithmeticalBaseOperator
{
    /**
     * PHP runs `3 * $a` as `$a * 3`, see runsSwapped().
     */
    protected bool $commutative = true;

    protected string $operator         = '*';
    protected string $zvalOperator     = 'mul_function';
    protected string $zvalLongOperator = 'zephir_mul_zval_long';
    protected string $longZvalOperator = 'zephir_mul_long_zval';
}
