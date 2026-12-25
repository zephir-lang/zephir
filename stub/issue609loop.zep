
namespace Stub;

/**
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
class Issue609Loop
{
    public items = [1, 2, 3];
    public a = 1;
    protected b = "x";
    public static list = [1, 2];

    public function values(var a)
    {
        var v;

        for &v in a {
            let v = v * 2;
        }
        let v = "last";

        return a;
    }

    public function keys(var a)
    {
        var k, v;

        for k, &v in a {
            let v = k . "=" . v;
        }

        return [a, k, v];
    }

    public function noKey(var a)
    {
        var v;

        for _, &v in a {
            let v = 0;
        }

        return a;
    }

    public function boundKey(var a)
    {
        var bound, k, v;
        let bound = &k;

        for k, &v in a {
            let v = bound;
        }

        return [a, bound];
    }

    public function parameter(var a, var v)
    {
        for &v in a {
            let v++;
        }

        return [a, v];
    }

    public function byReference(var a, var &v)
    {
        for &v in a {
            let v++;
        }

        return a;
    }

    public function captured(var a)
    {
        var v, read;
        let read = function () use (&v) { return v; };

        for &v in a {
            let v = read->__invoke() * 2;
        }

        return a;
    }

    public function property()
    {
        var v;

        for &v in this->items {
            let v++;
        }
        for &v in self::list {
            let v = v * 5;
        }

        return [this->items, self::list];
    }

    public function propertyOf(var o, string name)
    {
        var v;

        for &v in o->{name} {
            let v++;
        }

        return o;
    }

    public function element(var a, var k)
    {
        var v;

        for &v in a[k] {
            let v = v . "!";
        }

        return a;
    }

    public function own()
    {
        var v;

        for &v in this {
            let v = "own";
        }

        return this;
    }

    public function literal()
    {
        var v;
        array seen = [];

        for &v in [1, 2] {
            let v = v * 3;
            let seen[] = v;
        }

        return seen;
    }

    public function result(var a)
    {
        var v;
        array seen = [];

        for &v in array_reverse(a) {
            let v = v * 3;
            let seen[] = v;
        }

        return [a, seen];
    }

    public function parentheses(var a)
    {
        var v;

        for &v in (a) {
            let v = 1;
        }

        return a;
    }

    public function jumps(var a)
    {
        var v;

        for &v in a {
            if v == 1 {
                let v = 10;
                continue;
            }
            if v == 3 {
                break;
            }
            let v = 5;
        }
        let v = "after";

        return a;
    }

    public function leaves(var a)
    {
        var v;

        for &v in a {
            let v = 9;

            return a;
        }

        return null;
    }

    public function caught(var a)
    {
        var v;

        try {
            for &v in a {
                let v = "caught";
                throw new \Exception("stop");
            }
        } catch \Exception {
            return a;
        }

        return null;
    }

    public function grows(var a)
    {
        var v;
        int n = 0;

        for &v in a {
            let n++;
            if n < 12 {
                let a[] = v;
            }
            let v = n;
        }

        return a;
    }

    public function shrinks(var a, var k)
    {
        var v;
        array seen = [];

        for &v in a {
            let seen[] = v;
            unset a[k];
        }

        return [a, seen];
    }

    public function replaces(var a, var other)
    {
        var v;
        array seen = [];

        for &v in a {
            if count(seen) == 0 {
                let a = other;
            }
            let seen[] = v;
        }

        return [a, seen];
    }

    public function addsProperty(var o)
    {
        var k, v;

        for k, &v in o {
            if k == "a" {
                let o->late = 5;
            }
            let v = k;
        }

        return o;
    }

    public function nested(var a)
    {
        var row, v;

        for &row in a {
            for &v in row {
                let v = v * 2;
            }
        }

        return a;
    }

    public function twice(var a)
    {
        var v;

        for &v in a {
        }
        for v in a {
        }

        return a;
    }

    public function keepsCopy(var a)
    {
        var copy, v;
        let copy = a;

        for &v in a {
            let v = 0;
        }

        return [a, copy];
    }

    public function generate(var a)
    {
        var copy, v;
        let copy = a;

        for &v in copy {
            let v = v * 2;
            yield v;
        }

        yield copy;
    }
}
