/**
 * A trait whose methods PHP copies into every PHP class that uses it, each
 * copy running in the scope of its class. With `Child extends Parent`, both
 * using the trait, each class has a private `bag` of its own.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */

namespace Stub;

trait Issue2796Trait
{
    private bag = [];

    public function put(var k, var v) -> void
    {
        let this->bag[k] = v;
    }

    public function bag()
    {
        var out;

        let out = this->bag;

        return out;
    }
}
