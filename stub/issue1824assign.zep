namespace Stub;

/**
 * The null coalescing assignment operator `??=`. Every method has a twin in
 * Issue1824AssignMirror, the same code in plain PHP.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
class Issue1824Assign
{
    public p = null;

    protected cache = [];

    protected static s = null;

    protected static sarr = [];

    public static function variable(var a, var b)
    {
        let a ??= b;

        return a;
    }

    public static function lazy(var a, var o)
    {
        let a ??= o->hit(7);

        return a;
    }

    public static function unassignedVariable(var b)
    {
        var x;

        let x ??= b;

        return x;
    }

    public static function assignedFromAnOffset(array a)
    {
        var x;

        let x ??= a["k"];

        return x;
    }

    public static function offset(var a, var k, var b)
    {
        let a[k] ??= b;

        return a;
    }

    public static function nestedOffset(var a, var b)
    {
        let a["x"]["y"] ??= b;

        return a;
    }

    public static function callInIndex(var a, var o, var b)
    {
        let a[o->hit("k")] ??= b;

        return a;
    }

    public static function expressionInIndex(var a, int i, var b)
    {
        let a[i + 1] ??= b;

        return a;
    }

    public static function callsInIndexes(var a, var o)
    {
        let a[o->hit("k")][o->hit("j")] ??= o->hit("v");

        return a;
    }

    public static function property(var o, var b)
    {
        let o->p ??= b;

        return o->p;
    }

    public static function dynamicProperty(var o, var n, var b)
    {
        let o->{n} ??= b;

        return o->{n};
    }

    public static function quotedProperty(var o, var b)
    {
        let o->{"p"} ??= b;

        return o->p;
    }

    public static function propertyOffset(var o, var k, var b)
    {
        let o->p[k] ??= b;

        return o->p;
    }

    public static function propertyOfAProperty(var o, var b)
    {
        let o->p->q ??= b;

        return o->p->q;
    }

    public static function staticProperty(var b)
    {
        let self::s = null;
        let self::s ??= b;
        let self::s ??= 99;

        return self::s;
    }

    public static function staticPropertyOffset(var k, var b)
    {
        let self::sarr = [];
        let self::sarr[k]["z"] ??= b;
        let self::sarr[k]["z"] ??= 99;

        return self::sarr;
    }

    public static function nativeTypes(int i, bool f, double d, string s)
    {
        let i ??= 9, f ??= true, d ??= 9.5, s ??= "z";

        return [i, f, d, s];
    }

    public static function nullableString(string s = null)
    {
        let s ??= "nul";

        return s;
    }

    public static function nullableArray(array a = null)
    {
        let a ??= [1];

        return a;
    }

    public static function arrayOffset(array a, var b)
    {
        let a["n"] ??= b;
        let a["n"] ??= 5;

        return a;
    }

    public static function itself(var a)
    {
        let a ??= a;

        return a;
    }

    public static function keptWhenTheRightThrows(var o)
    {
        var a = null;

        try {
            let a ??= o->boom();
        } catch \Exception {
            return "caught";
        }

        return a;
    }

    public static function grouped(array l)
    {
        var r = [], x;

        for x in l {
            let r[x[0]] ??= [];
            let r[x[0]][] = x[1];
        }

        return r;
    }

    public static function groupedByHand(array l)
    {
        var r = [], x;

        for x in l {
            let r[x[0]] = r[x[0]] ?? [];
            let r[x[0]][] = x[1];
        }

        return r;
    }

    public static function inBranches(var c, var x)
    {
        if c {
            let x ??= 1;
        } else {
            let x ??= 2;
        }

        return x;
    }

    public static function dynamicVariable(var n, var b)
    {
        let {n} ??= b;
    }

    public static function quotedVariable(var b)
    {
        let {"sym"} ??= b;
    }

    public static function several(var a, var b)
    {
        let a ??= b, b ??= a;

        return [a, b];
    }

    public static function chain(var a, var b)
    {
        let a ??= b ?? "end";

        return a;
    }

    public static function inClosure(var a)
    {
        var f;

        let f = function() use (&a) {
            let a ??= 5;
        };

        {f}();

        return a;
    }

    public static function staticVariable()
    {
        static n = null;

        let n ??= 0;
        let n++;

        return n;
    }

    public static function superglobalOffset(var b)
    {
        let _GET["zz"] ??= b;
        let _GET["zz"] ??= 5;

        return _GET["zz"];
    }

    public static function betweenYields(var a)
    {
        let a ??= 3;

        yield a;
        let a["x"] ??= 1;

        yield a;
    }

    public function ownProperties(var b)
    {
        let this->p ??= b;
        let this->cache["a"]["b"] ??= b;
        let this->cache["a"]["b"] ??= 99;

        return [this->p, this->cache];
    }

    public static function deepPropertyOffset(var o, var b)
    {
        let o->p["a"]["b"] ??= b;

        return o->p;
    }

    public static function repeated(var a, int n)
    {
        int i = 0;
        var r = null;

        while i < n {
            let r = null;
            let r ??= [a, i];
            let r["l"] ??= [i, a];
            let a["zz"] ??= [i];
            let i++;
        }

        return r;
    }

    public static function cost(int n)
    {
        var r = [], i;

        for i in range(0, n) {
            let r["k"] ??= [];
            let r["k"][] = i;
        }

        return count(r["k"]);
    }

    public static function maybeAnInt(bool c)
    {
        var x;

        if c {
            let x = 1;
        }

        let x ??= 2;

        return x;
    }
}
