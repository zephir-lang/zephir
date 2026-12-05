namespace Stub;

/**
 * Literal array keys and names, made once for the process. Each method is
 * compared with the same PHP code: a numeric literal key is an integer key,
 * an ArrayAccess object gets the string, and every container keeps PHP's
 * diagnostics. A key or name has to outlive the request that made it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
class Issue2794
{
    public items = [];

    public text = "";

    public static sitems = [];

    public static stext = "";

    public function literalKeys(var v) -> array
    {
        return ["3": v, "-5": v, "03": v, "-0": v, " 3": v, "9223372036854775808": v, "": v, "k": v];
    }

    public function literalScalars() -> array
    {
        return ["3": 1, "-5": 2.5, "03": "s", "k": 4, "": 5];
    }

    public function updateKeys(var a, var v)
    {
        let a["3"] = v;
        let a["03"] = v;
        let a["k"] = v;
        let a[""] = v;

        return a;
    }

    public function readThree(var a)
    {
        return a["3"];
    }

    public function readKey(var a)
    {
        return a["k"];
    }

    public function issetKeys(var a) -> array
    {
        return [isset a["3"], isset a["03"], isset a["k"], isset a["missing"]];
    }

    public function fetchKeys(var a) -> array
    {
        var three = null, key = null, missing = null;
        bool f1, f2, f3;

        let f1 = fetch three, a["3"];
        let f2 = fetch key, a["k"];
        let f3 = fetch missing, a["missing"];

        return [f1, f2, f3, three, key, missing];
    }

    public function emptyKeys(var a) -> array
    {
        return [empty a["3"], empty a["k"], empty a["missing"]];
    }

    public function unsetKeys(var a)
    {
        unset a["3"];
        unset a["k"];

        return a;
    }

    public function unsetPath(var a)
    {
        unset a["x"]["k"];
        unset a["x"]["3"];

        return a;
    }

    public function multiKeys(var a, var v)
    {
        let a["x"]["3"] = v;
        let a["k"][] = v;
        let a["3"]["k"] = v;

        return a;
    }

    public function copyThenWrite(var a)
    {
        var b, c;

        let b = a;
        let b["k"] = "v";
        let c = b;
        let c["x"]["3"] = "w";

        return [a, b, c];
    }

    public function assignOpKeys(var a)
    {
        let a["3"] += 1;
        let a["k"] .= "z";

        return a;
    }

    public function byRefCreate(var a)
    {
        parse_str("x=1", a["m"]);
        parse_str("y=2", a["3"]);

        return a;
    }

    public function keyExists(var a) -> array
    {
        return [array_key_exists("3", a), array_key_exists("k", a), array_key_exists("missing", a)];
    }

    public function propertyKeys(var v) -> array
    {
        let this->items = [];
        let this->items["k"] = v;
        let this->items["3"] = v;
        let this->items[] = v;
        let this->items["x"]["y"] = v;
        let this->items["x"]["3"] = v;
        let this->items["k"] .= "z";
        unset this->items["3"];

        return this->items;
    }

    public static function staticPropertyKeys(var v) -> array
    {
        let self::sitems = [];
        let self::sitems["k"] = v;
        let self::sitems["3"] = v;
        let self::sitems["x"]["3"] = v;
        let self::sitems["x"][] = v;

        return self::sitems;
    }

    public function superglobals(var v) -> array
    {
        let _GET["issue2794"] = v;

        return [_GET["issue2794"], isset _GET["issue2794"], _SERVER["REQUEST_METHOD"]];
    }

    public function namedArguments() -> array
    {
        var matches = null;

        preg_match(pattern: "/b(c)/", subject: "abcd", matches: matches);

        return [str_pad(string: "a", length: 3, pad_string: "-"), matches, call_user_func("str_pad", "b", length: 3, pad_type: STR_PAD_LEFT)];
    }

    public function buildLiteral(long i) -> array
    {
        return ["alpha": i, "beta": i, "gamma": i];
    }

    public function buildUpdate(long i) -> array
    {
        var r = [];

        let r["alpha"] = i;
        let r["beta"] = i;
        let r["gamma"] = i;

        return r;
    }
}
