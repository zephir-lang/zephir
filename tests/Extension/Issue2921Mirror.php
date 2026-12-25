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

use ArrayObject;
use Exception;
use stdClass;

/**
 * stub/issue2921.zep in plain PHP. Without `strict_types`, which Zephir code
 * never has.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2921
 */
class Issue2921Mirror
{
    public $str = '';

    public $num = '';

    public $arr = [];

    public $obj = null;

    public static $st = '';

    public static $sarr = [];

    public static $sobj = null;

    protected $prot = '';

    private $priv = '';

    public function fill(): void
    {
        $this->str = str_repeat('a', 40);
        $this->num = str_repeat('0', 39) . '7';
        $this->prot = str_repeat('b', 40);
        $this->priv = str_repeat('c', 40);
        $this->arr = ['k' => str_repeat('d', 40), 'l' => [str_repeat('e', 40), str_repeat('f', 40)], 'm' => 1];
        $this->obj = new self();
        $this->obj->str = str_repeat('g', 40);
        $this->obj->arr = ['k' => str_repeat('h', 40), 'l' => [str_repeat('i', 40)]];
        self::$st = str_repeat('j', 40);
        self::$sarr = ['k' => str_repeat('k', 40), 'l' => [str_repeat('l', 40)]];
        $other = new self();
        $other->str = str_repeat('m', 40);
        self::$sobj = $other;
    }

    public function change($result = 'z')
    {
        $this->str = str_repeat('1', 40);
        $this->num = str_repeat('0', 39) . '2';
        $this->prot = str_repeat('3', 40);
        $this->priv = str_repeat('4', 40);
        $this->arr = ['k' => str_repeat('5', 40), 'l' => [str_repeat('6', 40)]];
        $this->obj = null;
        self::$st = str_repeat('7', 40);
        self::$sarr = ['k' => str_repeat('8', 40), 'l' => [str_repeat('9', 40)]];
        self::$sobj = null;

        return $result;
    }

    public function two($a, $b): array
    {
        return [$a, $b];
    }

    public function text($a = null): string
    {
        return $this->str;
    }

    public function concat($magic): array
    {
        $r = [];

        $this->fill();
        $r[] = $this->str . $this->change('z');
        $this->fill();
        $r[] = 'x' . $this->str . $this->change('z') . $this->str;
        $this->fill();
        $r[] = $this->prot . $this->priv . $this->change('z');
        $this->fill();
        $r[] = $this->arr['k'] . $this->change('z');
        $this->fill();
        $r[] = self::$st . $this->change('z');
        $this->fill();
        $r[] = $this->str . ($this->num . $this->change('z'));
        $this->fill();
        $r[] = $this->str . ($this->num ? $this->change('z') : 'n');
        $this->fill();
        $r[] = $this->str . $magic['k'];
        $this->fill();
        $r[] = $this->str . $magic->name;
        $this->fill();
        $r[] = $this->str . $magic->{'name'};
        $this->fill();
        $r[] = $this->str . (string) $magic;
        $this->fill();
        $r[] = $this->str . trim($magic);
        $this->fill();
        $r[] = $this->str . count($magic);
        $this->fill();
        $r[] = $this->str . isset($magic['k']);

        return $r;
    }

    public function comparison($magic): array
    {
        $r = [];
        $a = '';

        $a = str_repeat('a', 40);
        $this->fill();
        $r[] = $this->str == $this->change($a);
        $this->fill();
        $r[] = $this->str != $this->change($a);
        $this->fill();
        $r[] = $this->str === $this->change($a);
        $this->fill();
        $r[] = $this->str !== $this->change($a);
        $this->fill();
        $r[] = $this->num < $this->change(5);
        $this->fill();
        $r[] = $this->num <= $this->change(5);
        $this->fill();
        $r[] = $this->num > $this->change(5);
        $this->fill();
        $r[] = $this->num >= $this->change(5);
        $this->fill();
        $r[] = self::$st == $this->change(str_repeat('j', 40));
        $this->fill();
        $r[] = static::$st == $this->change(str_repeat('j', 40));
        $this->fill();
        $r[] = $this->arr['k'] == $this->change(str_repeat('d', 40));
        $this->fill();
        $r[] = $this->str == $this->change('') . $a;
        $this->fill();
        $r[] = $this->str == !$this->change('z');
        $this->fill();
        $r[] = $this->num == count($magic);

        return $r;
    }

