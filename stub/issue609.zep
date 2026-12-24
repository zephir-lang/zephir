namespace Stub;

/**
 * Parameters taken by reference, `&x`, and arguments passed to them.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
class Issue609
{
    public items = [1];

    public count = 1;

    public static shared = [1];

    public function assign(var &x, var value)
    {
        let x = value;
    }

    public function append(array &x, var value)
    {
        let x[] = value;
    }

    public function path(var &x, var value)
    {
        let x["a"]["b"] = value;
        let x["a"]["list"][] = value;
        unset x["gone"];
    }

    public function increment(int &x, int by = 1) -> int
    {
        let x += by;
        let x++;

        return x;
    }

    public function addOne(var &x)
    {
        let x++;
    }

    public function decrement(var &x)
    {
        let x--;
    }

    public function concat(string &x, var value)
    {
        let x .= value;
        let x .= x;
    }

    public function arithmetic(var &x)
    {
        let x *= 6;
        let x -= 2;
        let x /= 2;
        let x %= 7;
    }

    public function bits(var &x)
    {
        let x |= 6;
        let x &= 13;
        let x ^= 1;
        let x <<= 2;
        let x >>= 1;
    }

    public function read(var &x)
    {
        return x;
    }

    public function isEmpty(var &x) -> bool
    {
        return empty x;
    }

    public function withDefault(var &x = null, array &rest = [])
    {
        if x === null {
            let x = "default";
        }
        let rest[] = x;

        return [x, rest];
    }

    public function typed(double &x, bool &y, <\ArrayObject> &z = null)
    {
        return [x, y, z];
    }

    public function union(int | string &x)
    {
        let x = x . "!";
    }

    public function nullable(<\ArrayObject> &z = null)
    {
        let z = new \ArrayObject([1]);
    }

    public function callableParameter(callable &x)
    {
        let x = {x}("0", 1, 2);
    }

    public function callableOptional(callable &x = null) -> bool
    {
        return x === null;
    }

    public function objectParameter(object &x)
    {
        let x = get_class(x);
    }

    public function objectOptional(object &x = null)
    {
        let x = x === null ? new \ArrayObject([1]) : null;
    }

    public function mixedParameter(mixed &x = 5)
    {
        let x = [x];

        return x;
    }

    public function resourceParameter(resource &x, resource &y = null) -> bool
    {
        let x = 1;

        return y === null;
    }

    public function callsWithCallable() -> array
    {
        var a = "str_repeat", b;

        let b = [this, "hidden"];
        this->callableParameter(a);
        this->callableParameter(b);

        return [a, b];
    }

    private function hidden(var a) -> string
    {
        return "hidden " . a;
    }

    public function variadic(var first, var &...rest)
    {
        let rest[0] = first;
        let rest["new"] = 1;

        return count(rest);
    }

    public function swap(var &a, var &b)
    {
        var kept;

        let kept = a,
            a = b,
            b = kept;
    }

    public function same(var &a, var &b)
    {
        let a = [b, 1];
        let b[] = 2;
    }

    public function unsetParameter(var &x)
    {
        unset x;
        let x = "own";

        return x;
    }

    public function loops(var &k, var &v, array source)
    {
        for k, v in source {
        }
    }

    public function range(var &v)
    {
        int sum = 0;

        for v in range(1, 3) {
            let sum += (int) v;
        }

        return sum;
    }

    public function caught(var &e, var message)
    {
        try {
            throw new \Exception(message);
        } catch \Exception, e {
            return e->getMessage();
        }
    }

    public function fetched(var &x, var source, var key) -> bool
    {
        return fetch x, source[key];
    }

    public function destructured(var &a, var &b, array source)
    {
        let [a, b] = source;
    }

    public function matched(var &matches, string subject)
    {
        return preg_match("/(\\d+)/", subject, matches);
    }

    public function sorted(var &x)
    {
        sort(x);
        array_push(x, count(x));
    }

    public function captured(var &x)
    {
        return function () use (&x) {
            let x = x + 1;

            return x;
        };
    }

    public static function assignStatic(var &x, var value)
    {
        let x = value;
    }

    protected function assignProtected(var &x, var value)
    {
        let x = value;
    }

    private function assignPrivate(var &x, var value)
    {
        let x = value;
    }

    internal function assignInternal(var &x, var value)
    {
        let x = value;
    }

    internal function sortInternal(array x)
    {
        sort(x);

        return x;
    }

    private function sortPrivate(array x)
    {
        sort(x);

        return x;
    }

    /**
     * Calls to parameters the compiler knows to be references.
     */
    public function callsMethods()
    {
        var a = 1, b = 1, c = 1, d = 1, e = 1;
        int i = 1;
        string s = "s";

        this->assign(a, 2);
        this->assignProtected(b, 3);
        this->assignPrivate(c, 4);
        this->assignInternal(d, 5);
        self::assignStatic(e, 6);
        this->increment(i, 2);
        this->concat(s, "t");

        return [a, b, c, d, e, i, s];
    }

    public function callsWithWrittenOperator()
    {
        var a = 1, b = 1;

        this->assign(&a, 2);
        Issue609::assignStatic(&b, 3);

        return [a, b];
    }

    public function callsFunction()
    {
        var a = 1;

        issue609_assign(a, 2);

        return a;
    }

    public function callsConstructor()
    {
        var a = [], holder;

        let holder = new Issue609Holder(a);
        holder->add(1);
        let a[] = 2;
        holder->add(3);

        return a;
    }

    public function callsWithUndeclaredType(int n, array list)
    {
        var a = [3, 1, 2];

        this->increment(n);
        this->append(list, 1);
        sort(a);

        return [n, list, a];
    }

    public function passesProperties()
    {
        this->append(this->items, 2);
        this->append(self::shared, 2);
        this->increment(this->count);

        return [this->items, self::shared, this->count];
    }

    public function passesElements()
    {
        var a = ["k": 1, "n": ["d": [1]]];

        this->assign(a["k"], 2);
        this->append(a["n"]["d"], 2);
        this->assign(a["new"], 3);

        return a;
    }

    public function passesNamed()
    {
        var a = 1;

        this->assign(value: 2, x: a);

        return a;
    }

    public function passesOn(var &x)
    {
        this->assign(x, 7);
    }

    public function passesToValueParameter(var &x)
    {
        return [this->sortInternal(x), this->sortPrivate(x), x];
    }

    public function inLoop(array list)
    {
        var v, total = 0, out = [];

        for v in list {
            this->increment(total, v);
            let out[] = total;
        }

        return out;
    }

    public function blockLocal(var flag)
    {
        if flag {
            var inner = 1;
            this->assign(inner, 2);

            return inner;
        }

        return null;
    }

    /**
     * Calls the compiler cannot see through: `&x` passes the variable.
     */
    public function callsCallable(var callback)
    {
        var a = 1;

        {callback}(&a);

        return a;
    }

    public function callsCallableWithElement(var callback)
    {
        var a = ["k": 1];

        {callback}(&a["k"]);
        {callback}(&this->count);

        return [a, this->count];
    }

    public function callsObject(var target, var method)
    {
        var a = 1, b = 1;

        target->run(&a);
        target->{method}(&b);

        return [a, b];
    }

    public function callsOwnMethodByName(array data)
    {
        if method_exists(this, "beforeValidation") {
            this->{"beforeValidation"}(&data, null);
        }

        return data;
    }

    public function callsStaticByName(string name)
    {
        var a = 1;

        {name}::run(&a);

        return a;
    }

    public function callsMagic(var target)
    {
        var a = 1;

        target->anything(&a);
        let a = 2;

        return target->received;
    }

    /**
     * A function returning a reference gives a value to a call without `&`.
     */
    public function callsReturningReference(var target)
    {
        var a;

        let a = target->items();
        let a[] = 2;

        return [a, target->items()];
    }

    public function bindsParameter(var statement)
    {
        var a = 1;

        statement->bind(&a);
        let a = 2;

        return statement->bound();
    }

    public function bindsStatement(<\SQLite3Stmt> statement)
    {
        var a = 1, result, row;

        statement->bindParam(":a", a);
        let a = 2;
        statement->bindParam(":a", &a);
        let result = statement->execute();
        let row = result->fetchArray(SQLITE3_NUM);

        return row[0];
    }

    public function closureParameter()
    {
        return function (var &x, var value) {
            let x = value;
        };
    }

    public function optimizers()
    {
        int n = 0, m = 5;
        var a = [2, 1], matches = null, last;

        preg_replace("/a/", "b", "aaa", -1, n);
        settype(m, "string");
        let last = end(a);
        preg_match("/b/", "abc", matches);

        return [n, m, last, matches, array_pop(a), a];
    }

    public function parentheses()
    {
        int n = 5;
        var a = [2, 1], b = 1;

        sort((a));
        settype((n), "string");
        this->assign((b), 3);

        return [n, a, b];
    }

    /**
     * PHP compiles none of these.
     */
    public function values(var a)
    {
        return [end([1, 2]), similar_text("World", "Word", null), end(a ? a : [3])];
    }

    public function scans(string text)
    {
        var a = null, b = null, count;

        let count = sscanf(text, "%d %d", a, b);

        return [count, a, b];
    }
}

function issue609_assign(var &x, var value)
{
    let x = value;
}
