/**
 * In a trait `self` is the class that uses the trait, which is only known at
 * run time when that class is a PHP class.
 *
 * @see https://github.com/zephir-lang/zephir/issues/822
 */

namespace Stub;

trait Issue822Trait
{
    public function isSelf(var value) -> bool
    {
        return value instanceof self;
    }

    public function closureIsSelf()
    {
        return function (value) {
            return value instanceof self;
        };
    }
}