    public function arithmetic(): array
    {
        $r = [];

        $this->fill();
        $r[] = $this->num + $this->change(3);
        $this->fill();
        $r[] = $this->num - $this->change(3);
        $this->fill();
        $r[] = $this->num * $this->change(3);
        $this->fill();
        $r[] = $this->num / $this->change(2);
        $this->fill();
        $r[] = $this->num % $this->change(4);
        $this->fill();
        $r[] = $this->num & $this->change(3);
        $this->fill();
        $r[] = $this->num | $this->change(8);
        $this->fill();
        $r[] = $this->num ^ $this->change(3);
        $this->fill();
        $r[] = $this->num << $this->change(3);
        $this->fill();
        $r[] = $this->num >> $this->change(1);
        $this->fill();
        $r[] = $this->num + $this->change(3) * 2 - $this->num;

        return $r;
    }

    /**
     * An operand whose value is a C expression, read only where it is used.
     */
    public function nativeOperands($magic): array
    {
        $r = [];
        $a = '';

        $a = str_repeat('a', 40);
        $this->fill();
        $r[] = ($this->str == $a) == $this->change(true);
        $this->fill();
        $r[] = count($this->arr) == $this->change(3);
        $this->fill();
        $r[] = strlen($this->str . 'x') + $this->change(3);
        $this->fill();
        $r[] = count($magic) == $this->num;
        $this->fill();
        $r[] = $this->two(count($this->arr), $this->change('z'));
        $this->fill();
        $r[] = $this->two(count($magic), $this->str);
        $this->fill();
        $r[] = $this->two($this->str == $a, $this->change('z'));

        return $r;
    }

    public function conditions(): array
    {
        $r = [];
        $a = '';

        $a = str_repeat('a', 40);
        $this->fill();
        if ($this->str == $this->change($a)) {
            $r[] = 'if';
        }
        $this->fill();
        while ($this->str == $this->change($a)) {
            $r[] = 'while';
        }
        $this->fill();
        $r[] = $this->str == $this->change($a) ? 'yes' : 'no';
        $this->fill();
        $r[] = $this->str == $this->change($a) && $this->num == $this->change(2);

        return $r;
    }

    public function switches(): array
    {
        $r = [];

        $this->fill();
        switch ($this->str) {
            case $this->change('z'):
                $r[] = 'first';
                break;
            case str_repeat('a', 40):
                $r[] = 'second';
                break;
            default:
                $r[] = 'none';
        }

        $this->fill();
        switch (self::$st) {
            case $this->change('z'):
                $r[] = 'first';
                break;
            case str_repeat('j', 40):
                $r[] = 'second';
        }

        $this->fill();
        switch ($this->arr['k']) {
            case $this->change('z'):
                $r[] = 'first';
                break;
            case str_repeat('d', 40):
                $r[] = 'second';
        }

        return $r;
    }

    public function output($magic): void
    {
        $this->fill();
        echo $this->str . $this->change('z');
        $this->fill();
        echo $this->str, $this->change('z'), $this->str;
        $this->fill();
        echo $this->arr[$this->change('k')];
        $this->fill();
        echo $this->str . $magic['k'];
    }

    /**
     * The offsets run before the container is fetched.
     */
    public function offsets($magic): array
    {
        $r = [];

        $this->fill();
        $r[] = $this->arr[$this->change('k')];
        $this->fill();
        $x = $this->arr[$this->change('k')];
        $r[] = $x;
        $this->fill();
        $r[] = $this->arr['l'][$this->change(0)];
        $this->fill();
        $r[] = $this->arr[$this->change('l')][$this->change(0)];
        $this->fill();
        $r[] = $this->arr['l'][$this->change('z') == 'z' ? 0 : 1];
        $this->fill();
        $r[] = self::$sarr[$this->change('k')];
        $this->fill();
        $r[] = self::$sarr['l'][$this->change(0)];
        $this->fill();
        $r[] = $this->str[$this->change(0)];
        $this->fill();
        $r[] = $this->two($this->arr[$this->change('k')], $this->arr['l'][$this->change(0)]);
        $this->fill();
        $r[] = [$this->arr[$this->change('k')] => $this->arr['l'][$this->change(0)]];
        $this->fill();
        $r[] = $this->arr[$magic['k']];
        $this->fill();
        $r[] = $this->arr['l'][count($magic)];
        $this->fill();
        $r[] = $this->str . $this->arr[$this->change('k')];

        return $r;
    }

