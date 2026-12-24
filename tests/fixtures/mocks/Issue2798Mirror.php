<?php

/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view
 * the LICENSE file that was distributed with this source code.
 */

/**
 * Stub\Issue2798 written in PHP: every method is the same statement, so the
 * test can compare the two, value for value and byte for byte of memory.
 *
 * observeBeyondSlots() has no PHP form: only C can register more variables
 * with a frame than the method declares.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2798
 */
final class Issue2798Mirror
{
    public function frameUsage(): int
    {
        $used = memory_get_usage();

        return $used;
    }

    public function nestedUsage(int $depth): int
    {
        if ($depth > 1) {
            $used = $this->nestedUsage($depth - 1);

            return $used;
        }

        $used = memory_get_usage();

        return $used;
    }

    public function manyLocalsUsage(): int
    {
        $a0  = $this->zero();
        $a1  = $this->zero();
        $a2  = $this->zero();
        $a3  = $this->zero();
        $a4  = $this->zero();
        $a5  = $this->zero();
        $a6  = $this->zero();
        $a7  = $this->zero();
        $a8  = $this->zero();
        $a9  = $this->zero();
        $a10 = $this->zero();
        $a11 = $this->zero();
        $a12 = $this->zero();
        $a13 = $this->zero();
        $a14 = $this->zero();
        $a15 = $this->zero();
        $a16 = $this->zero();
        $a17 = $this->zero();
        $a18 = $this->zero();
        $a19 = $this->zero();
        $a20 = $this->zero();
        $a21 = $this->zero();
        $a22 = $this->zero();
        $a23 = $this->zero();
        $a24 = $this->zero();
        $a25 = $this->zero();
        $a26 = $this->zero();
        $a27 = $this->zero();
        $a28 = $this->zero();
        $a29 = $this->zero();
        $a30 = $this->zero();
        $a31 = $this->zero();

        $used = memory_get_usage();

        return $used + $a0 + $a1 + $a2 + $a3 + $a4 + $a5 + $a6 + $a7 + $a8 + $a9 + $a10 + $a11 + $a12 + $a13
            + $a14 + $a15 + $a16 + $a17 + $a18 + $a19 + $a20 + $a21 + $a22 + $a23 + $a24 + $a25 + $a26 + $a27
            + $a28 + $a29 + $a30 + $a31;
    }

    public function stringParamsUsage(string $name, string $alias): int
    {
        if ($name === $alias) {
            return -1;
        }

        $used = memory_get_usage();

        return $used;
    }

    public function defaultLiteralUsage(string $text = 'issue 2798 default'): int
    {
        $used = memory_get_usage();

        if ($text === '') {
            return -1;
        }

        return $used;
    }

    public function defaultLiteral(string $text = 'issue 2798 default'): string
    {
        return $text;
    }

    public function defaultNull(?string $text = null)
    {
        return $text;
    }

    public function defaultLiteralFramed(string $text = 'issue 2798 default'): string
    {
        $this->noop();

        return $text;
    }

    public function defaultNullFramed(?string $text = null)
    {
        $this->noop();

        return $text;
    }

    public function earlyReturn(string $text): string
    {
        if ($text != 'x') {
            return $text;
        }

        $this->noop();

        return $text;
    }

    public function earlyReturnDefault(string $text = 'issue 2798 default'): string
    {
        if ($text != 'x') {
            return $text;
        }

        $this->noop();

        return $text;
    }

    public function zero(): int
    {
        return 0;
    }

    public function noop(): void
    {
    }
}
