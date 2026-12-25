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
use LogicException;
use RuntimeException;
use Stub\Issue2924;

/**
 * stub/issue2924.zep in plain PHP. Without `strict_types`, which Zephir
 * code never has.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2924
 */
class Issue2924Mirror
{
    public $str = null;

    public function fail($fails)
    {
        if ($fails) {
            throw new RuntimeException(str_repeat('m', 40));
        }

        return str_repeat('v', 40);
    }

    public function nothing($fails): array
    {
        $r = [];

        try {
            $r[] = $this->fail($fails);
        } catch (Exception $e) {
            $r[] = $e->getMessage();
        }
        $e = null;

        return [$r, $e];
    }

    public function values($fails): array
    {
        $r = [];

        $this->str = str_repeat('p', 40);
        try {
            $this->fail($fails);
        } catch (Exception $a) {
            $r[] = $a->getMessage();
        }
        $a = [str_repeat('a', 40)];
        try {
            $this->fail($fails);
        } catch (Exception $b) {
            $r[] = $b->getMessage();
        }
        $b = $this->str . 'b';
        try {
            $this->fail($fails);
        } catch (Exception $c) {
            $r[] = $c->getMessage();
        }
        $c = $a[0];
        try {
            $this->fail($fails);
        } catch (Exception $d) {
            $r[] = $d->getMessage();
        }
        $d = $this->str;
        try {
            $this->fail($fails);
        } catch (Exception $f) {
            $r[] = $f->getMessage();
        }
        $f = new ArrayObject([str_repeat('f', 40)]);
        try {
            $this->fail($fails);
        } catch (Exception $g) {
            $r[] = $g->getMessage();
        }
        $g = $this->fail(false);
        try {
            $this->fail($fails);
        } catch (Exception $h) {
            $r[] = $h->getMessage();
        }
        $h = 'literal';

        return [$r, $a, $b, $c, $d, $f->count(), $g, $h];
    }

    public function fetched($fails): array
    {
        $r = [];

        $a = ['k' => str_repeat('k', 40)];
        try {
            $this->fail($fails);
        } catch (Exception $e) {
            $r[] = $e->getMessage();
        }
        if (null !== ($e = $a['k'] ?? null)) {
            $r[] = $e;
        }
        try {
            $this->fail($fails);
        } catch (Exception $i) {
            $r[] = $i->getMessage();
        }
        foreach ($a as $i) {
            $r[] = $i;
        }

        return [$r, $e];
    }

    public function insideCatch($fails): array
    {
        $r = [];

        try {
            $this->fail($fails);
        } catch (Exception $e) {
            $e = [$e->getMessage()];
            $r[] = $e;
        }
        try {
            $this->fail($fails);
        } catch (Exception $f) {
            $f = $f->getMessage();
            $r[] = $f;
        }
        try {
            $this->fail($fails);
        } catch (Exception $g) {
            $g = null;
            $r[] = $g;
        }

        return $r;
    }

    public function twice($fails): array
    {
        $r = [];

        try {
            $this->fail($fails);
        } catch (LogicException $e) {
            $r[] = 'logic';
        } catch (RuntimeException $e) {
            $r[] = $e->getMessage();
        }
        $e = [str_repeat('e', 40)];
        $r[] = $e;
        try {
            $this->fail($fails);
        } catch (LogicException | RuntimeException $e) {
            $r[] = $e->getMessage();
        }
        $e = $this->str;
        $r[] = $e;
        try {
            $this->fail($fails);
        } catch (Exception) {
            $r[] = 'unnamed';
        }

        return [$r, str_repeat('z', 40)];
    }

    public function parameter($fails, $e): array
    {
        $r = [];

        try {
            $this->fail($fails);
        } catch (Exception $e) {
            $r[] = $e->getMessage();
        }
        $r[] = $this->text($e);
        try {
            $this->fail($fails);
        } catch (LogicException | RuntimeException $e) {
            $e = [$e->getMessage()];
        }
        $r[] = $e;
        $e = str_repeat('e', 40);
        $r[] = $e;

        return $r;
    }

    public function byDefault($fails, $e = null, $f = [1, 2]): array
    {
        try {
            $this->fail($fails);
        } catch (Exception $e) {
        }
        try {
            $this->fail($fails);
        } catch (Exception $f) {
        }

        return [$this->text($e), $this->text($f)];
    }

    public function nested($fails, $e): array
    {
        $r = [];

        try {
            try {
                $this->fail($fails);
            } catch (LogicException $e) {
                $r[] = 'logic';
            }
        } catch (Exception $e) {
            $r[] = $e->getMessage();
            try {
                throw new LogicException(str_repeat('i', 40));
            } catch (Exception $e) {
                $r[] = $e->getMessage();
            }
        }
        $r[] = $this->text($e);

        return $r;
    }

