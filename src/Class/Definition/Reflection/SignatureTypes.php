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
use ReflectionMethod;
use ReflectionNamedType;
use ReflectionParameter;
use ReflectionType;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Method\Method;
use Zephir\Exception\CompilerException;
use Zephir\Name;

use function array_keys;
use function is_array;
use function ltrim;
use function method_exists;
use function strtolower;

/**
 * The types of a method signature as the engine sees them, a set of atoms.
 *
 * An atom is a built-in type name (`int`, `float`, `string`, `bool`, `false`, `array`, `callable`,
 * `object`, `null`, `static`, `void`, `mixed`) or `class:<lower-case name>`, and maps to the name shown
 * in a message. A parameter with no type is `mixed`; no return type is null.
 *
 * What Zephir declares is read as the arg-info Zephir generates for it, because that is what the
 * engine checks: a type with no arg-info form (`callable`, `object`, `resource` or `var` parameters,
 * `var` or `resource` returns) is no type at all.
 */
class SignatureTypes
{
    public const MIXED = 'mixed';

    /** Members a union, a return type or a typed parameter keeps in its arg-info. */
    private const MASK_TYPES = [
        'int'    => 'int',
        'uint'   => 'int',
        'long'   => 'int',
        'ulong'  => 'int',
        'char'   => 'int',
        'uchar'  => 'int',
        'double' => 'float',
        'bool'   => 'bool',
        'false'  => 'false',
        'string' => 'string',
        'array'  => 'array',
    ];

    /** Types a single parameter keeps in its arg-info. */
    private const PARAMETER_TYPES = [
        'array'   => 'array',
        'bool'    => 'bool',
        'boolean' => 'bool',
        'uchar'   => 'int',
        'int'     => 'int',
        'uint'    => 'int',
        'long'    => 'int',
        'ulong'   => 'int',
        'double'  => 'float',
        'char'    => 'string',
        'string'  => 'string',
    ];

    /** Types PHP names for the members of a reflected type. */
    private const REFLECTED_TYPES = [
        'int'      => 'int',
        'double'   => 'float',
        'string'   => 'string',
        'bool'     => 'bool',
        'false'    => 'false',
        'array'    => 'array',
        'callable' => 'callable',
        'object'   => 'object',
        'mixed'    => self::MIXED,
        'null'     => 'null',
    ];

    private TypeConverter $typeConverter;

    public function __construct()
    {
        $this->typeConverter = new TypeConverter();
    }

    /**
     * Returns the atoms of a parameter of a Zephir method, or null when its arg-info has no type.
     *
     * @return array<string, string>|null
     */
    public function getOwnParameterType(array $parameter, Definition $scope): ?array
    {
        $nullable = is_array($parameter['default'] ?? null) && 'null' === ($parameter['default']['type'] ?? null);

        if (!empty($parameter['variadic'])) {
            $type = self::MASK_TYPES[$parameter['data-type'] ?? ''] ?? null;

            return null === $type || 'false' === $type ? null : [$type => $type];
        }

        if (!empty($parameter['data-types'])) {
            return $this->getUnionType($parameter['data-types'], $nullable, $scope);
        }

        $atoms = match (true) {
            isset($parameter['cast'])                                   => $this->getClassAtom(
                $parameter['cast']['value'],
                $scope
            ),
            isset(self::PARAMETER_TYPES[$parameter['data-type'] ?? '']) => $this->getScalarAtom(
                self::PARAMETER_TYPES[$parameter['data-type']]
            ),
            default                                                     => null,
        };

        if (null !== $atoms && $nullable) {
            $atoms['null'] = 'null';
        }

        return $atoms;
    }

    /**
     * Returns the atoms of the return type of a Zephir method, or null when its arg-info has none.
     *
     * @return array<string, string>|null
     */
    public function getOwnReturnType(Method $method, Definition $scope): ?array
    {
        $atoms = $this->getDeclaredReturnType($method, $scope);

        if ('__tostring' === strtolower($method->getName()) && null === $atoms) {
            $atoms = $this->getScalarAtom('string');

            if ($method->areReturnTypesNullCompatible()) {
                $atoms['null'] = 'null';
            }
        }

        return $atoms;
    }

    /**
     * Returns the atoms of a reflected parameter, or null for no type.
     *
     * @return array<string, string>|null
     *
     * @throws CompilerException when Zephir cannot represent the type
     */
    public function getParentParameterType(ReflectionParameter $parameter): ?array
    {
        $context = 'parameter $' . $parameter->getName() . ' of ' . $parameter->getDeclaringClass()->getName()
            . '::' . $parameter->getDeclaringFunction()->getName() . '()';

        return $this->getReflectedType($parameter->getType(), $parameter->getDeclaringClass(), $context);
    }

