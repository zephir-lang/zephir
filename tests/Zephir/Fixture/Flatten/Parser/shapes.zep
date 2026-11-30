namespace Zephir\Test\Fixture\Flatten;

interface ParsedShapes
{
    /**
     * The first constant.
     */
    const FOO = 1;
    const NAME = "shapes";
    const RATIO = 0.1;
    const FLAG = true;
    const NOTHING = null;
    const ITEMS = [1, 2];
    const MAP = ["a": 1, "b": [true, null]];
    const INT_KEYS = [5: "a", 7: "b"];
    const TRICKY = "a\"b\\c\nd";

    /**
     * A class type, a nullable class type and a union with a class.
     */
    public function classTypes(<\Zephir\Test\Fixture\Flatten\Other> a, <\Zephir\Test\Fixture\Flatten\Other>|null b, <\Zephir\Test\Fixture\Flatten\Shapes> c, string|<\Zephir\Test\Fixture\Flatten\Other>|null d) -> void;

    public function unionTypes(int|string a, array|bool b, int|null c, mixed d, object e, callable f) -> void;

    public function scalarDefaults(int a = 1, double b = 0.1, double c = 0.30000000000000004, string d = "x", bool e = false, string|null f = null, int g = -1) -> void;

    public function arrayDefaults(array a = [], array b = [1, 2], array c = ["a": 1, "b": [true, null]]) -> void;

    public function constantDefaults(int a = PHP_INT_MAX, int b = \Zephir\Test\Fixture\Flatten\Shapes::FOO, int c = \Zephir\Test\Fixture\Flatten\Other::BAR, int d = PHP_INT_SIZE, e = null) -> void;

    public function iterableType(array|<\Traversable> a) -> void;

    public function byReference(array &a, string ...rest) -> void;

    public function variadic(...items) -> void;

    public function create() -> <static>;

    public function returnsVoid() -> void;

    public function returnsNullable() -> <\Zephir\Test\Fixture\Flatten\Other>|null;

    public function returnsClass() -> <\Zephir\Test\Fixture\Flatten\Other>;

    public function returnsSelf() -> <\Zephir\Test\Fixture\Flatten\Shapes>;

    public function returnsUnion() -> int|string|null;

    public function returnsBuiltin() -> array;

    public function returnsMixed() -> mixed;

    public function acceptsCountable(<\Countable> a) -> <\Countable>;
}
