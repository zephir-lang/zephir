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

namespace Zephir\Test\Fixture\Variance;

use Countable;

/**
 * Methods of one shape each for the variance checker to compare against.
 */
interface Contract
{
    public function plain($a);

    public function pair($a, $b);

    public function typed(string $a): string;

    public function mixedParameter(mixed $a): mixed;

    public function optional(string $a = ''): void;

    public function reference(&$a): void;

    public function variadic(string ...$rest): void;

    public function returnsInt(): int;

    public function returnsNothing();

    public function returnsVoid(): void;

    public function returnsStatic(): static;

    public function returnsNullableInt(): ?int;

    public function returnsCountable(): Countable;

    public function takesDescendant(Descendant $a): void;

    public function returnsAncestor(): Ancestor;

    public function returnsBool(): bool;

    public function returnsObject(): object;

    public function takesNullableAncestor(?Ancestor $a): void;

    public static function create(): void;
}
