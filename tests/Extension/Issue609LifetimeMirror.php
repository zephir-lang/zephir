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

use ArrayAccess;
use ArrayObject;
use Countable;
use Exception;
use Fiber;
use Stub\Issue609Holder;

use function array_map;
use function array_merge;
use function array_push;
use function call_user_func;
use function call_user_func_array;
use function count;
use function implode;
use function in_array;
use function range;
use function settype;
use function sort;
use function str_repeat;
use function strlen;

/**
 * stub/issue609lifetime.zep in plain PHP. Not `strict_types`, as Zephir code
 * never is.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
class Issue609LifetimeMirror
{
    public $items = [[1], [2]];

    public $value = 1;

    public $inner = null;

    public $key = null;

    public static $shared = [[1], [2]];

    public static $held = null;

    public function assign(&$x, $value)
    {
        $x = $value;

        return 'assigned';
    }

    public function append(&$x, $value)
    {
        $x[] = $value;
    }

    public function pair($a, $b)
    {
        return [$a, $b];
    }

    public function three($a, $b, $c)
    {
        return [$a, $b, $c];
    }

    public function same($x)
    {
        return $x;
    }

    public function counts(array $x)
    {
        return count($x);
    }

    public function wrap(&$x)
    {
        return [&$x];
    }

    public function keep(&$x)
    {
        $this->value = &$x;

        return $this;
    }

    /**
     * The copy is written, which the array shows if they are tied.
     */
    private function copied($list)
    {
        $copy = $list;
        $copy[0][] = 'copy';
        $copy[1][] = 'copy';

        return [$list, $copy];
    }

    public function nestedElement()
    {
        $a = [[[1]], [[2]]];
        $this->assign($a[0][0][0], 6);
        $b = $a;
        $b[0][0][0] = 8;
        $b[0][1] = 9;

        return [$a, $b];
    }

    public function nestedNewElement()
    {
        $a = [];
        $this->append($a['x']['y']['z'], 6);
        $b = $a;
        $b['x']['y']['z'][] = 8;

        return [$a, $b];
    }

    public function nestedProperty()
    {
        $this->assign($this->items[0][0], 7);
        $other = clone $this;
        $other->items[0][0] = 'other';
        $copy = $this->items;
        $copy[0][0] = 'copy';

        return [$this->items, $copy, $other->items];
    }

    public function nestedStatic()
    {
        $this->assign(self::$shared[0][0], 7);
        sort(self::$shared[0]);
        $copy = self::$shared;
        $copy[0][] = 'copy';

        return [self::$shared, $copy];
    }

    public function nestedSort()
    {
        $a = [[[3, 1, 2]]];
        sort($a[0][0]);
        $b = $a;
        $b[0][0][0] = 8;
        $b[0][1] = 8;

        return [$a, $b];
    }

    public function nestedBinding()
    {
        $a = [[1, 2]];
        $r = &$a[0][0];
        $b = $a;
        $b[0][0] = 8;
        $b[0][1] = 9;

        return [$a, $b, $r];
    }

    public function nestedLoop()
    {
        $a = [[[1, 2]]];
        foreach ($a[0][0] as &$v) {
            $v = $v + 1;
        }
        unset($v);
        $b = $a;
        $b[0][0][0] = 9;

        return [$a, $b];
    }

    public function nestedOrder()
    {
        $a = [[[0]]];
        $this->assign($a[$this->logged(0)][$this->logged(0)][$this->logged(0)], $this->logged(3));

        return [$a, $this->value];
    }

    private function logged($x)
    {
        $this->value = $this->value . ',' . $x;

        return $x;
    }

    public function inLiteral()
    {
        $a = [[1], [2]];
        $this->same(['k' => &$a[0], 'n' => [[&$a[1]]]]);

        return $this->copied($a);
    }

    public function inUserFunctionArray()
    {
        $a = [[1], [2]];
        call_user_func_array([$this, 'append'], [&$a[1], [7]]);

        return $this->copied($a);
    }

    public function inNewObject()
    {
        $a = [[1], [2]];
        $n = (new ArrayObject([&$a[0]]))->count();

        return [$n, $this->copied($a)];
    }

    public function inClosure()
    {
        $a = [[1], [2]];
        $r = &$a[0];
        $f = function () use (&$r) {
            return $r;
        };
        $f = null;
        unset($r);

        return $this->copied($a);
    }

    public function inPassedClosure()
    {
        $a = [[1], [2]];
        $r = &$a[0];
        array_map(static function ($x) use (&$r) {
            $r[] = $x;
        }, [5, 6]);
        unset($r);

        return $this->copied($a);
    }

    public function inResult()
    {
        $a = [[1], [2]];
        $this->wrap($a[0]);
        $this->same($this->wrap($a[1]));

        return $this->copied($a);
    }

    public function inReceiver()
    {
        $a = [[1], [2]];
        (new self())->keep($a[0])->same(1);

        return $this->copied($a);
    }

    public function inAssigned()
    {
        $a = [[1], [2]];
        $c = [];
        $c = [&$a[0]];
        $c['x'] = [&$a[1]];
        $c = null;

        return $this->copied($a);
    }

    public function inLaterArgument()
    {
        $a = [[1], [2]];

        return [$this->pair($this->counts([&$a[0]]), $this->copied($a)), $a];
    }

    public function inCondition()
    {
        $a = [[1], [2]];
        $b = null;
        if ($this->same(1) && $this->wrap($a[0])) {
            $b = $this->copied($a);
        } elseif ($a) {
            return 'none';
        }

        return $b;
    }

    public function inSecondCondition()
    {
        $a = [[1], [2]];
        $b = null;
        if (!$this->wrap($a[0])) {
            return 'none';
        } elseif ($this->same(0) || $this->wrap($a[1])) {
            $b = $this->copied($a);
        }

        return $b;
    }

    public function inLoopCondition()
    {
        $a = [[1], [2]];
        $b = [];
        $i = 0;
        while ($i < 2 && $this->wrap($a[0])) {
            $b[] = $this->copied($a);
            $i++;
            if ($i == 1) {
                continue;
            }
        }

        return $b;
    }

    public function inSwitch()
    {
        $a = [[1], [2]];
        switch ($this->pair(1, [&$a[0]])[0]) {
            case $this->same([&$a[1], 1])[1]:
                return $this->copied($a);
            default:
                return 'none';
        }
    }

    public function inTernary()
    {
        $a = [[1], [2]];
        $c = $this->same([&$a[0]]) ? $this->copied($a) : null;

        return $c;
    }

    public function inLoopSubject()
    {
        $a = [[1], [2]];
        $b = [];
        foreach ($this->pair(1, [[&$a[0]], [2]])[1][1] as $v) {
            $b[] = $this->copied($a);
        }

        return $b;
    }

    public function inTry()
    {
        $a = [[1], [2]];
        $b = null;
        try {
            $this->pair([&$a[0]], $this->throws($this->wrap($a[1])));
        } catch (Exception $e) {
            $b = $this->copied($a);
        }

        return [$b, $e->getMessage()];
    }

    private function throws($x)
    {
        throw new Exception('thrown ' . count($x));
    }

    public function results()
    {
        $a = null;
        $b = &$a;
        $c = $this->pair($a ?? $this->same('x'), $b ?: $this->same('y'));
        $a = $a ?? 'default';
        $c[] = $this->same($b) ? $this->same('yes') : 'no';
        $c[] = $this->same('s') . $b . $this->same(1);

        return [$a, $b, $c];
    }

    public function laterWrite()
    {
        $a = [1, 2];

        return [$this->pair($a, $this->assign($a[0], 5)), $this->three($a, $this->assign($a[0], 6), $this->assign($a[1], 7)), $a];
    }

    public function laterWriteOfInt()
    {
        $a = 1;
        $b = 1;

        return [$this->pair($a, $this->assign($a, 5)), $this->pair($b, $this->assign($b, 5))];
    }

    public function laterWriteOfArray(array $a)
    {
        return [$this->pair($a, sort($a)), array_merge($a, [$this->assign($a[0], 5)], $a)];
    }

    public function neverAssigned()
    {
        $f = static function (&$x) {
            $x = [5];
        };
        $this->assign($a['k'], [5]);
        settype($b['m'], 'string');
        $f($c['k']);
        foreach ($d['k'] as &$v) {
            $v = 1;
        }

        return [$a, $b, $c, $d];
    }

    public function neverAssignedThenLet()
    {
        $this->assign($a['k'], [5]);
        $a = $this->pair([1], 2);
        $b = &$a['k']['n'];
        $b = [5];

        return [$a, $b];
    }

    public function neverAssignedInBranch($first)
    {
        $a = null;
        $seen = [];
        if ($first) {
            settype($a, 'array');
        }
        foreach (range(0, 2) as $i) {
            $seen[] = $a;
            $this->assign($a[$i], $i);
        }

        return [$seen, $a];
    }

    public function neverAssignedRead($first)
    {
        $a = null;
        if ($first) {
            settype($a, 'array');
        }

        return $a;
    }

    public function nullDefault($x = null)
    {
        $this->assign($x['k'], [5]);

        return $x;
    }

    public function boolDefault($x = false)
    {
        settype($x, 'array');
        $x[] = 1;

        return $x;
    }

    public function declaredReceiver(Issue609LifetimeMirror $other)
    {
        $a = 1;
        $b = '1';
        $c = 1;
        $d = 1;
        $other->assign($a, [1]);
        $other->assign($b, [2]);
        $other->assign($d, 'text');
        $other->keep($c);
        $c = 5;

        return [$a, $b, $d, $other->value];
    }

    public function newReceiver()
    {
        $a = 1;
        $b = 1;
        $other = new self();
        $other->assign($a, [1]);
        $other = clone $other;
        $other->assign($b, [2]);

        return [$a, $b];
    }

    public function bindsAfterThrow(&$thrower)
    {
        $b = 1;
        $log = [];
        $a = $thrower;
        $thrower = null;
        try {
            $a = &$b;
            $log[] = 'missed';
        } catch (Exception $e) {
            $log[] = $e->getMessage();
        }
        $b = 2;

        return [$log, $a];
    }

    public function loopsAfterThrow(&$thrower)
    {
        $c = [1, 2];
        $log = [];
        $a = $thrower;
        $thrower = null;
        try {
            foreach ($c as &$a) {
                $log[] = 'missed';
            }
        } catch (Exception $e) {
            $log[] = $e->getMessage();
        }

        return [$log, $c];
    }

    public function suspended($other)
    {
        $a = &$other->reference();
        $a = 'written';

        return $a;
    }

    public function bindsProperty($other, string $name)
    {
        $a = 7;
        $other->{$name} = &$a;
        $a = 8;

        return [$a, $other->{$name}];
    }

    public function newByName(string $name)
    {
        $a = [1];
        $b = ['k' => [1]];
        (new $name($a))->add(2);
        (new $name($b['k']))->add(3);

        return [$a, $b];
    }

    public function passesProperties($o)
    {
        $this->assign($o->integer, '5');
        $this->assign($o->text, 6);

        return [$o->integer, $o->text];
    }

    public function passesWrongProperty($o)
    {
        $this->assign($o->integer, 'abc');
    }

    public function bindsLocal($o)
    {
        $a = &$o->integer;
        $a = '12';

        return [$a, $o->integer];
    }

    public function bindsTyped($o)
    {
        $a = 7;
        $b = 8;
        $o->integer = &$a;
        $o->integer = &$b;
        $a = 'free';
        $b = '9';

        return [$a, $b, $o->integer];
    }

    public function loopsProperties($o)
    {
        foreach ($o as $k => &$v) {
            if ($k === 'integer') {
                $v = '77';
            }
        }

        return $o->integer;
    }

    public function concatenates($o)
    {
        $o->integer .= 'x';
    }

    public function adds($o)
    {
        $o->integer += 1.0;
        $o->integer++;
        $o->list['k'] = 3;
        $o->list[] = 1;

        return [$o->integer, $o->list];
    }

    public function integers(int &...$x)
    {
        return $x;
    }

    public function lists($first, array &...$x)
    {
        return [$first, $x];
    }

    public function callables(callable &...$x)
    {
        return count($x);
    }

    public function objects(object &...$x)
    {
        return count($x);
    }

    public function classes(ArrayObject &...$x)
    {
        return count($x);
    }

    public function union(int | string &...$x)
    {
        return $x;
    }

    public function unionWithClass(ArrayObject | int &...$x)
    {
        return count($x);
    }

    /**
     * An object whose properties replaced() frees while a statement uses them.
     */
    public function prepared()
    {
        $this->inner = new self();
        $this->items = ['x' => ['y' => [3, 1], 'z' => str_repeat('z', 40)], 'o' => new self()];
        $this->key = str_repeat('k', 40);
        self::$shared = ['x' => ['y' => [3, 1]]];
        self::$held = new self();

        return $this;
    }

    private function replaced($x)
    {
        $this->inner = null;
        $this->items = ['x' => ['w' => str_repeat('w', 40)]];
        $this->key = null;
        $this->value = str_repeat('q', 40);
        self::$shared = ['x' => ['w' => str_repeat('w', 40)]];
        self::$held = null;

        return $x;
    }

    private function nextKey($x)
    {
        $this->key = null;
        $this->value = str_repeat('q', 40);

        return $x;
    }

    public function offsetOfInner()
    {
        $this->assign($this->inner->items[$this->replaced(0)], 5);
    }

    public function offsetsOfInner()
    {
        sort($this->inner->items[0][$this->replaced(0)]);
    }

    public function offsetOfInnerBound()
    {
        $r = &$this->inner->items[$this->replaced(0)];
        $r = 5;
    }

    public function offsetOfInnerLoop()
    {
        foreach ($this->inner->items[0][$this->replaced(0)] as &$v) {
            $v = 5;
        }
    }

    public function offsetOfHeld()
    {
        $this->assign(self::$held->items[0][$this->replaced(0)], 5);
    }

    public function offsetOfElement()
    {
        $a = ['o' => $this->inner];
        $this->assign($a['o']->items[0][$this->assign($a['o'], 'gone')], 5);

        return $a;
    }

    public function offsetOfProperty()
    {
        $this->assign($this->items['x'][$this->replaced('y')][0], 5);

        return $this->items;
    }

    public function offsetOfShared()
    {
        $this->assign(self::$shared['x'][$this->replaced('y')][0], 5);

        return self::$shared;
    }

    public function offsetsInOrder()
    {
        $this->assign($this->items[$this->logged('o')]->items[$this->logged(0)][$this->logged(1)], 5);
        $this->assign($this->itself()->items[$this->logged('n')][$this->logged('m')], 5);

        return [$this->items, $this->value];
    }

    private function itself()
    {
        $this->logged('itself');

        return $this;
    }

    public function offsetReadLate()
    {
        $a = [];
        $k = 'k';

        $this->assign($a[$k][$this->assign($k, 'changed')], 5);
        $this->assign($this->inner->items[$k . '1'][$this->assign($k, 'again')][$k], 5);

        return [$a, $this->inner->items];
    }

    public function offsetsOfTypes(int $i, float $d, bool $b)
    {
        $this->assign($this->inner->items[$i + 1][$d * 2.0][!$b], 5);
        $this->assign($this->inner->items[strlen($this->key)][$this->nextKey('n')], 6);

        return $this->inner->items;
    }

    public function keyInCompound()
    {
        $this->items = [str_repeat('k', 40) => ['y' => 's']];
        $this->items[$this->key][$this->nextKey('y')] .= 'a';

        return $this->items;
    }

    public function keyInCompoundShared()
    {
        self::$shared = [str_repeat('k', 40) => ['y' => 's']];
        self::$shared[$this->key][$this->nextKey('y')] .= 'a';

        return self::$shared;
    }

    public function keyInLocal()
    {
        $a = [];

        $a[$this->key][$this->nextKey('y')] = 'a';

        return $a;
    }

    public function keyInLocalAppend()
    {
        $a = [];

        $a[$this->key][$this->nextKey('y')][] = 'a';

        return $a;
    }

    public function keyInBinding()
    {
        $a = [];
        $b = 1;

        $a[$this->key][$this->nextKey('y')] = &$b;
        $b = 2;

        return $a;
    }

    public function keyInUnset()
    {
        $this->items = [str_repeat('k', 40) => ['y' => 1, 'z' => 2]];
        unset($this->items[$this->key][$this->nextKey('y')]);

        return $this->items;
    }

    public function keyInUnsetShared()
    {
        self::$shared = [str_repeat('k', 40) => ['y' => 1, 'z' => 2]];
        unset(self::$shared[$this->key][$this->nextKey('y')]);

        return self::$shared;
    }

    public function offsetInUnsetProperty()
    {
        $this->items['w'] = new self();
        unset($this->items[$this->replacedByObject('o')]->value);

        return $this->items;
    }

    private function replacedByObject($x)
    {
        $this->items = [$x => new self()];

        return $x;
    }

    /**
     * Assigns, and allocates something else where the old value was.
     */
    private function swap(&$x)
    {
        $old = str_repeat('l', 40);
        $x = 'new';
        $this->value = str_repeat('q', 40);

        return $old;
    }

    private function swapList(&$x)
    {
        $x = [4, 5, 6];
        $this->value = [null, null, null];

        return 2;
    }

    public function borrowedByConcat()
    {
        $a = ['k' => str_repeat('l', 40)];

        return $a['k'] . $this->assign($a['k'], str_repeat('m', 50));
    }

    public function borrowedByComparison()
    {
        $a = ['k' => str_repeat('l', 40)];

        return $a['k'] == $this->swap($a['k']);
    }

    public function borrowedBySwitch()
    {
        $a = ['k' => str_repeat('l', 40)];
        switch ($a['k']) {
            case $this->swap($a['k']):
                return 'first';
            case str_repeat('l', 40):
                return 'second';
        }

        return $a;
    }

    public function borrowedByOffset()
    {
        $a = ['l' => [str_repeat('l', 40), 1]];

        return $a['l'][$this->assign($a['l'], [str_repeat('l', 40), 2]) == 'assigned' ? 0 : 1];
    }

    public function borrowedByIsset()
    {
        $a = ['l' => [1, 2, 3]];

        return isset($a['l'][$this->swapList($a['l'])]);
    }

    public function borrowedByFunction()
    {
        $a = ['k' => str_repeat('l', 40)];

        return $a['k'] . settype($a['k'], 'int');
    }

    public function borrowedByConstructor()
    {
        $a = ['k' => [1]];

        return $a['k'] == $this->filled(new Issue609Holder($a['k']));
    }

    private function filled(Issue609Holder $holder)
    {
        $holder->add(2);

        return [1];
    }

    public function borrowedByLocal()
    {
        $other = str_repeat('q', 39);
        $a = ['k' => str_repeat('l', 40)];
        $v = $a['k'];
        $r = [&$a['k']];
        $r[0] = 5;
        $r[] = $other . 'q';

        return $v;
    }

    public function borrowedPropertyByLocal()
    {
        $other = str_repeat('q', 39);
        $this->value = str_repeat('l', 40);
        $v = $this->value;
        $r = [&$this->value];
        $r[0] = 5;
        $r[] = $other . 'q';

        return $v;
    }

    public function borrowedFromLiteral()
    {
        $b = str_repeat('l', 40);
        $a = ['k' => &$b];

        return $a['k'] . $this->assign($b, str_repeat('m', 50));
    }

    public function borrowedFromBinding()
    {
        $a = [];

        $b = str_repeat('l', 40);
        $a['k'] = &$b;

        return $a['k'] . $this->assign($b, str_repeat('m', 50));
    }

    public function borrowedFromCast()
    {
        $this->items = ['k' => str_repeat('l', 40)];
        $r = &$this->items['k'];
        $a = (array) $this->items;

        return $a['k'] . $this->assign($r, str_repeat('m', 50));
    }

    public function borrowedFromParameter(array $a, &$x)
    {
        return $a['k'] . $this->assign($x, str_repeat('m', 50));
    }

    public function borrowedWhileUsed($fill, string $how)
    {
        $x = null;
        $a = ['k' => null];
        $fill($a['k']);

        switch ($how) {
            case 'method':
                return $a['k']->name();
            case 'implode':
                return implode(',', $a['k']);
            case 'in_array':
                return in_array('y', $a['k']);
            case 'switch':
                switch ($a['k']) {
                    case 'x':
                        return 'first';
                    case 'old':
                        return 'second';
                }
                break;
            case 'offsetGet':
                return $a['k']['q'];
            case 'offsetUnset':
                unset($a['k']['q']);
                break;
            case 'property':
                $x = $a['k']->q ?? null;
                break;
            case 'reference':
                $x = &$a['k']['q'];
                break;
        }

        return [$x, $a];
    }

    public function parameterWhileUsed(array $a, string $how)
    {
        switch ($how) {
            case 'method':
                return $a['k']->name();
            case 'implode':
                return implode(',', $a['k']);
            case 'in_array':
                return in_array('y', $a['k']);
            case 'count':
                return count($a['k']);
            case 'offsetGet':
                return $a['k']['q'];
            case 'concat':
                return $a['k'] . $a['other'];
        }
    }

    public function castWhileUsed($x)
    {
        $a = (array) $x;

        return $a['k']->name();
    }

    public function boundWhileUsed($fill)
    {
        $fill($this->value);
        $x = &$this->value['q'];

        return [$x, $this->value];
    }

    public function unsetWhileUsed($fill)
    {
        $fill($this->value);
        unset($this->value['q']);

        return $this->value;
    }

    public function &referenced()
    {
        return $this->items;
    }

    public function callsBack()
    {
        $x = call_user_func([$this, 'referenced']);
        $x[] = 5;
        $y = call_user_func_array([$this, 'referenced'], []);
        $y[] = 6;
        array_push($y, 7);

        return [$x, $y, $this->items];
    }

    /**
     * As the function is called in a namespace. Under its full name PHP leaves
     * it out and calls what it is given.
     */
    public function callsBackByReference()
    {
        $function = 'call_user_func';

        $x = &$function([$this, 'referenced']);
        $x = 5;

        return [$x, $this->items];
    }
}

