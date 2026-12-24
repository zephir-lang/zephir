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

use Zephir\Class\Attribute;
use Zephir\Class\Constant;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Method\Method;
use Zephir\Class\Property;
use Zephir\CompilerFile;
use Zephir\Documentation\Model\ClassModel;
use Zephir\Documentation\Model\ConstantModel;
use Zephir\Documentation\Model\MethodModel;
use Zephir\Documentation\Model\ParameterModel;
use Zephir\Documentation\Model\PropertyModel;
use Zephir\Documentation\Model\TypeModel;
use Zephir\Documentation\Model\ValueModel;
use Zephir\Name;
use Zephir\Stubs\PhpStanTagValidator;
use Zephir\Stubs\TypeRenderer;
use Zephir\Stubs\ValueRenderer;

use function array_column;
use function array_filter;
use function array_map;
use function array_unique;
use function array_values;
use function end;
use function explode;
use function implode;
use function in_array;
use function preg_match;
use function preg_replace;
use function preg_replace_callback;
use function str_replace;
use function strtolower;
use function trim;

/**
 * Builds the documentation model of compiled classes. It runs after code
 * generation, which merges the traits and folds expressions to literals.
 */
final class ModelBuilder
{
    use TypeRenderer;
    use ValueRenderer;

    /**
     * @var array<string, Definition> by lower-case name
     */
    private array $definitions = [];

    private PhpStanTagValidator $phpDoc;

    /**
     * @param CompilerFile[] $files every compiled file, so a member merged from
     *                              a trait resolves its names where it is written
     */
    public function __construct(array $files)
    {
        foreach ($files as $file) {
            $definition = $file->getClassDefinition();

            $this->definitions[strtolower($definition->getCompleteName())] = $definition;
        }

        $this->phpDoc = new PhpStanTagValidator();
    }

    public function build(CompilerFile $file): ClassModel
    {
        $class       = $file->getClassDefinition();
        $docblock    = $this->docblock($class->getDocBlock());
        $attributes  = $class->getAttributes();
        $interfaces  = array_values($class->getImplementedInterfaces());
        $parent      = $class->getExtendsClass();
        $isInterface = $class->isInterface();

        $constants = [];
        foreach ($class->getConstants() as $constant) {
            $constants[$constant->getName()] = $this->constant($class, $constant);
        }

        $properties = [];
        foreach ($class->getProperties() as $property) {
            $properties[$property->getName()] = $this->property($class, $property);
        }

        $methods = [];
        foreach ($class->getMethods() as $key => $method) {
            if (!$method->isInternal()) {
                $methods[$key] = $this->method($class, $method);
            }
        }

        return new ClassModel(
            $class->getCompleteName(),
            $class->getName(),
            $class->getNamespace(),
            $class->getType(),
            str_replace('\\', '/', $file->getFilePath()),
            $class->isAbstract(),
            $class->isFinal(),
            $this->isDeprecated($docblock, $attributes),
            $isInterface ? $interfaces : array_values(array_filter([$parent])),
            $isInterface ? [] : $interfaces,
            array_values($class->getUsedTraits()),
            $class->getAliasManager()->getAliases(),
            $docblock,
            $constants,
            $properties,
            $methods,
            $this->attributes($attributes)
        );
    }

    /**
     * @param Attribute[] $attributes
     *
     * @return list<string>
     */
    private function attributes(array $attributes): array
    {
        return array_values(array_map([$this, 'renderAttribute'], $attributes));
    }

    private function constant(Definition $class, Constant $constant): ConstantModel
    {
        $docblock = $this->docblock($constant->getDocBlock());
        $trait    = $constant->getDeclaringTrait();

        [$docType, $text] = $this->tagType($docblock, 'var', $this->scope($class, $trait));

        return new ConstantModel(
            $constant->getName(),
            $this->value($constant->getOriginal()['default'] ?? $constant->getValue(), $constant->getValue()),
            $docType,
            $this->description($docblock, $text),
            $docblock,
            $trait,
            $this->attributes($constant->getAttributes())
        );
    }

