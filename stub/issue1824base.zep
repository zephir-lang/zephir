namespace Stub;

/**
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
class Issue1824Base
{
    const UP = 7;

    public static function inherited(int p = self::UP * 2, var z = 9)
    {
        return [p, z];
    }
}
