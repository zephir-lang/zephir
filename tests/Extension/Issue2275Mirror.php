<?php

/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view
 * the LICENSE file that was distributed with this source code.
 */

/*
 * Written without `strict_types`, like the calls a Zephir method makes.
 */

namespace Extension;

/**
 * Stub\Issue2275 written in PHP.
 */
class Issue2275Mirror extends Issue2275MirrorBase
{
    public const NAME = 'name';

    public static function visible(): string
    {
        return 'visible';
    }

    protected static function guarded(): string
    {
        return 'guarded';
    }

    private function hidden(): string
    {
        return 'hidden';
    }

    public function intValue(int $a)
    {
        return $a;
    }

    public function doubleValue(float $a)
    {
        return $a;
    }

    public function boolValue(bool $a)
    {
        return $a;
    }

    public function stringValue(string $a)
    {
        return $a;
    }

    public function arrayValue(array $a)
    {
        return $a;
    }

    public function objectValue(object $a)
    {
        return $a;
    }

    public function reassigned(string $a)
    {
        $a .= '!';

        return $a;
    }

    public function reassignedOptional(?string $a = null)
    {
        if ($a === null) {
            return 'none';
        }

        $a .= '!';

        return $a;
    }

    public function reassignedDefault(string $a = 'text')
    {
        $a .= '!';

        return $a;
    }

    public function constantDefault(string $a = self::NAME)
    {
        return $a;
    }

    public function runTimeDefault(string $a = PHP_VERSION)
    {
        $a .= '!';

        return $a;
    }

    public function captured(string $a)
    {
        $add = function () use (&$a) {
            $a .= '!';
        };
        $add();

        return $a;
    }

    public static function staticReassigned(string $a)
    {
        $a .= '!';

        return $a;
    }

    public function callableValue(callable $a)
    {
        return $a;
    }

    public function callableReassigned(callable $a)
    {
        $a = 'reassigned';

        return $a;
    }

    public function callableOptional(?callable $a = null)
    {
        return $a;
    }

    public function callableOptionalReassigned(?callable $a = null)
    {
        if ($a === null) {
            $a = 'strlen';
        }

        return $a;
    }

    public static function staticCallable(callable $a)
    {
        return $a;
    }

    public function objectOptional(?object $a = null)
    {
        return $a;
    }

    public function mixedOptional(mixed $a = null)
    {
        return $a;
    }

    public function mixedDefault(mixed $a = 5)
    {
        return $a;
    }

    public function mixedRunTimeDefault(mixed $a = PHP_VERSION_ID)
    {
        return $a;
    }

    public function order(callable $first, string $second, int $third = 1)
    {
        $second .= '!';

        return [$first, $second, $third];
    }

    public function optionals(int $first = 1, ?callable $second = null, string $third = 'third')
    {
        return [$first, $second, $third];
    }

    public function steps(string $a, callable $b)
    {
        $a .= '!';

        yield $a;
        yield $b;
    }

    public function passHidden()
    {
        return $this->callableValue([$this, 'hidden']);
    }

    public function passSelf()
    {
        return $this->callableValue('self::guarded');
    }

    public function passToAnother(Issue2275MirrorBase $other)
    {
        return $other->baseCallable([$this, 'hidden']);
    }

    public function passNumber()
    {
        return $this->callableValue(5);
    }

    public function passArray()
    {
        return $this->reassigned([1]);
    }

    public function passInt()
    {
        return $this->reassigned(5);
    }

    public function passToFunction(mixed $name, mixed $text)
    {
        return issue2275_check([$this, $name], $text);
    }

    public function intVariadic(int ...$a)
    {
        return $a;
    }

    public function doubleVariadic(float ...$a)
    {
        return $a;
    }

    public function boolVariadic(bool ...$a)
    {
        return $a;
    }

    public function stringVariadic(string ...$a)
    {
        return $a;
    }

    public function arrayVariadic(array ...$a)
    {
        return $a;
    }

    public function objectVariadic(object ...$a)
    {
        return $a;
    }

    public function callableVariadic(callable ...$a)
    {
        return $a;
    }

    public function classVariadic(Issue2275MirrorBase ...$a)
    {
        return $a;
    }

    public function unionVariadic(int|string ...$a)
    {
        return $a;
    }

    public function nullableVariadic(\stdClass|float|null ...$a)
    {
        return $a;
    }

    public function mixedVariadic(mixed ...$a)
    {
        return $a;
    }

    public static function staticVariadic(int ...$a)
    {
        return $a;
    }

    public function variadicAfterOthers(string $first, int $second = 2, int ...$a)
    {
        return [$first, $second, $a];
    }

    public function passHiddenToVariadic()
    {
        return $this->callableVariadic('strlen', [$this, 'hidden']);
    }
}

function issue2275_check(callable $a, string $b)
{
    $b .= '!';

    return [$a, $b];
}
