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

namespace Zephir\Test\Fixture\Flatten\Lazy;

/**
 * A userland declaration a flattening test reads at compile time.
 */
interface Contract
{
    public const FOO = 1;
    public const QUOTED = 'it\'s "q" \\ $x';

    public function classTypes(Target $a, ?Target $b, self $c, string|Target|null $d): void;

    public function unionTypes(int|string $a, array|bool $b, ?int $c, mixed $d): void;

    public function objectTypes(object $a, ?object $b, callable $c, ?callable $d, callable|string $e): void;

    public function variadicClass(Target ...$items): void;

    public function variadicNullableClass(?Target ...$items): void;

    public function variadicClasses(Target|Contract ...$items): void;

    public function variadicBuiltin(string ...$items): void;

    public function variadicNullableBuiltin(?int ...$items): void;

    public function variadicObject(object ...$items): void;

    public function variadicUntyped(...$items): void;

    public function variadicUnion(int|string ...$items): void;

    public function mixedTypes(mixed $y, mixed $x = null, mixed $z = 'd'): void;

    public function scalarDefaults(int $a = 1, float $b = 0.1, string $c = 'x', bool $d = false, ?string $e = null): void;

    public function arrayDefaults(array $a = [], array $b = [1, 2], array $c = ['a' => 1]): void;

    public function constantDefaults(int $a = PHP_INT_MAX, int $b = self::FOO, int $c = Target::BAR): void;

    public function returnsVoid(): void;

    public function returnsClass(): Target;

    public function returnsCallable(): callable;

    public function returnsNullable(): ?Target;

    public function returnsUnion(): int|string|null;

    public function returnsClasses(): Target|Contract;

    public function returnsSelf(): self;

    public function returnsArray(): array;

    public function returnsMixed(): mixed;

    public function returnsUntyped();

    public static function create(): static;
}
