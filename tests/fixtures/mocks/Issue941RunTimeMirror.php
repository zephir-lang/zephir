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

/**
 * The initial values of stub/issue941.zep that are computed at run time.
 * PHP before 8.3 does not compile this file, so it is not in tests/Extension,
 * where PHPUnit loads every file.
 *
 * @see https://github.com/zephir-lang/zephir/issues/941
 */
class Issue941RunTimeMirror
{
    public function runTimeValue(string $text)
    {
        static $length = strlen($text);

        return $length;
    }

    public function dependentValues()
    {
        static $a = 1, $b = $a + 1;

        $a++;
        $b++;

        return [$a, $b];
    }

    public function objectValue()
    {
        static $list = new ArrayObject([1]);

        $list->append(2);

        return $list->count();
    }

    public function throwingValue(bool $fail)
    {
        static $x = $this->failIf($fail);

        return $x;
    }

    public function recursiveValue(int $depth)
    {
        static $x = $depth > 0 ? $this->recursiveValue($depth - 1) + 1 : 100;

        return $x;
    }

    public function failIf(bool $fail)
    {
        if ($fail) {
            throw new Exception('no value yet');
        }

        return 7;
    }
}
