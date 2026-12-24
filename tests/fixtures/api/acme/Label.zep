/**
 * This file is part of Acme Shapes.
 */

namespace Acme;

final class Label
{
    public readonly string text;

    public function __construct(string text)
    {
        let this->text = text;
    }
}
