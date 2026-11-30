namespace Zephir\Test\Fixture\Flatten\Php82;

interface ParsedFalseUnions
{
    public function falseOrNull() -> false|null;

    public function stringOrFalse(string|false a) -> string|false;
}
