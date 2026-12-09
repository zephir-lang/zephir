namespace Stub;

/**
 * A write into a property array copies a shared or immutable array once, as
 * PHP does, never a second time to put it back. A compound assignment to a
 * static property applies the operator to the property in place, as PHP's
 * ZEND_ASSIGN_STATIC_PROP_OP does, instead of reading the value out, copying
 * it and writing it back.
 *
 * The test compares every method with the same code in plain PHP
 * (tests/fixtures/mocks/Issue2797Mirror.php).
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2797
 */
class Issue2797
{
    public items = [];

    /**
     * Typed, so the default is immutable and the first write of each object
     * separates it. Large enough that a second copy shows in the peak, and
     * short of its 128 slots, so one more element does not grow it.
     */
    protected array seeded = [
        "k0": 0, "k1": 1, "k2": 2, "k3": 3, "k4": 4, "k5": 5, "k6": 6, "k7": 7,
        "k8": 8, "k9": 9, "k10": 10, "k11": 11, "k12": 12, "k13": 13, "k14": 14, "k15": 15,
        "k16": 16, "k17": 17, "k18": 18, "k19": 19, "k20": 20, "k21": 21, "k22": 22, "k23": 23,
        "k24": 24, "k25": 25, "k26": 26, "k27": 27, "k28": 28, "k29": 29, "k30": 30, "k31": 31,
        "k32": 32, "k33": 33, "k34": 34, "k35": 35, "k36": 36, "k37": 37, "k38": 38, "k39": 39,
        "k40": 40, "k41": 41, "k42": 42, "k43": 43, "k44": 44, "k45": 45, "k46": 46, "k47": 47,
        "k48": 48, "k49": 49, "k50": 50, "k51": 51, "k52": 52, "k53": 53, "k54": 54, "k55": 55,
        "k56": 56, "k57": 57, "k58": 58, "k59": 59, "k60": 60, "k61": 61, "k62": 62, "k63": 63,
        "k64": 64, "k65": 65, "k66": 66, "k67": 67, "k68": 68, "k69": 69, "k70": 70, "k71": 71,
        "k72": 72, "k73": 73, "k74": 74, "k75": 75, "k76": 76, "k77": 77, "k78": 78, "k79": 79,
        "k80": 80, "k81": 81, "k82": 82, "k83": 83, "k84": 84, "k85": 85, "k86": 86, "k87": 87,
        "k88": 88, "k89": 89, "k90": 90, "k91": 91, "k92": 92, "k93": 93, "k94": 94, "k95": 95,
        "k96": 96, "k97": 97, "k98": 98, "k99": 99, "k100": 100, "k101": 101, "k102": 102, "k103": 103,
        "k104": 104, "k105": 105, "k106": 106, "k107": 107, "k108": 108, "k109": 109, "k110": 110, "k111": 111,
        "k112": 112, "k113": 113, "k114": 114, "k115": 115, "k116": 116, "k117": 117, "k118": 118, "k119": 119
    ];

    public static shared = [];

    public static value = null;

    public static int count = 0;

    public static string text = "";

    /**
     * Only the reference tests bind it, so the other statics stay plain.
     */
    public static bound = null;

    public function setItem(var k, var v) -> void
    {
        let this->items[k] = v;
    }

    public function appendItem(var v) -> void
    {
        let this->items[] = v;
    }

    public function unsetItem(var k) -> void
    {
        unset this->items[k];
    }

    public function setNested(var k, var j, var v) -> void
    {
        let this->items[k][j] = v;
    }

    public function appendNested(var k, var v) -> void
    {
        let this->items[k][] = v;
    }

    public function unsetNested(var k, var j) -> void
    {
        unset this->items[k][j];
    }

    public function addItem(var k, var v) -> void
    {
        let this->items[k] += v;
    }

    public function setOn(var target, var k, var v) -> void
    {
        let target->items[k] = v;
    }

    public function shiftItems() -> var
    {
        return array_shift(this->items);
    }

    public function setSeeded(var k, var v) -> void
    {
        let this->seeded[k] = v;
    }

    public function appendSeeded(var v) -> void
    {
        let this->seeded[] = v;
    }

