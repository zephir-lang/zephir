namespace Stub;

/**
 * An array assigned to a property is shared, as PHP shares it, and is
 * separated by the first write through any of its holders (#2795).
 *
 * The other methods are the in-place writers sharing has to stay safe with:
 * merge_append(), a local promoted to borrow what it reads, and the local of
 * a superglobal, which borrows the global.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2795
 */
class Issue2795
{
    public items = [];

    public array typed = [];

    public matrix = [];

    public static list = [];

    public function set(var value) -> void
    {
        let this->items = value;
    }

    public function setTyped(array value) -> void
    {
        let this->typed = value;
    }

    public function setNamed(string name, var value) -> void
    {
        let this->{name} = value;
    }

    public function writeLocalAfterShare(array value) -> array
    {
        var local;

        let local = value;
        let this->items = local;
        let local[] = 3;
        let local[0] = 10;
        unset local[1];

        return local;
    }

    public function writePropertyAfterShare(array value) -> array
    {
        var local;

        let local = value;
        let this->items = local;
        let this->items[] = 3;
        let this->items[0] = 10;
        unset this->items[1];

        return local;
    }

    public function writeNestedAfterShare(array value) -> void
    {
        let this->items = value;
        let this->items["row"]["col"] = 2;
    }

    public function compoundAfterShare(array value) -> array
    {
        var local;

        let local = value;
        let this->items = local;
        let local[0] += 5;

        return local;
    }

    public function setEach(array values) -> void
    {
        var value;

        for value in values {
            let this->items = value;
        }
    }

    public function mergeAppendParameter(array values) -> array
    {
        merge_append(values, [3]);

        return values;
    }

    public function mergeAppendLocal(array value) -> array
    {
        var local;

        let local = value;
        let this->items = local;
        merge_append(local, [3]);

        return local;
    }

    public function mergeAppendProperty(array value) -> array
    {
        let this->items = value;
        merge_append(this->items, [3]);

        return value;
    }

    public function mergeAppendElement(array value) -> array
    {
        var local;

        let local = value;
        merge_append(local["row"], [3]);

        return local;
    }

    public function mergeAppendStatic(array value) -> array
    {
        let self::list = value;
        merge_append(self::list, [3]);

        return value;
    }

    public static function getList() -> array
    {
        return self::list;
    }

    public function mergeAppendSelf(array value) -> array
    {
        var local;

        let local = value;
        merge_append(local, local);

        return local;
    }

    public function touch() -> void
    {
    }

    /**
     * `copy` is assigned once and read after the last call, so the read
     * borrows the property instead of taking a reference to it. A write in
     * an elseif branch must still leave the property alone. The guard keeps
     * the call off the line of the read (a statement carries the line of the
     * token after it).
     */
    public function elseifWrite(int mode) -> array
    {
        var copy;

        this->touch();
        if mode < 0 {
            return [];
        }

        let copy = this->items;
        if mode == 0 {
            return [];
        } elseif mode > 0 {
            let copy[] = "elseif";
        }

        return copy;
    }

    public function nestedUnset(int mode) -> array
    {
        var copy;

        this->touch();
        if mode < 0 {
            return [];
        }

        let copy = this->matrix;
        unset copy["row"]["col"];

        return copy;
    }

    public function elseifWriteElement(array source, int mode) -> array
    {
        var copy;

        this->touch();
        if mode < 0 {
            return [];
        }

        let copy = source["row"];
        if mode == 0 {
            return [];
        } elseif mode > 0 {
            let copy[] = "elseif";
        }

        return copy;
    }

    public function superGlobalCopyThenWrite() -> array
    {
        var copy;

        let copy = _GET;
        let _GET["issue2795"] = "write";

        return copy;
    }

    public function superGlobalCopyThenAppend() -> array
    {
        var copy;

        let copy = _GET;
        let _GET[] = "append";

        return copy;
    }

    public function superGlobalCopyThenUnset(string key) -> array
    {
        var copy;

        let copy = _GET;
        unset _GET[key];

        return copy;
    }

    public function superGlobalCopyThenCompound() -> array
    {
        var copy;

        let copy = _GET;
        let _GET["count"] += 1;

        return copy;
    }

    public function superGlobalCopyThenNested() -> array
    {
        var copy;

        let copy = _GET;
        let _GET["row"]["col"] = "nested";

        return copy;
    }

    public function superGlobalPropertyThenWrite() -> void
    {
        let this->items = _GET;
        let _GET["issue2795"] = "write";
    }

    /**
     * A loop walks the array it started with, as PHP's foreach does, so a
     * write to the source separates it instead of growing the table under
     * the loop. The literal after the write takes a block the size the grown
     * table released: a loop still walking that block reads the literal.
     */
    public function forInWriteLocal() -> array
    {
        var value, local, seen, filler;

        let local = [1, 2, 3, 4, 5, 6, 7, 8];
        let seen = [];
        let filler = null;
        for value in local {
            if value === 1 {
                let local[] = 9;
                let filler = ["x", "x", "x", "x", "x", "x", "x", "x"];
            }
            let seen[] = value;
        }

        return [seen, local, filler];
    }

    public function forInWriteParameter(array values) -> array
    {
        var value, seen, filler;

        let seen = [];
        let filler = null;
        for value in values {
            if value === 1 {
                let values[] = 9;
                let filler = ["x", "x", "x", "x", "x", "x", "x", "x"];
            }
            let seen[] = value;
        }

        return [seen, values, filler];
    }

    public function forInWriteProperty() -> array
    {
        var value, seen, filler;

        let seen = [];
        let filler = null;
        for value in this->items {
            if value === 1 {
                let this->items[] = 9;
                let filler = ["x", "x", "x", "x", "x", "x", "x", "x"];
            }
            let seen[] = value;
        }

        return [seen, filler];
    }

    public function forInDropProperty() -> array
    {
        var key, value, seen, filler;

        let seen = [];
        let filler = null;
        for key, value in this->items {
            if key === 0 {
                let this->items = null;
                let filler = ["x", "x", "x", "x", "x", "x", "x", "x"];
            }
            let seen[] = value;
        }

        return [seen, filler];
    }

    public function forInDropIterator(var iterator) -> array
    {
        var value, seen;

        let seen = [];
        for value in iterator {
            let iterator = null;
            let seen[] = value;
        }

        return seen;
    }
}
