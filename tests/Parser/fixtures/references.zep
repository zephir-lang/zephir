namespace Stub;

function &counter(&step, var &total, array &items, <Holder> &holder = null, &...rest)
{
    return total;
}

interface HolderInterface
{
    public function &items(string name) -> array;
}

class Holder
{
    public static function &shared()
    {
        return self::pool["a"];
    }

    public function assign(var a)
    {
        var b, k, v, c;

        let b = &a;
        let b = &a["k"][1];
        let this->b = &a;
        let this->{"b"} = &a;
        let this->list["k"] = &a;
        let this->list[] = &a;
        let self::pool = &a;
        let self::pool["k"] = &a;
        let b = &this->items("x");
        let b = [&a, "k": &a->p, 1: a];

        for &v in a {
            let v = 1;
        }
        for k, &v in this->items("x") {
            let v = k & 1;
        }

        this->go(&a, b & 1, name: &a->p);
        {b}(&a[0]);

        let c = function &(&x) use (&a) {
            return x;
        };

        return c;
    }
}
