<?php

/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view
 * the LICENSE file that was distributed with this source code.
 */

declare(strict_types=1);

namespace Zephir\Documentation;

use Zephir\Documentation\Model\ClassModel;
use Zephir\Documentation\Model\ConstantModel;
use Zephir\Documentation\Model\MethodModel;
use Zephir\Documentation\Model\ParameterModel;
use Zephir\Documentation\Model\PropertyModel;
use Zephir\Documentation\Model\TypeModel;
use Zephir\Documentation\Model\ValueModel;
use Zephir\Expression\ConstantExpressionSource;

use function array_filter;
use function array_map;
use function array_values;
use function explode;
use function implode;
use function json_encode;
use function ksort;
use function preg_match;
use function preg_replace;
use function str_starts_with;
use function strcmp;
use function strlen;
use function substr;
use function trim;
use function usort;

use const JSON_INVALID_UTF8_SUBSTITUTE;
use const JSON_PRETTY_PRINT;
use const JSON_THROW_ON_ERROR;
use const JSON_UNESCAPED_SLASHES;

/**
 * The API as the model document of Phalcon Quill, which its `parity` and
 * `docblocks` commands read.
 *
 * The shape is Quill's to change and carries a version. This is version 7, as
 * in Quill 0.4.0 to 0.6.0, holding what its own Zephir reader puts in it: the
 * members a file declares, with types and defaults as they are written. It has
 * no place for attributes, tags, `static` and trait members beyond what
 * `modifiers` and `relations` say, so those are left out.
 *
 * @see https://github.com/phalcon/quill
 * @see https://github.com/zephir-lang/zephir/issues/1799
 */
final class QuillDocument
{
    /**
     * `Phalcon\Quill\Model\ClassDefinition::MODEL_VERSION`.
     */
    public const MODEL_VERSION = 7;

    /**
     * The tags Quill takes out of a description. Any other, such as `@todo`
     * or `@see`, stays in it.
     */
    private const STRUCTURAL_TAG = '/^@(?:param|return|throws|var|deprecated|(?:phpstan|psalm)-\S+)\b/';

    /**
     * @param ClassModel[] $classes
     * @param string       $sourceDir  the directory of the sources, which file paths are relative to
     * @param string       $repository such as `phalcon/cphalcon`
     */
    public function __construct(
        private array $classes,
        private string $sourceDir,
        private string $repository,
    ) {
    }

    public function toArray(): array
    {
        $definitions = [];
        foreach ($this->classes as $class) {
            $definitions[$class->name] = $this->definition($class);
        }

        ksort($definitions);

        return [
            'version'     => self::MODEL_VERSION,
            'language'    => 'zephir',
            'repository'  => $this->repository,
            'definitions' => $definitions,
        ];
    }

    public function toJson(): string
    {
        return json_encode(
            $this->toArray(),
            JSON_PRETTY_PRINT | JSON_UNESCAPED_SLASHES | JSON_INVALID_UTF8_SUBSTITUTE | JSON_THROW_ON_ERROR
        ) . "\n";
    }

    /**
     * @param string[] $names
     *
     * @return list<string>
     */
    private function absolute(array $names): array
    {
        return array_values(array_map(static fn (string $name): string => '\\' . $name, $names));
    }

    private function constant(ConstantModel $constant): array
    {
        return [
            'name'        => $constant->name,
            'default'     => $this->value($constant->value),
            'varType'     => $this->varType($constant->docType, null, $constant->value),
            'description' => $this->description($constant->docblock),
        ];
    }

    private function definition(ClassModel $class): array
    {
        $isClass = 'class' === $class->kind;

        return [
            'version'     => self::MODEL_VERSION,
            'location'    => [
                'fqcn'      => $class->name,
                'namespace' => $class->namespace,
                'relPath'   => $this->relativePath($class->file),
            ],
            'structure'   => [
                'keyword'    => $class->kind,
                'isAbstract' => $isClass ? $class->isAbstract : null,
                'isFinal'    => $isClass ? $class->isFinal : null,
            ],
            'description' => $this->description($class->docblock),
            'imports'     => [
                'uses'    => array_values($class->imports),
                'aliases' => $class->imports,
            ],
            'relations'   => [
                'extends'    => $this->absolute($class->extends),
                'implements' => $this->absolute($class->implements),
                'traits'     => $this->absolute($class->traits),
            ],
            'members'     => [
                'constants'  => $this->members($class->constants, [$this, 'constant'], true),
                'properties' => $this->members($class->properties, [$this, 'property'], true),
                'methods'    => $this->members($class->methods, [$this, 'method']),
            ],
        ];
    }

