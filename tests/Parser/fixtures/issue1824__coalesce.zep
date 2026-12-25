namespace Stub;

class Coalesce
{
    const FOLDED = null ?? "a";

    protected p = self::FOLDED ?? 1;

    public function run(var a, var b)
    {
        var c;

        let c = a["x"] ?? b->y ?? self::p ?? 1;
        let c ??= a ?? b ? 1 : 2,
            a["k"][b] ??= c . "x" ?? b,
            b->y ??= 1,
            this->p["k"] ??= [a ?? 1],
            self::p ??= a ?: b ?? c;

        if a ?? b {
            return c ??
                a;
        }

        return (a ?? b) ?? c;
    }
}