    public function silentOffsets(): array
    {
        $r = [];

        $this->fill();
        $r[] = isset($this->arr[$this->change('m')]);
        $this->fill();
        $r[] = isset($this->arr['l'][$this->change(1)]);
        $this->fill();
        $r[] = isset(self::$sarr['l'][$this->change(0)]);
        $this->fill();
        $r[] = isset($this->str[$this->change(0)]);
        $this->fill();
        $r[] = empty($this->arr[$this->change('m')]);
        $this->fill();
        $r[] = empty($this->arr['l'][$this->change(0)]);
        $this->fill();
        $r[] = $this->arr[$this->change('m')] ?? 'none';
        $this->fill();
        $r[] = $this->arr['l'][$this->change(0)] ?? 'none';
        $this->fill();
        if (null !== $x = $this->arr[$this->change('k')] ?? null) {
            $r[] = $x;
        }
        $this->fill();
        if (null !== $x = $this->arr['l'][$this->change(0)] ?? null) {
            $r[] = $x;
        }

        return $r;
    }

    public function loops(): array
    {
        $r = [];

        $this->fill();
        foreach ($this->arr[$this->change('l')] as $v) {
            $r[] = $v;
        }
        $this->fill();
        foreach (self::$sarr[$this->change('l')] as $v) {
            $r[] = $v;
        }

        return $r;
    }

    public function otherObject($o): array
    {
        $r = [];

        $o->fill();
        $r[] = $o->arr[$o->change('k')];
        $o->fill();
        $r[] = $o->arr['l'][$o->change(0)];
        $o->fill();
        $r[] = $o->str . $o->change('z');
        $o->fill();
        $r[] = isset($o->arr[$o->change('m')]);

        return $r;
    }

    public function localElement(): array
    {
        $r = [];

        $a = ['l' => [str_repeat('l', 40)]];
        $r[] = $a['l'][settype($a['l'], 'int') ? 0 : 1];
        $a = ['l' => str_repeat('l', 40)];
        $r[] = $a['l'] . settype($a['l'], 'int');
        $r[] = $a;

        return $r;
    }

    /**
     * An element of `p` may be a reference the caller holds as well, and
     * `callback` writes through it.
     */
    public function referenceInConcat(array $p, $callback): string
    {
        return $p['k'] . $callback();
    }

    public function referenceInComparison(array $p, $callback): bool
    {
        return $p['k'] == $callback();
    }

    public function referenceInSwitch(array $p, $callback): int
    {
        switch ($p['k']) {
            case $callback():
                return 1;
            case str_repeat('v', 40):
                return 2;
        }

        return 3;
    }

    public function referenceInLocal(array $p, $callback): array
    {
        $v = $p['k'];
        $callback();

        return [$v, $p];
    }

    public function referenceInCast($p, $callback): string
    {
        $a = (array) $p;

        return $a['k'] . $callback();
    }

    public function referenceInOffset(array $p, $callback)
    {
        return $p['k'][$callback() == '' ? 0 : 1];
    }

    public function referenceInLoop(array $p, $callback): array
    {
        $r = [];

        foreach ($p['l'] as $v) {
            $r[] = $v . $callback();
        }

        return $r;
    }

    public function hinted(): array
    {
        $r = [];

        $this->fill();
        $r[] = $this->obj->text($this->change('z'));
        $this->fill();
        $r[] = self::$sobj->text($this->change('z'));
        $this->fill();
        $r[] = $this->obj == $this->change('z');

        return $r;
    }

