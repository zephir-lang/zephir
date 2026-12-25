
namespace Stub;

/**
 * Expressions that run code after they have read a property or an element.
 * Every method has a twin in Issue2921Mirror, the same code in plain PHP.
 *
 * `change()` replaces what `fill()` stored with strings of the same size, so
 * the memory of a freed value is reused at once and shows in the result. Every
 * method gets an object whose magic methods call `change()`.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2921
 */
class Issue2921
{
    public str = "";

    public num = "";

    public arr = [];

    public obj = null;

    public static st = "";

    public static sarr = [];

    public static sobj = null;

    protected prot = "";

    private priv = "";

    public function fill() -> void
    {
        var other;

        let this->str = str_repeat("a", 40);
        let this->num = str_repeat("0", 39) . "7";
        let this->prot = str_repeat("b", 40);
        let this->priv = str_repeat("c", 40);
        let this->arr = ["k": str_repeat("d", 40), "l": [str_repeat("e", 40), str_repeat("f", 40)], "m": 1];
        let this->obj = new self();
        let this->obj->str = str_repeat("g", 40);
        let this->obj->arr = ["k": str_repeat("h", 40), "l": [str_repeat("i", 40)]];
        let self::st = str_repeat("j", 40);
        let self::sarr = ["k": str_repeat("k", 40), "l": [str_repeat("l", 40)]];
        let other = new self();
        let other->str = str_repeat("m", 40);
        let self::sobj = other;
    }

    public function change(var result = "z")
    {
        let this->str = str_repeat("1", 40);
        let this->num = str_repeat("0", 39) . "2";
        let this->prot = str_repeat("3", 40);
        let this->priv = str_repeat("4", 40);
        let this->arr = ["k": str_repeat("5", 40), "l": [str_repeat("6", 40)]];
        let this->obj = null;
        let self::st = str_repeat("7", 40);
        let self::sarr = ["k": str_repeat("8", 40), "l": [str_repeat("9", 40)]];
        let self::sobj = null;

        return result;
    }

    public function two(var a, var b) -> array
    {
        return [a, b];
    }

    public function text(var a = null) -> string
    {
        return this->str;
    }

    public function concat(var magic) -> array
    {
        var r = [];

        this->fill();
        let r[] = this->str . this->change("z");
        this->fill();
        let r[] = "x" . this->str . this->change("z") . this->str;
        this->fill();
        let r[] = this->prot . this->priv . this->change("z");
        this->fill();
        let r[] = this->arr["k"] . this->change("z");
        this->fill();
        let r[] = self::st . this->change("z");
        this->fill();
        let r[] = this->str . (this->num . this->change("z"));
        this->fill();
        let r[] = this->str . (this->num ? this->change("z") : "n");
        this->fill();
        let r[] = this->str . magic["k"];
        this->fill();
        let r[] = this->str . magic->name;
        this->fill();
        let r[] = this->str . magic->{"name"};
        this->fill();
        let r[] = this->str . (string) magic;
        this->fill();
        let r[] = this->str . trim(magic);
        this->fill();
        let r[] = this->str . count(magic);
        this->fill();
        let r[] = this->str . isset(magic["k"]);

        return r;
    }

    public function comparison(var magic) -> array
    {
        var a, r = [];

        let a = str_repeat("a", 40);
        this->fill();
        let r[] = this->str == this->change(a);
        this->fill();
        let r[] = this->str != this->change(a);
        this->fill();
        let r[] = this->str === this->change(a);
        this->fill();
        let r[] = this->str !== this->change(a);
        this->fill();
        let r[] = this->num < this->change(5);
        this->fill();
        let r[] = this->num <= this->change(5);
        this->fill();
        let r[] = this->num > this->change(5);
        this->fill();
        let r[] = this->num >= this->change(5);
        this->fill();
        let r[] = self::st == this->change(str_repeat("j", 40));
        this->fill();
        let r[] = static::st == this->change(str_repeat("j", 40));
        this->fill();
        let r[] = this->arr["k"] == this->change(str_repeat("d", 40));
        this->fill();
        let r[] = this->str == this->change("") . a;
        this->fill();
        let r[] = this->str == !this->change("z");
        this->fill();
        let r[] = this->num == count(magic);

        return r;
    }

