/**
 * Offset writes, appends and unsets of `this->p`, a write-context fetch of
 * it, and `isset`, `empty` and `unset` of it, all through the property's
 * inline cache slot. Issue2796Test runs each method against a PHP class
 * written the same way and expects the same results, notices and errors.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */

namespace Stub;

class Issue2796
{
    public pub = [];

    private priv = [];

    public function set(var k, var v) -> void
    {
        let this->priv[k] = v;
    }

    public function add(var v) -> void
    {
        let this->priv[] = v;
    }

    public function setNested(var k, var j, var v) -> void
    {
        let this->priv[k][j] = v;
    }

    public function addNested(var k, var v) -> void
    {
        let this->priv[k][] = v;
    }

    public function remove(var k) -> void
    {
        unset this->priv[k];
    }

    public function removeNested(var k, var j) -> void
    {
        unset this->priv[k][j];
    }

    public function concat(var k, string v) -> void
    {
        let this->priv[k] .= v;
    }

    public function shift()
    {
        return array_shift(this->priv);
    }

    public function has() -> bool
    {
        return isset this->priv;
    }

    public function isEmpty() -> bool
    {
        return empty this->priv;
    }

    public function drop() -> void
    {
        unset this->priv;
    }

    public function dropBrace() -> void
    {
        unset this->{"priv"};
    }

    public function all()
    {
        var out;

        let out = this->priv;

        return out;
    }

    /**
     * One write and one unset site, run with a changing key and value.
     */
    public function churn(int n) -> array
    {
        int i;
        var out;

        for i in range(1, n) {
            let this->priv[i] = i;
            if i > 1 {
                unset this->priv[i - 1];
            }
        }

        let out = this->priv;

        return out;
    }

    public function setPub(var k, var v) -> void
    {
        let this->pub[k] = v;
    }

    public function removePub(var k) -> void
    {
        unset this->pub[k];
    }

    public function hasPub() -> bool
    {
        return isset this->pub;
    }

    public function dropPub() -> void
    {
        unset this->pub;
    }

    public function allPub()
    {
        var out;

        let out = this->pub;

        return out;
    }
}
