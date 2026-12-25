namespace Stub;

/**
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
interface Issue1824Interface
{
    const FROM = "interface";

    public function viaInterface(string p = self::FROM . "!", var z = 9);
}
