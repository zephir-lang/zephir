<?php

/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view
 * the LICENSE file that was distributed with this source code.
 */

namespace Extension;

/**
 * stub/issue609loop.zep in plain PHP. Not `strict_types`, as Zephir code
 * never is.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
class Issue609LoopMirror
{
    public $items = [1, 2, 3];

    public $a = 1;

    protected $b = 'x';

    public static $list = [1, 2];

    public function values($a)
    {
        foreach ($a as &$v) {
            $v = $v * 2;
        }
        $v = 'last';

        return $a;
    }

    public function keys($a)
    {
        foreach ($a as $k => &$v) {
            $v = $k . '=' . $v;
        }

        return [$a, $k, $v];
    }

    public function noKey($a)
    {
        foreach ($a as &$v) {
            $v = 0;
        }

        return $a;
    }

    public function boundKey($a)
    {
        $bound = &$k;

        foreach ($a as $k => &$v) {
            $v = $bound;
        }

        return [$a, $bound];
    }

    public function parameter($a, $v)
    {
        foreach ($a as &$v) {
            $v++;
        }

        return [$a, $v];
    }

    public function byReference($a, &$v)
    {
        foreach ($a as &$v) {
            $v++;
        }

        return $a;
    }

    public function captured($a)
    {
        $read = function () use (&$v) { return $v; };

        foreach ($a as &$v) {
            $v = $read->__invoke() * 2;
        }

        return $a;
    }

    public function property()
    {
        foreach ($this->items as &$v) {
            $v++;
        }
        foreach (self::$list as &$v) {
            $v = $v * 5;
        }

        return [$this->items, self::$list];
    }

    public function propertyOf($o, string $name)
    {
        foreach ($o->{$name} as &$v) {
            $v++;
        }

        return $o;
    }

    public function element($a, $k)
    {
        foreach ($a[$k] as &$v) {
            $v = $v . '!';
        }

        return $a;
    }

    public function own()
    {
        foreach ($this as &$v) {
            $v = 'own';
        }

        return $this;
    }

    public function literal()
    {
        $seen = [];

        foreach ([1, 2] as &$v) {
            $v = $v * 3;
            $seen[] = $v;
        }

        return $seen;
    }

    public function result($a)
    {
        $seen = [];

        foreach (array_reverse($a) as &$v) {
            $v = $v * 3;
            $seen[] = $v;
        }

        return [$a, $seen];
    }

    public function parentheses($a)
    {
        foreach (($a) as &$v) {
            $v = 1;
        }

        return $a;
    }

    public function jumps($a)
    {
        foreach ($a as &$v) {
            if ($v == 1) {
                $v = 10;
                continue;
            }
            if ($v == 3) {
                break;
            }
            $v = 5;
        }
        $v = 'after';

        return $a;
    }

    public function leaves($a)
    {
        foreach ($a as &$v) {
            $v = 9;

            return $a;
        }

        return null;
    }

    public function caught($a)
    {
        try {
            foreach ($a as &$v) {
                $v = 'caught';
                throw new \Exception('stop');
            }
        } catch (\Exception $e) {
            return $a;
        }

        return null;
    }

    public function grows($a)
    {
        $n = 0;

        foreach ($a as &$v) {
            $n++;
            if ($n < 12) {
                $a[] = $v;
            }
            $v = $n;
        }

        return $a;
    }

    public function shrinks($a, $k)
    {
        $seen = [];

        foreach ($a as &$v) {
            $seen[] = $v;
            unset($a[$k]);
        }

        return [$a, $seen];
    }

    public function replaces($a, $other)
    {
        $seen = [];

        foreach ($a as &$v) {
            if (count($seen) == 0) {
                $a = $other;
            }
            $seen[] = $v;
        }

        return [$a, $seen];
    }

    public function addsProperty($o)
    {
        foreach ($o as $k => &$v) {
            if ($k == 'a') {
                $o->late = 5;
            }
            $v = $k;
        }

        return $o;
    }

    public function nested($a)
    {
        foreach ($a as &$row) {
            foreach ($row as &$v) {
                $v = $v * 2;
            }
        }

        return $a;
    }

    public function twice($a)
    {
        foreach ($a as &$v) {
        }
        foreach ($a as $v) {
        }

        return $a;
    }

    public function keepsCopy($a)
    {
        $copy = $a;

        foreach ($a as &$v) {
            $v = 0;
        }

        return [$a, $copy];
    }

    public function generate($a)
    {
        $copy = $a;

        foreach ($copy as &$v) {
            $v = $v * 2;
            yield $v;
        }

        yield $copy;
    }
}