    public function looped($fails, $e): array
    {
        $r = [];

        foreach ([false, $fails, false, $fails] as $i) {
            try {
                $this->fail($i);
                $r[] = $this->text($e);
            } catch (Exception $e) {
                $r[] = $e->getMessage();
            }
        }

        return $r;
    }

    public function variadic($fails, ...$e): array
    {
        try {
            $this->fail($fails);
        } catch (Exception $e) {
        }

        return [$this->text($e)];
    }

    public function typed($fails, Issue2924 $e, object $o, mixed $m, ArrayObject $a): array
    {
        $r = [];

        try {
            $this->fail($fails);
        } catch (Exception $e) {
            $r[] = $e->getMessage();
        }
        try {
            $this->fail($fails);
        } catch (Exception $o) {
            $r[] = $o->getMessage();
        }
        try {
            $this->fail($fails);
        } catch (Exception $m) {
            $r[] = $m->getMessage();
        }
        try {
            $this->fail($fails);
        } catch (Exception $a) {
            $r[] = $a->getMessage();
        }
        $r[] = [get_class($e), get_class($o), $this->text($m), get_class($a)];

        return $r;
    }

    public function known($fails): array
    {
        $r = [];

        $a = null;
        try {
            $this->fail($fails);
        } catch (Exception $a) {
        }
        if ($a) {
            $x = $a->getMessage();
            $r[] = $x;
        }
        $b = new Issue2924();
        try {
            $this->fail($fails);
        } catch (Exception $b) {
            $r[] = $b->getMessage();
        }
        $c = [1, 2];
        try {
            $this->fail($fails);
        } catch (Exception $c) {
            $r[] = $c->getMessage();
        }
        $r[] = $this->text($c);

        return $r;
    }

    /**
     * Locals the compiler would keep as C numbers but for what a catch does.
     */
    public function numbers($fails): array
    {
        $a = 1;
        $b = true;
        $c = 1;
        $d = 5;
        $e = false;
        $f = 3;
        try {
            $this->fail($fails);
        } catch (Exception) {
            $a = 2.5;
            $b = 7;
            $c = 'failed';
            $d = null;
        }
        try {
            $this->fail($fails);
        } catch (Exception $e) {
        }
        try {
            $this->fail($fails);
        } catch (Exception $f) {
            $f = $f->getMessage();
        }

        return [$a, $b, $c, $d, $this->text($e), $f];
    }

    public function staticVariable($fails)
    {
        static $last;

        $before = $this->text($last);
        try {
            $this->fail($fails);
        } catch (Exception $last) {
        }

        return $before;
    }

    public function captured($fails): array
    {
        $r = [];

        $e = [str_repeat('e', 40)];
        $v = [str_repeat('v', 40)];
        $f = function ($self, $fails) use (&$e, $v) {
            try {
                $self->fail($fails);
            } catch (Exception $e) {
            }
            try {
                $self->fail($fails);
            } catch (Exception $v) {
            }

            return $self->text($v);
        };
        $r[] = $f($this, $fails);
        $r[] = $this->text($e);
        $r[] = $v;
        $r[] = $f($this, false);

        return $r;
    }

    public function generated($fails, $e)
    {
        yield 1;
        try {
            $this->fail($fails);
        } catch (Exception $e) {
            $e = [$e->getMessage()];
        }
        yield $e;
        yield 2;
        yield $e;
    }

    public function byReference($fails, &$e)
    {
        try {
            $this->fail($fails);
        } catch (Exception $e) {
            return $e->getMessage();
        }

        return 'none';
    }

    public function byReferenceLater($fails, &$e)
    {
        try {
            $this->fail($fails);
        } catch (Exception $e) {
            $e = $e->getMessage();
        }
        $e = [$e, str_repeat('z', 40)];
    }

    public function references($fails): array
    {
        $r = [];

        $a = str_repeat('a', 40);
        $r[] = $this->byReference($fails, $a);
        $r[] = $this->text($a);
        $this->str = str_repeat('p', 40);
        $r[] = $this->byReference($fails, $this->str);
        $r[] = $this->text($this->str);
        $b = str_repeat('b', 40);
        $this->byReferenceLater($fails, $b);
        $r[] = $b;
        $e = str_repeat('e', 40);
        $y = &$e;
        try {
            $this->fail($fails);
        } catch (Exception $e) {
        }
        $r[] = $this->text($y);
        $e = [str_repeat('f', 40)];
        $r[] = $y;

        return $r;
    }

    public function text($e)
    {
        return is_object($e) && $e instanceof Exception ? get_class($e) . ': ' . $e->getMessage() : $e;
    }
}
