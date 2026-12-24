namespace Stub;

/**
 * Method calls on objects whose class answers method lookups itself through
 * its get_method handler, as PHP's method calls ask it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2786
 */
class Issue2786
{
    public function invoke(var f, var x)
    {
        return f->__invoke(x);
    }

    public function invokeAsStatement(var f, var x) -> string
    {
        f->__invoke(x);

        return "done";
    }

    public function invokeByName(var f, string name, var x)
    {
        return f->{name}(x);
    }

    public function invokeOwnClosure(var x)
    {
        var f;

        let f = function (var y) {
            return y * 3;
        };

        return f->__invoke(x);
    }

    public function forwardedCount(var it)
    {
        return it->count();
    }

    public function methodExistsKeepsObject(var it) -> string
    {
        if !method_exists(it, "getArrayCopy") {
            return "missing";
        }

        return get_class(it);
    }
}
