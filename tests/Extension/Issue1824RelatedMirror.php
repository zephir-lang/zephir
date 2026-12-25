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
 * stub/issue1824related.zep in plain PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
class Issue1824RelatedMirror
{
    public const ARR = ['a' => 1, 'n' => null, 'd' => ['e' => 2]];

    protected $value = null;

    protected static $arr = ['k' => 1];

    public function __construct()
    {
        $this->value = str_repeat('ab', 20);
    }

    public static function issetNested($a)
    {
        return isset($a['x']['y']);
    }

    public static function issetParenthesized($a)
    {
        return isset(($a['x'])['y']);
    }

    public static function issetVariable($a, $k)
    {
        return isset($a[$k]);
    }

    public static function emptyNested($a)
    {
        return empty($a['x']['y']);
    }

    public static function emptyVariable($a, $k)
    {
        return empty($a[$k]);
    }

    public static function fetchNested($a)
    {
        return $a['x']['y'] ?? 'none';
    }

    public static function issetUndefinedStatic()
    {
        return isset(self::$nope['x']);
    }

    public static function issetStatic($k)
    {
        return isset(self::$arr[$k]);
    }

    public static function issetLateStatic()
    {
        return isset(static::$late);
    }

    public static function issetLateStaticOffset($k)
    {
        return isset(static::$late[$k]);
    }

    public static function emptyLateStatic()
    {
        return empty(static::$late);
    }

    public static function constantOffset($k)
    {
        return self::ARR[$k];
    }

    public static function twoShortTernaries($a, $b)
    {
        return max($a ?: 1, $b ?: 2);
    }

    public static function twoTernaries($a, $b)
    {
        return max($a ? $a : 1, $b ? $b : 2);
    }

    public static function ternariesInAnArray($a, $b, $c)
    {
        return [$b . 'z', $a ?: 1, $c . 'w', $b ? $b : 5, $c ?: 6];
    }

    public static function ternariesInACall($a, $b, $c)
    {
        return sprintf('%s-%s-%s', $b . 'z', $a ?: 1, $c . 'w');
    }

    public static function ternariesConcatenated($a, $b, $c)
    {
        return ($a . 'x') . ($b ?: 'y') . ($c . 'z');
    }

    public static function shortTernaryLoop($a)
    {
        $n = 0;

        foreach ($a ?: [1, 2] as $x) {
            $n += $x;
        }

        return $n;
    }

    public static function ternaryLoop($a)
    {
        $n = 0;

        foreach ($a ? $a : [1, 2] as $x) {
            $n += $x;
        }

        return $n;
    }

    public static function callInATernary($c, $a, $b)
    {
        return $c ? max($a . 'x', $b . 'y') : 1;
    }

    public function drop()
    {
        $this->value = 'gone';

        return str_repeat('zz', 20);
    }

    public function keepsValueAcrossTernary($c)
    {
        $this->issetStatic('k');
        $x = $this->value;
        $y = $c ? $this->drop() : 1;

        return [$x, $y, $this->value];
    }

    public function keepsValueAcrossShortTernary($c)
    {
        $this->issetStatic('k');
        $x = $this->value;
        $y = $c ?: $this->drop();

        return [$x, $y, $this->value];
    }

    public static function readsItselfInBranches($c, $x)
    {
        if ($c) {
            $x = $x . 'a';
        } else {
            $x = $x . 'b';
        }

        return $x;
    }

    public static function arrayOfItselfInBranches($c, $x)
    {
        if ($c) {
            $x = [$x];
        } else {
            $x = [$x, 1];
        }

        return $x;
    }

    public static function ternaryOfItselfInBranches($c, $x)
    {
        if ($c) {
            $x = $x ?: 1;
        } else {
            $x = $x ? $x : 2;
        }

        return $x;
    }

    public static function coalesceOfItselfInBranches($c, $x)
    {
        if ($c) {
            $x = $x ?? 1;
        } else {
            $x = $x ?? 2;
        }

        return $x;
    }

    public static function readBeforeItIsAssigned($c, $x)
    {
        if ($c) {
            $y = $x;
            $x = 1;
        } else {
            $y = [$x];
            $x = 2;
        }

        return [$x, $y];
    }

    public static function readInACondition($c, $x)
    {
        $y = null;

        if ($c) {
            $x = 1;
        } elseif ($x) {
            $y = $x;
            $x = 2;
        } else {
            $x = 3;
        }

        return [$x, $y];
    }

    public static function readInACall($c, $x)
    {
        $y = 0;

        if ($c) {
            $y = strtoupper($x);
            $x = 1;
        } else {
            $x = 3;
        }

        return [$x, $y];
    }

    public static function assignedBeforeTheBranches($c)
    {
        $x = 'local';
        if ($c) {
            $x = $x . 'a';
        } else {
            $x = $x . 'b';
        }

        return $x;
    }

    public static function nullWhenUnassigned($c)
    {
        $x = null;

        if ($c) {
            $x = 1;
        }

        return $x;
    }

    public static function identicalToNullWhenUnassigned($c)
    {
        $x = null;

        if ($c) {
            $x = 1;
        }

        return $x === null;
    }

    public static function passedWhenUnassigned($c)
    {
        $x = null;

        if ($c) {
            $x = 1;
        }

        return [$x, is_null($x)];
    }
}
