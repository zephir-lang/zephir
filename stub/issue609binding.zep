namespace Stub;

/**
 * `let x = &y` and the other places a reference is bound: elements,
 * properties and array literals.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
class Issue609Binding
{
    public items = [1];

    public value = 1;

    public int total = 1;

    public static shared = [1];

    public static ?int count = 1;

    private log = [];

    public function locals()
    {
        var a, b = 1, c;

        let a = &b;
        let a = 5;
        let c = &a;
        let c .= "x";

        return [a, b, c];
    }

    public function rebinds()
    {
        var a, b = 1, c = 2;

        let a = &b;
        let a = &c;
        let a = 9;

        return [a, b, c];
    }

    public function toItself()
    {
        var a = [1];

        let a = &a;
        let a[] = 2;

        return a;
    }

    public function undefined()
    {
        var a, b, first;

        let a = &b;
        let first = b;
        let a["k"] = 1;

        return [first, b];
    }

    public function operators()
    {
        var a, b = 1, seen = [];

        let a = &b;
        let a += 2;
        let seen[] = b;
        let a++;
        let seen[] = b;
        let a .= "x";
        let seen[] = b;
        let a = [b];
        let seen[] = b;
        let a[] = "last";

        return [seen, a, b];
    }

    public function typedLocals()
    {
        var a, b;
        int i = 1;
        string s = "s";

        let a = &i;
        let b = &s;
        let a = 5;
        let b .= "x";

        return [i + 1, s . "y"];
    }

    public function parameters(array list, string text, value)
    {
        var a, b, c;

        let a = &list;
        let b = &text;
        let c = &value;
        let a[] = 2;
        let b .= "x";
        let c = 3;

        return [list, text, value];
    }

    public function inBranch(bool flag)
    {
        var a = 0, b = 1;

        if flag {
            let a = &b;
        }
        let a = 3;

        return [a, b];
    }

    public function unsets()
    {
        var a, b = 1;

        let a = &b;
        unset a;
        let a = 2;

        return [a, b];
    }

    public function elements(array list)
    {
        var a, copy;

        let a = &list[0];
        let a = 5;
        let copy = list;
        let copy[0] = 6;
        let copy[1] = 7;

        return [a, list, copy];
    }

    public function createsElements()
    {
        var a, b = [];

        let a = &b["x"]["y"];
        let a[] = 1;

        return b;
    }

    public function path(array keys, value)
    {
        var node, root = [], key;

        let node = &root;
        for key in keys {
            let node = &node[key];
        }
        let node = value;
        unset node;

        return root;
    }

    public function tree(array rows)
    {
        var row, id, nodes = [], roots = [];

        for row in rows {
            let id = row["id"];
            let nodes[id]["name"] = row["name"];
            if row["parent"] {
                let nodes[row["parent"]]["children"][] = &nodes[id];
            } else {
                let roots[] = &nodes[id];
            }
        }

        return roots;
    }

    public function inLoop(array list)
    {
        var a, i;

        for i in range(0, 2) {
            let a = &list[i];
            let a = a * 2;
        }
        unset a;

        return list;
    }

    public function toElements()
    {
        var a = 1, b = [], k = "k";

        let b[k] = &a;
        let b["n"]["m"] = &a;
        let b[] = &a;
        let b["n"][] = &a;
        let b[7] = &a;
        let a = 5;

        return b;
    }

    public function replacesElement(array list)
    {
        var a = 1, old;

        let old = &list["k"];
        let list["k"] = &a;
        let a = 5;

        return [old, list];
    }

    public function literal()
    {
        var a = 1, b = 2, k = "k", c = [3], list;

        let list = [&a, "b": &b, k: &c[0], 7: &this->value, "in": [&a], "new": &c["new"]];
        let a = "a";
        let b = "b";
        let c[0] = "c";
        let this->value = "v";
        let list["new"] = "n";

        return [list, c];
    }

    public function callsWithLiteral(f)
    {
        var a = 1, b = [2];

        call_user_func_array(f, [&a, &b[0]]);

        return [a, b];
    }

    public function property()
    {
        var a, copy;

        let a = &this->items;
        let a[] = 2;
        let copy = this->items;
        let a = 3;

        return [copy, this->items];
    }

    public function toProperties(&x)
    {
        let this->value = &x;
        let this->items["k"] = &x;
        let this->items["n"]["m"] = &x;
        let this->items[] = &x;
        let this->items["n"][] = &x;
        let x = 5;

        return [this->value, this->items];
    }

    public function propertyByName(string name, value)
    {
        var a, b;

        let a = &this->{name};
        let a = value;
        let b = [this->{name}];
        let this->{name} = &b;
        let b[] = 1;

        return [a, b, this->{name}];
    }

    public function propertyByLiteralName()
    {
        var a = 2;

        let this->{"value"} = &a;
        let a = 3;

        return this->value;
    }

    public function staticProperty()
    {
        var a, b = 2, seen;

        let a = &self::shared;
        let a[] = 2;
        let seen = self::shared;
        let self::shared["k"] = &b;
        let self::shared[] = &b;
        let self::shared["n"]["m"] = &b;
        let b = 3;
        let seen = [seen, self::shared];
        let self::shared = &b;
        let b = 4;

        return [seen, a, self::shared];
    }

    public function objectProperty(o, value)
    {
        var a;

        let a = &o->child->value;
        let a = value;

        return o;
    }

    public function toObjectProperty(o)
    {
        var a = 1;

        let o->child->value = &a;
        let a = 2;

        return o;
    }

    public function betweenProperties()
    {
        let this->value = &this->items;
        let this->value[] = 2;

        return this->items;
    }

    public function typedProperty(value)
    {
        var a;

        let a = &this->total;
        let a = value;

        return this->total;
    }

    public function toTypedProperty(value, next)
    {
        var a;

        let a = value;
        let this->total = &a;
        let a = next;

        return [a, this->total];
    }

    public function typedStaticProperty(value)
    {
        var a;

        let a = &self::count;
        let a = value;

        return self::count;
    }

    public function toTypedStaticProperty(value, next)
    {
        var a;

        let a = value;
        let self::count = &a;
        let a = next;

        return [a, self::count];
    }

    public function take(o, string name, value)
    {
        var a;

        let a = &o->{name};
        let a = value;

        return a;
    }

    public function takeInt(o, value)
    {
        var a;

        let a = &o->integer;
        let a = value;

        return a;
    }

    public function takesOffsetOfProperty(o)
    {
        var a;

        let a = &o->nullable["k"];
        let a = 1;

        return o;
    }

    public function bind(o, string name, value, next)
    {
        var a;

        let a = value;
        let o->{name} = &a;
        let a = next;

        return a;
    }

    public function bindsToBoth(o, value)
    {
        var a;

        let a = value;
        let o->integer = &a;
        let o->text = &a;

        return a;
    }

    public function bindsOffsetOfProperty(o)
    {
        var a = 1;

        let o->nullable["k"] = &a;

        return o;
    }

    public function survivesTheObject(o)
    {
        var a;

        let a = &o->integer;
        let o = null;
        let a = "abc";

        return a;
    }

    public function takeElement(container, key, value)
    {
        var a;

        let a = &container[key];
        let a = value;

        return [a, container];
    }

    public function bindElement(container, key)
    {
        var a = 1;

        let container[key] = &a;
        let a = 2;

        return container;
    }

    public function appendElement(container)
    {
        var a = 1;

        let container[] = &a;
        let a = 2;

        return container;
    }

    public function order()
    {
        var a = ["x": 1], b = [];

        let b[this->logged("target")] = &a[this->logged("source")];
        let this->items[this->logged("property")] = &b[this->logged("element")];

        return this->log;
    }

    private function logged(string what)
    {
        let this->log[] = what;

        return what;
    }

    public function destroysOldValue(object old, f)
    {
        var a, b = 1;

        let a = old;
        let old = null;
        let a = &b;
        {f}("bound");
        let a = 2;

        return b;
    }

    public function captured()
    {
        var a, b = 1, f;

        let a = &b;
        let f = function () use (&a) {
            let a++;
        };
        {f}();

        return [a, b];
    }

    public function staticVariable()
    {
        static calls = 0;
        var a;

        let a = &calls;
        let a++;

        return calls;
    }

    public function caught(o)
    {
        var a, message = null, e;

        try {
            let a = &o->integer;
            let a = "abc";
        } catch \TypeError, e {
            let message = e->getMessage();
        }
        let a = 7;

        return [message, o];
    }

    public function borrowedRead(array list)
    {
        var a, b, c;

        let a = &list["k"];
        let b = list["k"];
        let c = &this->items;
        let a = "new " . a;
        let c = b;

        return [a, b, this->items];
    }

    public function superglobals(var other)
    {
        var copy, bound = 1, taken, v;
        let copy = _GET;

        let _GET["bound"] = &bound;
        let _GET["deep"]["bound"] = &bound;
        let taken = &_GET["taken"];
        let _POST["taken"] = &taken;
        let bound = 2, taken = 3;
        this->give(_GET["given"], other);
        settype(_GET["int"], "string");
        for &v in _GET["list"] {
            let v = v * 2;
        }

        return [copy, _GET, _POST];
    }

    private function give(var &x, value)
    {
        let x = value;
    }
}
