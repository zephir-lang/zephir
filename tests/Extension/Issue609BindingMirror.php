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
 * stub/issue609binding.zep in plain PHP. Not `strict_types`, as Zephir code
 * never is.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
class Issue609BindingMirror
{
    public $items = [1];

    public $value = 1;

    public int $total = 1;

    public static $shared = [1];

    public static ?int $count = 1;

    private $log = [];

    public function locals()
    {
        $b = 1;

        $a = &$b;
        $a = 5;
        $c = &$a;
        $c .= 'x';

        return [$a, $b, $c];
    }

    public function rebinds()
    {
        $b = 1;
        $c = 2;

        $a = &$b;
        $a = &$c;
        $a = 9;

        return [$a, $b, $c];
    }

    public function toItself()
    {
        $a = [1];

        $a = &$a;
        $a[] = 2;

        return $a;
    }

    public function undefined()
    {
        $a = &$b;
        $first = $b;
        $a['k'] = 1;

        return [$first, $b];
    }

    public function operators()
    {
        $b = 1;
        $seen = [];

        $a = &$b;
        $a += 2;
        $seen[] = $b;
        $a++;
        $seen[] = $b;
        $a .= 'x';
        $seen[] = $b;
        $a = [$b];
        $seen[] = $b;
        $a[] = 'last';

        return [$seen, $a, $b];
    }

    public function typedLocals()
    {
        $i = 1;
        $s = 's';

        $a = &$i;
        $b = &$s;
        $a = 5;
        $b .= 'x';

        return [$i + 1, $s . 'y'];
    }

    public function parameters(array $list, string $text, $value)
    {
        $a = &$list;
        $b = &$text;
        $c = &$value;
        $a[] = 2;
        $b .= 'x';
        $c = 3;

        return [$list, $text, $value];
    }

    public function inBranch(bool $flag)
    {
        $a = 0;
        $b = 1;

        if ($flag) {
            $a = &$b;
        }
        $a = 3;

        return [$a, $b];
    }

    public function unsets()
    {
        $b = 1;

        $a = &$b;
        unset($a);
        $a = 2;

        return [$a, $b];
    }

    public function elements(array $list)
    {
        $a = &$list[0];
        $a = 5;
        $copy = $list;
        $copy[0] = 6;
        $copy[1] = 7;

        return [$a, $list, $copy];
    }

    public function createsElements()
    {
        $b = [];

        $a = &$b['x']['y'];
        $a[] = 1;

        return $b;
    }

    public function path(array $keys, $value)
    {
        $root = [];

        $node = &$root;
        foreach ($keys as $key) {
            $node = &$node[$key];
        }
        $node = $value;
        unset($node);

        return $root;
    }

    public function tree(array $rows)
    {
        $nodes = [];
        $roots = [];

        foreach ($rows as $row) {
            $id = $row['id'];
            $nodes[$id]['name'] = $row['name'];
            if ($row['parent']) {
                $nodes[$row['parent']]['children'][] = &$nodes[$id];
            } else {
                $roots[] = &$nodes[$id];
            }
        }

        return $roots;
    }

    public function inLoop(array $list)
    {
        foreach (range(0, 2) as $i) {
            $a = &$list[$i];
            $a = $a * 2;
        }
        unset($a);

        return $list;
    }

    public function toElements()
    {
        $a = 1;
        $b = [];
        $k = 'k';

        $b[$k] = &$a;
        $b['n']['m'] = &$a;
        $b[] = &$a;
        $b['n'][] = &$a;
        $b[7] = &$a;
        $a = 5;

        return $b;
    }

    public function replacesElement(array $list)
    {
        $a = 1;

        $old = &$list['k'];
        $list['k'] = &$a;
        $a = 5;

        return [$old, $list];
    }

    public function literal()
    {
        $a = 1;
        $b = 2;
        $k = 'k';
        $c = [3];

        $list = [&$a, 'b' => &$b, $k => &$c[0], 7 => &$this->value, 'in' => [&$a], 'new' => &$c['new']];
        $a = 'a';
        $b = 'b';
        $c[0] = 'c';
        $this->value = 'v';
        $list['new'] = 'n';

        return [$list, $c];
    }

    public function callsWithLiteral($f)
    {
        $a = 1;
        $b = [2];

        call_user_func_array($f, [&$a, &$b[0]]);

        return [$a, $b];
    }

    public function property()
    {
        $a = &$this->items;
        $a[] = 2;
        $copy = $this->items;
        $a = 3;

        return [$copy, $this->items];
    }

    public function toProperties(&$x)
    {
        $this->value = &$x;
        $this->items['k'] = &$x;
        $this->items['n']['m'] = &$x;
        $this->items[] = &$x;
        $this->items['n'][] = &$x;
        $x = 5;

        return [$this->value, $this->items];
    }

