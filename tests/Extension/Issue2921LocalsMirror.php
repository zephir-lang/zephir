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
 * stub/issue2921locals.zep in plain PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2921
 */
class Issue2921LocalsMirror
{
    public $str = null;

    public $arr = null;

    public $tail = null;

    public static $st = null;

    protected $prot = null;

    public function __construct($owner = null)
    {
        if ($owner) {
            $owner->str = 'new';
            $owner->arr = null;

            return;
        }

        $this->str = str_repeat('a', 40);
        $this->prot = str_repeat('b', 40);
        $this->arr = ['k' => str_repeat('c', 40)];
        $this->tail = str_repeat('t', 39);
        self::$st = str_repeat('s', 40);
    }

    public function propertyWrite(bool $flag): array
    {
        $x = null;

        if ($flag) {
            $x = $this->str;
        }
        $this->str = 'new';
        $other = $this->tail . 'x';

        return [$x, $other];
    }

    public function propertyUnset(bool $flag): array
    {
        $x = null;

        if ($flag) {
            $x = $this->prot;
        }
        unset($this->prot);
        $other = $this->tail . 'x';

        return [$x, $other];
    }

    public function propertyAppend(bool $flag): array
    {
        $x = null;

        if ($flag) {
            $x = $this->str;
        }
        $this->str .= 'a';
        $other = $this->tail . 'x';

        return [$x, $other];
    }

    public function namedPropertyWrite(bool $flag): array
    {
        $x = null;

        if ($flag) {
            $x = $this->str;
        }
        $this->{'str'} = 'new';
        $other = $this->tail . 'x';

        return [$x, $other];
    }

    public function writeThroughAlias(bool $flag): array
    {
        $x = null;

        if ($flag) {
            $x = $this->str;
        }
        $alias = $this;
        $alias->str = 'new';
        $other = $this->tail . 'x';

        return [$x, $other];
    }

    public function created(bool $flag): array
    {
        $x = null;

        if ($flag) {
            $x = $this->str;
        }
        $other = new self($this);
        $other = $this->tail . 'x';

        return [$x, $other];
    }

    public function arrayProperty(bool $flag): array
    {
        $x = null;

        if ($flag) {
            $x = $this->arr;
        }
        $this->arr = 'new';
        $other = ['k' => 1];

        return [$x, $other];
    }

    public function propertyElement(bool $flag): array
    {
        $x = null;

        if ($flag) {
            $x = $this->arr;
        }
        $this->arr['k'] = 'new';
        $other = $this->tail . 'x';

        return [$x, $this->arr, $other];
    }

    public function propertyLoop(bool $flag): array
    {
        $x = null;

        if ($flag) {
            $x = $this->arr;
        }
        foreach ($this->arr as $v) {
            $this->arr = $v;
        }
        $other = ['k' => 1];

        return [$x, $other];
    }

    /**
     * The write runs before the read in the text, but after it in the loop.
     */
    public function earlierLine(): array
    {
        $x = null;

        $i = 0;
        while ($i < 2) {
            if ($i == 1) {
                $this->str = 'new';
                $other = $this->tail . 'x';

                return [$x, $other];
            }
            $x = $this->str;
            $i++;
        }

        return [];
    }

    public function elementWrite(bool $flag): array
    {
        $x = null;

        $a = ['k' => $this->tail . 'y'];
        if ($flag) {
            $x = $a['k'];
        }
        $a['k'] = 'new';
        $other = $this->tail . 'x';

        return [$x, $a, $other];
    }

    public function elementUnset(bool $flag): array
    {
        $x = null;

        $a = ['k' => $this->tail . 'y'];
        if ($flag) {
            $x = $a['k'];
        }
        unset($a['k']);
        $other = $this->tail . 'x';

        return [$x, $a, $other];
    }

    public function nestedElement(bool $flag): array
    {
        $x = null;

        $a = ['k' => [$this->tail . 'y']];
        if ($flag) {
            $x = $a['k'];
        }
        $a['k'] = 'new';
        $other = ['k' => 1];

        return [$x, $a, $other];
    }

    public function containerReplaced(bool $flag): array
    {
        $x = null;

        $a = ['k' => $this->tail . 'y'];
        if ($flag) {
            $x = $a['k'];
        }
        $a = [];
        $other = $this->tail . 'x';

        return [$x, $a, $other];
    }
}
