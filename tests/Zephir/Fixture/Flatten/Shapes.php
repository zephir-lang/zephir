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

namespace Zephir\Test\Fixture\Flatten;

use Countable;

/**
 * Userland interface covering one parameter, default and return type shape per
 * method, written exactly as a PHP 8.0 library would.
 */
interface Shapes extends Ancestor
{
    /**
     * The first constant.
     */
    public const FOO = 1;
    public const NAME = 'shapes';
    public const RATIO = 0.1;
    public const FLAG = true;
    public const NOTHING = null;
    public const ITEMS = [1, 2];
    public const MAP = ['a' => 1, 'b' => [true, null]];
    public const INT_KEYS = [5 => 'a', 7 => 'b'];
    public const TRICKY = "a\"b\\c\nd";

    /**
     * A class type, a nullable class type and a union with a class.
     */
    public function classTypes(Other $a, ?Other $b, self $c, string|Other|null $d): void;

    public function unionTypes(int|string $a, array|bool $b, ?int $c, mixed $d, object $e, callable $f): void;

    public function scalarDefaults(
        int $a = 1,
        float $b = 0.1,
        float $c = 0.30000000000000004,
        string $d = 'x',
        bool $e = false,
        ?string $f = null,
        int $g = -1
    ): void;

    public function arrayDefaults(array $a = [], array $b = [1, 2], array $c = ['a' => 1, 'b' => [true, null]]): void;

    public function constantDefaults(
        int $a = PHP_INT_MAX,
        int $b = self::FOO,
        int $c = Other::BAR,
        int $d = \PHP_INT_SIZE,
        $e = null
    ): void;

    public function iterableType(iterable $a): void;

    public function byReference(array &$a, string ...$rest): void;

    public function variadic(...$items): void;

    public static function create(): static;

    public function returnsVoid(): void;

    public function returnsNullable(): ?Other;

    public function returnsClass(): Other;

    public function returnsSelf(): self;

    public function returnsUnion(): int|string|null;

    public function returnsBuiltin(): array;

    public function returnsMixed(): mixed;

    public function returnsUntyped();

    public function acceptsCountable(Countable $a): Countable;
}
