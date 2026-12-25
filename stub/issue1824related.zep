namespace Stub;

/**
 * What `??` shares with `isset`, `empty`, `fetch`, `?:` and `? :`. Every
 * method has a twin in Issue1824RelatedMirror, the same code in plain PHP.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
class Issue1824Related
{
    const ARR = ["a": 1, "n": null, "d": ["e": 2]];

    protected value = null;

    protected static arr = ["k": 1];

    public function __construct()
    {
        let this->value = str_repeat("ab", 20);
    }

    public static function issetNested(var a) -> bool
    {
        return isset a["x"]["y"];
    }

    public static function issetParenthesized(var a) -> bool
    {
        return isset (a["x"])["y"];
    }

    public static function issetVariable(var a, var k) -> bool
    {
        return isset a[k];
    }

    public static function emptyNested(var a) -> bool
    {
        return empty a["x"]["y"];
    }

    public static function emptyVariable(var a, var k) -> bool
    {
        return empty a[k];
    }

    public static function fetchNested(var a)
    {
        var value;

        if fetch value, a["x"]["y"] {
            return value;
        }

        return "none";
    }

    public static function issetUndefinedStatic() -> bool
    {
        return isset self::nope["x"];
    }

    public static function issetStatic(var k) -> bool
    {
        return isset self::arr[k];
    }

    public static function issetLateStatic() -> bool
    {
        return isset static::late;
    }

    public static function issetLateStaticOffset(var k) -> bool
    {
        return isset static::late[k];
    }

    public static function emptyLateStatic() -> bool
    {
        return empty static::late;
    }

    public static function constantOffset(var k)
    {
        return self::ARR[k];
    }

    public static function twoShortTernaries(var a, var b)
    {
        return max(a ?: 1, b ?: 2);
    }

    public static function twoTernaries(var a, var b)
    {
        return max(a ? a : 1, b ? b : 2);
    }

    public static function ternariesInAnArray(var a, var b, var c)
    {
        return [b . "z", a ?: 1, c . "w", b ? b : 5, c ?: 6];
    }

    public static function ternariesInACall(var a, var b, var c)
    {
        return sprintf("%s-%s-%s", b . "z", a ?: 1, c . "w");
    }

    public static function ternariesConcatenated(var a, var b, var c)
    {
        return (a . "x") . (b ?: "y") . (c . "z");
    }

    public static function shortTernaryLoop(var a)
    {
        var x, n = 0;

        for x in a ?: [1, 2] {
            let n += x;
        }

        return n;
    }

    public static function ternaryLoop(var a)
    {
        var x, n = 0;

        for x in a ? a : [1, 2] {
            let n += x;
        }

        return n;
    }

    public static function callInATernary(var c, var a, var b)
    {
        return c ? max(a . "x", b . "y") : 1;
    }

    public function drop()
    {
        let this->value = "gone";

        return str_repeat("zz", 20);
    }

    public function keepsValueAcrossTernary(var c)
    {
        var x, y;

        this->issetStatic("k");
        let x = this->value;
        let y = c ? this->drop() : 1;

        return [x, y, this->value];
    }

    public function keepsValueAcrossShortTernary(var c)
    {
        var x, y;

        this->issetStatic("k");
        let x = this->value;
        let y = c ?: this->drop();

        return [x, y, this->value];
    }

    public static function readsItselfInBranches(var c, var x)
    {
        if c {
            let x = x . "a";
        } else {
            let x = x . "b";
        }

        return x;
    }

    public static function arrayOfItselfInBranches(var c, var x)
    {
        if c {
            let x = [x];
        } else {
            let x = [x, 1];
        }

        return x;
    }

    public static function ternaryOfItselfInBranches(var c, var x)
    {
        if c {
            let x = x ?: 1;
        } else {
            let x = x ? x : 2;
        }

        return x;
    }

    public static function coalesceOfItselfInBranches(var c, var x)
    {
        if c {
            let x = x ?? 1;
        } else {
            let x = x ?? 2;
        }

        return x;
    }

    public static function readBeforeItIsAssigned(var c, var x)
    {
        var y;

        if c {
            let y = x;
            let x = 1;
        } else {
            let y = [x];
            let x = 2;
        }

        return [x, y];
    }

    public static function readInACondition(var c, var x)
    {
        var y = null;

        if c {
            let x = 1;
        } elseif x {
            let y = x;
            let x = 2;
        } else {
            let x = 3;
        }

        return [x, y];
    }

    public static function readInACall(var c, var x)
    {
        var y = 0;

        if c {
            let y = strtoupper(x), x = 1;
        } else {
            let x = 3;
        }

        return [x, y];
    }

    public static function assignedBeforeTheBranches(var c)
    {
        var x;

        let x = "local";
        if c {
            let x = x . "a";
        } else {
            let x = x . "b";
        }

        return x;
    }

    public static function nullWhenUnassigned(bool c)
    {
        var x;

        if c {
            let x = 1;
        }

        return x;
    }

    public static function identicalToNullWhenUnassigned(bool c)
    {
        var x;

        if c {
            let x = 1;
        }

        return x === null;
    }

    public static function passedWhenUnassigned(bool c)
    {
        var x;

        if c {
            let x = 1;
        }

        return [x, is_null(x)];
    }
}
