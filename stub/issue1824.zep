
namespace Stub;

/**
 * The null coalescing operator `??`. Every method has a twin in
 * Issue1824Mirror, the same code in plain PHP.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
class Issue1824
{
    const ARR = ["a": 1, "n": null, "d": ["e": 2]];
    const NOTHING = null;
    const FOLDED = null ?? "folded";
    const FOLDED_ARRAY = self::NOTHING ?? self::ARR;
    const FOLDED_OFFSET = self::ARR["d"]["e"];
    const FOLDED_MISSING_OFFSET = self::ARR["none"]["e"] ?? "missing";
    const FOLDED_FALSY = 0 ?? 1;

    public a = null;

    protected dflt = self::ARR["n"] ?? 5;

    public static arr = ["k": ["j": 7]];

    protected static s = null;

    public static function offset(var a, var b)
    {
        return a["x"] ?? b;
    }

    public static function offsetVariable(var a, var k, var b)
    {
        return a[k] ?? b;
    }

    public static function nestedOffset(var a, var b)
    {
        return a["x"]["y"] ?? b;
    }

    public static function deepOffset(var a, var b)
    {
        return a[0][1][2] ?? b;
    }

    public static function parenthesized(var a, var b)
    {
        return ((a["x"])["y"]) ?? b;
    }

    public static function property(var o, var b)
    {
        return o->p ?? b;
    }

    public static function propertyChain(var o, var b)
    {
        return o->p["k"]->q ?? b;
    }

    public static function dynamicProperty(var o, var n, var b)
    {
        return o->{n} ?? b;
    }

    public static function staticProperty(var b)
    {
        return self::s ?? b;
    }

    public static function staticPropertyOffset(var k, var b)
    {
        return self::arr["k"][k] ?? b;
    }

    public static function undefinedStaticProperty(var b)
    {
        return self::nope ?? b;
    }

    public static function undefinedStaticPropertyOffset(var b)
    {
        return self::nope["x"] ?? b;
    }

    public static function constantOffset(var k, var b)
    {
        return self::ARR[k] ?? b;
    }

    public static function nestedConstantOffset(var k, var b)
    {
        return self::ARR["d"][k] ?? b;
    }

    public static function literalOffset(var k, var b)
    {
        return [1, 2, 3][k] ?? b;
    }

    public static function stringLiteralOffset(var k, var b)
    {
        return "abc"[k] ?? b;
    }

    public static function callResult(var f, var b)
    {
        return {f}() ?? b;
    }

    public static function callResultOffset(var f, var b)
    {
        return ({f}())["x"] ?? b;
    }

    public static function chain(var a, var b, var c)
    {
        return a["x"] ?? b["x"] ?? c["x"] ?? "end";
    }

    public static function lazy(var a, var o)
    {
        return a["x"] ?? o->hit("lazy");
    }

    public static function callInIndex(var a, var o, var b)
    {
        return a[o->hit("x")] ?? b;
    }

    public static function undefinedIndex(var a, var k, var b)
    {
        return a[k["none"]] ?? b;
    }

    public static function twoArguments(var a, var b)
    {
        return max(a ?? 1, b ?? 2);
    }

    public static function operands(var a, var b)
    {
        return (a ?? 1) + (b ?? 2);
    }

    public static function concatOnBothSides(var a, var b)
    {
        return a . "x" ?? b . "y";
    }

    public static function concatOnTheRight(var a, var b)
    {
        return a ?? b . "y";
    }

    public static function beforeTernary(var a, var b, var c)
    {
        return a ?? b ? "t" : c;
    }

    public static function rightOfOr(var a, var b, var c)
    {
        return a || b ?? c;
    }

    public static function leftOfOr(var a, var b, var c)
    {
        return a ?? b || c;
    }

    public static function negated(var a, var b)
    {
        return !a ?? b;
    }

    public static function beforeShortTernary(var a, var b)
    {
        return a ?? b ?: "z";
    }

    public static function loopSource(var a)
    {
        var x, n = 0;

        for x in a["l"] ?? [1, 2] {
            let n += x;
        }

        return n;
    }

    public static function loopSourceWithKeys(var a)
    {
        var k, x;
        array n = [];

        for k, x in a["l"] ?? ["q": 2] {
            let n[] = k . x;
        }

        return n;
    }

    public static function condition(var a)
    {
        if a["x"] ?? false {
            return 1;
        }

        return 2;
    }

    public static function conditionWithAnd(var a, var o)
    {
        if a && (a["x"] ?? o->hit(true)) {
            return 1;
        }

        return 2;
    }

    public static function elseIfCondition(var a)
    {
        if a === 5 {
            return 5;
        } elseif a["x"] ?? false {
            return 1;
        }

        return 2;
    }

    public static function whileCondition(var a)
    {
        int i = 0;

        while a[i] ?? false {
            let i++;
        }

        return i;
    }

    public static function likelyCondition(var a)
    {
        if likely a["x"] ?? false {
            return 1;
        }

        return 2;
    }

    public static function switchSubject(var a)
    {
        switch a["x"] ?? "d" {
            case "d":
                return "default";
            case 1:
                return "one";
            default:
                return "other";
            }
    }

    public static function ownOffset(var a)
    {
        let a = a["x"] ?? a;

        return a;
    }

    public static function ownDefault(var a, var b)
    {
        let a = b ?? a;

        return a;
    }

    public static function keptWhenTheRightThrows(var o)
    {
        var a = "old";

        try {
            let a = o->none ?? o->boom();
        } catch \Exception {
        }

        return a;
    }

    public static function arrayLiteral(var a, var b)
    {
        return [a ?? 1, "k": b["x"] ?? 2, "c": a . "w"];
    }

    public static function assignedToInt(var a) -> int
    {
        int i;

        let i = a["x"] ?? 5;

        return i;
    }

    public static function castToString(var a) -> string
    {
        string s;

        let s = (string) (a["x"] ?? "five");

        return s;
    }

    public static function assignedToArray(var a) -> array
    {
        array r;

        let r = a["x"] ?? [];
        let r[] = 1;

        return r;
    }

    public static function assignedToBool(var a) -> bool
    {
        bool r;

        let r = a["x"] ?? true;

        return r;
    }

    public static function assignedToDouble(var a) -> double
    {
        double r;

        let r = a["x"] ?? 1.5;

        return r;
    }

    public static function stringOffset(string s, int i, var b)
    {
        return s[i] ?? b;
    }

    public static function nativeTypes(int i, bool f, double d, string s)
    {
        return [i ?? 9, f ?? 9, d ?? 9, s ?? 9];
    }

    public static function unassignedVariable()
    {
        var a;

        return a ?? "un";
    }

    public static function unassignedVariableOffset()
    {
        var a;

        return a["x"]["y"] ?? "un";
    }

    public static function nullableString(string s = null)
    {
        return s ?? "nul";
    }

    public static function inClosure(var a)
    {
        return function(b) use (a) {
            return a["x"] ?? b;
        }

        ;
    }

    public static function callOnResult(var a)
    {
        return (a ?? new \ArrayObject([1, 2]))->count();
    }

    public static function thrown(var a)
    {
        throw a ?? new \LogicException("dflt");
    }

    public function ownProperty(var b)
    {
        return this->a ?? b;
    }

    public function undefinedOwnProperty(var b)
    {
        return this->zzz ?? b;
    }

    public function propertyDefault()
    {
        return this->dflt;
    }

    public static function superglobalOffset(var b)
    {
        return _SERVER["NOPE_X"] ?? b;
    }

    public static function nestedSuperglobalOffset(var b)
    {
        return _GET["a"]["b"] ?? b;
    }

    public static function yielded(var a)
    {
        yield a["x"] ?? 1;

        yield a["y"] ?? 2;
    }

    public static function echoed(var a)
    {
        echo a["x"] ?? "e", a["y"] ?? "f";
    }

    public static function writtenToOffsets(var a)
    {
        array r = [];

        let r[] = a["x"] ?? 1;
        let r["k"] = a["y"] ?? 2;
        let r[a["z"] ?? "zz"] = 3;

        return r;
    }

    public static function resultIsACopy(var a)
    {
        var r;

        let r = a["l"] ?? [];
        let r[] = 99;

        return [r, a];
    }

    public static function repeated(var a, int n)
    {
        int i = 0;
        var r = null;

        while i < n {
            let r = a["x"] ?? ["a", i];
            let r = a["l"] ?? 1;
            let i++;
        }

        return r;
    }

    public static function maybeAnInt(bool c)
    {
        var x;

        if c {
            let x = 1;
        }

        return x ?? 2;
    }

    public static function maybeADouble(bool c)
    {
        var x;

        if c {
            let x = 1.5;
        }

        return x ?? 2;
    }

    public static function maybeABool(bool c)
    {
        var x;

        if c {
            let x = true;
        }

        return x ?? 2;
    }

    public static function maybeAssignedInALoop(bool c)
    {
        var x, i;

        for i in [1, 2] {
            if c {
                let x = 5;
            }
        }

        return x ?? "none";
    }
}
