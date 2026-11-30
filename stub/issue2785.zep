namespace Stub;

/**
 * A generator body runs in the class it was called on, as PHP runs it:
 * `static`, get_called_class(), `$this` and the arguments are those of the
 * call that created the generator, never those of the code that iterates it.
 *
 * Exercised by tests/Extension/Issue2785Test.php.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2785
 */
class Issue2785
{
    public static function name() -> string
    {
        return "Issue2785";
    }

    public function label() -> string
    {
        return "label:" . get_class(this);
    }

    public static function names()
    {
        yield static::name();
        yield get_called_class();
        yield static::class;
        yield get_class(new static());
    }

    public function labels()
    {
        yield static::name();
        yield self::label();
        yield static::label();
    }

    public static function arguments(var a, var b = null)
    {
        yield func_num_args();
        yield func_get_args();
        yield func_get_arg(0);
    }

    public static function failing(var callback)
    {
        yield 1;
        {callback}();
        yield 2;
    }

    public static function collect(var gen) -> array
    {
        var value, values = [];

        for value in gen {
            let values[] = value;
        }

        return values;
    }
}
