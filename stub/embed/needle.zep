namespace Stub\Embed;

class Needle implements \Zephir\Test\Fixture\Embed\Gauge
{
    public function count() -> int
    {
        return 0;
    }

    public function measure(string label, int step = 1) -> int
    {
        return step;
    }

    public function describe() -> string
    {
        return "needle";
    }

    public function copy() -> <\Zephir\Test\Fixture\Embed\Gauge>
    {
        return this;
    }

    public function reset() -> void
    {
    }
}
