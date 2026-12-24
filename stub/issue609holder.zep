namespace Stub;

/**
 * Keeps a hold of what its constructor takes by reference.
 */
class Issue609Holder
{
    private closure;

    public function __construct(var &target)
    {
        let this->closure = function (var value) use (&target) {
            let target[] = value;
        };
    }

    public function add(var value)
    {
        var closure;

        let closure = this->closure;
        {closure}(value);
    }
}
