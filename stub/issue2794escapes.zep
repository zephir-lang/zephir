namespace Stub;

/**
 * Literal keys and string values spelled with a PHP escape that C does not
 * have, or reads otherwise: an unknown escape keeps its backslash, `\e` is
 * ESC, `\x` takes at most two hex digits and `\u{...}` is UTF-8. Each must
 * hold the string PHP makes, as a key and as a value.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
class Issue2794Escapes
{
    public items = [];

    public text = "";

    public static sitems = [];

    public static stext = "";

    public function escapedKeys() -> array
    {
        return ["\z": 1, "\e": 2, "x\x41BC": 3, "\u{41}": 4, "q\"q": 5, "t\tn\n": 6];
    }

    public function escapedUpdate() -> array
    {
        var a = [];

        let a["\z"] = 1;
        let a["\e"] = 2;
        let a["x\x41BC"] = 3;
        let a["\u{41}"] = 4;
        let a["q\"q"] = 5;
        let a["t\tn\n"] = 6;

        return a;
    }

    public function escapedReads(var a) -> array
    {
        return [a["\z"], isset a["\e"], array_key_exists("x\x41BC", a), a["\u{41}"], a["q\"q"], empty a["t\tn\n"]];
    }

    public function escapedValues() -> array
    {
        var a = [], b = [], o;

        let a["k"] = "\z|\e|x\x41BC|\u{41}|q\"q";
        let a[] = "\z|\e|x\x41BC|\u{41}|q\"q";
        let a["x"]["y"] = "\z|\e|x\x41BC|\u{41}|q\"q";

        let o = new \stdClass();
        let o->p = "\z|\e|x\x41BC|\u{41}|q\"q";
        let o->{"q"} = "\z|\e|x\x41BC|\u{41}|q\"q";

        let this->text = "\z|\e|x\x41BC|\u{41}|q\"q";
        let this->text .= "\z|\e";
        let this->items = [];
        let this->items["k"] = "\z|\e|x\x41BC|\u{41}|q\"q";
        let this->items[] = "\z|\e|x\x41BC|\u{41}|q\"q";

        let self::stext = "\z|\e|x\x41BC|\u{41}|q\"q";
        let self::sitems = [];
        let self::sitems["k"] = "\z|\e|x\x41BC|\u{41}|q\"q";

        let b[] = ["\z|\e|x\x41BC|\u{41}|q\"q"];
        let b[] = ["k": "\z|\e|x\x41BC|\u{41}|q\"q"];

        return [a, o->p, o->q, this->text, this->items, self::stext, self::sitems, b];
    }

    public function escapedConcat(var haystack) -> array
    {
        string s = "a";
        var v = "b";

        let s .= "\z|\e";
        let v .= "\z|\e";

        return [s, v, starts_with(haystack, "\z"), ends_with(haystack, "\x41BC")];
    }
}
