
namespace Stub;

/**
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
interface Issue609ReturnInterface
{
    public function &property();

    public function &typedReturn() -> int;
}
