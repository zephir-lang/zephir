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

use ReflectionMethod;
use ReflectionNamedType;
use ReflectionType;
use Zephir\Exception\CompilerException;

use function sprintf;

/**
 * Converts the reflected return type of a method into the `return-type` node
 * the Zephir parser builds.
 *
 * In strict mode a return type Zephir cannot represent raises a
 * CompilerException. In lenient mode the method is left without a return type.
 */
class ReturnTypeConverter
{
    private TypeConverter $typeConverter;

    public function __construct(private bool $strict = true)
    {
        $this->typeConverter = new TypeConverter();
    }

    /**
     * Returns the node, or null when the method declares no return type.
     *
     * @throws CompilerException
     */
    public function convert(ReflectionMethod $method): ?array
    {
        $type = $method->getReturnType();

        if (null === $type) {
            return null;
        }

        if ($type instanceof ReflectionNamedType && 'void' === $type->getName()) {
            return ['type' => 'return-type', 'void' => 1];
        }

        return $this->getTypeList($method, $type);
    }

    /**
     * Returns the node of a return type other than `void`; lenient mode leaves out one Zephir cannot represent.
     *
     * @throws CompilerException
     */
    private function getTypeList(ReflectionMethod $method, ReflectionType $type): ?array
    {
        try {
            $members = $this->typeConverter->getMembers(
                $type,
                $method->getDeclaringClass(),
                sprintf('the return type of %s::%s()', $method->getDeclaringClass()->getName(), $method->getName())
            );
        } catch (CompilerException $exception) {
            if ($this->strict) {
                throw $exception;
            }

            return null;
        }

        $list = [];

        foreach ($members as $member) {
            $list[] = $this->getListItem($member);
        }

        return ['type' => 'return-type', 'list' => $list, 'void' => 0];
    }

    /**
     * Wraps a type member as a return type list item.
     */
    private function getListItem(array $member): array
    {
        if (isset($member['cast'])) {
            return ['type' => 'return-type-parameter', 'cast' => $member['cast'], 'collection' => 0];
        }

        return ['type' => 'return-type-parameter', 'data-type' => $member['data-type'], 'mandatory' => 0];
    }
}
