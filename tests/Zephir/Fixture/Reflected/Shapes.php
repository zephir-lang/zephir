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

namespace Zephir\Test\Fixture\Reflected;

/**
 * A userland class with typed, by-reference, variadic and defaulted
 * parameters, constants of every scalar kind and members of every visibility.
 */
class Shapes extends Base implements Greeter
{
    public const WHOLE = 5;
    public const RATIO = 0.1;
    public const FLAG = true;
    public const OFF = false;
    public const NOTHING = null;
    public const QUOTED = "a\"b";
    private const HIDDEN = 'x';

    public static $counter = 0;

    public $open;

    protected $guarded;

    private $secret;

    public function greet(string $name, string $punctuation = '!'): string
    {
        return self::GREETING . $name . $punctuation;
    }

    public function typed(int $a, ?Base $b, string|int $c = 'x', ?array $d = null): ?string
    {
        return null;
    }

    public function byReference(array &$items, $flag = false): void
    {
        // Reflection fixture: only the signature is read.
    }

    public function variadic($first, ...$rest): void
    {
        // Reflection fixture: only the signature is read.
    }

    public function onlyVariadic(string ...$names): int
    {
        return 0;
    }

    public function defaults($a = null, $b = [1, 2], $c = self::WHOLE, $d = PHP_INT_MAX): void
    {
        // Reflection fixture: only the signature is read.
    }

    public static function helper(): void
    {
        // Reflection fixture: only the signature is read.
    }

    final public function sealed(): void
    {
        // Reflection fixture: only the signature is read.
    }

    protected function build(array $options = []): array
    {
        return $options;
    }

    protected function guarded(): void
    {
        // Reflection fixture: only the signature is read.
    }

    private function hidden(): void
    {
        // Reflection fixture: only the signature is read.
    }
}
