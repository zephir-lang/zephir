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
use ReflectionParameter;
use Throwable;
use Zephir\Exception\CompilerException;
use Zephir\Name;

use function array_values;
use function defined;
use function explode;
use function get_debug_type;
use function is_array;
use function is_bool;
use function is_float;
use function is_infinite;
use function is_int;
use function is_object;
use function is_nan;
use function is_string;
use function sprintf;
use function str_contains;
use function strrpos;
use function substr;
use function var_export;

/**
 * Converts a reflected default or constant value into the expression node the
 * Zephir parser builds for the same literal.
 */
class DefaultValueConverter
{
    /**
     * Converts the default of a parameter. A default written as a constant
     * keeps its constant expression, so it is evaluated in Zephir's scope.
     *
     * @param string $context names the parameter in error messages
     *
     * @throws CompilerException
     */
    public function getParameterDefault(ReflectionParameter $parameter, string $context): array
    {
        if (!$parameter->isDefaultValueAvailable()) {
            throw new CompilerException(sprintf('Cannot read the default value of %s', $context));
        }

        if ($parameter->isDefaultValueConstant()) {
            try {
                $resolved = $parameter->getDefaultValue();
            } catch (Throwable $exception) {
                throw new CompilerException(
                    sprintf('Cannot resolve the default value of %s: %s', $context, $exception->getMessage()),
                    [],
                    0,
                    $exception
                );
            }

            $this->checkRepresentable($resolved, $context);

            return $this->getConstantReference(
                $parameter->getDefaultValueConstantName(),
                $parameter->getDeclaringClass(),
                $context
            );
        }

        return $this->getValue($parameter->getDefaultValue(), $context);
    }

    /**
     * Converts a PHP value, arrays included, into an expression node.
     *
     * @throws CompilerException
     */
    public function getValue(mixed $value, string $context): array
    {
        if (null === $value) {
            return ['type' => 'null'];
        }

        if (is_bool($value)) {
            return ['type' => 'bool', 'value' => $value ? 'true' : 'false'];
        }

        if (is_int($value)) {
            return ['type' => 'int', 'value' => (string) $value];
        }

        if (is_float($value)) {
            return $this->getFloat($value, $context);
        }

        if (is_string($value)) {
            // A quote stays raw, where the parser keeps it escaped; Name::addSlashes() makes both the same C string.
            return ['type' => 'string', 'value' => Name::encodeSource($value)];
        }

        if (is_array($value)) {
            return $this->getArray($value, $context);
        }

        throw new CompilerException(
            sprintf('Cannot represent a value of type %s in Zephir (%s)', get_debug_type($value), $context)
        );
    }

    /**
     * Converts a float; one without a literal form is rejected.
     *
     * @throws CompilerException
     */
    private function getFloat(float $value, string $context): array
    {
        if (is_nan($value) || is_infinite($value)) {
            throw new CompilerException(
                sprintf('Cannot represent the float %s in Zephir (%s)', var_export($value, true), $context)
            );
        }

        return ['type' => 'double', 'value' => var_export($value, true)];
    }

    /**
     * Rejects a value an object sits in, which no constant reference can stand for.
     *
     * @throws CompilerException
     */
    private function checkRepresentable(mixed $value, string $context): void
    {
        if (is_object($value)) {
            throw new CompilerException(
                sprintf('Cannot represent a constant of type %s in Zephir (%s)', get_debug_type($value), $context)
            );
        }

        if (is_array($value)) {
            foreach ($value as $item) {
                $this->checkRepresentable($item, $context);
            }
        }
    }

    /**
     * A list becomes keyless items, anything else keeps every key.
     *
     * @throws CompilerException
     */
    private function getArray(array $value, string $context): array
    {
        if ([] === $value) {
            return ['type' => 'empty-array'];
        }

        $isList = array_values($value) === $value;
        $items  = [];

        foreach ($value as $key => $item) {
            $node = ['value' => $this->getValue($item, $context)];

            if (!$isList) {
                $node = ['key' => $this->getValue($key, $context)] + $node;
            }

            $items[] = $node;
        }

        return ['type' => 'array', 'left' => $items];
    }

    /**
     * Turns a constant name read from reflection into the node the parser
     * builds for `NAME` or `Class::NAME`. A class name is written absolute, so
     * the namespace of the class the node lands in is not prefixed to it.
     *
     * @throws CompilerException
     */
    private function getConstantReference(string $name, ?ReflectionClass $declaring, string $context): array
    {
        if (!str_contains($name, '::')) {
            return ['type' => 'constant', 'value' => $this->getGlobalConstantName($name, $context)];
        }

        [$class, $member] = explode('::', $name, 2);

        $class = match ($class) {
            'self'   => $declaring?->getName(),
            'parent' => $declaring?->getParentClass()?->getName(),
            default  => $class,
        };

        if (null === $class) {
            throw new CompilerException(sprintf('Cannot resolve %s (%s)', $name, $context));
        }

        return [
            'type'  => 'static-constant-access',
            'left'  => ['type' => 'variable', 'value' => '\\' . $class],
            'right' => ['type' => 'variable', 'value' => $member],
        ];
    }

    /**
     * Reflection can name a global constant used inside a namespace with that
     * namespace in front. Zephir has no namespaced constants, so only the
     * global one is representable.
     *
     * @throws CompilerException
     */
    private function getGlobalConstantName(string $name, string $context): string
    {
        $position = strrpos($name, '\\');

        if (false === $position) {
            return $name;
        }

        $short = substr($name, $position + 1);

        if (!defined($name) && defined($short)) {
            return $short;
        }

        throw new CompilerException(
            sprintf('Cannot represent the namespaced constant %s in Zephir (%s)', $name, $context)
        );
    }
}
