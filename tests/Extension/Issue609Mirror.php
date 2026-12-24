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
use Exception;
use Generator;
use IteratorAggregate;
use ReturnTypeWillChange;

/**
 * stub/issue609.zep in plain PHP. Not `strict_types`, as Zephir code never is.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
class Issue609Mirror
{
    public $items = [1];

    public $count = 1;

    public static $shared = [1];

    public function assign(&$x, $value)
    {
        $x = $value;
    }

    public function append(array &$x, $value)
    {
        $x[] = $value;
    }

    public function path(&$x, $value)
    {
        $x['a']['b'] = $value;
        $x['a']['list'][] = $value;
        unset($x['gone']);
    }

    public function increment(int &$x, int $by = 1): int
    {
        $x += $by;
        $x++;

        return $x;
    }

    public function addOne(&$x)
    {
        $x++;
    }

    public function decrement(&$x)
    {
        $x--;
    }

    public function concat(string &$x, $value)
    {
        $x .= $value;
        $x .= $x;
    }

    public function arithmetic(&$x)
    {
        $x *= 6;
        $x -= 2;
        $x /= 2;
        $x %= 7;
    }

    public function bits(&$x)
    {
        $x |= 6;
        $x &= 13;
        $x ^= 1;
        $x <<= 2;
        $x >>= 1;
    }

    public function read(&$x)
    {
        return $x;
    }

    public function isEmpty(&$x): bool
    {
        return empty($x);
    }

    public function withDefault(&$x = null, array &$rest = [])
    {
        if ($x === null) {
            $x = 'default';
        }
        $rest[] = $x;

        return [$x, $rest];
    }

    public function typed(float &$x, bool &$y, ?ArrayObject &$z = null)
    {
        return [$x, $y, $z];
    }

    public function union(int | string &$x)
    {
        $x = $x . '!';
    }

    public function nullable(?ArrayObject &$z = null)
    {
        $z = new ArrayObject([1]);
    }

    public function callableParameter(callable &$x)
    {
        $x = $x('0', 1, 2);
    }

    public function callableOptional(?callable &$x = null): bool
    {
        return $x === null;
    }

    public function objectParameter(object &$x)
    {
        $x = get_class($x);
    }

    public function objectOptional(?object &$x = null)
    {
        $x = $x === null ? new ArrayObject([1]) : null;
    }

    public function mixedParameter(mixed &$x = 5)
    {
        $x = [$x];

        return $x;
    }

    public function callsWithCallable(): array
    {
        $a = 'str_repeat';
        $b = [$this, 'hidden'];
        $this->callableParameter($a);
        $this->callableParameter($b);

        return [$a, $b];
    }

    private function hidden($a): string
    {
        return 'hidden ' . $a;
    }

    public function variadic($first, &...$rest)
    {
        $rest[0] = $first;
        $rest['new'] = 1;

        return count($rest);
    }

    public function swap(&$a, &$b)
    {
        $kept = $a;
        $a = $b;
        $b = $kept;
    }

    public function same(&$a, &$b)
    {
        $a = [$b, 1];
        $b[] = 2;
    }

    public function unsetParameter(&$x)
    {
        unset($x);
        $x = 'own';

        return $x;
    }

    public function loops(&$k, &$v, array $source)
    {
        foreach ($source as $k => $v) {
        }
    }

    public function range(&$v)
    {
        $sum = 0;

        foreach (range(1, 3) as $v) {
            $sum += (int) $v;
        }

        return $sum;
    }

    public function caught(&$e, $message)
    {
        try {
            throw new Exception($message);
        } catch (Exception $e) {
            return $e->getMessage();
        }
    }

    public function fetched(&$x, $source, $key): bool
    {
        $found = isset($source[$key]);
        $x = $source[$key] ?? null;

        return $found;
    }

    public function destructured(&$a, &$b, array $source)
    {
        [$a, $b] = $source;
    }

    public function matched(&$matches, string $subject)
    {
        return preg_match('/(\d+)/', $subject, $matches);
    }

    public function sorted(&$x)
    {
        sort($x);
        array_push($x, count($x));
    }

    public function captured(&$x)
    {
        return function () use (&$x) {
            $x = $x + 1;

            return $x;
        };
    }

    public static function assignStatic(&$x, $value)
    {
        $x = $value;
    }

    protected function assignProtected(&$x, $value)
    {
        $x = $value;
    }

    private function assignPrivate(&$x, $value)
    {
        $x = $value;
    }

    private function assignInternal(&$x, $value)
    {
        $x = $value;
    }

    private function sortInternal(array $x)
    {
        sort($x);

        return $x;
    }

    private function sortPrivate(array $x)
    {
        sort($x);

        return $x;
    }

    public function callsMethods()
    {
        $a = 1;
        $b = 1;
        $c = 1;
        $d = 1;
        $e = 1;
        $i = 1;
        $s = 's';

        $this->assign($a, 2);
        $this->assignProtected($b, 3);
        $this->assignPrivate($c, 4);
        $this->assignInternal($d, 5);
        self::assignStatic($e, 6);
        $this->increment($i, 2);
        $this->concat($s, 't');

        return [$a, $b, $c, $d, $e, $i, $s];
    }

    public function callsWithWrittenOperator()
    {
        $a = 1;
        $b = 1;

        $this->assign($a, 2);
        self::assignStatic($b, 3);

        return [$a, $b];
    }

    public function callsFunction()
    {
        $a = 1;

        issue609_php_assign($a, 2);

        return $a;
    }

    public function callsConstructor()
    {
        $a = [];

        $holder = new Issue609HolderMirror($a);
        $holder->add(1);
        $a[] = 2;
        $holder->add(3);

        return $a;
    }

    public function callsWithUndeclaredType(int $n, array $list)
    {
        $a = [3, 1, 2];

        $this->increment($n);
        $this->append($list, 1);
        sort($a);

        return [$n, $list, $a];
    }

    public function passesProperties()
    {
        $this->append($this->items, 2);
        $this->append(self::$shared, 2);
        $this->increment($this->count);

        return [$this->items, self::$shared, $this->count];
    }

    public function passesElements()
    {
        $a = ['k' => 1, 'n' => ['d' => [1]]];

        $this->assign($a['k'], 2);
        $this->append($a['n']['d'], 2);
        $this->assign($a['new'], 3);

        return $a;
    }

    public function passesNamed()
    {
        $a = 1;

        $this->assign(value: 2, x: $a);

        return $a;
    }

    public function passesOn(&$x)
    {
        $this->assign($x, 7);
    }

    public function passesToValueParameter(&$x)
    {
        return [$this->sortInternal($x), $this->sortPrivate($x), $x];
    }

    public function inLoop(array $list)
    {
        $total = 0;
        $out = [];

        foreach ($list as $v) {
            $this->increment($total, $v);
            $out[] = $total;
        }

        return $out;
    }

    public function blockLocal($flag)
    {
        if ($flag) {
            $inner = 1;
            $this->assign($inner, 2);

            return $inner;
        }

        return null;
    }

    public function callsCallable($callback)
    {
        $a = 1;

        $callback($a);

        return $a;
    }

    public function callsCallableWithElement($callback)
    {
        $a = ['k' => 1];

        $callback($a['k']);
        $callback($this->count);

        return [$a, $this->count];
    }

    public function callsObject($target, $method)
    {
        $a = 1;
        $b = 1;

        $target->run($a);
        $target->{$method}($b);

        return [$a, $b];
    }

    public function callsOwnMethodByName(array $data)
    {
        if (method_exists($this, 'beforeValidation')) {
            $this->{'beforeValidation'}($data, null);
        }

        return $data;
    }

    public function callsStaticByName(string $name)
    {
        $a = 1;

        $name::run($a);

        return $a;
    }

    public function callsMagic($target)
    {
        $a = 1;

        $target->anything($a);
        $a = 2;

        return $target->received;
    }

    public function callsReturningReference($target)
    {
        $a = $target->items();
        $a[] = 2;

        return [$a, $target->items()];
    }

    public function bindsParameter($statement)
    {
        $a = 1;

        $statement->bind($a);
        $a = 2;

        return $statement->bound();
    }

    public function closureParameter()
    {
        return function (&$x, $value) {
            $x = $value;
        };
    }

    public function optimizers()
    {
        $n = 0;
        $m = 5;
        $a = [2, 1];
        $matches = null;

        preg_replace('/a/', 'b', 'aaa', -1, $n);
        settype($m, 'string');
        $last = end($a);
        preg_match('/b/', 'abc', $matches);

        return [$n, $m, $last, $matches, array_pop($a), $a];
    }

    public function parentheses()
    {
        $n = 5;
        $a = [2, 1];
        $b = 1;

        sort($a);
        settype($n, 'string');
        $this->assign($b, 3);

        return [$n, $a, $b];
    }

    public function scans(string $text)
    {
        $a = null;
        $b = null;

        $count = sscanf($text, '%d %d', $a, $b);

        return [$count, $a, $b];
    }
}

class Issue609HolderMirror
{
    private $closure;

    public function __construct(&$target)
    {
        $this->closure = function ($value) use (&$target) {
            $target[] = $value;
        };
    }

    public function add($value)
    {
        ($this->closure)($value);
    }
}

/**
 * The PHP code the Zephir class calls.
 */
