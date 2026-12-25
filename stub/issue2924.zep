namespace Stub;

/**
 * Assignments to a catch variable that nothing has assigned before the `try`,
 * and catch variables that are something else than a plain local.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2924
 */
class Issue2924
{
    public str = null;

    public function fail(var fails)
    {
        if fails {
            throw new \RuntimeException(str_repeat("m", 40));
        }

        return str_repeat("v", 40);
    }

    public function nothing(var fails) -> array
    {
        var e, r = [];

        try {
            let r[] = this->fail(fails);
        } catch \Exception, e {
            let r[] = e->getMessage();
        }
        let e = null;

        return [r, e];
    }

    public function values(var fails) -> array
    {
        var a, b, c, d, f, g, h, r = [];

        let this->str = str_repeat("p", 40);
        try {
            this->fail(fails);
        } catch \Exception, a {
            let r[] = a->getMessage();
        }
        let a = [str_repeat("a", 40)];
        try {
            this->fail(fails);
        } catch \Exception, b {
            let r[] = b->getMessage();
        }
        let b = this->str . "b";
        try {
            this->fail(fails);
        } catch \Exception, c {
            let r[] = c->getMessage();
        }
        let c = a[0];
        try {
            this->fail(fails);
        } catch \Exception, d {
            let r[] = d->getMessage();
        }
        let d = this->str;
        try {
            this->fail(fails);
        } catch \Exception, f {
            let r[] = f->getMessage();
        }
        let f = new \ArrayObject([str_repeat("f", 40)]);
        try {
            this->fail(fails);
        } catch \Exception, g {
            let r[] = g->getMessage();
        }
        let g = this->fail(false);
        try {
            this->fail(fails);
        } catch \Exception, h {
            let r[] = h->getMessage();
        }
        let h = "literal";

        return [r, a, b, c, d, f->count(), g, h];
    }

    public function fetched(var fails) -> array
    {
        var e, i, r = [], a;

        let a = ["k": str_repeat("k", 40)];
        try {
            this->fail(fails);
        } catch \Exception, e {
            let r[] = e->getMessage();
        }
        if fetch e, a["k"] {
            let r[] = e;
        }
        try {
            this->fail(fails);
        } catch \Exception, i {
            let r[] = i->getMessage();
        }
        for i in a {
            let r[] = i;
        }

        return [r, e];
    }

    public function insideCatch(var fails) -> array
    {
        var e, f, g, r = [];

        try {
            this->fail(fails);
        } catch \Exception, e {
            let e = [e->getMessage()];
            let r[] = e;
        }
        try {
            this->fail(fails);
        } catch \Exception, f {
            let f = f->getMessage();
            let r[] = f;
        }
        try {
            this->fail(fails);
        } catch \Exception, g {
            let g = null;
            let r[] = g;
        }

        return r;
    }

    public function twice(var fails) -> array
    {
        var e, r = [];

        try {
            this->fail(fails);
        } catch \LogicException, e {
            let r[] = "logic";
        } catch \RuntimeException, e {
            let r[] = e->getMessage();
        }
        let e = [str_repeat("e", 40)];
        let r[] = e;
        try {
            this->fail(fails);
        } catch \LogicException|\RuntimeException, e {
            let r[] = e->getMessage();
        }
        let e = this->str;
        let r[] = e;
        try {
            this->fail(fails);
        } catch \Exception {
            let r[] = "unnamed";
        }

        return [r, str_repeat("z", 40)];
    }

    public function parameter(var fails, var e) -> array
    {
        var r = [];

        try {
            this->fail(fails);
        } catch \Exception, e {
            let r[] = e->getMessage();
        }
        let r[] = this->text(e);
        try {
            this->fail(fails);
        } catch \LogicException|\RuntimeException, e {
            let e = [e->getMessage()];
        }
        let r[] = e;
        let e = str_repeat("e", 40);
        let r[] = e;

        return r;
    }

    public function byDefault(var fails, var e = null, var f = [1, 2]) -> array
    {
        try {
            this->fail(fails);
        } catch \Exception, e {
        }
        try {
            this->fail(fails);
        } catch \Exception, f {
        }

        return [this->text(e), this->text(f)];
    }

    public function nested(var fails, var e) -> array
    {
        var r = [];

        try {
            try {
                this->fail(fails);
            } catch \LogicException, e {
                let r[] = "logic";
            }
        } catch \Exception, e {
            let r[] = e->getMessage();
            try {
                throw new \LogicException(str_repeat("i", 40));
            } catch \Exception, e {
                let r[] = e->getMessage();
            }
        }
        let r[] = this->text(e);

        return r;
    }

