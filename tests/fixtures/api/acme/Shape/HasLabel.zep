namespace Acme\Shape;

use Acme\Label as Text;

/**
 * Something with a label.
 */
trait HasLabel
{
    const MAX_LABEL = 80;

    /**
     * @var Text|null the label itself
     */
    protected label = null;

    public function label() -> <Text> | null
    {
        return this->label;
    }
}
