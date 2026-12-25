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

namespace Zephir\Class\Method;

use ArrayAccess;
use Countable;
use Iterator;
use Zephir\Exception\CompilerException;
use Zephir\Types\Types;

use function count;

/**
 * Represents the parameters defined in a method.
 */
class Parameters implements Countable, Iterator, ArrayAccess
{
    /**
     * List of Optional parameters (with default value)
     */
    private array $optionalParameters = [];
    private int   $position           = 0;
    /**
     * List of Required parameters
     */
    private array $requiredParameters = [];

    /**
     * Mirrors Method::BYREF_SHADOW_SUFFIX: the C identifier a by-reference
     * captured parameter keeps its native value under.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2668
     */
    public const BYREF_SHADOW_SUFFIX = '_byref';

    /**
     * @throws CompilerException
     */
    public function __construct(private array $parameters)
    {
        foreach ($parameters as $parameter) {
            if (!empty($parameter['reference']) && !empty($parameter['const'])) {
                throw new CompilerException(
                    "Parameter '" . $parameter['name'] . "' cannot be both 'const' and a reference",
                    $parameter
                );
            }
        }
    }

    public function count(): int
    {
        return count($this->parameters);
    }

    public function countOptionalParameters(): int
    {
        return count($this->optionalParameters);
    }

    public function countRequiredParameters(): int
    {
        return count($this->requiredParameters);
    }

    public function current(): mixed
    {
        return $this->parameters[$this->position];
    }

    /**
     * Whether the method declares a variadic parameter (e.g. `...rest`).
     */
    public function hasVariadicParameter(): bool
    {
        return $this->getVariadicParameter() !== null;
    }

    /**
     * Returns the variadic parameter definition, if any.
     */
    public function getVariadicParameter(): ?array
    {
        foreach ($this->parameters as $parameter) {
            if (!empty($parameter['variadic'])) {
                return $parameter;
            }
        }

        return null;
    }

    /**
     * @param array<string, true> $byRefCaptured parameter names a closure
     *                                           captures by reference, whose
     *                                           value lives under a shadow C
     *                                           identifier
     *
     * @see https://github.com/zephir-lang/zephir/issues/2668
     */
    public function fetchParameters(bool $isMethodInternal, array $byRefCaptured = []): array
    {
        $parameters = [];

        foreach ($this->parameters as $parameter) {
            /**
             * The variadic parameter is not fetched through zephir_fetch_params;
             * its array is populated separately from the trailing arguments.
             */
            if (!empty($parameter['variadic'])) {
                continue;
            }

            $name     = $parameter['name'];
            $dataType = self::storageType($parameter);

            if (isset($byRefCaptured[$name])) {
                $name .= self::BYREF_SHADOW_SUFFIX;
            }

            $parameters[] = match ($dataType) {
                Types::T_OBJECT,
                Types::T_CALLABLE,
                Types::T_RESOURCE,
                Types::T_VARIABLE,
                Types::T_MIXED => $isMethodInternal ? $name : '&' . $name,
                default        => ($isMethodInternal ? $name : '&' . $name) . '_param',
            };

            if (isset($parameter['default'])) {
                $this->optionalParameters[] = $parameter;
            } else {
                $this->requiredParameters[] = $parameter;
            }
        }

        return $parameters;
    }

    /**
     * The type of the C local a parameter arrives in. A parameter taken by
     * reference is the caller's own variable, so it stays a zval whatever it
     * is declared as; the declared type is checked in place.
     *
     * @see https://github.com/zephir-lang/zephir/issues/609
     */
    public static function storageType(array $parameter): string
    {
        return empty($parameter['reference'])
            ? $parameter['data-type'] ?? Types::T_VARIABLE
            : Types::T_VARIABLE;
    }

    public function getOptionalParameters(): array
    {
        return $this->optionalParameters;
    }

    /**
     * Return internal parameters.
     */
    public function getParameters(): array
    {
        return $this->parameters;
    }

    public function getRequiredParameters(): array
    {
        return $this->requiredParameters;
    }

    public function hasNullableParameters(): bool
    {
        foreach ($this->optionalParameters as $parameter) {
            if (isset($parameter['default']['type']) && $parameter['default']['type'] === 'null') {
                return true;
            }
        }

        return false;
    }

    public function key(): int
    {
        return $this->position;
    }

    public function next(): void
    {
        ++$this->position;
    }

    public function offsetExists(mixed $offset): bool
    {
        return isset($this->parameters[$offset]);
    }

    public function offsetGet(mixed $offset): mixed
    {
        return $this->parameters[$offset];
    }

    public function offsetSet(mixed $offset, mixed $value): void
    {
        $this->parameters[$offset] = $value;
    }

    public function offsetUnset(mixed $offset): void
    {
        unset($this->parameters[$offset]);
    }

    /**
     * Resolves the defaults, once the constants they read are known.
     *
     * @throws CompilerException
     */
    public function resolveDefaults(ParameterDefaults $defaults): void
    {
        foreach ($this->parameters as $index => $parameter) {
            $this->parameters[$index] = $defaults->resolve($parameter);
        }
    }

    public function rewind(): void
    {
        $this->position = 0;
    }

    public function valid(): bool
    {
        return isset($this->parameters[$this->position]);
    }
}
