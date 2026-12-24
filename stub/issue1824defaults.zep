namespace Stub;

function issue1824_defaults(int p = 1 + 2, var q = PHP_VERSION_ID, string n = "in " . __FUNCTION__, var z = 9)
{
    return [p, q, n, z];
}

/**
 * Constant expressions as the default of a parameter. Every method has a twin
 * in Issue1824DefaultsMirror, the same code in plain PHP.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
class Issue1824Defaults extends Issue1824Base implements Issue1824Interface
{
    use Issue1824Trait;

    const A = 1;
    const B = 2;
    const S = "s";
    const Q = "it's \"q\" \\ \n";
    const D = 1.5;
    const T = true;
    const N = null;
    const ARR = ["k": [1, 2]];

    public function viaInterface(string p = self::FROM . "!", var z = 9)
    {
        return [p, z];
    }

    public static function constant(int p = self::A, var z = 9)
    {
        return [p, z];
    }

    public static function stringConstant(string p = self::S, var z = 9)
    {
        return [p, z];
    }

    public static function untypedConstant(var p = self::D, var z = 9)
    {
        return [p, z];
    }

    public static function nullConstant(var p = self::N, var z = 9)
    {
        return [p, z];
    }

    public static function escapedConstant(var p = self::Q, var z = 9)
    {
        return [p, z];
    }

    public static function arrayConstant(array p = self::ARR, var z = 9)
    {
        return [p, z];
    }

    public static function intConstantForADouble(double p = self::A, var z = 9)
    {
        return [p, z];
    }

    public static function sum(int p = 1 + 2, var z = 9)
    {
        return [p, z];
    }

    public static function flags(int p = self::A | self::B, var z = 9)
    {
        return [p, z];
    }

    public static function partlyFolded(int p = self::A | 1 + 3, var z = 9)
    {
        return [p, z];
    }

    public static function concatenation(string p = "a" . "b", var z = 9)
    {
        return [p, z];
    }

    public static function concatenatedConstants(string p = self::Q . "-" . self::S, var z = 9)
    {
        return [p, z];
    }

    public static function reassignedString(string p = self::S . "'\\\n", var z = 9)
    {
        let p = p . "m";

        return [p, z];
    }

    public static function reassignedInt(int p = self::B * 2, var z = 9)
    {
        let p = p + 1;

        return [p, z];
    }

    public static function reassignedVariable(var p = self::B * 2, var z = 9)
    {
        let p = [p];

        return [p, z];
    }

    public static function ternary(var p = self::T ? self::A : self::B, var z = 9)
    {
        return [p, z];
    }

    public static function shortTernary(var p = self::N ?: "x", var z = 9)
    {
        return [p, z];
    }

    public static function coalesce(var p = self::N ?? "x", var z = 9)
    {
        return [p, z];
    }

    public static function coalesceKeepsTheLeft(int p = self::A ?? 1, var z = 9)
    {
        return [p, z];
    }

    public static function coalesceOfAMissingOffset(var p = self::ARR["none"]["e"] ?? "none", var z = 9)
    {
        return [p, z];
    }

    public static function offset(var p = self::ARR["k"][1], var z = 9)
    {
        return [p, z];
    }

    public static function arrayOfExpressions(
        array p = [self::A | self::B, "k": 1 + 1, self::S: [self::D * 2]],
        var z = 9
    )
    {
        return [p, z];
    }

    public static function arrayOfConstants(array p = [self::A, "k": self::ARR], var z = 9)
    {
        return [p, z];
    }

    public static function arrayUnion(array p = self::ARR + ["z": 1], var z = 9)
    {
        return [p, z];
    }

    public static function emptyArray(array p = self::N ?? [], var z = 9)
    {
        return [p, z];
    }

    public static function intForADouble(double p = 1 + 2, var z = 9)
    {
        return [p, z];
    }

    public static function division(double p = self::D / 2, var z = 9)
    {
        return [p, z];
    }

    public static function negative(int p = -self::A, var z = 9)
    {
        return [p, z];
    }

    public static function negation(bool p = !self::T, var z = 9)
    {
        return [p, z];
    }

    public static function comparison(bool p = self::A < self::B && true, var z = 9)
    {
        return [p, z];
    }

    public static function nullExpression(string p = null ?? null, var z = 9)
    {
        return [p, z];
    }

    public static function nullFromATernary(int p = true ? null : 1, var z = 9)
    {
        return [z];
    }

    public static function phpConstant(int p = PHP_INT_MAX, var z = 9)
    {
        return [p, z];
    }

    public static function phpVersion(var p = PHP_VERSION_ID, var z = 9)
    {
        return [p, z];
    }

    public static function phpFlags(var p = E_USER_ERROR | E_USER_WARNING, var z = 9)
    {
        return [p, z];
    }

    public static function phpString(string p = PHP_EOL . "x", var z = 9)
    {
        return [p, z];
    }

    public static function constantDefinedLater(string p = ISSUE1824_LATE_CONSTANT . "x", var z = 9)
    {
        return [p, z];
    }

    public static function neverDefined(var p = ISSUE1824_NEVER_DEFINED, var z = 9)
    {
        return [p, z];
    }

    public static function laterNumber(int p = ISSUE1824_LATER_NUMBER, var z = 9)
    {
        return [p, z];
    }

    public static function laterWord(int p = ISSUE1824_LATER_WORD, var z = 9)
    {
        return [p, z];
    }

    public static function foreignConstant(int p = \ArrayObject::ARRAY_AS_PROPS, var z = 9)
    {
        return [p, z];
    }

    public static function foreignString(string p = \DateTimeInterface::ATOM . "!", var z = 9)
    {
        return [p, z];
    }

    public static function foreignInAnArray(array p = [\ArrayObject::STD_PROP_LIST, self::A], var z = 9)
    {
        return [p, z];
    }

    public static function foreignComparison(bool p = \ArrayObject::STD_PROP_LIST > 0, var z = 9)
    {
        return [p, z];
    }

    public static function foreignIntForADouble(double p = \ArrayObject::STD_PROP_LIST, var z = 9)
    {
        return [p, z];
    }

    public static function versionDependentFlags(
        int p = \Attribute::TARGET_CLASS | \Attribute::IS_REPEATABLE,
        var z = 9
    )
    {
        return [p, z];
    }

    public static function versionDependentSum(var p = \Attribute::TARGET_ALL + 1, var z = 9)
    {
        return [p, z];
    }

    public static function versionDependentConstant(int p = \Attribute::TARGET_ALL, var z = 9)
    {
        return [p, z];
    }

    public static function className(string p = self::class . "x", var z = 9)
    {
        return [p, z];
    }

    public static function parentConstant(int p = parent::UP + 1, var z = 9)
    {
        return [p, z];
    }

    public static function grouped(int p = (self::A + self::B) * self::B - -1, var z = 9)
    {
        return [p, z];
    }

    public static function groupedCoalesce(var p = (self::T ? self::N : 5) ?? (self::A . self::B), var z = 9)
    {
        return [p, z];
    }

    public static function groupedSigns(var p = -(-self::A) - (self::B - self::A), var z = 9)
    {
        return [p, z];
    }

    public static function union(int | string p = self::A . "u", var z = 9)
    {
        return [p, z];
    }

    public static function closure()
    {
        return function (int p = self::A | self::B, var z = 9) {
            return [p, z];
        };
    }

    public static function closureWithAForeignConstant()
    {
        return function (var p = [self::A, \ArrayObject::STD_PROP_LIST], var z = 9) {
            return [p, z];
        };
    }

    public static function calledFromZephir()
    {
        return [
            self::sum(),
            self::foreignConstant(),
            self::flags(),
            self::constantDefinedLater(),
            self::concatenatedConstants()
        ];
    }

    public static function generator(int p = self::A | self::B, var z = 9)
    {
        yield p;

        yield z;
    }
}
