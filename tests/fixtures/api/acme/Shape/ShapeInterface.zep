/**
 * This file is part of Acme Shapes.
 */

namespace Acme\Shape;

interface ShapeInterface extends \Countable, \JsonSerializable
{
    /**
     * The area, in square units.
     */
    public function area() -> float;
}
