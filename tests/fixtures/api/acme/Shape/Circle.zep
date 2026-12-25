/**
 * This file is part of Acme Shapes.
 */

namespace Acme\Shape;

use Acme\Label;
use InvalidArgumentException as Invalid;

/**
 * A circle of a given radius, which
 * may carry a <label>.
 *
 * Its area is **pi** * r * r. Ask shapes@example.com for more.
 *
 * ```php
 * // @todo is part of the sample
 * $circle = new Circle(2);
 *
 * if ($circle->area() > 12) {
 *     echo $circle->label();
 * }
 * ```
 *
 * @see ShapeInterface
 * @deprecated use an ellipse
 */
#[AllowDynamicProperties]
abstract class Circle implements ShapeInterface
{
    use HasLabel;

    const BUFFER = 1024 * 8;

    /**
     * The unit, "cm" by default.
     *
     * @var string
     */
    const UNIT = "a \"unit\"\n";

    const NOTHING = null;

    const FILL = 1;

    const STROKE = self::FILL << 1;

    const COLOURS = ["fill": "red"];

    /**
     * How far it reaches.
     */
    protected float radius = 1.5 { get };

    /**
     * @var array<string, Label>|null $labels by name
     */
    protected labels;

    private static <Label> | null shared = null;

    /**
     * @var Invalid|resource|null the last error
     */
    protected error;

    public options = ["a": 1, "b": [true]];

    /**
     * Makes a circle.
     *
     * @param float $radius how far it reaches,
     *                      in units
     * @param Label|string $label
     *
     * @throws Invalid when it is negative
     */
    public function __construct(float radius, var label = null, array options = [], string unit = self::UNIT)
    {
        if radius < 0 {
            throw new Invalid("negative");
        }

        let this->radius = radius;
        let this->options = [label, options, unit];
    }

    public function area() -> float
    {
        return 3.14 * this->radius * this->radius;
    }

    public function count() -> int
    {
        return 1;
    }

    public function jsonSerialize() -> var
    {
        return [this->shift(1)];
    }

    final public static function merge(var ...shapes) -> <Circle[]> | array
    {
        return shapes;
    }

    /**
     * The options, to change in place.
     *
     * @param array &$seen the names read
     */
    public function &optionsOf(array &seen, var &...rest) -> array
    {
        return this->options;
    }

    /**
     * Finds one.
     *
     * @return Label|false
     */
    public function find(<Label> label, uint | string | null key = "k")
    {
        return false;
    }

    public function paint(
        int flags = self::FILL | self::STROKE,
        var colour = self::COLOURS["edge"] ?? "a \"red\"\n",
        string type = Label::class,
        int width = (1 + 2) * 8,
        int mode = \ReflectionMethod::IS_STATIC | self::FILL,
        array sizes = [self::FILL, 2],
        string version = PHP_VERSION
    ) -> void
    {
    }

    abstract protected function grow(int by = 2) -> <static>;

    protected function reset() -> void
    {
        let this->labels = null;
    }

    internal function shift(int by) -> int
    {
        return by;
    }
}
