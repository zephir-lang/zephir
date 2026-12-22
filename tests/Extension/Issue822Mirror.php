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

namespace Extension;

use ArrayObject;
use Closure;
use Error;
use Issue822NotLoaded;
use RuntimeException;
use Traversable;

use function array_shift;
use function current;

/**
 * Stub\Issue822 written in PHP: the methods the extension is compared with.
 *
 * @see https://github.com/zephir-lang/zephir/issues/822
 */
class Issue822Mirror
{
    public const TEXT = 'text';
    public const CLASS_NAME = 'ArrayObject';

    public $type;

    public $calls = 0;

    public function isThis($value): bool
    {
        return $value instanceof $this;
    }

    public function isOwnClass($value): bool
    {
        return $value instanceof Issue822Mirror;
    }

    public function isSelf($value): bool
    {
        return $value instanceof self;
    }

    public function isStatic($value): bool
    {
        return $value instanceof static;
    }

    public function isInternalClass($value): bool
    {
        return $value instanceof ArrayObject;
    }

    public function isNotLoaded($value): bool
    {
        return $value instanceof Issue822NotLoaded;
    }

    public function isMixed(mixed $value): bool
    {
        return $value instanceof ArrayObject;
    }

    public function isInt(int $value): bool
    {
        return $value instanceof ArrayObject;
    }

    public function isLong(int $value): bool
    {
        return $value instanceof ArrayObject;
    }

    public function isDouble(float $value): bool
    {
        return $value instanceof ArrayObject;
    }

    public function isBool(bool $value): bool
    {
        return $value instanceof ArrayObject;
    }

    public function isChar(): bool
    {
        $value = 'c';

        return $value instanceof ArrayObject;
    }

    public function isString(string $value): bool
    {
        return $value instanceof ArrayObject;
    }

    public function isArray(array $value): bool
    {
        return $value instanceof ArrayObject;
    }

    public function literals(): array
    {
        return [
            'text' instanceof ArrayObject,
            '' instanceof Issue822Mirror,
            5 instanceof ArrayObject,
            1.5 instanceof $this,
            true instanceof ArrayObject,
            null instanceof ArrayObject,
            'c' instanceof ArrayObject,
            [] instanceof ArrayObject,
            [1, 2] instanceof Traversable,
            self::TEXT instanceof ArrayObject,
            ('text') instanceof ArrayObject,
        ];
    }

    public function isComparison($left, $right): bool
    {
        return ($left < $right) instanceof ArrayObject;
    }

    public function isCast($value): bool
    {
        return ((int) $value) instanceof ArrayObject;
    }

    public function isRemainder(int $left, int $right): bool
    {
        return ($left % $right) instanceof ArrayObject;
    }

    public function isClassOf($value, $type): bool
    {
        return $value instanceof $type;
    }

    public function isClassOfMixed($value, mixed $type): bool
    {
        return $value instanceof $type;
    }

    public function isNamed($value, string $type): bool
    {
        return $value instanceof $type;
    }

    public function isIntClassOf(int $value, $type): bool
    {
        return $value instanceof $type;
    }

    public function isLiteralClassOf($type): bool
    {
        return 5 instanceof $type;
    }

    public function isPropertyClass($value): bool
    {
        return $value instanceof $this->type;
    }

    public function isElementClass($value, array $types): bool
    {
        return $value instanceof $types['key'];
    }

    public function isReturnedClass($value, $type): bool
    {
        return $value instanceof ($this->countCall($type));
    }

    public function isIntReturnedClass(int $value, $type): bool
    {
        return $value instanceof ($this->countCall($type));
    }

    public function isLiteralName($value): bool
    {
        return $value instanceof ('ArrayObject');
    }

    public function isQualifiedLiteralName($value): bool
    {
        return $value instanceof ('\\Extension\\Issue822Mirror');
    }

    public function isShortLiteralName($value): bool
    {
        return $value instanceof ('Issue822Mirror');
    }

    public function isEmptyLiteralName($value): bool
    {
        return $value instanceof ('');
    }

    public function isConstantName($value): bool
    {
        return $value instanceof (self::CLASS_NAME);
    }

    public function ifClassOf($value, $type): string
    {
        $result = 'no';

        if ($value instanceof $type) {
            $result = 'yes';
        }

        return $result;
    }

    public function ifNotClassOf($value, $type): string
    {
        if (!($value instanceof $type)) {
            return 'no';
        }

        return 'yes';
    }

    public function whileClassOf(array $values, $type): int
    {
        $count = 0;

        while (current($values) instanceof $type) {
            array_shift($values);
            $count += 1;
        }

        return $count;
    }

    public function andClassOf(bool $first, $value, $type): bool
    {
        return $first && $value instanceof $type;
    }

    public function orClassOf(bool $first, $value, $type): bool
    {
        return $first || $value instanceof $type;
    }

    public function ternaryClassOf($value, $type): string
    {
        return $value instanceof $type ? 'yes' : 'no';
    }

    public function caughtClassOf($value, $type): string
    {
        try {
            if ($value instanceof $type) {
                return 'yes';
            }

            return 'no';
        } catch (Error $e) {
            return $e->getMessage();
        }
    }

    public function closureIsThis(): Closure
    {
        return function ($value) {
            return $value instanceof $this;
        };
    }

    public function closureIsClassOf($type): Closure
    {
        return function ($value) use ($type) {
            return $value instanceof $type;
        };
    }

    public function catchNotLoaded($exception): string
    {
        try {
            throw $exception;
        } catch (Issue822NotLoaded $e) {
            return 'not loaded';
        }

        return 'nothing';
    }

    public function catchAfterNotLoaded($exception): string
    {
        try {
            throw $exception;
        } catch (Issue822NotLoaded $e) {
            return 'not loaded';
        } catch (RuntimeException $e) {
            return $e->getMessage();
        }

        return 'nothing';
    }

    public function countCall($type)
    {
        $this->calls += 1;

        return $type;
    }
}
