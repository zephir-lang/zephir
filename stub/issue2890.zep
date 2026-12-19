namespace Stub;

function issue2890_items(var subject)
{
    return subject->getItems();
}

/**
 * An array a method returns is shared, as PHP's `return` shares it: `return
 * local` hands the caller the local's array, and the result of a call keeps
 * the array the callee returned until a write separates it (#2890).
 *
 * The writer methods take the result of a call, which shares the callee's
 * array, and write to it: each write must separate first and leave the
 * callee's array as it was.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2890
 */
class Issue2890
{
    public items = [];

    public static list = [];

    public function set(var items) -> void
    {
        let this->items = items;
    }

    public static function setList(var list) -> void
    {
        let self::list = list;
    }

    public function getItems() -> array
    {
        return this->items;
    }

    public static function getList() -> array
    {
        return self::list;
    }

    public function touch() -> void
    {
    }

    /**
     * The call after the read keeps `local` from borrowing the property, so
     * the return is `RETURN_CCTOR` of a local that shares it.
     */
    public function localOfProperty() -> array
    {
        var local;

        let local = this->items;
        this->touch();

        return local;
    }

    public function returnParameter(var value) -> array
    {
        var local;

        let local = value;

        return local;
    }

    public function build(int n) -> array
    {
        var result;
        int i;

        let result = [];
        for i in range(1, n) {
            let result[] = i;
        }

        return result;
    }

    public function returnCall() -> array
    {
        return this->getItems();
    }

    public static function returnStaticCall() -> array
    {
        return self::getList();
    }

    public function returnFunctionCall() -> array
    {
        return issue2890_items(this);
    }

    public function readItems() -> array
    {
        var items;

        let items = this->getItems();

        return items;
    }

    /**
     * The memory a call result takes while a local holds it.
     */
    public function holdCallResult() -> array
    {
        var items, before, after;

        let before = memory_get_usage();
        let items = this->getItems();
        let after = memory_get_usage();

        return [after - before, count(items)];
    }

    public function appendToCall() -> array
    {
        var x;

        let x = this->getItems();
        let x[] = "new";

        return x;
    }

    public function setIndexOfCall() -> array
    {
        var x;

        let x = this->getItems();
        let x[0] = "new";

        return x;
    }

    public function setNestedOfCall() -> array
    {
        var x;

        let x = this->getItems();
        let x["row"]["col"] = "new";

        return x;
    }

    public function appendNestedOfCall() -> array
    {
        var x;

        let x = this->getItems();
        let x["row"][] = "new";

        return x;
    }

    public function addToIndexOfCall() -> array
    {
        var x;

        let x = this->getItems();
        let x[0] += 5;

        return x;
    }

    public function concatToIndexOfCall() -> array
    {
        var x;

        let x = this->getItems();
        let x["text"] .= "b";

        return x;
    }

    public function unsetIndexOfCall() -> array
    {
        var x;

        let x = this->getItems();
        unset x[0];

        return x;
    }

    public function unsetNestedOfCall() -> array
    {
        var x;

        let x = this->getItems();
        unset x["row"]["col"];

        return x;
    }

    public function unionWithCall() -> array
    {
        var x;

        let x = this->getItems();
        let x += [10: "union"];

        return x;
    }

    public function mergeAppendToCall() -> array
    {
        var x;

        let x = this->getItems();
        merge_append(x, ["merged"]);

        return x;
    }

    public function sortCall() -> array
    {
        var x;

        let x = this->getItems();
        sort(x);

        return x;
    }

    public function ksortCall() -> array
    {
        var x;

        let x = this->getItems();
        ksort(x);

        return x;
    }

    public function pushToCall() -> array
    {
        var x;

        let x = this->getItems();
        array_push(x, "pushed");

        return x;
    }

    public function unshiftToCall() -> array
    {
        var x;

        let x = this->getItems();
        array_unshift(x, "first");

        return x;
    }

    public function popFromCall() -> array
    {
        var x, popped;

        let x = this->getItems();
        let popped = array_pop(x);

        return [popped, x];
    }

    public function spliceCall() -> array
    {
        var x, removed;

        let x = this->getItems();
        let removed = array_splice(x, 1, 1);

        return [removed, x];
    }

    public function pushMethodOnCall() -> array
    {
        array x;

        let x = (array) this->getItems();
        x->push("pushed");

        return x;
    }

    public function appendToTypedCall() -> array
    {
        array x;

        let x = (array) this->getItems();
        let x[] = "new";
        let x[0] = "set";
        unset x[1];

        return x;
    }

    public function appendToStaticCall() -> array
    {
        var x;

        let x = self::getList();
        let x[] = "new";

        return x;
    }

    public function appendToFunctionCall() -> array
    {
        var x;

        let x = issue2890_items(this);
        let x[] = "new";

        return x;
    }

    public function appendToCallUserFunc() -> array
    {
        var x;

        let x = call_user_func([this, "getItems"]);
        let x[] = "new";

        return x;
    }

    public function appendToReturnedCall() -> array
    {
        var x;

        let x = this->returnCall();
        let x[] = "new";

        return x;
    }

    public function appendToReturnedLocal() -> array
    {
        var x;

        let x = this->localOfProperty();
        let x[] = "new";

        return x;
    }

    public function writePropertyAfterCall() -> array
    {
        var x;

        let x = this->getItems();
        let this->items[] = "property";
        let this->items[0] = "set";

        return x;
    }

    public function loopOverCallWritingProperty() -> array
    {
        var value, seen;

        let seen = [];
        for value in this->getItems() {
            let this->items[] = value;
            let seen[] = value;
        }

        return seen;
    }

    /**
     * A write through an ArrayAccess element reads it with offsetGet(),
     * whose result shares the object's array: PHP says the write has no
     * effect and leaves the object alone.
     */
    public function setNestedOfOffsetGet(var store) -> void
    {
        let store["row"]["col"] = "new";
    }
}
