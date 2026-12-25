namespace Stub;

/**
 * How long a reference lives: what it is bound to for the length of a call,
 * and what is let go when the call, the condition or the statement is over.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
class Issue609Lifetime
{
    public items = [[1], [2]];

    public value = 1;

    public inner = null;

    public key = null;

    public static shared = [[1], [2]];

    public static held = null;

    public function assign(var &x, var value)
    {
        let x = value;

        return "assigned";
    }

    public function append(var &x, var value)
    {
        let x[] = value;
    }

    public function pair(var a, var b)
    {
        return [a, b];
    }

    public function three(var a, var b, var c)
    {
        return [a, b, c];
    }

    public function same(var x)
    {
        return x;
    }

    public function counts(array x)
    {
        return count(x);
    }

    public function wrap(var &x)
    {
        return [&x];
    }

    public function keep(var &x)
    {
        let this->value = &x;

        return this;
    }

    /**
     * The copy is written, which the array shows if they are tied.
     */
    private function copied(var list)
    {
        var copy;

        let copy = list;
        let copy[0][] = "copy";
        let copy[1][] = "copy";

        return [list, copy];
    }

    public function nestedElement()
    {
        var a, b;

        let a = [[[1]], [[2]]];
        this->assign(a[0][0][0], 6);
        let b = a;
        let b[0][0][0] = 8;
        let b[0][1] = 9;

        return [a, b];
    }

    public function nestedNewElement()
    {
        var a = [], b;

        this->append(a["x"]["y"]["z"], 6);
        let b = a;
        let b["x"]["y"]["z"][] = 8;

        return [a, b];
    }

    public function nestedProperty()
    {
        var copy, other;

        this->assign(this->items[0][0], 7);
        let other = clone this;
        let other->items[0][0] = "other";
        let copy = this->items;
        let copy[0][0] = "copy";

        return [this->items, copy, other->items];
    }

    public function nestedStatic()
    {
        var copy;

        this->assign(self::shared[0][0], 7);
        sort(self::shared[0]);
        let copy = self::shared;
        let copy[0][] = "copy";

        return [self::shared, copy];
    }

    public function nestedSort()
    {
        var a, b;

        let a = [[[3, 1, 2]]];
        sort(a[0][0]);
        let b = a;
        let b[0][0][0] = 8;
        let b[0][1] = 8;

        return [a, b];
    }

    public function nestedBinding()
    {
        var a, b, r;

        let a = [[1, 2]];
        let r = &a[0][0];
        let b = a;
        let b[0][0] = 8;
        let b[0][1] = 9;

        return [a, b, r];
    }

    public function nestedLoop()
    {
        var a, b, v;

        let a = [[[1, 2]]];
        for &v in a[0][0] {
            let v = v + 1;
        }
        unset v;
        let b = a;
        let b[0][0][0] = 9;

        return [a, b];
    }

    public function nestedOrder()
    {
        var a = [[[0]]];

        this->assign(a[this->logged(0)][this->logged(0)][this->logged(0)], this->logged(3));

        return [a, this->value];
    }

    private function logged(var x)
    {
        let this->value = this->value . "," . x;

        return x;
    }

    public function inLiteral()
    {
        var a = [[1], [2]];

        this->same(["k": &a[0], "n": [[&a[1]]]]);

        return this->copied(a);
    }

    public function inUserFunctionArray()
    {
        var a = [[1], [2]];

        call_user_func_array([this, "append"], [&a[1], [7]]);

        return this->copied(a);
    }

    public function inNewObject()
    {
        var a = [[1], [2]], n;

        let n = (new \ArrayObject([&a[0]]))->count();

        return [n, this->copied(a)];
    }

    public function inClosure()
    {
        var a = [[1], [2]], r, f;

        let r = &a[0];
        let f = function () use (&r) {
            return r;
        };
        let f = null;
        unset r;

        return this->copied(a);
    }

    public function inPassedClosure()
    {
        var a = [[1], [2]], r;

        let r = &a[0];
        array_map(function (var x) use (&r) {
            let r[] = x;
        }, [5, 6]);
        unset r;

        return this->copied(a);
    }

    public function inResult()
    {
        var a = [[1], [2]];

        this->wrap(a[0]);
        this->same(this->wrap(a[1]));

        return this->copied(a);
    }

    public function inReceiver()
    {
        var a = [[1], [2]];

        (new self())->keep(a[0])->same(1);

        return this->copied(a);
    }

    public function inAssigned()
    {
        var a = [[1], [2]], c = [];

        let c = [&a[0]];
        let c["x"] = [&a[1]];
        let c = null;

        return this->copied(a);
    }

    public function inLaterArgument()
    {
        var a = [[1], [2]];

        return [this->pair(this->counts([&a[0]]), this->copied(a)), a];
    }

    public function inCondition()
    {
        var a = [[1], [2]], b = null;

        if this->same(1) && this->wrap(a[0]) {
            let b = this->copied(a);
        } elseif a {
            return "none";
        }

        return b;
    }

    public function inSecondCondition()
    {
        var a = [[1], [2]], b = null;

        if !this->wrap(a[0]) {
            return "none";
        } elseif this->same(0) || this->wrap(a[1]) {
            let b = this->copied(a);
        }

        return b;
    }

    public function inLoopCondition()
    {
        var a = [[1], [2]], b = [], i = 0;

        while i < 2 && this->wrap(a[0]) {
            let b[] = this->copied(a);
            let i++;
            if i == 1 {
                continue;
            }
        }

        return b;
    }

    public function inSwitch()
    {
        var a = [[1], [2]];

        switch this->pair(1, [&a[0]])[0] {
            case this->same([&a[1], 1])[1]:
                return this->copied(a);
            default:
                return "none";
        }
    }

    public function inTernary()
    {
        var a = [[1], [2]], c;

        let c = this->same([&a[0]]) ? this->copied(a) : null;

        return c;
    }

    public function inLoopSubject()
    {
        var a = [[1], [2]], b = [], v;

        for v in this->pair(1, [[&a[0]], [2]])[1][1] {
            let b[] = this->copied(a);
        }

        return b;
    }

    public function inTry()
    {
        var a = [[1], [2]], b = null, e;

        try {
            this->pair([&a[0]], this->throws(this->wrap(a[1])));
        } catch \Exception, e {
            let b = this->copied(a);
        }

        return [b, e->getMessage()];
    }

    private function throws(var x)
    {
        throw new \Exception("thrown " . count(x));
    }

    public function results()
    {
        var a = null, b, c;

        let b = &a;
        let c = this->pair(a ?? this->same("x"), b ?: this->same("y"));
        let a = a ?? "default";
        let c[] = this->same(b) ? this->same("yes") : "no";
        let c[] = this->same("s") . b . this->same(1);

        return [a, b, c];
    }

    public function laterWrite()
    {
        var a = [1, 2];

        return [this->pair(a, this->assign(a[0], 5)), this->three(a, this->assign(a[0], 6), this->assign(a[1], 7)), a];
    }

    public function laterWriteOfInt()
    {
        var a = 1;
        int b = 1;

        return [this->pair(a, this->assign(a, 5)), this->pair(b, this->assign(b, 5))];
    }

    public function laterWriteOfArray(array a)
    {
        return [this->pair(a, sort(a)), array_merge(a, [this->assign(a[0], 5)], a)];
    }

    public function neverAssigned()
    {
        var a, b, c, d, f, v;

        let f = function (var &x) {
            let x = [5];
        };
        this->assign(a["k"], [5]);
        settype(b["m"], "string");
        {f}(&c["k"]);
        for &v in d["k"] {
            let v = 1;
        }

        return [a, b, c, d];
    }

    public function neverAssignedThenLet()
    {
        var a, b;

        this->assign(a["k"], [5]);
        let a = this->pair([1], 2);
        let b = &a["k"]["n"];
        let b = [5];

        return [a, b];
    }

    public function neverAssignedInBranch(var first)
    {
        var a, i, seen = [];

        if first {
            settype(a, "array");
        }
        for i in range(0, 2) {
            let seen[] = a;
            this->assign(a[i], i);
        }

        return [seen, a];
    }

    public function neverAssignedRead(var first)
    {
        var a;

        if first {
            settype(a, "array");
        }

        return a;
    }

    public function nullDefault(var x = null)
    {
        this->assign(x["k"], [5]);

        return x;
    }

    public function boolDefault(var x = false)
    {
        settype(x, "array");
        let x[] = 1;

        return x;
    }

    public function declaredReceiver(<Issue609Lifetime> other)
    {
        var a = 1, b = "1", c = 1;
        int d = 1;

        other->assign(a, [1]);
        other->assign(b, [2]);
        other->assign(d, "text");
        other->keep(c);
        let c = 5;

        return [a, b, d, other->value];
    }

    public function newReceiver()
    {
        var a = 1, b = 1, other;

        let other = new self();
        other->assign(a, [1]);
        let other = clone other;
        other->assign(b, [2]);

        return [a, b];
    }

    public function bindsAfterThrow(var &thrower)
    {
        var a, b = 1, e, log = [];

        let a = thrower;
        let thrower = null;
        try {
            let a = &b;
            let log[] = "missed";
        } catch \Exception, e {
            let log[] = e->getMessage();
        }
        let b = 2;

        return [log, a];
    }

    public function loopsAfterThrow(var &thrower)
    {
        var a, c = [1, 2], e, log = [];

        let a = thrower;
        let thrower = null;
        try {
            for &a in c {
                let log[] = "missed";
            }
        } catch \Exception, e {
            let log[] = e->getMessage();
        }

        return [log, c];
    }

    public function suspended(var other)
    {
        var a;

        let a = &other->reference();
        let a = "written";

        return a;
    }

    public function bindsProperty(var other, string name)
    {
        var a = 7;

        let other->{name} = &a;
        let a = 8;

        return [a, other->{name}];
    }

    public function newByName(string name)
    {
        var a = [1], b = ["k": [1]];

        (new {name}(&a))->add(2);
        (new {name}(&b["k"]))->add(3);

        return [a, b];
    }

    public function passesProperties(var o)
    {
        this->assign(o->integer, "5");
        this->assign(o->text, 6);

        return [o->integer, o->text];
    }

    public function passesWrongProperty(var o)
    {
        this->assign(o->integer, "abc");
    }

    public function bindsLocal(var o)
    {
        var a;

        let a = &o->integer;
        let a = "12";

        return [a, o->integer];
    }

    public function bindsTyped(var o)
    {
        var a = 7, b = 8;

        let o->integer = &a;
        let o->integer = &b;
        let a = "free";
        let b = "9";

        return [a, b, o->integer];
    }

    public function loopsProperties(var o)
    {
        var k, v;

        for k, &v in o {
            if k === "integer" {
                let v = "77";
            }
        }

        return o->integer;
    }

    public function concatenates(var o)
    {
        let o->integer .= "x";
    }

    public function adds(var o)
    {
        let o->integer += 1.0;
        let o->integer++;
        let o->list["k"] = 3;
        let o->list[] = 1;

        return [o->integer, o->list];
    }

    public function integers(int &...x)
    {
        return x;
    }

    public function lists(var first, array &...x)
    {
        return [first, x];
    }

    public function callables(callable &...x)
    {
        return count(x);
    }

    public function objects(object &...x)
    {
        return count(x);
    }

    public function classes(<\ArrayObject> &...x)
    {
        return count(x);
    }

    public function character(char &x)
    {
        return x;
    }

    public function characters(char &...x)
    {
        return x;
    }

    public function union(int | string &...x)
    {
        return x;
    }

    public function unionWithClass(<\ArrayObject> | int &...x)
    {
        return count(x);
    }

    /**
     * An object whose properties replaced() frees while a statement uses them.
     */
    public function prepared()
    {
        let this->inner = new self();
        let this->items = ["x": ["y": [3, 1], "z": str_repeat("z", 40)], "o": new self()];
        let this->key = str_repeat("k", 40);
        let self::shared = ["x": ["y": [3, 1]]];
        let self::held = new self();

        return this;
    }

    private function replaced(var x)
    {
        let this->inner = null;
        let this->items = ["x": ["w": str_repeat("w", 40)]];
        let this->key = null;
        let this->value = str_repeat("q", 40);
        let self::shared = ["x": ["w": str_repeat("w", 40)]];
        let self::held = null;

        return x;
    }

    private function nextKey(var x)
    {
        let this->key = null;
        let this->value = str_repeat("q", 40);

        return x;
    }

    public function offsetOfInner()
    {
        this->assign(this->inner->items[this->replaced(0)], 5);
    }

    public function offsetsOfInner()
    {
        sort(this->inner->items[0][this->replaced(0)]);
    }

    public function offsetOfInnerBound()
    {
        var r;

        let r = &this->inner->items[this->replaced(0)];
        let r = 5;
    }

    public function offsetOfInnerLoop()
    {
        var v;

        for &v in this->inner->items[0][this->replaced(0)] {
            let v = 5;
        }
    }

    public function offsetOfHeld()
    {
        this->assign(self::held->items[0][this->replaced(0)], 5);
    }

    public function offsetOfElement()
    {
        var a;

        let a = ["o": this->inner];
        this->assign(a["o"]->items[0][this->assign(a["o"], "gone")], 5);

        return a;
    }

    public function offsetOfProperty()
    {
        this->assign(this->items["x"][this->replaced("y")][0], 5);

        return this->items;
    }

    public function offsetOfShared()
    {
        this->assign(self::shared["x"][this->replaced("y")][0], 5);

        return self::shared;
    }

    public function offsetsInOrder()
    {
        this->assign(this->items[this->logged("o")]->items[this->logged(0)][this->logged(1)], 5);
        this->assign(this->itself()->items[this->logged("n")][this->logged("m")], 5);

        return [this->items, this->value];
    }

    private function itself()
    {
        this->logged("itself");

        return this;
    }

    public function offsetReadLate()
    {
        var a = [], k = "k";

        this->assign(a[k][this->assign(k, "changed")], 5);
        this->assign(this->inner->items[k . "1"][this->assign(k, "again")][k], 5);

        return [a, this->inner->items];
    }

    public function offsetsOfTypes(int i, double d, bool b)
    {
        this->assign(this->inner->items[i + 1][d * 2.0][!b], 5);
        this->assign(this->inner->items[strlen(this->key)][this->nextKey("n")], 6);

        return this->inner->items;
    }

    public function keyInCompound()
    {
        let this->items = [str_repeat("k", 40): ["y": "s"]];
        let this->items[this->key][this->nextKey("y")] .= "a";

        return this->items;
    }

    public function keyInCompoundShared()
    {
        let self::shared = [str_repeat("k", 40): ["y": "s"]];
        let self::shared[this->key][this->nextKey("y")] .= "a";

        return self::shared;
    }

    public function keyInLocal()
    {
        var a = [];

        let a[this->key][this->nextKey("y")] = "a";

        return a;
    }

    public function keyInLocalAppend()
    {
        var a = [];

        let a[this->key][this->nextKey("y")][] = "a";

        return a;
    }

    public function keyInBinding()
    {
        var a = [], b = 1;

        let a[this->key][this->nextKey("y")] = &b;
        let b = 2;

        return a;
    }

    public function keyInUnset()
    {
        let this->items = [str_repeat("k", 40): ["y": 1, "z": 2]];
        unset this->items[this->key][this->nextKey("y")];

        return this->items;
    }

    public function keyInUnsetShared()
    {
        let self::shared = [str_repeat("k", 40): ["y": 1, "z": 2]];
        unset self::shared[this->key][this->nextKey("y")];

        return self::shared;
    }

    public function offsetInUnsetProperty()
    {
        let this->items["w"] = new self();
        unset this->items[this->replacedByObject("o")]->value;

        return this->items;
    }

    private function replacedByObject(var x)
    {
        let this->items = [x: new self()];

        return x;
    }

    /**
     * Assigns, and allocates something else where the old value was.
     */
    private function swap(var &x)
    {
        var old;

        let old = str_repeat("l", 40);
        let x = "new";
        let this->value = str_repeat("q", 40);

        return old;
    }

    private function swapList(var &x)
    {
        let x = [4, 5, 6];
        let this->value = [null, null, null];

        return 2;
    }

    public function borrowedByConcat()
    {
        var a;

        let a = ["k": str_repeat("l", 40)];

        return a["k"] . this->assign(a["k"], str_repeat("m", 50));
    }

    public function borrowedByComparison()
    {
        var a;

        let a = ["k": str_repeat("l", 40)];

        return a["k"] == this->swap(a["k"]);
    }

    public function borrowedBySwitch()
    {
        var a;

        let a = ["k": str_repeat("l", 40)];
        switch a["k"] {
            case this->swap(a["k"]):
                return "first";
            case str_repeat("l", 40):
                return "second";
        }

        return a;
    }

    public function borrowedByOffset()
    {
        var a;

        let a = ["l": [str_repeat("l", 40), 1]];

        return a["l"][this->assign(a["l"], [str_repeat("l", 40), 2]) == "assigned" ? 0 : 1];
    }

    public function borrowedByIsset()
    {
        var a;

        let a = ["l": [1, 2, 3]];

        return isset(a["l"][this->swapList(a["l"])]);
    }

    public function borrowedByFunction()
    {
        var a;

        let a = ["k": str_repeat("l", 40)];

        return a["k"] . settype(a["k"], "int");
    }

    public function borrowedByConstructor()
    {
        var a;

        let a = ["k": [1]];

        return a["k"] == this->filled(new Issue609Holder(a["k"]));
    }

    private function filled(<Issue609Holder> holder)
    {
        holder->add(2);

        return [1];
    }

    public function borrowedByLocal()
    {
        var a, v, r, other;

        let other = str_repeat("q", 39);
        let a = ["k": str_repeat("l", 40)];
        let v = a["k"];
        let r = [&a["k"]];
        let r[0] = 5;
        let r[] = other . "q";

        return v;
    }

    public function borrowedPropertyByLocal()
    {
        var v, r, other;

        let other = str_repeat("q", 39);
        let this->value = str_repeat("l", 40);
        let v = this->value;
        let r = [&this->value];
        let r[0] = 5;
        let r[] = other . "q";

        return v;
    }

    public function borrowedFromLiteral()
    {
        var a, b;

        let b = str_repeat("l", 40);
        let a = ["k": &b];

        return a["k"] . this->assign(b, str_repeat("m", 50));
    }

    public function borrowedFromBinding()
    {
        var a = [], b;

        let b = str_repeat("l", 40);
        let a["k"] = &b;

        return a["k"] . this->assign(b, str_repeat("m", 50));
    }

    public function borrowedFromCast()
    {
        var a, r;

        let this->items = ["k": str_repeat("l", 40)];
        let r = &this->items["k"];
        let a = (array) this->items;

        return a["k"] . this->assign(r, str_repeat("m", 50));
    }

    public function borrowedFromParameter(array a, var &x)
    {
        return a["k"] . this->assign(x, str_repeat("m", 50));
    }

    /**
     * What is done with an element runs code that replaces the element.
     */
    public function borrowedWhileUsed(var fill, string how)
    {
        var a, x = null;

        let a = ["k": null];
        {fill}(&a["k"]);

        switch how {
            case "method":
                return a["k"]->name();
            case "implode":
                return implode(",", a["k"]);
            case "in_array":
                return in_array("y", a["k"]);
            case "switch":
                switch a["k"] {
                    case "x":
                        return "first";
                    case "old":
                        return "second";
                }
                break;
            case "offsetGet":
                return a["k"]["q"];
            case "offsetUnset":
                unset a["k"]["q"];
                break;
            case "property":
                fetch x, a["k"]->q;
                break;
            case "reference":
                let x = &a["k"]["q"];
                break;
        }

        return [x, a];
    }

    public function parameterWhileUsed(array a, string how)
    {
        switch how {
            case "method":
                return a["k"]->name();
            case "implode":
                return implode(",", a["k"]);
            case "in_array":
                return in_array("y", a["k"]);
            case "count":
                return count(a["k"]);
            case "offsetGet":
                return a["k"]["q"];
            case "concat":
                return a["k"] . a["other"];
        }
    }

    public function castWhileUsed(var x)
    {
        var a;

        let a = (array) x;

        return a["k"]->name();
    }

    public function boundWhileUsed(var fill)
    {
        var x;

        {fill}(&this->value);
        let x = &this->value["q"];

        return [x, this->value];
    }

    public function unsetWhileUsed(var fill)
    {
        {fill}(&this->value);
        unset this->value["q"];

        return this->value;
    }

    public function &referenced()
    {
        return this->items;
    }

    public function callsBack()
    {
        var x, y;

        let x = call_user_func([this, "referenced"]);
        let x[] = 5;
        let y = call_user_func_array([this, "referenced"], []);
        let y[] = 6;
        array_push(y, 7);

        return [x, y, this->items];
    }

    public function callsBackByReference()
    {
        var x;

        let x = &call_user_func([this, "referenced"]);
        let x = 5;

        return [x, this->items];
    }
}