    public function arithmetic() -> array
    {
        var r = [];

        this->fill();
        let r[] = this->num + this->change(3);
        this->fill();
        let r[] = this->num - this->change(3);
        this->fill();
        let r[] = this->num * this->change(3);
        this->fill();
        let r[] = this->num / this->change(2);
        this->fill();
        let r[] = this->num % this->change(4);
        this->fill();
        let r[] = this->num & this->change(3);
        this->fill();
        let r[] = this->num | this->change(8);
        this->fill();
        let r[] = this->num ^ this->change(3);
        this->fill();
        let r[] = this->num << this->change(3);
        this->fill();
        let r[] = this->num >> this->change(1);
        this->fill();
        let r[] = this->num + this->change(3) * 2 - this->num;

        return r;
    }

    /**
     * An operand whose value is a C expression, read only where it is used.
     */
    public function nativeOperands(var magic) -> array
    {
        var a, r = [];

        let a = str_repeat("a", 40);
        this->fill();
        let r[] = (this->str == a) == this->change(true);
        this->fill();
        let r[] = count(this->arr) == this->change(3);
        this->fill();
        let r[] = strlen(this->str . "x") + this->change(3);
        this->fill();
        let r[] = count(magic) == this->num;
        this->fill();
        let r[] = this->two(count(this->arr), this->change("z"));
        this->fill();
        let r[] = this->two(count(magic), this->str);
        this->fill();
        let r[] = this->two(this->str == a, this->change("z"));

        return r;
    }

    public function conditions() -> array
    {
        var a, r = [];

        let a = str_repeat("a", 40);
        this->fill();
        if this->str == this->change(a) {
            let r[] = "if";
        }
        this->fill();
        while this->str == this->change(a) {
            let r[] = "while";
        }
        this->fill();
        let r[] = this->str == this->change(a) ? "yes" : "no";
        this->fill();
        let r[] = this->str == this->change(a) && this->num == this->change(2);

        return r;
    }

    public function switches() -> array
    {
        var r = [];

        this->fill();
        switch this->str {
            case this->change("z"):
                let r[] = "first";
                break;
            case str_repeat("a", 40):
                let r[] = "second";
                break;
            default:
                let r[] = "none";
        }

        this->fill();
        switch self::st {
            case this->change("z"):
                let r[] = "first";
                break;
            case str_repeat("j", 40):
                let r[] = "second";
        }

        this->fill();
        switch this->arr["k"] {
            case this->change("z"):
                let r[] = "first";
                break;
            case str_repeat("d", 40):
                let r[] = "second";
        }

        return r;
    }

    public function output(var magic) -> void
    {
        this->fill();
        echo this->str . this->change("z");
        this->fill();
        echo this->str, this->change("z"), this->str;
        this->fill();
        echo this->arr[this->change("k")];
        this->fill();
        echo this->str . magic["k"];
    }

    /**
     * The offsets run before the container is fetched.
     */
    public function offsets(var magic) -> array
    {
        var r = [], x;

        this->fill();
        let r[] = this->arr[this->change("k")];
        this->fill();
        let x = this->arr[this->change("k")];
        let r[] = x;
        this->fill();
        let r[] = this->arr["l"][this->change(0)];
        this->fill();
        let r[] = this->arr[this->change("l")][this->change(0)];
        this->fill();
        let r[] = this->arr["l"][this->change("z") == "z" ? 0 : 1];
        this->fill();
        let r[] = self::sarr[this->change("k")];
        this->fill();
        let r[] = self::sarr["l"][this->change(0)];
        this->fill();
        let r[] = this->str[this->change(0)];
        this->fill();
        let r[] = this->two(this->arr[this->change("k")], this->arr["l"][this->change(0)]);
        this->fill();
        let r[] = [this->arr[this->change("k")]: this->arr["l"][this->change(0)]];
        this->fill();
        let r[] = this->arr[magic["k"]];
        this->fill();
        let r[] = this->arr["l"][count(magic)];
        this->fill();
        let r[] = this->str . this->arr[this->change("k")];

        return r;
    }

