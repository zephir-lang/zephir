namespace Stub;

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2804
 *
 * Calls the compiler optimizes, each run with the arguments PHP would get:
 * preg_match() and preg_match_all() with any value, json_encode() and
 * json_decode() with depth and flags, a math function of a call, and
 * functions given more arguments than they take.
 */
class Issue2804
{
	public function match(var pattern, var subject)
	{
		return preg_match(pattern, subject);
	}

	public function matchCaptures(var pattern, var subject)
	{
		var matches = "untouched", result;

		let result = preg_match(pattern, subject, matches);

		return [result, matches];
	}

	public function matchFlags(var pattern, var subject, var flags)
	{
		var matches = "untouched", result;

		let result = preg_match(pattern, subject, matches, flags);

		return [result, matches];
	}

	public function matchOffset(var pattern, var subject, var flags, var offset)
	{
		var matches = "untouched", result;

		let result = preg_match(pattern, subject, matches, flags, offset);

		return [result, matches];
	}

	public function matchAll(var pattern, var subject, var flags)
	{
		var matches = "untouched", result;

		let result = preg_match_all(pattern, subject, matches, flags);

		return [result, matches];
	}

	public function matchAllSetOrder(var subject)
	{
		var matches = "untouched", result;

		let result = preg_match_all("/(a)(b)?/", subject, matches, 2);

		return [result, matches];
	}

	public function matchLiteral(var subject)
	{
		var matches = "untouched", result;

		let result = preg_match("/^issue(\\d+)$/", subject, matches);

		return [result, matches];
	}

	public function countLiteral(var items) -> int
	{
		var item;
		int n = 0;

		for item in items {
			if preg_match("/^[a-z]+$/", item) {
				let n++;
			}
		}

		return n;
	}

	/**
	 * The statement after a throwing preg_match() must not run.
	 */
	public function stopsAfterThrow(var pattern, var subject)
	{
		var result;

		let result = preg_match(pattern, subject);
		echo "reached";

		return result;
	}

	/**
	 * Inside a try the throw jumps to the catch.
	 */
	public function catchesInTry(var pattern, var subject)
	{
		var result, e;

		try {
			let result = preg_match(pattern, subject);
			echo "reached";

			return result;
		} catch \TypeError|\ValueError, e {
			return get_class(e);
		}
	}

	public function jsonDecode(var json, var assoc, var depth, var flags)
	{
		var decoded;

		let decoded = json_decode(json, assoc, depth, flags);

		return [decoded, json_last_error()];
	}

	public function jsonDecodeOne(var json)
	{
		var decoded;

		let decoded = json_decode(json);

		return [decoded, json_last_error()];
	}

	public function jsonEncode(var value, var flags, var depth)
	{
		var encoded;

		let encoded = json_encode(value, flags, depth);

		return [encoded, json_last_error()];
	}

	public function jsonEncodeOne(var value)
	{
		var encoded;

		let encoded = json_encode(value);

		return [encoded, json_last_error()];
	}

	public function sqrtOfIntval(var value) -> double
	{
		return sqrt(intval(value));
	}

	public function microtimeExtra(var a, var b)
	{
		return microtime(a, b);
	}

	public function roundExtra(var a, var b, var c, var d)
	{
		return round(a, b, c, d);
	}

	public function strposExtra(var a, var b, var c, var d)
	{
		return strpos(a, b, c, d);
	}

	public function explodeExtra(var a, var b, var c, var d)
	{
		return explode(a, b, c, d);
	}

	public function classExistsExtra(var a, var b, var c)
	{
		return class_exists(a, b, c);
	}

	public function interfaceExistsExtra(var a, var b, var c)
	{
		return interface_exists(a, b, c);
	}
}
