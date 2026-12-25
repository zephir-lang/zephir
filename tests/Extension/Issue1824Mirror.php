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

use ArrayObject;
use Exception;
use LogicException;

/**
 * stub/issue1824.zep in plain PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
class Issue1824Mirror
{
    public const ARR                   = ['a' => 1, 'n' => null, 'd' => ['e' => 2]];
    public const NOTHING               = null;
    public const FOLDED                = null ?? 'folded';
    public const FOLDED_ARRAY          = self::NOTHING ?? self::ARR;
    public const FOLDED_OFFSET         = self::ARR['d']['e'];
    public const FOLDED_MISSING_OFFSET = self::ARR['none']['e'] ?? 'missing';
    public const FOLDED_FALSY          = 0 ?? 1;

    public static $arr = ['k' => ['j' => 7]];

    public $a = null;

    protected static $s = null;

    protected $dflt = self::ARR['n'] ?? 5;

    public static function offset($a, $b)
    {
        return $a['x'] ?? $b;
    }

    public static function offsetVariable($a, $k, $b)
    {
        return $a[$k] ?? $b;
    }

    public static function nestedOffset($a, $b)
    {
        return $a['x']['y'] ?? $b;
    }

    public static function deepOffset($a, $b)
    {
        return $a[0][1][2] ?? $b;
    }

    public static function parenthesized($a, $b)
    {
        return (($a['x'])['y']) ?? $b;
    }

    public static function property($o, $b)
    {
        return $o->p ?? $b;
    }

    public static function propertyChain($o, $b)
    {
        return $o->p['k']->q ?? $b;
    }

    public static function dynamicProperty($o, $n, $b)
    {
        return $o->{$n} ?? $b;
    }

    public static function staticProperty($b)
    {
        return self::$s ?? $b;
    }

    public static function staticPropertyOffset($k, $b)
    {
        return self::$arr['k'][$k] ?? $b;
    }

    public static function undefinedStaticProperty($b)
    {
        return self::$nope ?? $b;
    }

    public static function undefinedStaticPropertyOffset($b)
    {
        return self::$nope['x'] ?? $b;
    }

    public static function constantOffset($k, $b)
    {
        return self::ARR[$k] ?? $b;
    }

    public static function nestedConstantOffset($k, $b)
    {
        return self::ARR['d'][$k] ?? $b;
    }

    public static function literalOffset($k, $b)
    {
        return [1,2,3][$k] ?? $b;
    }

    public static function stringLiteralOffset($k, $b)
    {
        return 'abc'[$k] ?? $b;
    }

    public static function callResult($f, $b)
    {
        return $f() ?? $b;
    }

    public static function callResultOffset($f, $b)
    {
        return $f()['x'] ?? $b;
    }

    public static function chain($a, $b, $c)
    {
        return $a['x'] ?? $b['x'] ?? $c['x'] ?? 'end';
    }

    public static function lazy($a, $o)
    {
        return $a['x'] ?? $o->hit('lazy');
    }

    public static function callInIndex($a, $o, $b)
    {
        return $a[$o->hit('x')] ?? $b;
    }

    public static function undefinedIndex($a, $k, $b)
    {
        return $a[$k['none']] ?? $b;
    }

    public static function twoArguments($a, $b)
    {
        return max($a ?? 1, $b ?? 2);
    }

    public static function operands($a, $b)
    {
        return ($a ?? 1) + ($b ?? 2);
    }

    public static function concatOnBothSides($a, $b)
    {
        return $a . 'x' ?? $b . 'y';
    }

    public static function concatOnTheRight($a, $b)
    {
        return $a ?? $b . 'y';
    }

    public static function beforeTernary($a, $b, $c)
    {
        return $a ?? $b ? 't' : $c;
    }

    public static function rightOfOr($a, $b, $c)
    {
        return $a || $b ?? $c;
    }

    public static function leftOfOr($a, $b, $c)
    {
        return $a ?? $b || $c;
    }

    public static function negated($a, $b)
    {
        return !$a ?? $b;
    }

    public static function beforeShortTernary($a, $b)
    {
        return $a ?? $b ?: 'z';
    }

    public static function loopSource($a)
    {
        $n = 0;
        foreach ($a['l'] ?? [1, 2] as $x) $n += $x;

        return $n;
    }

    public static function loopSourceWithKeys($a)
    {
        $n = [];
        foreach ($a['l'] ?? ['q' => 2] as $k => $x) $n[] = $k . $x;

        return $n;
    }

    public static function condition($a)
    {
        return ($a['x'] ?? false) ? 1 : 2;
    }

    public static function conditionWithAnd($a, $o)
    {
        return ($a && ($a['x'] ?? $o->hit(true))) ? 1 : 2;
    }

    public static function elseIfCondition($a)
    {
        return $a === 5 ? 5 : (($a['x'] ?? false) ? 1 : 2);
    }

    public static function whileCondition($a)
    {
        $i = 0;
        while ($a[$i] ?? false) $i++;

        return $i;
    }

    public static function likelyCondition($a)
    {
        return ($a['x'] ?? false) ? 1 : 2;
    }

    public static function switchSubject($a)
    {
        switch ($a['x'] ?? 'd') {
            case 'd':
                return 'default';
            case 1:
                return 'one';
            default:
                return 'other';
            }
    }

    public static function ownOffset($a)
    {
        $a = $a['x'] ?? $a;

        return $a;
    }

    public static function ownDefault($a, $b)
    {
        $a = $b ?? $a;

        return $a;
    }

    public static function keptWhenTheRightThrows($o)
    {
        $a = 'old';

        try {
            $a = $o->none ?? $o->boom();
        } catch (Exception) {
        }

        return $a;
    }

    public static function arrayLiteral($a, $b)
    {
        return [$a ?? 1, 'k' => $b['x'] ?? 2, 'c' => $a . 'w'];
    }

    public static function assignedToInt($a)
    {
        return (int) ($a['x'] ?? 5);
    }

    public static function castToString($a)
    {
        return (string) ($a['x'] ?? 'five');
    }

    public static function assignedToArray($a)
    {
        $r = $a['x'] ?? [];
        $r[] = 1;

        return $r;
    }

    public static function assignedToBool($a)
    {
        return (bool) ($a['x'] ?? true);
    }

    public static function assignedToDouble($a)
    {
        return (float) ($a['x'] ?? 1.5);
    }

    public static function stringOffset($s, $i, $b)
    {
        return $s[$i] ?? $b;
    }

    public static function nativeTypes($i, $f, $d, $s)
    {
        return [$i ?? 9, $f ?? 9, $d ?? 9, $s ?? 9];
    }

    public static function unassignedVariable()
    {
        return $a ?? 'un';
    }

    public static function unassignedVariableOffset()
    {
        return $a['x']['y'] ?? 'un';
    }

    public static function nullableString($s = null)
    {
        return $s ?? 'nul';
    }

    public static function inClosure($a)
    {
        return fn($b) => $a['x'] ?? $b;
    }

    public static function callOnResult($a)
    {
        return ($a ?? new ArrayObject([1, 2]))->count();
    }

    public static function thrown($a)
    {
        throw $a ?? new LogicException('dflt');
    }

    public function ownProperty($b)
    {
        return $this->a ?? $b;
    }

    public function undefinedOwnProperty($b)
    {
        return $this->zzz ?? $b;
    }

    public function propertyDefault()
    {
        return $this->dflt;
    }

    public static function superglobalOffset($b)
    {
        return $_SERVER['NOPE_X'] ?? $b;
    }

    public static function nestedSuperglobalOffset($b)
    {
        return $_GET['a']['b'] ?? $b;
    }

    public static function yielded($a)
    {
        yield $a['x'] ?? 1;

        yield $a['y'] ?? 2;
    }

    public static function echoed($a)
    {
        echo $a['x'] ?? 'e', $a['y'] ?? 'f';
    }

    public static function writtenToOffsets($a)
    {
        $r = [];
        $r[] = $a['x'] ?? 1;
        $r['k'] = $a['y'] ?? 2;
        $r[$a['z'] ?? 'zz'] = 3;

        return $r;
    }

    public static function resultIsACopy($a)
    {
        $r = $a['l'] ?? [];
        $r[] = 99;

        return [$r, $a];
    }

    public static function repeated($a, $n)
    {
        $i = 0;
        $r = null;

        while ($i < $n) {
            $r = $a['x'] ?? ['a', $i];
            $r = $a['l'] ?? 1;
            $i++;
        }

        return $r;
    }

    public static function maybeAnInt($c)
    {
        if ($c) {
            $x = 1;
        }

        return $x ?? 2;
    }

    public static function maybeADouble($c)
    {
        if ($c) {
            $x = 1.5;
        }

        return $x ?? 2;
    }

    public static function maybeABool($c)
    {
        if ($c) {
            $x = true;
        }

        return $x ?? 2;
    }

    public static function maybeAssignedInALoop($c)
    {
        foreach ([1, 2] as $i) {
            if ($c) {
                $x = 5;
            }
        }

        return $x ?? 'none';
    }
}
