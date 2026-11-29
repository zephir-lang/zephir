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

use ReflectionException;
use ReflectionParameter;
use Zephir\Exception\CompilerException;

use function count;
use function sprintf;

/**
 * Converts a reflected parameter into the parameter node the Zephir parser
 * builds.
 *
 * In strict mode a type or default Zephir cannot represent raises a
 * CompilerException. In lenient mode that part falls back to a plain `variable`
 * type and to the raw PHP default value. In signature-only mode no parameter
 * carries a type, which is what a call site needs of a class it does not compile.
 */
class ParameterConverter
{
    private TypeConverter $typeConverter;

    private DefaultValueConverter $defaultConverter;

    public function __construct(private bool $strict = true, private bool $signatureOnly = false)
    {
        $this->typeConverter    = new TypeConverter();
        $this->defaultConverter = new DefaultValueConverter();
    }

    /**
     * Converts a parameter. `mandatory` keeps the parser's meaning (the `!`
     * type modifier), so it is always 0 and a parameter is required when it has
     * no `default`.
     *
     * @throws CompilerException
     */
    public function convert(ReflectionParameter $parameter): array
    {
        $context = $this->getContext($parameter);
        $node    = [
            'type'      => 'parameter',
            'name'      => $parameter->getName(),
            'const'     => 0,
            'data-type' => 'variable',
            'mandatory' => 0,
        ];

        if (!$this->signatureOnly) {
            $node = $this->getTypeNode($parameter, $context) + $node;
        }

        if ($parameter->isOptional() && !$parameter->isVariadic()) {
            $node['default'] = $this->getDefaultNode($parameter, $context);
        }

        // A by-reference parameter is rejected by Parameters, so lenient and signature-only modes drop the flag.
        $node['reference'] = $this->strict && !$this->signatureOnly && $parameter->isPassedByReference() ? 1 : 0;

        if ($parameter->isVariadic()) {
            $node['variadic'] = 1;
        }

        return $node;
    }

    /**
     * Returns the type keys of the node: `data-type`, plus `cast` for a single
     * class or `data-types` for several types.
     *
     * @throws CompilerException
     */
    private function getTypeNode(ReflectionParameter $parameter, string $context): array
    {
        try {
            $members = $this->typeConverter->getMembers(
                $parameter->getType(),
                $parameter->getDeclaringClass(),
                $context
            );
        } catch (CompilerException $exception) {
            if ($this->strict) {
                throw $exception;
            }

            return [];
        }

        if (0 === count($members)) {
            return [];
        }

        if (count($members) > 1) {
            return ['data-type' => 'variable', 'data-types' => $members];
        }

        if (isset($members[0]['cast'])) {
            return ['data-type' => 'variable', 'cast' => $members[0]['cast']];
        }

        return ['data-type' => $members[0]['data-type']];
    }

    /**
     * Returns the default as an expression node; lenient mode falls back to the raw PHP value.
     *
     * @throws CompilerException
     */
    private function getDefaultNode(ReflectionParameter $parameter, string $context): mixed
    {
        try {
            return $this->defaultConverter->getParameterDefault($parameter, $context);
        } catch (CompilerException $exception) {
            if ($this->strict) {
                throw $exception;
            }
        }

        try {
            return $parameter->getDefaultValue();
        } catch (ReflectionException) {
            // Internal parameters can have no readable default; any value marks it optional.
            return true;
        }
    }

    /**
     * Names the parameter for error messages.
     */
    private function getContext(ReflectionParameter $parameter): string
    {
        $function = $parameter->getDeclaringFunction();
        $class    = $parameter->getDeclaringClass();

        return sprintf(
            'parameter $%s of %s%s()',
            $parameter->getName(),
            $class ? $class->getName() . '::' : '',
            $function->getName()
        );
    }
}
