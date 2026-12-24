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

use ArrayAccess;
use ArrayObject;
use Closure;
use Exception;
use Iterator;
use LogicException;
use Throwable;

/**
 * Arguments for the Issue1824 tests, and one call seen from the outside.
 *
 * An argument that is a closure is a factory: each side gets an object of its
 * own, and what the object recorded is part of the comparison.
 */
trait Issue1824Subjects
{
    use AssertsPhpParity;

    /**
     * Calls a method with every list of arguments, compiled and in plain PHP.
     */
    private function assertSameAsPhp(string $compiled, string $php, string $method, array $calls): void
    {
        foreach ($calls as $number => $arguments) {
            $this->assertMatchesPhp(
                static fn () => self::observe([$compiled, $method], $arguments),
                static fn () => self::observe([$php, $method], $arguments),
                "in $method(), call $number"
            );
        }
    }

    /**
     * The result, the output and what every argument recorded.
     */
    private static function observe(callable $subject, array $arguments): array
    {
        $arguments = self::build($arguments);

        ob_start();
        try {
            $result = $subject(...$arguments);
            if ($result instanceof Iterator && !$result instanceof ArrayObject) {
                $result = iterator_to_array($result, false);
            }
        } catch (Throwable $e) {
            $result = get_class($e) . ': ' . $e->getMessage();
        } finally {
            $output = ob_get_clean();
        }

        // An exception holds the arguments of every call up to the test runner.
        $arguments = array_map(
            static fn ($value) => $value instanceof Throwable
                ? get_class($value) . ': ' . $value->getMessage()
                : $value,
            $arguments
        );

        return [$result, $output, $arguments];
    }

    /**
     * Calls the factories in a list, nested ones included.
     */
    private static function build(array $values): array
    {
        return array_map(
            static fn ($value) => match (true) {
                $value instanceof Closure => $value(),
                is_array($value)          => self::build($value),
                default                   => $value,
            },
            $values
        );
    }

    /**
     * An ArrayAccess that records its calls.
     */
    private static function arrayAccess(array $data): Closure
    {
        return static fn () => new class (self::build($data)) implements ArrayAccess {
            public array $calls = [];

            public function __construct(public array $data)
            {
            }

            public function offsetExists($offset): bool
            {
                $this->calls[] = ['exists', $offset];

                return array_key_exists($offset, $this->data);
            }

            #[\ReturnTypeWillChange]
            public function offsetGet($offset)
            {
                $this->calls[] = ['get', $offset];

                return $this->data[$offset] ?? null;
            }

            public function offsetSet($offset, $value): void
            {
                $this->calls[] = ['set', $offset];

                $this->data[$offset] = $value;
            }

            public function offsetUnset($offset): void
            {
                throw new LogicException('Never unset');
            }
        };
    }

    /**
     * An object with magic properties that records its calls.
     */
    private static function magic(array $data): Closure
    {
        return static fn () => new class (self::build($data)) {
            public array $calls = [];

            private array $data;

            public function __construct(array $data)
            {
                $this->data = $data;
            }

            public function __isset($name)
            {
                $this->calls[] = ['isset', $name];

                return array_key_exists($name, $this->data);
            }

            public function __get($name)
            {
                $this->calls[] = ['get', $name];

                return $this->data[$name] ?? null;
            }

            public function __set($name, $value)
            {
                $this->calls[] = ['set', $name];

                $this->data[$name] = $value;
            }
        };
    }

    /**
     * An object whose methods record that they ran, with properties the
     * caller may not read.
     */
    private static function recorder(): Closure
    {
        return static fn () => new class () {
            public array $calls = [];

            protected ?int $typed;

            private $secret = 1;

            public function hit($value)
            {
                $this->calls[] = $value;

                return $value;
            }

            public function boom()
            {
                throw new Exception('boom');
            }
        };
    }

    private static function plain(array $properties): Closure
    {
        return static fn () => (object) self::build($properties);
    }

    /**
     * Every pair of $values.
     */
    private static function pairs(array $values, array ...$more): array
    {
        return self::combine($values, $values, ...$more);
    }

    /**
     * Every combination of one value of each list.
     */
    private static function combine(array ...$lists): array
    {
        $rows = [[]];
        foreach ($lists as $list) {
            $next = [];
            foreach ($rows as $row) {
                foreach ($list as $value) {
                    $next[] = [...$row, $value];
                }
            }
            $rows = $next;
        }

        return $rows;
    }
}
