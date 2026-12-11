namespace Stub;

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2800
 *
 * A variable holding an int combined with an int by `+`, `-`, `*`, `/` or
 * `%`, or changed by `++` or `--`, is computed inline. Every other value
 * still goes through PHP's operator. The test compares each method with the
 * same PHP code, so the inline path must give PHP's result to the bit: an
 * overflow becomes a float, `/` keeps an exact quotient an int, `%` by -1 is
 * 0 and a zero divisor throws.
 */
class Issue2800
{
	public function addOne(var a)
	{
		return a + 1;
	}

	public function subOne(var a)
	{
		return a - 1;
	}

	public function mulTwo(var a)
	{
		return a * 2;
	}

	public function oneMinus(var a)
	{
		return 1 - a;
	}

	public function minusOneTimes(var a)
	{
		return -1 * a;
	}

	public function addUint(var a)
	{
		uint b = 4;

		return a + b;
	}

	public function subUlong(var a)
	{
		ulong b = 4;

		return a - b;
	}

	public function mulChar(var a)
	{
		char c = 'a';

		return a * c;
	}

	public function charMinus(var a)
	{
		char c = 'a';

		return c - a;
	}

	public function selfOneMinus(var a)
	{
		let a = 1 - a;

		return a;
	}

	public function assignedToOther(var a)
	{
		var b;

		let b = a + 1;
		let b = b * 2;

		return [a, b];
	}

	/**
	 * Each step reads what the step before wrote, so an overflow to float in
	 * one round is what the next round computes with.
	 */
	public function compoundRounds(var a, long rounds) -> array
	{
		var results = [];
		long i = 0;

		while i < rounds {
			let a += 1;
			let results[] = a;
			let a -= 3;
			let results[] = a;
			let a *= 2;
			let results[] = a;
			let i++;
		}

		return results;
	}

	public function byReference(var a) -> array
	{
		var bump;

		let bump = function () use (&a) {
			let a = a + 1;

			return a * 2;
		};

		return [{bump}(), a];
	}

	public function divLong(var a, long b)
	{
		return a / b;
	}

	public function longDiv(long b, var a)
	{
		return b / a;
	}

	public function modLong(var a, long b)
	{
		return a % b;
	}

	public function longMod(long b, var a)
	{
		return b % a;
	}

	public function increment(var a)
	{
		let a++;

		return a;
	}

	public function decrement(var a)
	{
		let a--;

		return a;
	}
}
