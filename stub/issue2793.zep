namespace Stub;

/**
 * Call sites whose method name is kept for the life of the process: the
 * names must outlive every request that made or used them.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2793
 */
class Issue2793
{
    public function callDoThing(var o)
    {
        return o->doThing();
    }

    public function callGetValue(array objects) -> array
    {
        var o, out = [];

        for o in objects {
            let out[] = o->getValue();
        }

        return out;
    }
}
