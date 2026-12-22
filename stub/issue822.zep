/**
 * `x instanceof C` is false when x is not an object, whatever its type, and
 * when C is not loaded, as in PHP. C can also be an object or a string known
 * only at run time.
 *
 * @see https://github.com/zephir-lang/zephir/issues/822
 */

namespace Stub;

class Issue822
{
    const TEXT = "text";
    const CLASS_NAME = "ArrayObject";

    public type;

    public calls = 0;

    public function isThis(var value) -> bool
    {
        return value instanceof this;
    }

    public function isOwnClass(var value) -> bool
    {
        return value instanceof Issue822;
    }

    public function isSelf(var value) -> bool
    {
        return value instanceof self;
    }

    public function isStatic(var value) -> bool
    {
        return value instanceof static;
    }

    public function isInternalClass(var value) -> bool
    {
        return value instanceof \ArrayObject;
    }

    public function isNotLoaded(var value) -> bool
    {
        return value instanceof \Issue822NotLoaded;
    }

    public function isMixed(mixed value) -> bool
    {
        return value instanceof \ArrayObject;
    }

    public function isInt(int value) -> bool
    {
        return value instanceof \ArrayObject;
    }

    public function isLong(long value) -> bool
    {
        return value instanceof \ArrayObject;
    }

    public function isDouble(double value) -> bool
    {
        return value instanceof \ArrayObject;
    }

    public function isBool(bool value) -> bool
    {
        return value instanceof \ArrayObject;
    }

    public function isChar() -> bool
    {
        char value = 'c';

        return value instanceof \ArrayObject;
    }

    public function isString(string value) -> bool
    {
        return value instanceof \ArrayObject;
    }

    public function isArray(array value) -> bool
    {
        return value instanceof \ArrayObject;
    }

    /**
     * Values written in the source, and the ones the compiler folds.
     */
    public function literals() -> array
    {
        var result = [];

        let result[] = "text" instanceof \ArrayObject;
        let result[] = "" instanceof Issue822;
        let result[] = 5 instanceof \ArrayObject;
        let result[] = 1.5 instanceof this;
        let result[] = true instanceof \ArrayObject;
        let result[] = null instanceof \ArrayObject;
        let result[] = 'c' instanceof \ArrayObject;
        let result[] = [] instanceof \ArrayObject;
        let result[] = [1, 2] instanceof \Traversable;
        let result[] = self::TEXT instanceof \ArrayObject;
        let result[] = ("text") instanceof \ArrayObject;

        return result;
    }

    /**
     * A native value still has to be computed: it can throw or warn.
     */
    public function isComparison(var left, var right) -> bool
    {
        return (left < right) instanceof \ArrayObject;
    }

    public function isCast(var value) -> bool
    {
        return ((int) value) instanceof \ArrayObject;
    }

    public function isRemainder(int left, int right) -> bool
    {
        return (left % right) instanceof \ArrayObject;
    }

    public function isClassOf(var value, var type) -> bool
    {
        return value instanceof type;
    }

    public function isClassOfMixed(var value, mixed type) -> bool
    {
        return value instanceof type;
    }

    public function isNamed(var value, string type) -> bool
    {
        return value instanceof type;
    }

    public function isIntClassOf(int value, var type) -> bool
    {
        return value instanceof type;
    }

    public function isLiteralClassOf(var type) -> bool
    {
        return 5 instanceof type;
    }

    public function isPropertyClass(var value) -> bool
    {
        return value instanceof this->type;
    }

    public function isElementClass(var value, array types) -> bool
    {
        return value instanceof types["key"];
    }

    public function isReturnedClass(var value, var type) -> bool
    {
        return value instanceof this->countCall(type);
    }

    public function isIntReturnedClass(int value, var type) -> bool
    {
        return value instanceof this->countCall(type);
    }

    public function isLiteralName(var value) -> bool
    {
        return value instanceof "ArrayObject";
    }

    public function isQualifiedLiteralName(var value) -> bool
    {
        return value instanceof "\\Stub\\Issue822";
    }

    /**
     * A string is a full name: this one is not Stub\Issue822.
     */
    public function isShortLiteralName(var value) -> bool
    {
        return value instanceof "Issue822";
    }

    public function isEmptyLiteralName(var value) -> bool
    {
        return value instanceof "";
    }

    public function isConstantName(var value) -> bool
    {
        return value instanceof self::CLASS_NAME;
    }

    public function ifClassOf(var value, var type) -> string
    {
        string result = "no";

        if value instanceof type {
            let result = "yes";
        }

        return result;
    }

    public function ifNotClassOf(var value, var type) -> string
    {
        if !(value instanceof type) {
            return "no";
        }

        return "yes";
    }

    public function whileClassOf(array values, var type) -> int
    {
        int count = 0;

        while current(values) instanceof type {
            array_shift(values);
            let count += 1;
        }

        return count;
    }

    public function andClassOf(bool first, var value, var type) -> bool
    {
        return first && value instanceof type;
    }

    public function orClassOf(bool first, var value, var type) -> bool
    {
        return first || value instanceof type;
    }

    public function ternaryClassOf(var value, var type) -> string
    {
        return value instanceof type ? "yes" : "no";
    }

    public function caughtClassOf(var value, var type) -> string
    {
        var e;

        try {
            if value instanceof type {
                return "yes";
            }

            return "no";
        } catch \Error, e {
            return e->getMessage();
        }
    }

    public function closureIsThis()
    {
        return function (value) {
            return value instanceof this;
        };
    }

    public function closureIsClassOf(var type)
    {
        return function (value) use (type) {
            return value instanceof type;
        };
    }

    public function catchNotLoaded(var exception) -> string
    {
        var e;

        try {
            throw exception;
        } catch \Issue822NotLoaded, e {
            return "not loaded";
        }

        return "nothing";
    }

    public function catchAfterNotLoaded(var exception) -> string
    {
        var e;

        try {
            throw exception;
        } catch \Issue822NotLoaded, e {
            return "not loaded";
        } catch \RuntimeException, e {
            return e->getMessage();
        }

        return "nothing";
    }

    public function countCall(var type)
    {
        let this->calls += 1;

        return type;
    }
}
