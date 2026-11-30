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
use ReflectionClassConstant;
use Zephir\Class\Constant;
use Zephir\Exception\CompilerException;

use function is_float;
use function is_infinite;
use function is_nan;
use function sprintf;

/**
 * Converts reflected class constants into Zephir constants, arrays included. A
 * value Zephir cannot represent (an object or an enum case) raises a
 * CompilerException naming the constant. In lenient mode a float with no
 * literal form (INF, NAN) is kept as a raw `double` value, so reflecting the
 * class never fails.
 */
class ConstantConverter
{
    private DefaultValueConverter $defaultConverter;

    private DocBlockConverter $docBlockConverter;

    public function __construct(private bool $strict = true)
    {
        $this->defaultConverter  = new DefaultValueConverter();
        $this->docBlockConverter = new DocBlockConverter();
    }

    /**
     * Converts every constant of the class, inherited ones included, keyed by
     * name.
     *
     * @return array<string, Constant>
     *
     * @throws CompilerException
     */
    public function convertAll(ReflectionClass $class): array
    {
        $constants = [];

        foreach ($class->getReflectionConstants() as $reflected) {
            $constants[$reflected->getName()] = $this->convert($reflected);
        }

        return $constants;
    }

    /**
     * Converts one constant.
     *
     * @throws CompilerException
     */
    public function convert(ReflectionClassConstant $constant): Constant
    {
        $raw = $constant->getValue();

        if (!$this->strict && is_float($raw) && (is_nan($raw) || is_infinite($raw))) {
            return new Constant(
                $constant->getName(),
                ['type' => 'double', 'value' => $raw],
                $this->docBlockConverter->convert($constant->getDocComment())
            );
        }

        $value = $this->defaultConverter->getValue(
            $raw,
            sprintf('constant %s::%s', $constant->getDeclaringClass()->getName(), $constant->getName())
        );

        return new Constant(
            $constant->getName(),
            $value,
            $this->docBlockConverter->convert($constant->getDocComment())
        );
    }
}