    public function looped(var fails, var e) -> array
    {
        var i, r = [];

        for i in [false, fails, false, fails] {
            try {
                this->fail(i);
                let r[] = this->text(e);
            } catch \Exception, e {
                let r[] = e->getMessage();
            }
        }

        return r;
    }

    public function variadic(var fails, ...e) -> array
    {
        try {
            this->fail(fails);
        } catch \Exception, e {
        }

        return [this->text(e)];
    }

    public function typed(var fails, <Issue2924> e, object o, mixed m, <\ArrayObject> a) -> array
    {
        var r = [];

        try {
            this->fail(fails);
        } catch \Exception, e {
            let r[] = e->getMessage();
        }
        try {
            this->fail(fails);
        } catch \Exception, o {
            let r[] = o->getMessage();
        }
        try {
            this->fail(fails);
        } catch \Exception, m {
            let r[] = m->getMessage();
        }
        try {
            this->fail(fails);
        } catch \Exception, a {
            let r[] = a->getMessage();
        }
        let r[] = [get_class(e), get_class(o), this->text(m), get_class(a)];

        return r;
    }

    public function known(var fails) -> array
    {
        var a, b, c, x, r = [];

        let a = null;
        try {
            this->fail(fails);
        } catch \Exception, a {
        }
        if a {
            let x = a->getMessage();
            let r[] = x;
        }
        let b = new Issue2924();
        try {
            this->fail(fails);
        } catch \Exception, b {
            let r[] = b->getMessage();
        }
        let c = [1, 2];
        try {
            this->fail(fails);
        } catch \Exception, c {
            let r[] = c->getMessage();
        }
        let r[] = this->text(c);

        return r;
    }

    /**
     * Locals the compiler would keep as C numbers but for what a catch does.
     */
    public function numbers(var fails) -> array
    {
        var a, b, c, d, e, f;

        let a = 1, b = true, c = 1, d = 5, e = false, f = 3;
        try {
            this->fail(fails);
        } catch \Exception {
            let a = 2.5, b = 7, c = "failed", d = null;
        }
        try {
            this->fail(fails);
        } catch \Exception, e {
        }
        try {
            this->fail(fails);
        } catch \Exception, f {
            let f = f->getMessage();
        }

        return [a, b, c, d, this->text(e), f];
    }

    public function staticVariable(var fails)
    {
        static last;
        var before;

        let before = this->text(last);
        try {
            this->fail(fails);
        } catch \Exception, last {
        }

        return before;
    }

    public function captured(var fails) -> array
    {
        var e, v, f, r = [];

        let e = [str_repeat("e", 40)];
        let v = [str_repeat("v", 40)];
        let f = function (self, fails) use (&e, v) {
            try {
                self->fail(fails);
            } catch \Exception, e {
            }
            try {
                self->fail(fails);
            } catch \Exception, v {
            }

            return self->text(v);
        };
        let r[] = {f}(this, fails);
        let r[] = this->text(e);
        let r[] = v;
        let r[] = {f}(this, false);

        return r;
    }

    public function generated(var fails, var e)
    {
        yield 1;
        try {
            this->fail(fails);
        } catch \Exception, e {
            let e = [e->getMessage()];
        }
        yield e;
        yield 2;
        yield e;
    }

    public function byReference(var fails, var &e)
    {
        try {
            this->fail(fails);
        } catch \Exception, e {
            return e->getMessage();
        }

        return "none";
    }

    public function byReferenceLater(var fails, var &e)
    {
        try {
            this->fail(fails);
        } catch \Exception, e {
            let e = e->getMessage();
        }
        let e = [e, str_repeat("z", 40)];
    }

    public function references(var fails) -> array
    {
        var a, b, e, y, r = [];

        let a = str_repeat("a", 40);
        let r[] = this->byReference(fails, a);
        let r[] = this->text(a);
        let this->str = str_repeat("p", 40);
        let r[] = this->byReference(fails, this->str);
        let r[] = this->text(this->str);
        let b = str_repeat("b", 40);
        this->byReferenceLater(fails, b);
        let r[] = b;
        let e = str_repeat("e", 40);
        let y = &e;
        try {
            this->fail(fails);
        } catch \Exception, e {
        }
        let r[] = this->text(y);
        let e = [str_repeat("f", 40)];
        let r[] = y;

        return r;
    }

    public function text(var e)
    {
        return is_object(e) && e instanceof \Exception ? get_class(e) . ": " . e->getMessage() : e;
    }
}
