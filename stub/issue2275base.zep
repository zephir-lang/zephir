namespace Stub;

/**
 * @link https://github.com/zephir-lang/zephir/issues/2275
 */
class Issue2275Base
{
	public static function visible() -> string
	{
		return "base";
	}

	public function baseCallable(callable a)
	{
		return a;
	}
}