    /**
     * What a constant or property is, from its text or else from its `@var`.
     */
    private function description(Docblock $docblock, string $text): string
    {
        return trim($docblock->getSummary() . "\n\n" . $docblock->getDescription()) ?: $text;
    }

    private function docblock(?string $comment): Docblock
    {
        return (new DocblockParser((string) $comment))->parse();
    }

    /**
     * @param Attribute[] $attributes
     */
    private function isDeprecated(Docblock $docblock, array $attributes, ?Method $method = null): bool
    {
        if ([] !== $docblock->getAnnotationsByType('deprecated') || ($method?->isDeprecated() ?? false)) {
            return true;
        }

        foreach ($attributes as $attribute) {
            if ('deprecated' === strtolower(trim($attribute->getName(), '\\'))) {
                return true;
            }
        }

        return false;
    }

    private function method(Definition $class, Method $method): MethodModel
    {
        $docblock   = $this->docblock($method->getDocBlock());
        $trait      = $method->getDeclaringTrait();
        $scope      = $this->scope($class, $trait);
        $returnType = $method->hasReturnTypesRaw() ? $method->getReturnTypesRaw() : [];

        $documented = [];
        foreach ($docblock->getAnnotationsByType('param') as $tag) {
            [$type, $rest] = $this->splitType($tag->getString(), $scope);
            if (1 === preg_match('/^(?:&|\.\.\.)*\$?(\w+)\s*(.*)$/s', $rest, $matches)) {
                $documented[$matches[1]] ??= [$type, $matches[2]];
            }
        }

        // The compiler resolves the defaults, but not in the node of the method.
        $written    = $method->getExpression()['parameters'] ?? [];
        $parameters = [];
        foreach ($method->getParameters()?->getParameters() ?? [] as $index => $parameter) {
            $name    = $parameter['name'];
            $default = $parameter['default'] ?? null;

            [$docType, $text] = $documented[$name] ?? [null, ''];

            $parameters[$name] = new ParameterModel(
                $name,
                $this->type($parameter, $scope, 'null' === ($default['type'] ?? null)),
                $docType,
                null === $default ? null : $this->value($written[$index]['default'] ?? $default),
                !empty($parameter['reference']),
                !empty($parameter['variadic']),
                $text
            );
        }

        if (!empty($returnType['void'])) {
            $returnType = $this->type(['data-type' => 'void'], $scope);
        } elseif (!empty($returnType['list'])) {
            $returnType = $this->type(['data-types' => $returnType['list']], $scope);
        } else {
            $returnType = null;
        }

        $throws = [];
        foreach ($docblock->getAnnotationsByType('throws') as $tag) {
            [$type, $text] = $this->splitType($tag->getString(), $scope);
            if (null !== $type) {
                $throws[] = ['type' => $type, 'description' => $text];
            }
        }

        [$docReturnType, $text] = $this->tagType($docblock, 'return', $scope);

        return new MethodModel(
            $method->getName(),
            array_values($method->getVisibility()),
            $this->visibility($method->getVisibility()),
            $this->isDeprecated($docblock, $method->getAttributes(), $method),
            $parameters,
            $returnType,
            $docReturnType,
            $text,
            $throws,
            $docblock,
            $method->isShortcut(),
            $method->returnsReference(),
            $trait,
            $this->attributes($method->getAttributes())
        );
    }

    private function property(Definition $class, Property $property): PropertyModel
    {
        $docblock = $this->docblock($property->getDocBlock());
        $trait    = $property->getDeclaringTrait();
        $scope    = $this->scope($class, $trait);
        $node     = $property->getOriginal() ?? [];
        $isTyped  = isset($node['data-type']) || isset($node['data-types']) || isset($node['cast']);

        [$docType, $text] = $this->tagType($docblock, 'var', $scope);

        // As in `@var int $size the size`.
        $text = preg_replace('/^\$\w+\s*/', '', $text);

        return new PropertyModel(
            $property->getName(),
            $property->isPublic() ? 'public' : ($property->isProtected() ? 'protected' : 'private'),
            $property->isStatic(),
            $property->isReadOnly(),
            $isTyped ? $this->type($node, $scope, !empty($node['nullable'])) : null,
            $docType,
            isset($node['default']) ? $this->value($node['default'], $property->getDefaultValue()) : null,
            array_column($node['shortcuts'] ?? [], 'name'),
            $this->description($docblock, $text),
            $docblock,
            $trait,
            $this->attributes($property->getAttributes())
        );
    }

