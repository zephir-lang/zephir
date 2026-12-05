namespace Stub;

/**
 * Calls of a function known when the extension is compiled: from a loop, a
 * site with its own cache variable and the function's slot; outside one, a
 * site with the slot only.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2793
 */
class Issue2793Functions
{
    public function inLoop(string s, long n) -> array
    {
        var e, out = [];
        long i = 0;

        while i < n {
            try {
                let out[] = strrev(s);
            } catch \Throwable, e {
                let out[] = get_class(e) . ": " . e->getMessage();
            }

            let i++;
        }

        return out;
    }

    public function once(string s)
    {
        return strrev(s);
    }

    public function onceMore(string s)
    {
        return strrev(s);
    }
}
