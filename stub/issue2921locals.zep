
namespace Stub;

/**
 * Locals assigned once from a property or an element, which is written or
 * freed afterwards by something that is not a call. Every method has a twin in
 * Issue2921LocalsMirror, the same code in plain PHP.
 *
 * `other` takes the memory of the freed value, so a stale read shows.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2921
 */
class Issue2921Locals
{
    public str = null;

    public arr = null;

    public tail = null;

    public static st = null;

    protected prot = null;

    public function __construct(var owner = null)
    {
        if owner {
            let owner->str = "new";
            let owner->arr = null;

            return;
        }

        let this->str = str_repeat("a", 40);
        let this->prot = str_repeat("b", 40);
        let this->arr = ["k": str_repeat("c", 40)];
        let this->tail = str_repeat("t", 39);
        let self::st = str_repeat("s", 40);
    }

    public function propertyWrite(bool flag) -> array
    {
        var x, other;

        if flag {
            let x = this->str;
        }
        let this->str = "new";
        let other = this->tail . "x";

        return [x, other];
    }

    public function propertyUnset(bool flag) -> array
    {
        var x, other;

        if flag {
            let x = this->prot;
        }
        unset this->prot;
        let other = this->tail . "x";

        return [x, other];
    }

    public function propertyAppend(bool flag) -> array
    {
        var x, other;

        if flag {
            let x = this->str;
        }
        let this->str .= "a";
        let other = this->tail . "x";

        return [x, other];
    }

    public function namedPropertyWrite(bool flag) -> array
    {
        var x, other;

        if flag {
            let x = this->str;
        }
        let this->{"str"} = "new";
        let other = this->tail . "x";

        return [x, other];
    }

    public function writeThroughAlias(bool flag) -> array
    {
        var x, other, alias;

        if flag {
            let x = this->str;
        }
        let alias = this;
        let alias->str = "new";
        let other = this->tail . "x";

        return [x, other];
    }

    public function created(bool flag) -> array
    {
        var x, other;

        if flag {
            let x = this->str;
        }
        let other = new self(this);
        let other = this->tail . "x";

        return [x, other];
    }

    public function arrayProperty(bool flag) -> array
    {
        var x, other;

        if flag {
            let x = this->arr;
        }
        let this->arr = "new";
        let other = ["k": 1];

        return [x, other];
    }

    public function propertyElement(bool flag) -> array
    {
        var x, other;

        if flag {
            let x = this->arr;
        }
        let this->arr["k"] = "new";
        let other = this->tail . "x";

        return [x, this->arr, other];
    }

    public function propertyLoop(bool flag) -> array
    {
        var x, v, other;

        if flag {
            let x = this->arr;
        }
        for v in this->arr {
            let this->arr = v;
        }
        let other = ["k": 1];

        return [x, other];
    }

    /**
     * The write runs before the read in the text, but after it in the loop.
     */
    public function earlierLine() -> array
    {
        var x, i, other;

        let i = 0;
        while i < 2 {
            if i == 1 {
                let this->str = "new";
                let other = this->tail . "x";

                return [x, other];
            }
            let x = this->str;
            let i++;
        }

        return [];
    }

    public function elementWrite(bool flag) -> array
    {
        var x, a, other;

        let a = ["k": this->tail . "y"];
        if flag {
            let x = a["k"];
        }
        let a["k"] = "new";
        let other = this->tail . "x";

        return [x, a, other];
    }

    public function elementUnset(bool flag) -> array
    {
        var x, a, other;

        let a = ["k": this->tail . "y"];
        if flag {
            let x = a["k"];
        }
        unset a["k"];
        let other = this->tail . "x";

        return [x, a, other];
    }

    public function nestedElement(bool flag) -> array
    {
        var x, a, other;

        let a = ["k": [this->tail . "y"]];
        if flag {
            let x = a["k"];
        }
        let a["k"] = "new";
        let other = ["k": 1];

        return [x, a, other];
    }

    public function containerReplaced(bool flag) -> array
    {
        var x, a, other;

        let a = ["k": this->tail . "y"];
        if flag {
            let x = a["k"];
        }
        let a = [];
        let other = this->tail . "x";

        return [x, a, other];
    }
}
