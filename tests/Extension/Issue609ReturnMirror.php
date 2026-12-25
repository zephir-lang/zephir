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

function &issue609_counter()
{
    static $counter = 0;

    return $counter;
}

/**
 * stub/issue609return.zep in plain PHP. Not `strict_types`, as Zephir code
 * never is.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
class Issue609ReturnMirror implements ArrayAccess
{
    public $number = 1;

    public $value = 1;

    public $list = null;

    public static $shared = 1;

    private $hidden = ['k' => 1];

    public $kept = 1;

    public function &nothing()
    {
    }

    public function &returnsNothing()
    {
        return;
    }

    public function &literal()
    {
        return 5;
    }

    public function &itself()
    {
        return $this;
    }

    public function &created()
    {
        return new \stdClass();
    }

    public function &property()
    {
        return $this->number;
    }

    public function &undefined()
    {
        return $x;
    }

    public function &local()
    {
        $a = 'abc';

        return $a;
    }

    public function &nativeLocal()
    {
        $a = 5;

        return $a;
    }

    public function &plainResult()
    {
        return $this->plain();
    }

    public function &returnedReference()
    {
        return $this->property();
    }

    public function plain()
    {
        return 'abc';
    }

    public function &element($a)
    {
        return $this->list[$a];
    }

    public function &overloaded()
    {
        $o = new \ArrayObject(['k' => 1]);

        return $o['k'];
    }

    public function &ternary()
    {
        return true ? $this->number : 1;
    }

    public function &parentheses()
    {
        return ($this->value);
    }

    public static function &staticProperty()
    {
        return self::$shared;
    }

    public function &parameter(&$x)
    {
        return $x;
    }

    public function &typedReturn(): int
    {
        return $this->value;
    }

    public function &throws()
    {
        throw new \Exception('x');
    }

    public function &inBranch($b)
    {
        if ($b) {
            return $this->value;
        }
    }

    public function &closure()
    {
        return function &() {
            return $this->value;
        };
    }

    public function byValue()
    {
        $a = $this->property();
        $a = 99;

        return [$a, $this->number];
    }

    public function takes()
    {
        $a = &$this->property();
        $a = 42;

        return $this->number;
    }

    public function takePlain()
    {
        $b = 1;
        $a = &$b;
        $a = &$this->plain();

        return [$a, $b];
    }

    public function takeForElements()
    {
        $x = [1];
        $x[0] = &$this->plain();
        $x['n'] = &$this->property();
        $x['n'] = 43;

        return [$x, $this->number];
    }

    public function takeForProperty()
    {
        $q = &$this->value;
        $this->value = &$this->plain();

        return [$q, $this->value];
    }

    public function takeStatic()
    {
        $a = &self::staticProperty();
        $a = 50;

        return self::$shared;
    }

    public function takeForStaticProperty()
    {
        self::$shared = &$this->property();
        $this->number = 51;

        return self::$shared;
    }

    public function takeDynamic(string $n)
    {
        $a = &$this->{$n}();
        $a = 52;

        return [$this->number, $this->value, self::$shared];
    }

    public function takeCallable($f)
    {
        $a = &$f();
        $a = 53;

        return $a;
    }

    public function takeInvoke($f)
    {
        $a = &$f->__invoke();
        $a = 53;

        return $a;
    }

    public function loops($f)
    {
        foreach ($f() as &$v) {
            $v = $v * 2;
        }
    }

    public function loopsOwn()
    {
        $this->list = [1, 2];
        foreach ($this->items() as &$v) {
            $v = $v * 2;
        }

        return $this->list;
    }

    public function &items()
    {
        return $this->list;
    }

    public function takeNested()
    {
        $a = &$this->setsAndReturns($this->property());
        $a = 60;

        return $this->value;
    }

    public function &setsAndReturns($x)
    {
        $t = &$this->property();
        $t = $x;

        return $this->value;
    }

    public function &fromFunction($value)
    {
        $counter = &issue609_counter();
        $counter = $value;

        return issue609_counter();
    }

    public function &__get(string $name)
    {
        return $this->hidden[$name];
    }

    public function &offsetGet($offset): mixed
    {
        return $this->hidden[$offset];
    }

    public function offsetSet($offset, $value): void
    {
        $this->hidden[$offset] = $value;
    }

    public function offsetExists($offset): bool
    {
        return isset($this->hidden[$offset]);
    }

    public function offsetUnset($offset): void
    {
        unset($this->hidden[$offset]);
    }

    public function &typedProperty($o)
    {
        return $o->integer;
    }

    public function writesTypedProperty($o, $value)
    {
        $a = &$this->typedProperty($o);
        $a = $value;

        return $a;
    }

    public function assignsTypedProperty($o, $f)
    {
        $o->integer = &$f();

        return $o;
    }

    public function survivesNesting($f)
    {
        $a = &$this->passes($f());
        $a = 'outer';

        return [$a, $this->value, $f()];
    }

    public function &passes($x)
    {
        $a = &$this->property();
        $a = $x;

        return $this->value;
    }

    public function passesReference()
    {
        return [$this->writes($this->property()), $this->number];
    }

    public function passesPlain()
    {
        return [$this->writes($this->plain()), $this->number];
    }

    public function passesNested()
    {
        return [$this->writes($this->writes($this->property())), $this->number];
    }

    public function passesToStatic()
    {
        return [self::writesStatic($this->property()), $this->number];
    }

    public function passesCallable($f)
    {
        return $this->writes($f());
    }

    public function passesToFunctions($value)
    {
        $this->list = $value;

        return [sort($this->items()), $this->list, array_pop($this->items()), $this->list];
    }

    public function passesPlainToFunction()
    {
        return end(explode(',', 'a,b'));
    }

    public function passesWhereAValueIsTaken($value)
    {
        return array_multisort(array_values($value), $value);
    }

    public function &fromTrait()
    {
        return $this->kept;
    }

    public function writesTraitValue(&$x)
    {
        $a = &$this->fromTrait();
        $a = $x;
        $x = 'written';

        return $this->kept;
    }

    public function passesToTrait($x)
    {
        return [$this->writesTraitValue($x), $x, $this->kept];
    }

    public function writes(&$x)
    {
        $x = 'written';

        return $x;
    }

    public static function writesStatic(&$x)
    {
        $x = 'written';

        return $x;
    }
}
