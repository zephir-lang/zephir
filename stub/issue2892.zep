namespace Stub;

/**
 * Reads and writes protected properties that UnexpectedValueException
 * inherits from Exception, its grandparent.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2892
 */
class Issue2892 extends \UnexpectedValueException
{
    public function readMessage()
    {
        return this->message;
    }

    public function readCode()
    {
        var code;

        let code = this->code;

        return code;
    }

    public function readOther(<Issue2892> other) -> array
    {
        return [other->message, other->code];
    }

    public function writeMessage(string message)
    {
        let this->message = message;

        return this->message;
    }
}
