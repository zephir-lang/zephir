namespace Stub;

/**
 * `!` and every conversion to bool follow PHP's truthiness for each Zephir
 * type: a string is false when it is "" or "0", an array when it is empty,
 * a double when it is 0.0, and a NAN double warns in PHP 8.5 and later.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1634
 */
class Issue1634
{
    public function notString(string s) -> bool
    {
        return !s;
    }

    public function notNotString(string s) -> bool
    {
        boolean b = !!s;

        return b;
    }

    public function notOptionalString(string s = null) -> bool
    {
        return !s;
    }

    public function notStringLocal(var v) -> bool
    {
        string s;

        let s = (string) v;

        return !s;
    }

    public function notStringOrNull(string s) -> bool
    {
        return !s || s === null;
    }

    public function notStringAnd(string s, var v) -> bool
    {
        return !s && v;
    }

    public function notArray(array a) -> bool
    {
        return !a;
    }

    public function notNotArray(array a) -> bool
    {
        return !!a;
    }

    public function ifArray(array a) -> bool
    {
        if a {
            return true;
        }

        return false;
    }

    public function ifNotArray(array a) -> bool
    {
        if !a {
            return true;
        }

        return false;
    }

    public function notDouble(double d) -> bool
    {
        return !d;
    }

    public function notUlong(ulong u) -> bool
    {
        return !u;
    }

    public function notChar(int i) -> bool
    {
        char c;

        let c = (char) i;

        return !c;
    }

    public function notUchar(int i) -> bool
    {
        uchar c;

        let c = (uchar) i;

        return !c;
    }

    public function notLiterals() -> array
    {
        return [
            "empty":       !"",
            "zero":        !"0",
            "abc":         !"abc",
            "escapedZero": !"\x30",
            "zeroDouble":  !0.0,
            "double":      !1.5,
            "char":        !'a',
            "null":        !null,
            "emptyArray":  ![],
            "array":       ![1]
        ];
    }

    public function boolFromStringLiterals() -> array
    {
        boolean isEmpty, zero, abc, escapedZero;

        let isEmpty = "",
            zero = "0",
            abc = "abc",
            escapedZero = "\x30";

        return [isEmpty, zero, abc, escapedZero];
    }

    public function boolFromEmptyArray() -> bool
    {
        boolean b = [];

        return b;
    }

    public function boolFromArray() -> bool
    {
        boolean b = [1];

        return b;
    }

    public function ifDouble(double d) -> bool
    {
        if d {
            return true;
        }

        return false;
    }

    public function boolFromDouble(double d) -> bool
    {
        boolean b;

        let b = d;

        return b;
    }

    public function castDouble(double d) -> bool
    {
        return (boolean) d;
    }

    public function ternaryDouble(double d) -> bool
    {
        return d ? true : false;
    }
}