    public function silentOffsets() -> array
    {
        var r = [], x;

        this->fill();
        let r[] = isset(this->arr[this->change("m")]);
        this->fill();
        let r[] = isset(this->arr["l"][this->change(1)]);
        this->fill();
        let r[] = isset(self::sarr["l"][this->change(0)]);
        this->fill();
        let r[] = isset(this->str[this->change(0)]);
        this->fill();
        let r[] = empty(this->arr[this->change("m")]);
        this->fill();
        let r[] = empty(this->arr["l"][this->change(0)]);
        this->fill();
        let r[] = this->arr[this->change("m")] ?? "none";
        this->fill();
        let r[] = this->arr["l"][this->change(0)] ?? "none";
        this->fill();
        if fetch x, this->arr[this->change("k")] {
            let r[] = x;
        }
        this->fill();
        if fetch x, this->arr["l"][this->change(0)] {
            let r[] = x;
        }

        return r;
    }

    public function loops() -> array
    {
        var r = [], v;

        this->fill();
        for v in this->arr[this->change("l")] {
            let r[] = v;
        }
        this->fill();
        for v in self::sarr[this->change("l")] {
            let r[] = v;
        }

        return r;
    }

    public function otherObject(var o) -> array
    {
        var r = [];

        o->fill();
        let r[] = o->arr[o->change("k")];
        o->fill();
        let r[] = o->arr["l"][o->change(0)];
        o->fill();
        let r[] = o->str . o->change("z");
        o->fill();
        let r[] = isset(o->arr[o->change("m")]);

        return r;
    }

    public function localElement() -> array
    {
        var a, r = [];

        let a = ["l": [str_repeat("l", 40)]];
        let r[] = a["l"][settype(a["l"], "int") ? 0 : 1];
        let a = ["l": str_repeat("l", 40)];
        let r[] = a["l"] . settype(a["l"], "int");
        let r[] = a;

        return r;
    }

    /**
     * An element of `p` may be a reference the caller holds as well, and
     * `callback` writes through it.
     */
    public function referenceInConcat(array p, var callback) -> string
    {
        return p["k"] . {callback}();
    }

    public function referenceInComparison(array p, var callback) -> bool
    {
        return p["k"] == {callback}();
    }

    public function referenceInSwitch(array p, var callback) -> int
    {
        switch p["k"] {
            case {callback}():
                return 1;
            case str_repeat("v", 40):
                return 2;
        }

        return 3;
    }

    public function referenceInLocal(array p, var callback) -> array
    {
        var v;

        let v = p["k"];
        {callback}();

        return [v, p];
    }

    public function referenceInCast(var p, var callback) -> string
    {
        var a;

        let a = (array) p;

        return a["k"] . {callback}();
    }

    public function referenceInOffset(array p, var callback)
    {
        return p["k"][{callback}() == "" ? 0 : 1];
    }

    public function referenceInLoop(array p, var callback) -> array
    {
        var v, r = [];

        for v in p["l"] {
            let r[] = v . {callback}();
        }

        return r;
    }

    public function hinted() -> array
    {
        var r = [];

        this->fill();
        let r[] = (<Issue2921> this->obj)->text(this->change("z"));
        this->fill();
        let r[] = (<Issue2921> self::sobj)->text(this->change("z"));
        this->fill();
        let r[] = (<Issue2921> this->obj) == this->change("z");

        return r;
    }