    /**
     * Returns the atoms of the return type of a reflected method, the tentative one when it declares
     * no real one, or null for none. Whether the type is tentative is set in $tentative.
     *
     * @return array<string, string>|null
     *
     * @throws CompilerException when Zephir cannot represent the type
     */
    public function getParentReturnType(ReflectionMethod $method, bool &$tentative): ?array
    {
        $type      = $method->getReturnType();
        $tentative = false;

        if (null === $type && method_exists($method, 'hasTentativeReturnType') && $method->hasTentativeReturnType()) {
            $type      = $method->getTentativeReturnType();
            $tentative = true;
        }

        if ($type instanceof ReflectionNamedType && 'void' === $type->getName()) {
            return ['void' => 'void'];
        }

        $context = 'the return type of ' . $method->getDeclaringClass()->getName() . '::' . $method->getName() . '()';

        return $this->getReflectedType($type, $method->getDeclaringClass(), $context);
    }

    /**
     * Returns the atoms of the declared return type, null when its arg-info has none.
     *
     * @return array<string, string>|null
     */
    private function getDeclaredReturnType(Method $method, Definition $scope): ?array
    {
        if ($method->isVoid()) {
            return ['void' => 'void'];
        }

        if (!$method->isReturnTypesHintDetermined() || !$method->areReturnTypesCompatible()) {
            return null;
        }

        return $method->isMixed() ? [self::MIXED => self::MIXED] : $this->getReturnTypeAtoms($method, $scope);
    }

    /**
     * Returns the atoms of the return types a method declares, or null when there are none.
     *
     * @return array<string, string>|null
     */
    private function getReturnTypeAtoms(Method $method, Definition $scope): ?array
    {
        $atoms   = [];
        $classes = $method->getReturnClassTypes();

        foreach (array_keys($method->getReturnTypes()) as $type) {
            if ('object' === $type) {
                $atoms += [] === $classes ? ['object' => 'object'] : [];

                continue;
            }

            $atoms += 'null' === $type ? ['null' => 'null'] : $this->getScalarAtom(self::MASK_TYPES[$type] ?? $type);
        }

        foreach ($classes as $class) {
            $atoms += $this->getClassAtom($class, $scope);
        }

        return [] === $atoms ? null : $atoms;
    }

    /**
     * Returns the atoms of a union, or null when a member has no place in the arg-info.
     *
     * @return array<string, string>|null
     */
    private function getUnionType(array $members, bool $nullable, Definition $scope): ?array
    {
        $atoms = $nullable ? ['null' => 'null'] : [];

        foreach ($members as $member) {
            $dataType = $member['data-type'] ?? null;

            if (isset($member['cast'])) {
                $atoms += $this->getClassAtom($member['cast']['value'], $scope);
            } elseif ('null' === $dataType || 'object' === $dataType) {
                $atoms[$dataType] = $dataType;
            } elseif (isset(self::MASK_TYPES[$dataType])) {
                $atoms += $this->getScalarAtom(self::MASK_TYPES[$dataType]);
            } else {
                return null;
            }
        }

        return $atoms;
    }

    /**
     * Returns the atoms of a reflected type through the converter Zephir builds its own
     * definitions with.
     *
     * @return array<string, string>|null
     *
     * @throws CompilerException
     */
    private function getReflectedType(?ReflectionType $type, ReflectionClass $declaring, string $context): ?array
    {
        $members = $this->typeConverter->getMembers($type, $declaring, $context);

        if ([] === $members) {
            return null;
        }

        $atoms = [];

        foreach ($members as $member) {
            if (isset($member['cast'])) {
                $atoms += $this->getReflectedClassAtom($member['cast']['value']);

                continue;
            }

            $atom = self::REFLECTED_TYPES[$member['data-type']] ?? $member['data-type'];
            if (self::MIXED === $atom) {
                return [self::MIXED => self::MIXED];
            }

            $atoms[$atom] = $atom;
        }

        return $atoms;
    }

    /**
     * Returns the atom of a class a reflected type names; `static` is its own atom.
     *
     * @return array<string, string>
     */
    private function getReflectedClassAtom(string $name): array
    {
        $name = ltrim($name, '\\');

        return 'static' === strtolower($name) ? ['static' => 'static'] : ['class:' . strtolower($name) => $name];
    }

    /**
     * Returns the atom of a class a Zephir method names, resolved where the method is written.
     *
     * @return array<string, string>
     */
    private function getClassAtom(string $name, Definition $scope): array
    {
        switch (strtolower($name)) {
            case 'static':
                return ['static' => 'static'];
            case 'self':
                $name = $scope->getCompleteName();
                break;
            case 'parent':
                $name = (string) $scope->getExtendsClass();
                break;
            default:
                $name = Name::fetchFQN($name, $scope->getSourceNamespace(), $scope->getAliasManager());
        }

        return ['class:' . strtolower(ltrim($name, '\\')) => ltrim($name, '\\')];
    }

    /**
     * Returns the atom of a built-in type.
     *
     * @return array<string, string>
     */
    private function getScalarAtom(string $type): array
    {
        return [$type => $type];
    }
}