    /**
     * The text of a docblock without its structural tags. Such a tag goes on
     * until the next blank line, whatever follows it.
     */
    private function description(Docblock $docblock): string
    {
        $text   = explode("\n", $docblock->getText());
        $fenced = DocblockParser::fencedLines($text);
        $lines  = [];
        $inTag  = false;
        foreach ($text as $i => $line) {
            $trimmed = trim($line);
            if ($inTag) {
                $inTag = '' !== $trimmed;
                continue;
            }

            $inTag = !isset($fenced[$i]) && 1 === preg_match(self::STRUCTURAL_TAG, $trimmed);
            if (!$inTag) {
                $lines[] = $line;
            }
        }

        return trim(preg_replace("/\n{3,}/", "\n\n", implode("\n", $lines)), "\n");
    }

    /**
     * The members a file declares itself: neither those of a trait nor the
     * accessors of a property shortcut, which the property lists.
     *
     * @param array<ConstantModel|PropertyModel|MethodModel> $members
     *
     * @return list<array<string, mixed>>
     */
    private function members(array $members, callable $export, bool $isSorted = false): array
    {
        $declared = array_filter(
            $members,
            static fn (object $member): bool => null === $member->trait
                && !($member instanceof MethodModel && $member->isShortcut)
        );

        if ($isSorted) {
            usort($declared, static fn (object $a, object $b): int => strcmp($a->name, $b->name));
        }

        return array_values(array_map($export, $declared));
    }

    private function method(MethodModel $method): array
    {
        return [
            'name'        => $method->name,
            'modifiers'   => $method->modifiers,
            'visibility'  => $method->visibility,
            'parameters'  => array_values(array_map([$this, 'parameter'], $method->parameters)),
            'returnType'  => $method->returnType?->source,
            'description' => $this->description($method->docblock),
        ];
    }

    private function parameter(ParameterModel $parameter): array
    {
        return [
            'name'    => $parameter->name,
            'type'    => $parameter->type->source,
            'default' => null === $parameter->default ? null : $this->value($parameter->default),
        ];
    }

    private function property(PropertyModel $property): array
    {
        return [
            'name'        => $property->name,
            'visibility'  => $property->visibility,
            'isReadonly'  => $property->isReadonly,
            'default'     => null === $property->default ? null : $this->value($property->default),
            'varType'     => $this->varType($property->docType, $property->type, $property->default),
            'description' => $this->description($property->docblock),
            'shortcuts'   => $property->shortcuts,
        ];
    }

    private function relativePath(string $file): string
    {
        return str_starts_with($file, $this->sourceDir . '/') ? substr($file, strlen($this->sourceDir) + 1) : $file;
    }

    /**
     * A value in Quill's notation, which keeps the escapes of a string as
     * written and does not list the items of an array.
     *
     * An expression is spelled as Quill does for PHP, which it only knows for
     * `|`. From Zephir it reads the name of the operator's node, `bitwise_or`.
     */
    private function value(ValueModel $value): string
    {
        if ($value->isExpression()) {
            $writer = new ConstantExpressionSource(
                static fn (string $name): string => $name,
                static fn (string $text): string => '"' . $text . '"'
            );

            return $writer->write($value->node);
        }

        return match ($value->node['type']) {
            'string', 'istring' => '"' . $value->node['value'] . '"',
            'char'              => "'" . $value->node['value'] . "'",
            'array'             => '[...]',
            default             => $value->code,
        };
    }

    /**
     * The type of a constant or property: its `@var`, or else the declared
     * type, or else the type of its default.
     */
    private function varType(?TypeModel $docType, ?TypeModel $type, ?ValueModel $default): string
    {
        if (null !== $docType) {
            return $docType->source;
        }

        if (null !== $type) {
            $source     = $type->source;
            $isNullable = 'null' === $default?->getType()
                && 1 !== preg_match('/(?:^|\|)(?:null|mixed)(?:$|\|)/', $source);

            return $source . ($isNullable ? '|null' : '');
        }

        return match ($default?->getType()) {
            'string', 'istring', 'char'    => 'string',
            'int', 'uint', 'long', 'ulong' => 'int',
            'double', 'float'              => 'float',
            'bool'                         => 'bool',
            'array', 'empty-array'         => 'array',
            default                        => 'mixed',
        };
    }
}
