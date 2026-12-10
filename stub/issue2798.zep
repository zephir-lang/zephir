namespace Stub;

/**
 * A method that opens a memory frame allocates nothing for it, as a PHP method
 * allocates nothing for its call frame: the frame and the addresses it
 * registers live on the C stack, sized for the method's variables. A `string`
 * parameter that defaults to a literal or to null needs no frame at all.
 *
 * Each `*Usage()` method returns memory_get_usage() read inside the method,
 * so the test sees what the call holds while it runs. The test compares every
 * method with the same code in plain PHP
 * (tests/fixtures/mocks/Issue2798Mirror.php).
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2798
 */
class Issue2798
{
    /**
     * The call opens the frame.
     */
    public function frameUsage() -> int
    {
        var used;

        let used = memory_get_usage();

        return used;
    }

    /**
     * Each level holds its own frame while the next one runs.
     */
    public function nestedUsage(int depth) -> int
    {
        var used;

        if depth > 1 {
            let used = this->nestedUsage(depth - 1);

            return used;
        }

        let used = memory_get_usage();

        return used;
    }

    /**
     * More variables registered with the frame than a fixed array of 24 holds.
     */
    public function manyLocalsUsage() -> int
    {
        var a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
            a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29,
            a30, a31, used;

        let a0 = this->zero();
        let a1 = this->zero();
        let a2 = this->zero();
        let a3 = this->zero();
        let a4 = this->zero();
        let a5 = this->zero();
        let a6 = this->zero();
        let a7 = this->zero();
        let a8 = this->zero();
        let a9 = this->zero();
        let a10 = this->zero();
        let a11 = this->zero();
        let a12 = this->zero();
        let a13 = this->zero();
        let a14 = this->zero();
        let a15 = this->zero();
        let a16 = this->zero();
        let a17 = this->zero();
        let a18 = this->zero();
        let a19 = this->zero();
        let a20 = this->zero();
        let a21 = this->zero();
        let a22 = this->zero();
        let a23 = this->zero();
        let a24 = this->zero();
        let a25 = this->zero();
        let a26 = this->zero();
        let a27 = this->zero();
        let a28 = this->zero();
        let a29 = this->zero();
        let a30 = this->zero();
        let a31 = this->zero();

        let used = memory_get_usage();

        return used + a0 + a1 + a2 + a3 + a4 + a5 + a6 + a7 + a8 + a9 + a10 + a11 + a12 + a13 + a14 + a15
            + a16 + a17 + a18 + a19 + a20 + a21 + a22 + a23 + a24 + a25 + a26 + a27 + a28 + a29 + a30 + a31;
    }

    /**
     * Shaped like Phalcon's Container::setAlias(): two string parameters and a
     * call that opens the frame.
     */
    public function stringParamsUsage(string name, string alias) -> int
    {
        var used;

        if name === alias {
            return -1;
        }

        let used = memory_get_usage();

        return used;
    }

    public function defaultLiteralUsage(string text = "issue 2798 default") -> int
    {
        var used;

        let used = memory_get_usage();

        if text === "" {
            return -1;
        }

        return used;
    }

    public function defaultLiteral(string text = "issue 2798 default") -> string
    {
        return text;
    }

    public function defaultNull(string text = null)
    {
        return text;
    }

    public function defaultLiteralFramed(string text = "issue 2798 default") -> string
    {
        this->noop();

        return text;
    }

    public function defaultNullFramed(string text = null)
    {
        this->noop();

        return text;
    }

    /**
     * The first return comes before the call that opens the frame.
     */
    public function earlyReturn(string text) -> string
    {
        if text != "x" {
            return text;
        }

        this->noop();

        return text;
    }

    public function earlyReturnDefault(string text = "issue 2798 default") -> string
    {
        if text != "x" {
            return text;
        }

        this->noop();

        return text;
    }

    /**
     * Registers more variables than the compiler counted, which only C code
     * can do: the frame has to take them all and release them all.
     */
    public function observeBeyondSlots(int count) -> int
    {
        var used;

        %{
        zval extra[128];
        zend_long i;

        for (i = 0; i < count && i < 128; i++) {
            zephir_memory_observe(&extra[i]);
            ZVAL_STR(&extra[i], zend_string_init("registered beyond the slots", sizeof("registered beyond the slots") - 1, 0));
        }
        }%

        let used = memory_get_usage();

        return used;
    }

    public function zero() -> int
    {
        return 0;
    }

    public function noop() -> void
    {
    }
}