class Issue609Target
{
    public $received = [];

    private $items = [1];

    private $bound;

    public static function run(&$x)
    {
        $x = 5;
    }

    public function other(&$x)
    {
        $x = 6;
    }

    public function &items()
    {
        return $this->items;
    }

    public function bind(&$x)
    {
        $this->bound = &$x;
    }

    public function bound()
    {
        return $this->bound;
    }

    public function __call($name, $arguments)
    {
        $this->received = $arguments;
    }
}

/**
 * Typed properties, which no write through a reference may break.
 */
class Issue609Typed
{
    public int $integer = 1;

    public ?int $nullable = null;

    public array $list = [1];

    public string $text = 's';

    public ?ArrayObject $child = null;

    public int | float $number = PHP_INT_MAX;
}

class Issue609Uninitialized
{
    public int $integer;

    public ?int $nullable;
}

class Issue609Hidden
{
    public $visible = 1;

    protected $guarded = 2;

    private $hidden = 3;
}

class Issue609Aggregate implements IteratorAggregate
{
    public $items = ['a' => 1, 'b' => 2];

    public function &getIterator(): Generator
    {
        foreach ($this->items as $key => &$item) {
            yield $key => $item;
        }
    }
}

class Issue609Magic
{
    public function __get($name)
    {
        return 1;
    }
}

class Issue609Offsets implements ArrayAccess
{
    public $items = ['k' => 1];

    public function offsetExists($offset): bool
    {
        return isset($this->items[$offset]);
    }

    #[ReturnTypeWillChange]
    public function &offsetGet($offset)
    {
        return $this->items[$offset];
    }

    public function offsetSet($offset, $value): void
    {
        $this->items[$offset] = $value;
    }

    public function offsetUnset($offset): void
    {
        unset($this->items[$offset]);
    }
}

class Issue609MagicReference
{
    public $values = ['value' => 1];

    public function &__get($name)
    {
        return $this->values[$name];
    }
}

function issue609_php_assign(&$x, $value)
{
    $x = $value;
}

/**
 * Calls with coercive typing, which a `strict_types` test cannot make.
 */
function issue609_weak(object $object, string $method, &$x, ...$arguments)
{
    return $object->$method($x, ...$arguments);
}

/**
 * The same with an array of arguments, which are written in it.
 */
function issue609_spread(object $object, string $method, array &$arguments)
{
    return $object->$method(...$arguments);
}