    public function thrown()
    {
        $this->fill();

        throw new Exception($this->str . $this->change('z'));
    }

    public function returned($magic): string
    {
        $this->fill();

        return $this->str . $magic['k'];
    }

    /**
     * A key whose value is a C expression, read before its value runs.
     */
    public function nativeKeys($magic): array
    {
        $r = [];
        $a = str_repeat('a', 40);
        $this->fill();
        $r[] = [strlen($this->str . 'x') => $this->change('z')];
        $this->fill();
        $r[] = [count($this->arr) => $this->change('z'), 'l' => $this->str];
        $this->fill();
        $r[] = [count($this->arr['l']) => $this->change('z')];
        $this->fill();
        $r[] = [($this->str == $a) => $this->change('z')];
        $this->fill();
        $r[] = [(int) $this->num => $this->change('z')];
        $this->fill();
        $r[] = [count($this->arr) => $this->arr[$this->change('k')]];
        $this->fill();
        $r[] = ['a' => 1, count($magic) => count($this->arr), count($this->arr) => $magic['k']];

        return $r;
    }

    public function odd(int $i): int
    {
        if ($i % 2) {
            throw new Exception('odd');
        }

        return 0;
    }

    public function value()
    {
        return $this->arr['l'];
    }

    /**
     * An offset that throws where the loop reuses what the read before it
     * filled, which something else still holds.
     */
    public function thrownOffsets(): array
    {
        $r = [];

        $this->fill();
        $a = [str_repeat('n', 40)];
        foreach ([0, 1, 2, 3, 4] as $i) {
            try {
                $r[] = $this->value()[$this->odd($i)];
            } catch (Exception $e) {
                $r[] = $e->getMessage();
            }
            try {
                $r[] = $this->arr['l'][$this->odd($i)];
            } catch (Exception $e) {
                $r[] = $e->getMessage();
            }
            try {
                $r[] = $a[$this->odd($i)];
            } catch (Exception $e) {
                $r[] = $e->getMessage();
            }
        }
        $r[] = [str_repeat('y', 40), $this->arr, $a];

        return $r;
    }

    private function thrownRead(): array
    {
        $r = [];

        foreach ([0, 1] as $i) {
            $r[] = $this->value()[$this->odd($i)];
        }

        return $r;
    }

    public function thrownOut(): array
    {
        $r = [];

        $this->fill();
        try {
            $r = $this->thrownRead();
        } catch (Exception $e) {
            $r[] = $e->getMessage();
        }
        $r[] = [str_repeat('y', 40), $this->arr];

        return $r;
    }

    /**
     * A local read into itself, with and without another holder of its value.
     */
    public function readsOfItself(): array
    {
        $r    = [];
        $held = [];

        foreach (range(0, 2) as $i) {
            $x = ['k' => ['k' => str_repeat('k', 40), 'i' => 'k'], 'i' => 'k', 'o' => new ArrayObject(['k' => str_repeat('o', 40)])];
            $held[] = $x;
            $x = $x['k'];
            $x = $x['k'];
            $r[] = $x;

            $x = ['k' => ['k' => str_repeat('m', 40), 'i' => 'k'], 'i' => 'k'];
            $x = $x['k'];
            $x = $x[$x['i']];
            $r[] = $x;

            $x = ['k' => [$i, str_repeat('p', 40)], 'i' => 'k'];
            $y = $x;
            $x = $x[$x['i']];
            $x = $x[1];
            $r[] = [$x, $y];

            $x = $this->pass(['k' => str_repeat('q', 40)])['k'];
            $x = $this->pass([$x => $x])[$x];
            $r[] = $x;

            $o = new stdClass();
            $o->p = new stdClass();
            $o->p->p = str_repeat('r', 40);
            $x = $o;
            $x = $x->p;
            $x = $x->p;
            $r[] = $x;
            $x = $o;
            $o = null;
            $x = $x->p;
            $x = $x->{'p'};
            $r[] = $x;

            $x = $held[$i]['o'];
            $x = $x['k'];
            $r[] = $x;
        }

        return [$r, $held[2]['k']];
    }

    public function pass($a)
    {
        return $a;
    }
}