    public function propertyByName(string $name, $value)
    {
        $a = &$this->{$name};
        $a = $value;
        $b = [$this->{$name}];
        $this->{$name} = &$b;
        $b[] = 1;

        return [$a, $b, $this->{$name}];
    }

    public function propertyByLiteralName()
    {
        $a = 2;

        $this->{'value'} = &$a;
        $a = 3;

        return $this->value;
    }

    public function staticProperty()
    {
        $b = 2;

        $a = &self::$shared;
        $a[] = 2;
        $seen = self::$shared;
        self::$shared['k'] = &$b;
        self::$shared[] = &$b;
        self::$shared['n']['m'] = &$b;
        $b = 3;
        $seen = [$seen, self::$shared];
        self::$shared = &$b;
        $b = 4;

        return [$seen, $a, self::$shared];
    }

    public function objectProperty($o, $value)
    {
        $a = &$o->child->value;
        $a = $value;

        return $o;
    }

    public function toObjectProperty($o)
    {
        $a = 1;

        $o->child->value = &$a;
        $a = 2;

        return $o;
    }

    public function betweenProperties()
    {
        $this->value = &$this->items;
        $this->value[] = 2;

        return $this->items;
    }

    public function typedProperty($value)
    {
        $a = &$this->total;
        $a = $value;

        return $this->total;
    }

    public function toTypedProperty($value, $next)
    {
        $a = $value;
        $this->total = &$a;
        $a = $next;

        return [$a, $this->total];
    }

    public function typedStaticProperty($value)
    {
        $a = &self::$count;
        $a = $value;

        return self::$count;
    }

    public function toTypedStaticProperty($value, $next)
    {
        $a = $value;
        self::$count = &$a;
        $a = $next;

        return [$a, self::$count];
    }

    public function take($o, string $name, $value)
    {
        $a = &$o->{$name};
        $a = $value;

        return $a;
    }

    public function takeInt($o, $value)
    {
        $a = &$o->integer;
        $a = $value;

        return $a;
    }

    public function takesOffsetOfProperty($o)
    {
        $a = &$o->nullable['k'];
        $a = 1;

        return $o;
    }

    public function bind($o, string $name, $value, $next)
    {
        $a = $value;
        $o->{$name} = &$a;
        $a = $next;

        return $a;
    }

    public function bindsToBoth($o, $value)
    {
        $a = $value;
        $o->integer = &$a;
        $o->text = &$a;

        return $a;
    }

    public function bindsOffsetOfProperty($o)
    {
        $a = 1;

        $o->nullable['k'] = &$a;

        return $o;
    }

    public function survivesTheObject($o)
    {
        $a = &$o->integer;
        $o = null;
        $a = 'abc';

        return $a;
    }

    public function takeElement($container, $key, $value)
    {
        $a = &$container[$key];
        $a = $value;

        return [$a, $container];
    }

    public function bindElement($container, $key)
    {
        $a = 1;

        $container[$key] = &$a;
        $a = 2;

        return $container;
    }

    public function appendElement($container)
    {
        $a = 1;

        $container[] = &$a;
        $a = 2;

        return $container;
    }

    public function order()
    {
        $a = ['x' => 1];
        $b = [];

        $b[$this->logged('target')] = &$a[$this->logged('source')];
        $this->items[$this->logged('property')] = &$b[$this->logged('element')];

        return $this->log;
    }

    private function logged(string $what)
    {
        $this->log[] = $what;

        return $what;
    }

    public function destroysOldValue(object $old, $f)
    {
        $b = 1;

        $a = $old;
        $old = null;
        $a = &$b;
        $f('bound');
        $a = 2;

        return $b;
    }

    public function captured()
    {
        $b = 1;

        $a = &$b;
        $f = function () use (&$a) {
            $a++;
        };
        $f();

        return [$a, $b];
    }

    public function staticVariable()
    {
        static $calls = 0;

        $a = &$calls;
        $a++;

        return $calls;
    }

    public function caught($o)
    {
        $message = null;

        try {
            $a = &$o->integer;
            $a = 'abc';
        } catch (\TypeError $e) {
            $message = $e->getMessage();
        }
        $a = 7;

        return [$message, $o];
    }

    public function borrowedRead(array $list)
    {
        $a = &$list['k'];
        $b = $list['k'];
        $c = &$this->items;
        $a = 'new ' . $a;
        $c = $b;

        return [$a, $b, $this->items];
    }

    public function superglobals($other)
    {
        $bound = 1;
        $copy = $_GET;

        $_GET['bound'] = &$bound;
        $_GET['deep']['bound'] = &$bound;
        $taken = &$_GET['taken'];
        $_POST['taken'] = &$taken;
        $bound = 2;
        $taken = 3;
        $this->give($_GET['given'], $other);
        settype($_GET['int'], 'string');
        foreach ($_GET['list'] as &$v) {
            $v = $v * 2;
        }

        return [$copy, $_GET, $_POST];
    }

    private function give(&$x, $value)
    {
        $x = $value;
    }
}
