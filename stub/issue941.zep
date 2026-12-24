
namespace Stub;

/**
 * Static variables. Every method has a twin in Issue941Mirror, the same code
 * in plain PHP.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/941
 */
class Issue941
{
	const LIMIT = 40;

	public name = "obj";

	public function issue()
	{
		static somevar;

		let somevar = "static var";

		return somevar;
	}

	public function counter()
	{
		static n = 0;

		let n++;

		return n;
	}

	public static function staticCounter()
	{
		static n = 0;

		let n++;

		return n;
	}

	public function sameNameElsewhere()
	{
		static n = 50;

		let n--;

		return n;
	}

	public function withoutValue(var value)
	{
		static last;
		var before;

		let before = last;
		let last = value;

		return before;
	}

	public function several()
	{
		static a = 1, b = "x", c;

		let a += 1;
		let b .= "y";
		let c[] = a;

		return [a, b, c];
	}

	public function literals()
	{
		static i = 3, d = 1.5, t = true, s = "s", nothing = null, list = [1, "k": "v"], limit = self::LIMIT;
		var before;

		let before = [i, d, t, s, nothing, list, limit];
		let i = "changed", d = null, t = [], s = 4.5, nothing = 1, list = "list", limit = false;

		return before;
	}

	public function arithmetic()
	{
		static x = 10;

		let x -= 3;
		let x *= 2;
		let x /= 4;
		let x = x + 1;

		return x;
	}

	public function concat(string part)
	{
		static text = "";

		let text .= part;
		let text = text . "|";

		return text;
	}

	public function appendTo(var key, var value)
	{
		static items = [];

		let items[key] = value;
		let items[] = value;

		return items;
	}

	public function nested(string key)
	{
		static items = ["a": ["b": 1]];

		let items["a"]["b"] += 1;
		let items["a"][key] = key;

		return items;
	}

	public function unsetOffset()
	{
		static items = ["a": 1, "b": ["c": 2, "d": 3]];
		var before;

		let before = items;
		unset items["a"];
		unset items["b"]["c"];

		return before;
	}

	public function shareThenWrite()
	{
		static items = [];
		var copy;

		let items[] = count(items);
		let copy = items;
		let copy[] = "copy";

		return [items, copy];
	}

	public function sameObject()
	{
		static o = null;

		if o === null {
			let o = new \stdClass();
			let o->hits = 0;
		}

		let o->hits = o->hits + 1;

		return o;
	}

	public function objectOfAnotherClass(var next)
	{
		static o = null;
		var result = null;

		if o === null {
			let o = new \SplStack();
		} else {
			let result = o->getArrayCopy();
		}

		let o = next;

		return result;
	}

	public function neverUsed()
	{
		static unused, alsoUnused = 1;

		return "ok";
	}

	public function fetchInto(array source)
	{
		static found = "none";
		var before;

		let before = found;

		if fetch found, source["key"] {
			return [before, true];
		}

		return [before, false];
	}

	public function loopVariable(array source)
	{
		static last = "none";
		var before;

		let before = last;

		for last in source {
		}

		return before;
	}

	public function destructure(array pair)
	{
		static x = 0, y = 0;
		var before;

		let before = [x, y];
		let [x, y] = pair;

		return before;
	}

	public function referenceArgument(string subject)
	{
		static matches = [];
		var before;

		let before = matches;
		preg_match("/[a-z]+/", subject, matches);

		return before;
	}

	public function sorted(var value)
	{
		static list = [];

		let list[] = value;
		sort(list);

		return list;
	}

	public function checks()
	{
		static items = [], n;
		var result;

		let result = [isset items["k"], empty items, typeof n, n === null, is_array(items)];
		let items["k"] = 1;
		let n = new self();

		return result;
	}

	public function recursive(int depth)
	{
		static n = 0;

		let n++;

		if depth > 0 {
			this->recursive(depth - 1);
		}

		return n;
	}

	public function inLoop()
	{
		var i, seen = [];

		for i in range(1, 3) {
			static n = 10;

			let n += i;
			let seen[] = n;
		}

		return seen;
	}

	public function inIf(bool flag)
	{
		if flag {
			static n = 1;

			let n++;

			return n;
		} else {
			var n = "plain";

			return n;
		}
	}

	public function inSwitch(int which)
	{
		switch which {
			case 1:
				static a = "a";
				let a .= "1";
				return a;
			case 2:
				static b = "b";
				let b .= "2";
				return b;
		}

		return "none";
	}

	public function inTry(bool fail)
	{
		var e;

		try {
			static n = 0;

			let n++;

			if fail {
				throw new \Exception("failed at " . n);
			}

			return n;
		} catch \Exception, e {
			return e->getMessage();
		}
	}

	public function runTimeValue(string text)
	{
		static length = strlen(text);

		return length;
	}

	public function dependentValues()
	{
		static a = 1, b = a + 1;

		let a++, b++;

		return [a, b];
	}

	public function objectValue()
	{
		static list = new \ArrayObject([1]);

		list->append(2);

		return list->count();
	}

	public function throwingValue(bool fail)
	{
		static x = this->failIf(fail);

		return x;
	}

	public function recursiveValue(int depth)
	{
		static x = depth > 0 ? this->recursiveValue(depth - 1) + 1 : 100;

		return x;
	}

	public function failIf(bool fail)
	{
		if fail {
			throw new \Exception("no value yet");
		}

		return 7;
	}

	public function captureValue()
	{
		static n = 1;

		let n++;

		return function () use (n) {
			let n = n * 10;

			return n;
		};
	}

	public function captureReference()
	{
		static n = 0;

		return function () use (&n) {
			let n++;

			return n;
		};
	}

	public function closure()
	{
		return function () {
			static n = 0;

			let n++;

			return n;
		};
	}

	public function closureWithCapture(var step)
	{
		return function () use (step) {
			static n = 0, seen = [];

			let n += step;
			let seen[] = n;

			return seen;
		};
	}

	public function closureWithThis()
	{
		return function (string part) {
			static text = "";

			let text .= part;

			return this->name . text;
		};
	}

	public function closureWithoutValue()
	{
		return function (var value) {
			static last;
			var before;

			let before = last;
			let last = value;

			return before;
		};
	}

	public static function closureInStatic()
	{
		return function () {
			static n = 5;

			let n++;

			return n;
		};
	}

	public function nestedClosures()
	{
		return function () {
			static outer = 0;

			let outer++;

			return [outer, function () {
				static inner = 100;

				let inner++;

				return inner;
			}];
		};
	}

	public function callback(array items)
	{
		return array_map(function (var x) {
			static sum = 0;

			let sum += x;

			return sum;
		}, items);
	}

	public function ownReference()
	{
		var items = [];

		return function (var value) use (&items) {
			let items[] = value;

			return count(items);
		};
	}

	public function generator()
	{
		static n = 0;

		let n++;
		yield n;

		let n++;
		yield n;
	}

	public function generatorDeclaresLate()
	{
		yield "first";

		static n = 0;

		let n += 10;
		yield n;
	}

	public function generatorReference()
	{
		var x = 0, bump;

		let bump = function () use (&x) {
			let x++;
		};

		yield x;

		call_user_func(bump);
		yield x;

		let x = 10;
		call_user_func(bump);
		yield x;
	}

	public function throughInternal()
	{
		return this->hidden();
	}

	internal function hidden()
	{
		static n = 0;

		let n++;

		return n;
	}

	public function __toString()
	{
		static n = 0;

		let n++;

		return "string " . n;
	}
}
