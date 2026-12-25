namespace Stub;

function issue2275_check(callable a, string b)
{
	let b = b . "!";

	return [a, b];
}

function issue2275_numbers(int ...a)
{
	return a;
}

/**
 * Parameters of every type PHP checks, without the strict type mark.
 *
 * @link https://github.com/zephir-lang/zephir/issues/2275
 */
class Issue2275 extends Issue2275Base
{
	const NAME = "name";

	public static function visible() -> string
	{
		return "visible";
	}

	protected static function guarded() -> string
	{
		return "guarded";
	}

	private function hidden() -> string
	{
		return "hidden";
	}

	public function intValue(int a)
	{
		return a;
	}

	public function doubleValue(double a)
	{
		return a;
	}

	public function boolValue(bool a)
	{
		return a;
	}

	public function stringValue(string a)
	{
		return a;
	}

	public function arrayValue(array a)
	{
		return a;
	}

	public function objectValue(object a)
	{
		return a;
	}

	public function reassigned(string a)
	{
		let a = a . "!";

		return a;
	}

	public function reassignedOptional(string a = null)
	{
		if a === null {
			return "none";
		}

		let a = a . "!";

		return a;
	}

	public function reassignedDefault(string a = "text")
	{
		let a = a . "!";

		return a;
	}

	public function constantDefault(string a = self::NAME)
	{
		return a;
	}

	/** Only the PHP that runs the extension knows the default. */
	public function runTimeDefault(string a = PHP_VERSION)
	{
		let a = a . "!";

		return a;
	}

	public function captured(string a)
	{
		var add;

		let add = function () use (&a) {
			let a = a . "!";
		};
		{add}();

		return a;
	}

	public static function staticReassigned(string a)
	{
		let a = a . "!";

		return a;
	}

	public function callableValue(callable a)
	{
		return a;
	}

	public function callableReassigned(callable a)
	{
		let a = "reassigned";

		return a;
	}

	public function callableOptional(callable a = null)
	{
		return a;
	}

	public function callableOptionalReassigned(callable a = null)
	{
		if a === null {
			let a = "strlen";
		}

		return a;
	}

	public static function staticCallable(callable a)
	{
		return a;
	}

	public function objectOptional(object a = null)
	{
		return a;
	}

	public function mixedOptional(mixed a = null)
	{
		return a;
	}

	public function mixedDefault(mixed a = 5)
	{
		return a;
	}

	public function mixedRunTimeDefault(mixed a = PHP_VERSION_ID)
	{
		return a;
	}

	public function order(callable first, string second, int third = 1)
	{
		let second = second . "!";

		return [first, second, third];
	}

	public function optionals(int first = 1, callable second = null, string third = "third")
	{
		return [first, second, third];
	}

	public function inClosure(var argument, var number = 1)
	{
		var check;

		let check = function (callable a, int ...numbers) {
			return [a, numbers];
		};

		return {check}(argument, number);
	}

	public function steps(string a, callable b)
	{
		let a = a . "!";

		yield a;
		yield b;
	}

	/** From inside the class its own private method is callable. */
	public function passHidden()
	{
		return this->callableValue([this, "hidden"]);
	}

	public function passSelf()
	{
		return this->callableValue("self::guarded");
	}

	public function passToAnother(<Issue2275Base> other)
	{
		return other->baseCallable([this, "hidden"]);
	}

	public function passNumber()
	{
		return this->callableValue(5);
	}

	public function passArray()
	{
		return this->reassigned([1]);
	}

	/** A Zephir method calls like a PHP file without `strict_types`. */
	public function passInt()
	{
		return this->reassigned(5);
	}

	/** A function runs in no class, so the private method does not pass. */
	public function passToFunction(var name, var text)
	{
		return issue2275_check([this, name], text);
	}

	public function intVariadic(int ...a)
	{
		return a;
	}

	public function doubleVariadic(double ...a)
	{
		return a;
	}

	public function boolVariadic(bool ...a)
	{
		return a;
	}

	public function stringVariadic(string ...a)
	{
		return a;
	}

	public function arrayVariadic(array ...a)
	{
		return a;
	}

	public function objectVariadic(object ...a)
	{
		return a;
	}

	public function callableVariadic(callable ...a)
	{
		return a;
	}

	public function classVariadic(<Issue2275Base> ...a)
	{
		return a;
	}

	public function unionVariadic(int | string ...a)
	{
		return a;
	}

	public function nullableVariadic(<\stdClass> | double | null ...a)
	{
		return a;
	}

	public function mixedVariadic(mixed ...a)
	{
		return a;
	}

	public function charVariadic(char ...a)
	{
		return a;
	}

	public function resourceVariadic(resource ...a)
	{
		return a;
	}

	public static function staticVariadic(int ...a)
	{
		return a;
	}

	public function variadicAfterOthers(string first, int second = 2, int ...a)
	{
		return [first, second, a];
	}

	public function variadicSteps(int ...a)
	{
		var value;

		for value in a {
			yield value;
		}
	}

	public function passHiddenToVariadic()
	{
		return this->callableVariadic("strlen", [this, "hidden"]);
	}
}