    public function thrown()
    {
        this->fill();

        throw new \Exception(this->str . this->change("z"));
    }

    public function returned(var magic) -> string
    {
        this->fill();

        return this->str . magic["k"];
    }

    /**
     * A key whose value is a C expression, read before its value runs.
     */
    public function nativeKeys(var magic) -> array
    {
        var a, r = [];

        let a = str_repeat("a", 40);
        this->fill();
        let r[] = [strlen(this->str . "x"): this->change("z")];
        this->fill();
        let r[] = [count(this->arr): this->change("z"), "l": this->str];
        this->fill();
        let r[] = [count(this->arr["l"]): this->change("z")];
        this->fill();
        let r[] = [(this->str == a): this->change("z")];
        this->fill();
        let r[] = [(int) this->num: this->change("z")];
        this->fill();
        let r[] = [count(this->arr): this->arr[this->change("k")]];
        this->fill();
        let r[] = ["a": 1, count(magic): count(this->arr), count(this->arr): magic["k"]];

        return r;
    }

    public function odd(int i) -> int
    {
        if i % 2 {
            throw new \Exception("odd");
        }

        return 0;
    }

    public function value()
    {
        return this->arr["l"];
    }

    /**
     * An offset that throws where the loop reuses what the read before it
     * filled, which something else still holds.
     */
    public function thrownOffsets() -> array
    {
        var i, e, a, r = [];

        this->fill();
        let a = [str_repeat("n", 40)];
        for i in [0, 1, 2, 3, 4] {
            try {
                let r[] = this->value()[this->odd(i)];
            } catch \Exception, e {
                let r[] = e->getMessage();
            }
            try {
                let r[] = this->arr["l"][this->odd(i)];
            } catch \Exception, e {
                let r[] = e->getMessage();
            }
            try {
                let r[] = a[this->odd(i)];
            } catch \Exception, e {
                let r[] = e->getMessage();
            }
        }
        let r[] = [str_repeat("y", 40), this->arr, a];

        return r;
    }

    private function thrownRead() -> array
    {
        var i, r = [];

        for i in [0, 1] {
            let r[] = this->value()[this->odd(i)];
        }

        return r;
    }

    public function thrownOut() -> array
    {
        var e, r = [];

        this->fill();
        try {
            let r = this->thrownRead();
        } catch \Exception, e {
            let r[] = e->getMessage();
        }
        let r[] = [str_repeat("y", 40), this->arr];

        return r;
    }

    /**
     * A local read into itself, with and without another holder of its value.
     */
    public function readsOfItself() -> array
    {
        var i, x, y, o, r = [], held = [];

        for i in range(0, 2) {
            let x = ["k": ["k": str_repeat("k", 40), "i": "k"], "i": "k", "o": new \ArrayObject(["k": str_repeat("o", 40)])];
            let held[] = x;
            let x = x["k"];
            let x = x["k"];
            let r[] = x;

            let x = ["k": ["k": str_repeat("m", 40), "i": "k"], "i": "k"];
            let x = x["k"];
            let x = x[x["i"]];
            let r[] = x;

            let x = ["k": [i, str_repeat("p", 40)], "i": "k"];
            let y = x;
            let x = x[x["i"]];
            let x = x[1];
            let r[] = [x, y];

            let x = this->pass(["k": str_repeat("q", 40)])["k"];
            let x = this->pass([x: x])[x];
            let r[] = x;

            let o = new \stdClass();
            let o->p = new \stdClass();
            let o->p->p = str_repeat("r", 40);
            let x = o;
            let x = x->p;
            let x = x->p;
            let r[] = x;
            let x = o;
            let o = null;
            let x = x->p;
            let x = x->{"p"};
            let r[] = x;

            let x = held[i]["o"];
            let x = x["k"];
            let r[] = x;
        }

        return [r, held[2]["k"]];
    }

    public function pass(var a)
    {
        return a;
    }
}
