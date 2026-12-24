namespace Stub;

/**
 * Calls an internal function from Zephir, for the tests that look at the
 * frames such a call leaves to debuggers and profilers.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2792
 */
class Issue2792
{
    public function map(var callback, array items) -> array
    {
        return array_map(callback, items);
    }
}