    public function unsetSeeded(var k) -> void
    {
        unset this->seeded[k];
    }

    public function getSeeded() -> array
    {
        return this->seeded;
    }

    public static function setShared(var k, var v) -> void
    {
        let self::shared[k] = v;
    }

    public static function appendShared(var v) -> void
    {
        let self::shared[] = v;
    }

    public static function unsetShared(var k) -> void
    {
        unset self::shared[k];
    }

    public static function setSharedNested(var k, var j, var v) -> void
    {
        let self::shared[k][j] = v;
    }

    public static function addShared(var k, var v) -> void
    {
        let self::shared[k] += v;
    }

    public static function add(var v) -> void
    {
        let self::value += v;
    }

    public static function sub(var v) -> void
    {
        let self::value -= v;
    }

    public static function mul(var v) -> void
    {
        let self::value *= v;
    }

    public static function div(var v) -> void
    {
        let self::value /= v;
    }

    public static function mod(var v) -> void
    {
        let self::value %= v;
    }

    public static function concat(var v) -> void
    {
        let self::value .= v;
    }

    public static function bitwiseAnd(var v) -> void
    {
        let self::value &= v;
    }

    public static function bitwiseOr(var v) -> void
    {
        let self::value |= v;
    }

    public static function bitwiseXor(var v) -> void
    {
        let self::value ^= v;
    }

    public static function shiftLeft(var v) -> void
    {
        let self::value <<= v;
    }

    public static function shiftRight(var v) -> void
    {
        let self::value >>= v;
    }

    public static function concatLiterals() -> void
    {
        let self::value .= "s";
        let self::value .= 'c';
        let self::value .= 5;
        let self::value .= 1.5;
        let self::value .= true;
        let self::value .= false;
        let self::value .= null;
        let self::value .= "";
    }

    public static function concatObject(object o) -> void
    {
        let self::value .= o;
    }

    public static function addEmptyArray() -> void
    {
        let self::value += [];
    }

    public static function arithmeticLiterals() -> void
    {
        let self::value += 2;
        let self::value += 'c';
        let self::value -= 1.5;
        let self::value *= 3;
        let self::value += true;
        let self::value /= 4;
    }

    public static function bitwiseLiterals() -> void
    {
        let self::value |= 12;
        let self::value &= 10;
        let self::value ^= 3;
        let self::value <<= 2;
        let self::value >>= 1;
        let self::value %= 7;
    }

    public static function concatNatives(int i, char c, double d, bool b, string s) -> void
    {
        let self::value .= i;
        let self::value .= c;
        let self::value .= d;
        let self::value .= b;
        let self::value .= s;
    }

    public static function arithmeticNatives(int i, char c, double d, bool b) -> void
    {
        let self::value += i;
        let self::value -= c;
        let self::value *= d;
        let self::value += b;
    }

    public static function concatCount(var v) -> void
    {
        let self::count .= v;
    }

    public static function addCount(var v) -> void
    {
        let self::count += v;
    }

    public static function divCount(var v) -> void
    {
        let self::count /= v;
    }

    public static function concatText(var v) -> void
    {
        let self::text .= v;
    }

    public static function addText(var v) -> void
    {
        let self::text += v;
    }

    public static function concatBound(var v) -> void
    {
        let self::bound .= v;
    }

    public static function addBound(var v) -> void
    {
        let self::bound += v;
    }

    /**
     * Changes the property while the right-hand side is evaluated: PHP
     * evaluates it before it reads the property.
     */
    public static function bump() -> string
    {
        let self::value = "bumped";

        return "!";
    }

    public static function concatBump() -> void
    {
        let self::value .= self::bump();
    }

    public static function bumpNumber() -> int
    {
        let self::value = 10;

        return 3;
    }

    public static function mulBump() -> void
    {
        let self::value *= self::bumpNumber();
    }

    public static function concatItself() -> void
    {
        let self::value .= self::value;
    }

    public static function addItself() -> void
    {
        let self::value += self::value;
    }

    public static function concatAfterRead() -> var
    {
        var before;

        let before = self::value;
        let self::value .= "x";

        return before;
    }
}
