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

namespace Zephir\Class\Definition\Reflection;

use ReflectionClass;
use ReflectionIntersectionType;
use ReflectionNamedType;
use ReflectionType;
use ReflectionUnionType;
use Zephir\Exception\CompilerException;

use function array_values;
use function sprintf;

/**
 * Converts a reflected PHP type into the member list the Zephir parser builds
 * for a type declaration: `['data-type' => 'int']` or `['cast' => <node>]`.
 */
class TypeConverter
{
    private const BUILTIN_TYPES = [
        'int'      => 'int',
        'float'    => 'double',
        'string'   => 'string',
        'bool'     => 'bool',
        'false'    => 'false',
        'array'    => 'array',
        'callable' => 'callable',
        'object'   => 'object',
        'mixed'    => 'mixed',
        'null'     => 'null',
    ];

    /**
     * Returns the type members, empty for an untyped declaration. A nullable
     * type carries a `null` member, as `<T>|null` does in Zephir.
     *
     * @param ReflectionClass|null $declaring the class `self` and `parent` resolve against
     * @param string               $context   names the declaration in error messages
     *
     * @return list<array>
     *
     * @throws CompilerException
     */
    public function getMembers(?ReflectionType $type, ?ReflectionClass $declaring, string $context): array
    {
        if (null === $type) {
            return [];
        }

        if ($type instanceof ReflectionIntersectionType) {
            throw new CompilerException(
                sprintf('Cannot represent the intersection type %s of %s in Zephir', $type, $context)
            );
        }

        $members = [];
        $types   = $type instanceof ReflectionUnionType ? $type->getTypes() : [$type];

        if ($type instanceof ReflectionNamedType && $this->isStandalone($type)) {
            throw new CompilerException(
                sprintf('Cannot represent the standalone type %s of %s in Zephir', $type->getName(), $context)
            );
        }

        foreach ($types as $member) {
            if (!$member instanceof ReflectionNamedType) {
                throw new CompilerException(
                    sprintf('Cannot represent the type %s of %s in Zephir', $type, $context)
                );
            }

            foreach ($this->getNamedMembers($member, $declaring, $context) as $item) {
                $members[$this->getMemberKey($item)] = $item;
            }
        }

        if ($type->allowsNull() && !isset($members['mixed'])) {
            $members['null'] = ['data-type' => 'null'];
        }

        return array_values($members);
    }

    /**
     * Whether the type is `null` or `false` on its own; `false|null` reflects as a nullable `false`.
     */
    private function isStandalone(ReflectionNamedType $type): bool
    {
        return 'null' === $type->getName() || ('false' === $type->getName() && !$type->allowsNull());
    }

    /**
     * @return list<array>
     *
     * @throws CompilerException
     */
    private function getNamedMembers(ReflectionNamedType $type, ?ReflectionClass $declaring, string $context): array
    {
        $name = $type->getName();

        if (isset(self::BUILTIN_TYPES[$name])) {
            return [['data-type' => self::BUILTIN_TYPES[$name]]];
        }

        return match ($name) {
            'true'     => throw new CompilerException(
                sprintf('Cannot represent the type true of %s in Zephir', $context)
            ),
            'iterable' => [['data-type' => 'array'], ['cast' => $this->buildCast('\\Traversable')]],
            'static'   => [['cast' => $this->buildCast('static')]],
            'self'     => [['cast' => $this->buildCast('\\' . $this->getRelative($name, $declaring, $context))]],
            'parent'   => [['cast' => $this->buildCast('\\' . $this->getRelative($name, $declaring, $context))]],
            'never'    => throw new CompilerException(
                sprintf('Cannot represent the type never of %s in Zephir', $context)
            ),
            default    => [['cast' => $this->buildCast('\\' . $name)]],
        };
    }

    /**
     * Resolves `self` to the declaring class and `parent` to its parent.
     *
     * @throws CompilerException
     */
    private function getRelative(string $keyword, ?ReflectionClass $declaring, string $context): string
    {
        $class = 'parent' === $keyword ? $declaring?->getParentClass() : $declaring;

        if (!$class) {
            throw new CompilerException(
                sprintf('Cannot resolve %s in the type of %s', $keyword, $context)
            );
        }

        return $class->getName();
    }

    /**
     * Builds the node the parser produces for `<Name>`.
     */
    private function buildCast(string $name): array
    {
        return ['type' => 'variable', 'value' => $name];
    }

    /**
     * Returns the key that identifies a member, so a repeated member is kept once.
     */
    private function getMemberKey(array $member): string
    {
        return $member['data-type'] ?? 'cast:' . $member['cast']['value'];
    }
}
