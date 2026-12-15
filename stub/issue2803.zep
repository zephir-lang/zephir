namespace Stub;

/**
 * A `for` loop over a value whose type is only known at run time iterates it
 * like PHP's `foreach`: arrays, `Traversable` objects through their engine
 * iterator, other objects through their visible properties, and a warning for
 * anything else. Each method has a PHP twin in Issue2803Test.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2803
 */
class Issue2803
{
    public function pairs(var source) -> array
    {
        var k, v, out = [];

        for k, v in source {
            let out[] = [k, v];
        }

        return out;
    }

    public function values(var source) -> array
    {
        var v, out = [];

        for v in source {
            let out[] = v;
        }

        return out;
    }

    public function discardKey(var source) -> array
    {
        var v, out = [];

        for _, v in source {
            let out[] = v;
        }

        return out;
    }

    public function keysOnly(var source) -> array
    {
        var k, out = [];

        for k, _ in source {
            let out[] = k;
        }

        return out;
    }

    public function reversed(var source) -> array
    {
        var k, v, out = [];

        for k, v in reverse source {
            let out[] = [k, v];
        }

        return out;
    }

    public function last(var source) -> array
    {
        var k = "before", v = "before";

        for k, v in source {
        }

        return [k, v];
    }

    public function skipAndStop(var source, var skip, var stop) -> array
    {
        var v, out = [];

        for v in source {
            if v === skip {
                continue;
            }
            if v === stop {
                break;
            }
            let out[] = v;
        }

        return out;
    }

    public function nested(var outer) -> array
    {
        var k, inner, v, out = [];

        for k, inner in outer {
            for v in inner {
                let out[] = [k, v];
            }
        }

        return out;
    }

    public function caught(var source) -> string
    {
        var v, e;
        string out = "";

        try {
            for v in source {
                let out .= v;
            }
        } catch \Exception, e {
            return out . "|caught:" . e->getMessage();
        }

        return out . "|done";
    }

    public function returnsFirst(var source)
    {
        var v;

        for v in source {
            return v;
        }

        return null;
    }

    public function renameDuring(var source) -> array
    {
        var k, v, out = [];

        for k, v in source {
            if k === "a" {
                let source->c = 3;
                unset(source->b);
            }
            let out[] = k;
        }

        return out;
    }

    public function countLoops(var source, int times) -> int
    {
        var v;
        int i, n = 0;

        for i in range(1, times) {
            for v in source {
                let n++;
            }
        }

        return n;
    }

    public function viaIterator(var source) -> array
    {
        var k, v, out = [];

        for k, v in iterator(source) {
            let out[] = [k, v];
        }

        return out;
    }

    public function viaIteratorCaught(var source) -> string
    {
        var v, e;
        string out = "";

        try {
            for v in iterator(source) {
                let out .= v;
            }
        } catch \Exception, e {
            return out . "|caught:" . e->getMessage();
        }

        return out . "|done";
    }

    public function generated(var source)
    {
        var k, v;

        for k, v in source {
            yield k, v;
        }
    }
}
