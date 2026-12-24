
namespace Stub;

function &issue609_counter()
{
    static counter = 0;

    return counter;
}

/**
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
class Issue609Return implements \ArrayAccess, Issue609ReturnInterface
{
    use Issue609ReturnTrait;

    public number = 1;
    public value = 1;
    public list = null;
    public static shared = 1;

    private hidden = ["k": 1];

    public function &nothing()
    {
    }

    public function &returnsNothing()
    {
        return;
    }

    public function &literal()
    {
        return 5;
    }

    public function &itself()
    {
        return this;
    }

    public function &created()
    {
        return new \stdClass();
    }

    public function &property()
    {
        return this->number;
    }

    public function &undefined()
    {
        var x;

        return x;
    }

    public function &local()
    {
        var a;

        let a = "abc";

        return a;
    }

    public function &nativeLocal()
    {
        int a = 5;

        return a;
    }

    public function &plainResult()
    {
        return this->plain();
    }

    public function &returnedReference()
    {
        return this->property();
    }

    public function plain()
    {
        return "abc";
    }

    public function &element(a)
    {
        return this->list[a];
    }

    public function &overloaded()
    {
        var o;

        let o = new \ArrayObject(["k": 1]);

        return o["k"];
    }

    public function &ternary()
    {
        return true ? this->number : 1;
    }

    public function &parentheses()
    {
        return (this->value);
    }

    public static function &staticProperty()
    {
        return self::shared;
    }

    public function &parameter(&x)
    {
        return x;
    }

    public function &typedReturn() -> int
    {
        return this->value;
    }

    public function &throws()
    {
        throw new \Exception("x");
    }

    public function &inBranch(b)
    {
        if b {
            return this->value;
        }
    }

    public function &closure()
    {
        return function &() {
            return this->value;
        };
    }

    public function byValue()
    {
        var a;

        let a = this->property();
        let a = 99;

        return [a, this->number];
    }

    public function takes()
    {
        var a;

        let a = &this->property();
        let a = 42;

        return this->number;
    }

    public function takePlain()
    {
        var a, b = 1;

        let a = &b;
        let a = &this->plain();

        return [a, b];
    }

    public function takeForElements()
    {
        array x = [1];
        let x[0] = &this->plain();
        let x["n"] = &this->property();
        let x["n"] = 43;

        return [x, this->number];
    }

    public function takeForProperty()
    {
        var q;

        let q = &this->value;
        let this->value = &this->plain();

        return [q, this->value];
    }

    public function takeStatic()
    {
        var a;

        let a = &self::staticProperty();
        let a = 50;

        return self::shared;
    }

    public function takeForStaticProperty()
    {
        let self::shared = &this->property();
        let this->number = 51;

        return self::shared;
    }

    public function takeDynamic(string n)
    {
        var a;

        let a = &this->{n}();
        let a = 52;

        return [this->number, this->value, self::shared];
    }

    public function takeCallable(f)
    {
        var a;

        let a = &{f}();
        let a = 53;

        return a;
    }

    public function takeInvoke(f)
    {
        var a;

        let a = &f->__invoke();
        let a = 53;

        return a;
    }

    public function loops(f)
    {
        var v;

        for &v in {f}() {
            let v = v * 2;
        }
    }

    public function loopsOwn()
    {
        var v;

        let this->list = [1, 2];
        for &v in this->items() {
            let v = v * 2;
        }

        return this->list;
    }

    public function &items()
    {
        return this->list;
    }

    public function takeNested()
    {
        var a;

        let a = &this->setsAndReturns(this->property());
        let a = 60;

        return this->value;
    }

    public function &setsAndReturns(x)
    {
        var t;

        let t = &this->property();
        let t = x;

        return this->value;
    }

    public function &fromFunction(var value)
    {
        var counter;

        let counter = &issue609_counter();
        let counter = value;

        return issue609_counter();
    }

    public function &__get(string name)
    {
        return this->hidden[name];
    }

    public function &offsetGet(var offset) -> mixed
    {
        return this->hidden[offset];
    }

    public function offsetSet(var offset, var value) -> void
    {
        let this->hidden[offset] = value;
    }

    public function offsetExists(var offset) -> bool
    {
        return isset this->hidden[offset];
    }

    public function offsetUnset(var offset) -> void
    {
        unset this->hidden[offset];
    }

    public function &typedProperty(var o)
    {
        return o->integer;
    }

    public function writesTypedProperty(var o, var value)
    {
        var a;

        let a = &this->typedProperty(o);
        let a = value;

        return a;
    }

    public function assignsTypedProperty(var o, var f)
    {
        let o->integer = &{f}();

        return o;
    }

    public function survivesNesting(var f)
    {
        var a;

        let a = &this->passes({f}());
        let a = "outer";

        return [a, this->value, {f}()];
    }

    public function &passes(var x)
    {
        var a;

        let a = &this->property();
        let a = x;

        return this->value;
    }

    public function passesReference()
    {
        return [this->writes(this->property()), this->number];
    }

    public function passesPlain()
    {
        return [this->writes(this->plain()), this->number];
    }

    public function passesNested()
    {
        return [this->writes(this->writes(this->property())), this->number];
    }

    public function passesToStatic()
    {
        return [self::writesStatic(this->property()), this->number];
    }

    public function passesCallable(var f)
    {
        return this->writes({f}());
    }

    public function passesToFunctions(var value)
    {
        let this->list = value;

        return [sort(this->items()), this->list, array_pop(this->items()), this->list];
    }

    public function passesPlainToFunction()
    {
        return end(explode(",", "a,b"));
    }

    public function passesWhereAValueIsTaken(var value)
    {
        return array_multisort(array_values(value), value);
    }

    public function passesToTrait(var x)
    {
        return [this->writesTraitValue(x), x, this->kept];
    }

    public function writes(var &x)
    {
        let x = "written";

        return x;
    }

    public static function writesStatic(var &x)
    {
        let x = "written";

        return x;
    }
}
