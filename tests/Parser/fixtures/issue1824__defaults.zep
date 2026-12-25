namespace Test;

class Issue1824Defaults
{
	public function run(
		int a = 1 + 2,
		int b = self::A | self::B,
		string c = "a" . "b",
		var d = self::A ? 1 : 2,
		var e = self::ARR["k"] ?? "x",
		array f = [self::A | 1, "k": -1],
		var g = (1 + 2) * 3,
		int h = -1,
		var i = null
	) {
		return function (int j = 1 + 2, var k = self::A) {
		};
	}
}
