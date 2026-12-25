namespace Stubs;

use Stubs\Events\ManagerInterface;

/**
 * Constant expressions as the default of a parameter keep the constants they
 * name, and the parentheses they need.
 */
class Issue_1824
{
    const A = 1;
    const B = 2;
    const ARR = ["k": 1];

    public function run(
        int a = 1 + 2,
        int b = self::A | self::B,
        string c = "it's" . " here",
        var d = (self::A ? self::B : 3) ?? 4,
        var e = self::ARR["none"] ?? "x",
        array f = [self::A, "k": 1 + 1],
        int g = (self::A + self::B) * 2,
        int h = \PDO::PARAM_STR | self::A,
        string i = ManagerInterface::class . "!",
        var j = PHP_VERSION
    ) -> void
    {
    }
}
