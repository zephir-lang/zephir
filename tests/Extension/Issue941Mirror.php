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
use SplStack;
use stdClass;

/**
 * stub/issue941.zep in plain PHP. The initial values only PHP 8.3 and later
 * accept are in Issue941RunTimeMirror.
 *
 * @see https://github.com/zephir-lang/zephir/issues/941
 */
class Issue941Mirror
{
    public const LIMIT = 40;

    public $name = 'obj';

    public function issue()
    {
        static $somevar;

        $somevar = 'static var';

        return $somevar;
    }

    public function counter()
    {
        static $n = 0;

        $n++;

        return $n;
    }

    public static function staticCounter()
    {
        static $n = 0;

        $n++;

        return $n;
    }

    public function sameNameElsewhere()
    {
        static $n = 50;

        $n--;

        return $n;
    }

    public function withoutValue($value)
    {
        static $last;

        $before = $last;
        $last   = $value;

        return $before;
    }

    public function several()
    {
        static $a = 1, $b = 'x', $c;

        $a += 1;
        $b .= 'y';
        $c[] = $a;

        return [$a, $b, $c];
    }

    public function literals()
    {
        static $i = 3, $d = 1.5, $t = true, $s = 's', $nothing = null, $list = [1, 'k' => 'v'], $limit = self::LIMIT;

        $before  = [$i, $d, $t, $s, $nothing, $list, $limit];
        $i       = 'changed';
        $d       = null;
        $t       = [];
        $s       = 4.5;
        $nothing = 1;
        $list    = 'list';
        $limit   = false;

        return $before;
    }

    public function arithmetic()
    {
        static $x = 10;

        $x -= 3;
        $x *= 2;
        $x /= 4;
        $x = $x + 1;

        return $x;
    }

    public function concat(string $part)
    {
        static $text = '';

        $text .= $part;
        $text = $text . '|';

        return $text;
    }

    public function appendTo($key, $value)
    {
        static $items = [];

        $items[$key] = $value;
        $items[]     = $value;

        return $items;
    }

    public function nested(string $key)
    {
        static $items = ['a' => ['b' => 1]];

        $items['a']['b'] += 1;
        $items['a'][$key] = $key;

        return $items;
    }

    public function unsetOffset()
    {
        static $items = ['a' => 1, 'b' => ['c' => 2, 'd' => 3]];

        $before = $items;
        unset($items['a']);
        unset($items['b']['c']);

        return $before;
    }

    public function shareThenWrite()
    {
        static $items = [];

        $items[] = count($items);
        $copy    = $items;
        $copy[]  = 'copy';

        return [$items, $copy];
    }

    public function sameObject()
    {
        static $o = null;

        if ($o === null) {
            $o       = new stdClass();
            $o->hits = 0;
        }

        $o->hits = $o->hits + 1;

        return $o;
    }

    public function objectOfAnotherClass($next)
    {
        static $o = null;
        $result = null;

        if ($o === null) {
            $o = new SplStack();
        } else {
            $result = $o->getArrayCopy();
        }

        $o = $next;

        return $result;
    }

    public function neverUsed()
    {
        static $unused, $alsoUnused = 1;

        return 'ok';
    }

    public function fetchInto(array $source)
    {
        static $found = 'none';

        $before = $found;
        $found  = $source['key'] ?? null;

        return [$before, isset($source['key'])];
    }

    public function loopVariable(array $source)
    {
        static $last = 'none';

        $before = $last;

        foreach ($source as $last) {
        }

        return $before;
    }

    public function destructure(array $pair)
    {
        static $x = 0, $y = 0;

        $before = [$x, $y];
        [$x, $y] = $pair;

        return $before;
    }

    public function referenceArgument(string $subject)
    {
        static $matches = [];

        $before = $matches;
        preg_match('/[a-z]+/', $subject, $matches);

        return $before;
    }

    public function sorted($value)
    {
        static $list = [];

        $list[] = $value;
        sort($list);

        return $list;
    }

    public function checks()
    {
        static $items = [], $n;

        $result = [
            isset($items['k']),
            empty($items),
            gettype($n),
            $n === null,
            is_array($items),
        ];
        $items['k'] = 1;
        $n          = new self();

        return $result;
    }

    public function recursive(int $depth)
    {
        static $n = 0;

        $n++;

        if ($depth > 0) {
            $this->recursive($depth - 1);
        }

        return $n;
    }

    public function inLoop()
    {
        $seen = [];

        foreach (range(1, 3) as $i) {
            static $n = 10;

            $n += $i;
            $seen[] = $n;
        }

        return $seen;
    }

    public function inIf(bool $flag)
    {
        if ($flag) {
            static $n = 1;

            $n++;

            return $n;
        }

        return 'plain';
    }

    public function inSwitch(int $which)
    {
        switch ($which) {
            case 1:
                static $a = 'a';
                $a .= '1';
                return $a;
            case 2:
                static $b = 'b';
                $b .= '2';
                return $b;
        }

        return 'none';
    }

    public function inTry(bool $fail)
    {
        try {
            static $n = 0;

            $n++;

            if ($fail) {
                throw new Exception('failed at ' . $n);
            }

            return $n;
        } catch (Exception $e) {
            return $e->getMessage();
        }
    }

    public function captureValue()
    {
        static $n = 1;

        $n++;

        return function () use ($n) {
            $n = $n * 10;

            return $n;
        };
    }

    public function captureReference()
    {
        static $n = 0;

        return function () use (&$n) {
            $n++;

            return $n;
        };
    }

    public function closure()
    {
        return function () {
            static $n = 0;

            $n++;

            return $n;
        };
    }

    public function closureWithCapture($step)
    {
        return function () use ($step) {
            static $n = 0, $seen = [];

            $n += $step;
            $seen[] = $n;

            return $seen;
        };
    }

    public function closureWithThis()
    {
        return function (string $part) {
            static $text = '';

            $text .= $part;

            return $this->name . $text;
        };
    }

    public function closureWithoutValue()
    {
        return function ($value) {
            static $last;

            $before = $last;
            $last   = $value;

            return $before;
        };
    }

    public static function closureInStatic()
    {
        return function () {
            static $n = 5;

            $n++;

            return $n;
        };
    }

    public function nestedClosures()
    {
        return function () {
            static $outer = 0;

            $outer++;

            return [$outer, function () {
                static $inner = 100;

                $inner++;

                return $inner;
            }];
        };
    }

    public function callback(array $items)
    {
        return array_map(function ($x) {
            static $sum = 0;

            $sum += $x;

            return $sum;
        }, $items);
    }

    public function ownReference()
    {
        $items = [];

        return function ($value) use (&$items) {
            $items[] = $value;

            return count($items);
        };
    }

    public function generator()
    {
        static $n = 0;

        $n++;
        yield $n;

        $n++;
        yield $n;
    }

    public function generatorDeclaresLate()
    {
        yield 'first';

        static $n = 0;

        $n += 10;
        yield $n;
    }

    public function generatorReference()
    {
        $x = 0;

        $bump = function () use (&$x) {
            $x++;
        };

        yield $x;

        call_user_func($bump);
        yield $x;

        $x = 10;
        call_user_func($bump);
        yield $x;
    }

    public function throughInternal()
    {
        return $this->hidden();
    }

    private function hidden()
    {
        static $n = 0;

        $n++;

        return $n;
    }

    public function __toString(): string
    {
        static $n = 0;

        $n++;

        return 'string ' . $n;
    }
}
