# Acme\Shape\Circle

> **Deprecated** use an ellipse

```php
#[AllowDynamicProperties]
abstract class Circle implements Acme\Shape\ShapeInterface
```

- Namespace: [Acme\Shape](../../../namespace/Acme/Shape.md)
- Implements: [Acme\Shape\ShapeInterface](../../../class/Acme/Shape/ShapeInterface.md)
- Uses: [Acme\Shape\HasLabel](../../../class/Acme/Shape/HasLabel.md)
- Source: [acme/Shape/Circle.zep](https://github.com/acme/shapes.git/tree/master/acme/Shape/Circle.zep)

A circle of a given radius, which
may carry a &lt;label>.

Its area is **pi** * r * r. Ask shapes@example.com for more.

```php
// @todo is part of the sample
$circle = new Circle(2);

if ($circle->area() > 12) {
    echo $circle->label();
}
```

**See also**

- `ShapeInterface`

## Constants

| Name | Value | Description |
| --- | --- | --- |
| `BUFFER` | `1024 * 8` |  |
| `UNIT` | `"a \"unit\"\n"` | The unit, "cm" by default. |
| `NOTHING` | `null` |  |
| `FILL` | `1` |  |
| `STROKE` | `self::FILL << 1` |  |
| `COLOURS` | `['fill' => 'red']` |  |
| `MAX_LABEL` | `80` |  |

## Properties

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| protected `$radius` | float | `1.5` | How far it reaches. |
| protected `$labels` | array&lt;string, [Acme\Label](../../../class/Acme/Label.md)> \| null |  | by name |
| private static `$shared` | [Acme\Label](../../../class/Acme/Label.md) \| null | `null` |  |
| protected `$error` | InvalidArgumentException \| resource \| null |  | the last error |
| public `$options` |  | `['a' => 1, 'b' => [true]]` |  |
| protected `$label` | [Acme\Label](../../../class/Acme/Label.md) \| null | `null` | the label itself |

## Methods

### getRadius()

```php
public function getRadius(): float
```

How far it reaches.

### \_\_construct()

```php
public function __construct(
    float $radius,
    mixed $label = null,
    array $options = [],
    string $unit = self::UNIT
)
```

Makes a circle.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `$radius` | float |  | how far it reaches, in units |
| `$label` | [Acme\Label](../../../class/Acme/Label.md) \| string | `null` |  |
| `$options` | array | `[]` |  |
| `$unit` | string | `self::UNIT` |  |

**Throws**

- InvalidArgumentException when it is negative

### area()

```php
public function area(): float
```

### count()

```php
public function count(): int
```

### jsonSerialize()

```php
public function jsonSerialize(): mixed
```

### merge()

```php
final public static function merge(mixed ...$shapes): Acme\Shape\Circle[]|array
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `...$shapes` | mixed |  |  |

**Returns** [Acme\Shape\Circle](../../../class/Acme/Shape/Circle.md)[] | array

### optionsOf()

```php
public function &optionsOf(array &$seen, mixed &...$rest): array
```

The options, to change in place.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `&$seen` | array |  | the names read |
| `&...$rest` | mixed |  |  |

### find()

```php
public function find(Acme\Label $label, int|string|null $key = 'k')
```

Finds one.

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `$label` | [Acme\Label](../../../class/Acme/Label.md) |  |  |
| `$key` | int \| string \| null | `'k'` |  |

**Returns** [Acme\Label](../../../class/Acme/Label.md) | false

### paint()

```php
public function paint(
    int $flags = self::FILL | self::STROKE,
    mixed $colour = self::COLOURS['edge'] ?? "a \"red\"\n",
    string $type = Label::class,
    int $width = (1 + 2) * 8,
    int $mode = \ReflectionMethod::IS_STATIC | self::FILL,
    array $sizes = [self::FILL, 2],
    string $version = PHP_VERSION
): void
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `$flags` | int | `self::FILL \| self::STROKE` |  |
| `$colour` | mixed | `self::COLOURS['edge'] ?? "a \"red\"\n"` |  |
| `$type` | string | `Label::class` |  |
| `$width` | int | `(1 + 2) * 8` |  |
| `$mode` | int | `\ReflectionMethod::IS_STATIC \| self::FILL` |  |
| `$sizes` | array | `[self::FILL, 2]` |  |
| `$version` | string | `PHP_VERSION` |  |

### grow()

```php
abstract protected function grow(int $by = 2): static
```

| Parameter | Type | Default | Description |
| --- | --- | --- | --- |
| `$by` | int | `2` |  |

### reset()

```php
protected function reset(): void
```

### label()

```php
public function label(): Acme\Label|null
```

**Returns** [Acme\Label](../../../class/Acme/Label.md) | null

From [Acme\Shape\HasLabel](../../../class/Acme/Shape/HasLabel.md).
