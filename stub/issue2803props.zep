namespace Stub;

/**
 * A `for` loop over an object that is not `Traversable` walks the properties
 * the calling scope can see, like PHP's `foreach`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2803
 */
class Issue2803Props
{
    public pub = 1;

    protected prot = 2;

    private priv = 3;

    public function walk() -> array
    {
        var k, v, out = [];

        for k, v in this {
            let out[] = [k, v];
        }

        return out;
    }

    public function walkOther(var other) -> array
    {
        var k, v, out = [];

        for k, v in other {
            let out[] = [k, v];
        }

        return out;
    }
}
