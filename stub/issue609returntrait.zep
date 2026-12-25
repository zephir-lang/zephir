
namespace Stub;

/**
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
trait Issue609ReturnTrait
{
    public kept = 1;

    public function &fromTrait()
    {
        return this->kept;
    }

    public function writesTraitValue(var &x)
    {
        var a;

        let a = &this->fromTrait();
        let a = x;
        let x = "written";

        return this->kept;
    }
}