class Issue609Thrower
{
    public function __destruct()
    {
        throw new Exception('destroyed');
    }
}

/**
 * Suspends the fiber before it returns its reference.
 */
class Issue609Suspending
{
    public $value;

    public function __construct($value)
    {
        $this->value = $value;
    }

    public function &reference()
    {
        Fiber::suspend();

        return $this->value;
    }
}

/**
 * Replaces what it is stored in when it is used, and puts another one where it
 * was in memory.
 */
class Issue609Replacing implements ArrayAccess, Countable
{
    public static $unset;

    private static $next;

    private $slot;
    private $name;

    private function __construct(&$slot, string $name)
    {
        $this->slot = &$slot;
        $this->name = $name;
    }

    public static function fill(&$slot): void
    {
        $slot = new self($slot, 'old');
    }

    public static function fillList(&$slot): void
    {
        $slot = [new self($slot, 'old'), 'x', 'y'];
    }

    public function name(): string
    {
        $this->slot = null;
        self::$next = [new self($unused, 'new'), 'new', 'new'];

        return $this->name;
    }

    public function __toString(): string
    {
        return $this->name();
    }

    public function __isset(string $name): bool
    {
        return true;
    }

    public function __get(string $name): string
    {
        return $this->name();
    }

    public function count(): int
    {
        return 'old' === $this->name() ? 1 : 2;
    }

    public function offsetExists($offset): bool
    {
        return true;
    }

    public function offsetGet($offset): string
    {
        return $this->name();
    }

    public function offsetSet($offset, $value): void
    {
    }

    public function offsetUnset($offset): void
    {
        self::$unset = $this->name();
    }
}
