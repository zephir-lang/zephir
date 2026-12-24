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

use Closure;
use ErrorException;
use PHPUnit\Framework\TestCase;
use Throwable;

use function class_exists;
use function error_reporting;
use function explode;
use function get_class;
use function json_encode;
use function memory_get_usage;
use function preg_quote;
use function preg_replace;
use function restore_error_handler;
use function serialize;
use function set_error_handler;
use function str_replace;

require_once __DIR__ . '/Issue609Mirror.php';

/**
 * Runs a scenario on a Zephir class and on the same class in plain PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
abstract class Issue609TestCase extends TestCase
{
    /**
     * The static properties of a class, to compare them too.
     */
    protected static function statics(string $class): array
    {
        return [];
    }

    /**
     * Scenarios that call one method twice on the same object.
     *
     * @param array<string, array> $calls the arguments by `method` or `method: case`
     *
     * @return array<string, array{Closure}>
     */
    protected static function callsTwice(array $calls): array
    {
        $scenarios = [];
        foreach ($calls as $name => $arguments) {
            $method           = explode(':', $name)[0];
            $scenarios[$name] = [static function ($c) use ($method, $arguments) {
                $object = new $c();
                $result = [$object->$method(...$arguments)];

                return [$result, $object, static::statics($c), $object->$method(...$arguments)];
            }];
        }

        return $scenarios;
    }

    /**
     * A scenario that calls a method with an object, and gives what is left in
     * it, also after an error.
     *
     * @param Closure(): object $create
     *
     * @return array{Closure}
     */
    protected static function leaves(Closure $create, string $method, ...$arguments): array
    {
        return [static function ($c) use ($create, $method, $arguments) {
            $object = $create();
            try {
                $result = (new $c())->$method($object, ...$arguments);
            } catch (Throwable $e) {
                $result = self::thrown($e, $c);
            }

            return [$result, $object];
        }];
    }

    protected function assertBehavesLike(string $php, string $zephir, Closure $scenario): void
    {
        $this->assertSame(
            self::printed(self::outcome($scenario, $php), $php),
            self::printed(self::outcome($scenario, $zephir), $zephir)
        );
    }

    /**
     * A leak grows with every round. Xdebug's develop mode grows in the first
     * one only, by what it keeps of the exceptions.
     */
    protected function assertKeepsNoMemory(Closure $call): void
    {
        for ($i = 0; $i < 5; ++$i) {
            $call();
        }

        for ($round = 0, $growth = 1; $round < 2 && $growth > 0; ++$round) {
            $before = memory_get_usage();
            for ($i = 0; $i < 1000; ++$i) {
                $call();
            }

            $growth = memory_get_usage() - $before;
        }

        $this->assertLessThanOrEqual(0, $growth);
    }

    /**
     * What a method returned and left in the variable, for each value.
     */
    protected static function after(string $class, string $method, array $values, ...$arguments): array
    {
        $results = [];
        foreach ($values as $value) {
            $result    = issue609_weak(new $class(), $method, $value, ...$arguments);
            $results[] = [$result, $value];
        }

        return $results;
    }

    /**
     * @return mixed what the scenario returned, or the error it threw, a
     *               warning included
     */
    protected static function outcome(Closure $scenario, string $class)
    {
        class_exists(Issue609Target::class);
        set_error_handler(static function (int $severity, string $message) {
            if (error_reporting() & $severity) {
                throw new ErrorException($message);
            }
        });

        try {
            return $scenario($class);
        } catch (Throwable $e) {
            return self::thrown($e, $class);
        } finally {
            restore_error_handler();
        }
    }

    /**
     * An error without what differs between the twins: the name of the class,
     * and the call site PHP adds for a user function.
     */
    protected static function thrown(Throwable $e, string $class): array
    {
        return [
            get_class($e),
            preg_replace('/, called in .*$/', '', str_replace($class, 'Issue609', $e->getMessage())),
        ];
    }

    /**
     * The value with its types and with what is shared by reference in it, a
     * class of either twin under the same name.
     */
    protected static function printed($value, string $class): string
    {
        return preg_replace(
            '/([Os]):\d+:"(\0?)' . preg_quote($class, '/') . '/',
            '$1:"$2Issue609',
            serialize($value)
        ) . json_encode($value);
    }
}
