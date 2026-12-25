namespace Stub;

/**
 * `self` and `__CLASS__` in the default of a parameter name the class that uses
 * the trait: a Zephir one compiles a copy of the method, a PHP one runs it.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
trait Issue1824Trait
{
    public function user(string p = self::class . "!", var c = __CLASS__, var t = __TRAIT__, var z = 9)
    {
        return [p, c, t, z];
    }

    public function inTrait(string p = \DateTimeInterface::ATOM . "!", var m = __METHOD__, var z = 9)
    {
        return [p, m, z];
    }
}