    /**
     * The fully qualified name of a class.
     */
    private function resolve(string $name, Definition $scope): string
    {
        return in_array(strtolower($name), ['self', 'static', 'parent'], true)
            ? $name
            : Name::fetchFQN($name, $scope->getNamespace(), $scope->getAliasManager());
    }

    /**
     * The class whose file a member's names resolve in: the trait it comes
     * from, as in PHP, or the class itself.
     */
    private function scope(Definition $class, ?string $trait): Definition
    {
        return $this->definitions[strtolower((string) $trait)] ?? $class;
    }

    /**
     * Splits the value of a tag into the type it starts with and its text.
     *
     * @return array{0: TypeModel|null, 1: string}
     */
    private function splitType(string $value, Definition $scope): array
    {
        [$type, $text] = $this->phpDoc->splitType($value);
        $text          = preg_replace('/\s+/', ' ', $text);
        if (null === $type) {
            return [null, $text];
        }

        $imports = $scope->getAliasManager()->getAliases();
        $source  = preg_replace(['/\s*([|&])\s*/', '/\s+/'], ['$1', ' '], $type);

        /**
         * A type in a docblock may hold anything PHPStan reads, so only an
         * imported name and that of a compiled class are resolved. An array
         * key, as in `array{name: string}`, is not a name.
         */
        $name = preg_replace_callback(
            '/(?<![\w$\\\\-])\\\\?[a-z_]\w*(?:\\\\\w+)*+(?![\w-]|\??:(?!:))/i',
            function (array $matches) use ($imports, $scope): string {
                $class   = $this->resolve($matches[0], $scope);
                $isKnown = isset($imports[explode('\\', $matches[0])[0]])
                    || ($this->definitions[strtolower($class)] ?? null)?->getCompleteName() === $class;

                return $isKnown ? $class : $matches[0];
            },
            $source
        );

        return [new TypeModel($name, $source), $text];
    }

    /**
     * The type and the text of the first tag of that name.
     *
     * @return array{0: TypeModel|null, 1: string}
     */
    private function tagType(Docblock $docblock, string $name, Definition $scope): array
    {
        $tags = $docblock->getAnnotationsByType($name);

        return [] === $tags ? [null, ''] : $this->splitType($tags[0]->getString(), $scope);
    }

    /**
     * @param array $node a parameter or property, or the list of a return type
     */
    private function type(array $node, Definition $scope, bool $isNullable = false): TypeModel
    {
        $names   = [];
        $sources = [];
        foreach ($node['data-types'] ?? [$node] as $member) {
            if (isset($member['cast'])) {
                $suffix    = empty($member['collection']) ? '' : '[]';
                $names[]   = $this->resolve($member['cast']['value'], $scope) . $suffix;
                $sources[] = $member['cast']['value'] . $suffix;
                continue;
            }

            $keyword   = $member['data-type'] ?? 'variable';
            $names[]   = 'variable' === $keyword ? 'mixed' : $this->phpTypeName($keyword) ?? $keyword;
            $sources[] = end($names);
        }

        if ($isNullable && !in_array('mixed', $names, true)) {
            $names[]   = 'null';
            $sources[] = 'null';
        }

        return new TypeModel(
            in_array('mixed', $names, true) ? 'mixed' : implode('|', array_unique($names)),
            implode('|', array_unique($sources))
        );
    }

    /**
     * A value as it is written, such as `1024 * 8` or `self::A | self::B`.
     */
    private function value(array $node, ?array $folded = null): ValueModel
    {
        return new ValueModel($this->writeExpression($node), $node, $folded);
    }

    /**
     * @param string[] $modifiers
     */
    private function visibility(array $modifiers): string
    {
        foreach (['private', 'protected'] as $visibility) {
            if (in_array($visibility, $modifiers, true)) {
                return $visibility;
            }
        }

        return 'public';
    }
}
