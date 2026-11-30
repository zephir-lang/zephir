namespace Stub;

/**
 * @see https://github.com/zephir-lang/zephir/issues/2785
 */
class Issue2785Child extends Issue2785
{
    public static function name() -> string
    {
        return "Issue2785Child";
    }
}
