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

use Exception;

/**
 * stub/issue1824assign.zep in plain PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
class Issue1824AssignMirror
{
    public $p = null;

    protected static $s = null;

    protected static $sarr = [];

    protected $cache = [];

    public static function variable($a, $b)
    {
        $a ??= $b;

        return $a;
    }

    public static function lazy($a, $o)
    {
        $a ??= $o->hit(7);

        return $a;
    }

    public static function unassignedVariable($b)
    {
        $x ??= $b;

        return $x;
    }

    public static function assignedFromAnOffset(array $a)
    {
        $x ??= $a['k'];

        return $x;
    }

    public static function offset($a, $k, $b)
    {
        $a[$k] ??= $b;

        return $a;
    }

    public static function nestedOffset($a, $b)
    {
        $a['x']['y'] ??= $b;

        return $a;
    }

    public static function callInIndex($a, $o, $b)
    {
        $a[$o->hit('k')] ??= $b;

        return $a;
    }

    public static function expressionInIndex($a, $i, $b)
    {
        $a[$i + 1] ??= $b;

        return $a;
    }

    public static function callsInIndexes($a, $o)
    {
        $a[$o->hit('k')][$o->hit('j')] ??= $o->hit('v');

        return $a;
    }

    public static function property($o, $b)
    {
        $o->p ??= $b;

        return $o->p;
    }

    public static function dynamicProperty($o, $n, $b)
    {
        $o->{$n} ??= $b;

        return $o->{$n};
    }

    public static function quotedProperty($o, $b)
    {
        $o->{'p'} ??= $b;

        return $o->p;
    }

    public static function propertyOffset($o, $k, $b)
    {
        $o->p[$k] ??= $b;

        return $o->p;
    }

    public static function propertyOfAProperty($o, $b)
    {
        $o->p->q ??= $b;

        return $o->p->q;
    }

    public static function staticProperty($b)
    {
        self::$s = null;
        self::$s ??= $b;
        self::$s ??= 99;

        return self::$s;
    }

    public static function staticPropertyOffset($k, $b)
    {
        self::$sarr = [];
        self::$sarr[$k]['z'] ??= $b;
        self::$sarr[$k]['z'] ??= 99;

        return self::$sarr;
    }

    public static function nativeTypes(int $i, bool $f, float $d, string $s)
    {
        $i ??= 9;
        $f ??= true;
        $d ??= 9.5;
        $s ??= 'z';

        return [$i, $f, $d, $s];
    }

    public static function nullableString($s = null)
    {
        $s ??= 'nul';

        return $s;
    }

    public static function nullableArray(?array $a = null)
    {
        $a ??= [1];

        return $a;
    }

    public static function arrayOffset(array $a, $b)
    {
        $a['n'] ??= $b;
        $a['n'] ??= 5;

        return $a;
    }

    public static function itself($a)
    {
        $a ??= $a;

        return $a;
    }

    public static function keptWhenTheRightThrows($o)
    {
        $a = null;

        try {
            $a ??= $o->boom();
        } catch (Exception) {
            return 'caught';
        }

        return $a;
    }

    public static function grouped($l)
    {
        $r = [];

        foreach ($l as $x) {
            $r[$x[0]] ??= [];
            $r[$x[0]][] = $x[1];
        }

        return $r;
    }

    public static function groupedByHand($l)
    {
        $r = [];

        foreach ($l as $x) {
            $r[$x[0]] = $r[$x[0]] ?? [];
            $r[$x[0]][] = $x[1];
        }

        return $r;
    }

    public static function inBranches($c, $x)
    {
        if ($c) {
            $x ??= 1;
        } else {
            $x ??= 2;
        }

        return $x;
    }

    public static function several($a, $b)
    {
        $a ??= $b;
        $b ??= $a;

        return [$a, $b];
    }

    public static function chain($a, $b)
    {
        $a ??= $b ?? 'end';

        return $a;
    }

    public static function inClosure($a)
    {
        $f = function () use (&$a) {
            $a ??= 5;
        };
        $f();

        return $a;
    }

    public static function staticVariable()
    {
        static $n = null;

        $n ??= 0;
        $n++;

        return $n;
    }

    public static function superglobalOffset($b)
    {
        $_GET['zz'] ??= $b;
        $_GET['zz'] ??= 5;

        return $_GET['zz'];
    }

    public static function betweenYields($a)
    {
        $a ??= 3;

        yield $a;
        $a['x'] ??= 1;

        yield $a;
    }

    public function ownProperties($b)
    {
        $this->p ??= $b;
        $this->cache['a']['b'] ??= $b;
        $this->cache['a']['b'] ??= 99;

        return [$this->p, $this->cache];
    }

    public static function deepPropertyOffset($o, $b)
    {
        $o->p['a']['b'] ??= $b;

        return $o->p;
    }

    public static function repeated($a, $n)
    {
        $i = 0;
        $r = null;

        while ($i < $n) {
            $r = null;
            $r ??= [$a, $i];
            $r['l'] ??= [$i, $a];
            $a['zz'] ??= [$i];
            $i++;
        }

        return $r;
    }

    public static function maybeAnInt($c)
    {
        if ($c) {
            $x = 1;
        }

        $x ??= 2;

        return $x;
    }
}
