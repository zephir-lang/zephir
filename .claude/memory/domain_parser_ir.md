---
name: Zephir Parser IR Shapes
description: the node shapes Zephir's parser emits for parameters, class types, unions and docblocks, which reflection converters must reproduce; and test-suite loading constraints
type: domain
---

- **Parameter `mandatory`** means only the `!` modifier. A parameter is required when its node has no `default` key.
- **Class type:** `data-type: variable` plus `cast: {type: variable, value: '\Abs\Name'}`.
- **Union:** a `data-types` list of members. Nullable is a `null` member; there is no `?T` node.
- The parser cannot parse a parameter union whose first member is `false`.
- **Docblocks** are stored with their outer `/` stripped (`** … *`); `Printer::outputDocBlock()` adds them back.
- `Parameters::__construct` rejects every by-reference parameter.
- `new PhpParser()->parse()` works without `ext-zephir_parser`, so converter tests can compare against real parser output.

**Test suite:** the Zephir PHPUnit suite loads every `.php` file under `tests/Zephir`, and CI runs PHP 8.0. Fixtures using newer syntax go in a folder excluded in `phpunit.xml.dist` (`tests/Zephir/Fixture/Flatten/Php81`, `Php82`).

**How to apply:** when converting reflection output into IR (`src/Class/Definition/Reflection/`), check the shape against `ParserShapeTest`, which compares converter output with the parser's for an equivalent `.zep` declaration.

**Reflected definitions** (`Definition::buildFromReflection()`, built through the converters):
- Methods are signature-only: no visibility, parameter types, return types or docblock, and by-reference dropped. `MethodCall` and `StaticCall` act on visibility and types, so typed reflected methods would add compile errors and warnings to existing projects.
- Constants are IR nodes: scalars are strings, bool is `'true'`/`'false'`, arrays are representable, and top-level `INF`/`NAN` stay raw doubles.
- A string's IR value keeps `"` and `\` escaped as the parser does (`Name::encodeSource`), because folded constants are emitted into C raw.
- Under `flatten`, a chained call through a class-typed flattened return warns `nonexistent-class` when the returned interface isn't loaded at compile time. It is a warning only.
