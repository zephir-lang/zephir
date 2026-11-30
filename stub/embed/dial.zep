namespace Stub\Embed;

class Dial implements GaugeInterface
{
    protected readings = 0;

    public function count() -> int
    {
        return this->readings;
    }

    public function measure(string label, int step = 1) -> int
    {
        let this->readings += step;

        return this->readings;
    }

    public function describe() -> string
    {
        return "dial";
    }

    public function copy() -> <\Zephir\Test\Fixture\Embed\Gauge>
    {
        return this;
    }

    public function reset() -> void
    {
        let this->readings = 0;
    }
}
