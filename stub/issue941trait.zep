
namespace Stub;

trait Issue941Trait
{
	public function traitCounter()
	{
		static n = 0;

		let n++;

		return n;
	}

	public static function traitStatic()
	{
		static n = 0;

		let n++;

		return n;
	}

	public function traitGenerator()
	{
		static n = 0;

		let n++;
		yield n;

		let n++;
		yield n;
	}

	public function traitClosure()
	{
		return function () {
			static n = 0;

			let n++;

			return n;
		};
	}
}
