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
use Exception;
use Issue2747TypedRefHolder;
use Issue2797Mirror;
use PHPUnit\Framework\TestCase;
use stdClass;
use Stub\Issue2797;
use Throwable;

use function addslashes;
use function array_slice;
use function count;
use function gc_collect_cycles;
use function memory_get_peak_usage;
use function memory_get_usage;
use function memory_reset_peak_usage;
use function sprintf;
use function str_repeat;
use function str_replace;
use function strlen;

use const PHP_INT_MAX;

/**
 * A write into a property array copies a shared or immutable array once, as
 * PHP does: the kernel writes through the property's own slot and never puts
 * a second copy back. A compound assignment to a static property applies the
 * operator to the property in place, PHP's ZEND_ASSIGN_STATIC_PROP_OP, so
 * `.=` extends the string and `+=` adds to the array the property owns.
 *
 * Every case runs against Issue2797Mirror, the same code in plain PHP.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2797
 */
final class Issue2797Test extends TestCase
{
    use AssertsPhpParity;

    /**
     * Elements of the array a property shares, about 1.3 MB: a second copy
     * cannot hide in the slack.
     */
    private const SHARED_SIZE = 20000;

    /**
     * What Zephir may allocate around a call that PHP does not, such as its
     * memory frame. A copy of the smallest array below is over 5 KiB.
     */
    private const SLACK = 2048;

    protected function tearDown(): void
    {
        foreach ([Issue2797::class, Issue2797Mirror::class] as $class) {
            $class::$shared = [];
            $class::$value  = null;
            $class::$count  = 0;
            $class::$text   = '';
        }
    }

    /**
     * The probe must see a second copy, or a test that finds none proves
     * nothing.
     *
     * @requires function memory_reset_peak_usage
     */
    public function testTheProbeSeesASecondCopy(): void
    {
        $array = self::sharedArray();

        $one = $this->peakOf(static function () use ($array): void {
            $copy   = $array;
            $copy[] = 1;
        });
        $two = $this->peakOf(static function () use ($array): void {
            $first    = $array;
            $first[]  = 1;
            $second   = $array;
            $second[] = 1;
        });

        $this->assertGreaterThan($one + self::SLACK, $two);
    }

    /**
     * @return array<string, array{string, string, array<int, mixed>, bool}>
     */
    public static function propertyArrayWrites(): array
    {
        return [
            'this->p[k] = v'           => ['items', 'setItem', ['new', 1], false],
            'this->p[] = v'            => ['items', 'appendItem', [1], false],
            'unset this->p[k]'         => ['items', 'unsetItem', ['k5'], false],
            'this->p[k] += v'          => ['items', 'addItem', ['k5', 1], false],
            'target->p[k] = v'         => ['items', 'setOn', [null, 'new', 1], false],
            'array_shift(this->p)'     => ['items', 'shiftItems', [], false],
            'this->p[k][j] = v'        => ['items', 'setNested', ['row', 'new', 1], true],
            'this->p[k][] = v'         => ['items', 'appendNested', ['row', 1], true],
            'unset this->p[k][j]'      => ['items', 'unsetNested', ['row', 'k5'], true],
            'self::p[k] = v'           => ['shared', 'setShared', ['new', 1], false],
            'self::p[] = v'            => ['shared', 'appendShared', [1], false],
            'unset self::p[k]'         => ['shared', 'unsetShared', ['k5'], false],
            'self::p[k] += v'          => ['shared', 'addShared', ['k5', 1], false],
            'self::p[k][j] = v'        => ['shared', 'setSharedNested', ['row', 'new', 1], true],
            'first write of a default' => ['seeded', 'setSeeded', ['new', 1], false],
            'first append to default'  => ['seeded', 'appendSeeded', [1], false],
            'first unset of a default' => ['seeded', 'unsetSeeded', ['k5'], false],
        ];
    }

    /**
     * The property shares its array with the test, or holds the immutable
     * default of a new object, so the write separates it: one copy, as in
     * PHP, and the array the test holds is left as it was. A nested write
     * also separates the inner array, and both are large, so a second copy
     * of either shows.
     *
     * @dataProvider propertyArrayWrites
     *
     * @requires function memory_reset_peak_usage
     *
     * @param array<int, mixed> $arguments
     */
    public function testAWriteCopiesThePropertyArrayOnceAsPhpDoes(
        string $target,
        string $method,
        array $arguments,
        bool $nested
    ): void {
        $prepare = static function (string $class) use ($target, $method, $arguments, $nested): array {
            $array = self::sharedArray();
            if ($nested) {
                $array['row'] = self::sharedArray();
            }

            $object = new $class();
            $held   = null;

            if ('items' === $target) {
                $object->items = $array;
                $held          = $object->items;
            } elseif ('shared' === $target) {
                $class::$shared = $array;
                $held           = $class::$shared;
            }

            if ('setOn' === $method) {
                $arguments[0] = $object;
            }

            $operation = static function () use ($object, $method, $arguments): void {
                $object->$method(...$arguments);
            };
            $state     = static function () use ($object, $class, $target, $held, $nested): array {
                $now = match ($target) {
                    'items'  => $object->items,
                    'shared' => $class::$shared,
                    default  => $object->getSeeded(),
                };

                if ($nested) {
                    $now  = $now['row'];
                    $held = $held['row'];
                }

                return [count($now), array_slice($now, -2, 2, true), $now['k5'] ?? 'unset', null === $held ? 0 : count($held)];
            };

            return [$operation, $state];
        };

        $this->assertPeakAsPhp($prepare);
    }

    /**
     * @return array<string, array{string, string}>
     */
    public static function staticConcats(): array
    {
        return [
            'PHP, untyped'      => [Issue2797Mirror::class, 'concat'],
            'PHP, typed'        => [Issue2797Mirror::class, 'concatText'],
            'Zephir, untyped'   => [Issue2797::class, 'concat'],
            'Zephir, typed'     => [Issue2797::class, 'concatText'],
        ];
    }

    /**
     * `self::s .= x` extends the string the property owns. One byte more
     * stays within the same run of 4 KiB pages, so the engine reallocates it
     * where it is; reading it out first made the append copy it whole. The
     * first call, with nothing to append, fills the method's run-time cache
     * outside the measure: a full arena page makes that a new page.
     *
     * @dataProvider staticConcats
     *
     * @requires function memory_reset_peak_usage
     */
    public function testAStaticConcatAppendsInPlace(string $class, string $method): void
    {
        $length = (1 << 20) - 4096;
        $field  = 'concat' === $method ? 'value' : 'text';

        $class::$$field = str_repeat('x', $length);
        $class::$method('');
        $peak           = $this->peakOf(static function () use ($class, $method): void {
            $class::$method('y');
        });

        $this->assertLessThan(self::SLACK, $peak, sprintf('%s::%s() peaks at %d bytes', $class, $method, $peak));
        $this->assertSame($length + 1, strlen($class::$$field));
    }

    /**
     * @return array<string, array{string}>
     */
    public static function classes(): array
    {
        return [
            'PHP'    => [Issue2797Mirror::class],
            'Zephir' => [Issue2797::class],
        ];
    }

    /**
     * `self::a += b` adds to the array the property owns, which has room for
     * the new key, instead of building a copy. The first call, with nothing
     * to add, fills the method's run-time cache outside the measure.
     *
     * @dataProvider classes
     *
     * @requires function memory_reset_peak_usage
     */
    public function testAStaticArrayAddAddsInPlace(string $class): void
    {
        $class::$value = self::sharedArray();
        $class::add([]);
        $peak          = $this->peakOf(static function () use ($class): void {
            $class::add(['new' => 1]);
        });

        $this->assertLessThan(self::SLACK, $peak, sprintf('%s::add() peaks at %d bytes', $class, $peak));
        $this->assertCount(self::SHARED_SIZE + 1, $class::$value);
    }

    /**
     * @return array<string, array{string, mixed, mixed}>
     */
    public static function operatorCases(): array
    {
        $operands = [
            'ints'           => [10, 3],
            'float'          => [10, 2.5],
            'numeric string' => ['7', '2'],
            'float string'   => ['1.5', 2],
            'leading digits' => ['5 apples', 2],
            'strings'        => ['ab', 'cd'],
            'null'           => [null, 5],
            'bools'          => [true, true],
            'arrays'         => [[1, 2], [5 => 3]],
            'array and int'  => [[1], 1],
            'zero'           => [10, 0],
            'negative'       => [10, -1],
            'overflow'       => [PHP_INT_MAX, 1],
            'object'         => [1, new stdClass()],
        ];
        $methods  = [
            'add', 'sub', 'mul', 'div', 'mod', 'concat',
            'bitwiseAnd', 'bitwiseOr', 'bitwiseXor', 'shiftLeft', 'shiftRight',
        ];

        $cases = [];
        foreach ($methods as $method) {
            foreach ($operands as $name => [$initial, $operand]) {
                $cases[$method . ', ' . $name] = [$method, $initial, $operand];
            }
        }

        return $cases;
    }

    /**
     * Every operator gives PHP's result, diagnostics and error, and a failed
     * one leaves the property as it was.
     *
     * @dataProvider operatorCases
     */
    public function testEachStaticOperatorMatchesPhp(string $method, mixed $initial, mixed $operand): void
    {
        $this->assertSameAsPhp(static function (string $class) use ($method, $initial, $operand): array {
            $class::$value = $initial;

            return self::outcome(static fn () => $class::$method($operand), static fn () => $class::$value);
        });
    }

    public function testLiteralOperandsMatchPhp(): void
    {
        $this->assertSameAsPhp(static function (string $class): array {
            $class::$value = 'a';
            $class::concatLiterals();
            $concat = $class::$value;

            $class::$value = 1;
            $class::arithmeticLiterals();
            $arithmetic = $class::$value;

            $class::$value = 5;
            $class::bitwiseLiterals();
            $bitwise = $class::$value;

            $class::$value = [1];
            $class::addEmptyArray();
            $emptyArray = $class::$value;

            $class::$value = 'a';
            $stringless    = self::outcome(
                static fn () => $class::concatObject(new ArrayObject()),
                static fn () => $class::$value
            );

            $class::$value = 'a';
            $class::concatObject(new Exception('e'));

            return [$concat, $arithmetic, $bitwise, $emptyArray, $stringless, strlen($class::$value) > 1];
        });
    }

    public function testNativeOperandsMatchPhp(): void
    {
        $this->assertSameAsPhp(static function (string $class): array {
            $class::$value = 'a';
            $class::concatNatives(7, 'z', 1.5, true, 's');
            $concat = $class::$value;

            $class::$value = 100;
            $class::arithmeticNatives(7, 'z', 1.5, true);

            return [$concat, $class::$value];
        });
    }

    /**
     * @return array<string, array{string, string, mixed, mixed}>
     */
    public static function typedCases(): array
    {
        return [
            'int .= digit'         => ['count', 'concatCount', 1, 5],
            'int .= letter'        => ['count', 'concatCount', 1, 'x'],
            'int += float'         => ['count', 'addCount', 1, 2.5],
            'int += integral'      => ['count', 'addCount', 1, 2.0],
            'int /= 2'             => ['count', 'divCount', 5, 2],
            'int /= 0'             => ['count', 'divCount', 5, 0],
            'string .= int'        => ['text', 'concatText', 'x', 5],
            'string += numeric'    => ['text', 'addText', '3', 1],
            'string += non-number' => ['text', 'addText', 'abc', 1],
        ];
    }

    /**
     * A typed static property takes the result only if its type accepts it,
     * coerced as PHP's weak mode coerces it.
     *
     * @dataProvider typedCases
     */
    public function testATypedStaticPropertyChecksTheResultAsPhpDoes(
        string $field,
        string $method,
        mixed $initial,
        mixed $operand
    ): void {
        $this->assertSameAsPhp(static function (string $class) use ($field, $method, $initial, $operand): array {
            $class::$$field = $initial;

            return self::outcome(static fn () => $class::$method($operand), static fn () => $class::$$field);
        });
    }

    /**
     * A static property bound to a typed property by reference checks the
     * result against that property's type.
     */
    public function testAStaticBoundToATypedReferenceChecksItsType(): void
    {
        $this->assertSameAsPhp(static function (string $class): array {
            $holder        = new Issue2747TypedRefHolder();
            $class::$bound = &$holder->i;

            $digit  = self::outcome(static fn () => $class::concatBound('2'), static fn () => $holder->i);
            $letter = self::outcome(static fn () => $class::concatBound('x'), static fn () => $holder->i);
            $float  = self::outcome(static fn () => $class::addBound(0.5), static fn () => $holder->i);

            $plain         = 'a';
            $class::$bound = &$plain;
            $class::concatBound('b');

            return [$digit, $letter, $float, $plain];
        });
    }

    /**
     * PHP evaluates the right-hand side before it reads the property, so a
     * call that changes the property is seen.
     */
    public function testTheRightHandSideIsEvaluatedFirst(): void
    {
        $this->assertSameAsPhp(static function (string $class): array {
            $class::$value = 'start';
            $class::concatBump();
            $concat = $class::$value;

            $class::$value = 2;
            $class::mulBump();

            return [$concat, $class::$value];
        });
    }

    /**
     * The property as its own operand, and a local that read the property
     * before `.=` extended it in place.
     */
    public function testThePropertyAsItsOwnOperand(): void
    {
        $this->assertSameAsPhp(static function (string $class): array {
            $class::$value = str_repeat('ab', 2);
            $class::concatItself();
            $string = $class::$value;

            $class::$value = [1, 2];
            $class::addItself();
            $array = $class::$value;

            $class::$value = 5;
            $class::addItself();
            $number = $class::$value;

            $class::$value = str_repeat('a', 3);
            $before        = $class::concatAfterRead();

            return [$string, $array, $number, $before, $class::$value];
        });
    }

    /**
     * Runs `$operation` and reports what it threw, if anything, and the value
     * it left behind.
     *
     * @return array{0: string, 1: mixed}
     */
    private static function outcome(callable $operation, callable $value): array
    {
        try {
            $operation();
            $thrown = 'none';
        } catch (Throwable $e) {
            $thrown = $e::class . ': ' . $e->getMessage();
        }

        return [$thrown, $value()];
    }

    /**
     * Runs `$run` for the mirror and for the extension and compares the two
     * transcripts, with the class names made the same, as written and as
     * var_export() escapes them.
     *
     * @param callable(string): mixed $run
     */
    private function assertSameAsPhp(callable $run): void
    {
        $normalize = static fn (string $transcript): string => str_replace(
            [Issue2797Mirror::class, addslashes(Issue2797::class), Issue2797::class],
            'C',
            $transcript
        );

        $this->assertSame(
            $normalize($this->transcript(static fn () => $run(Issue2797Mirror::class))),
            $normalize($this->transcript(static fn () => $run(Issue2797::class)))
        );
    }

    /**
     * The extension's peak while it runs the operation `$prepare` built for
     * it is the mirror's, give or take the slack, and both end in the same
     * state. Each side runs once before it is measured, so caches the first
     * call fills are not counted.
     *
     * @param callable(string): array{callable(): void, callable(): array} $prepare
     */
    private function assertPeakAsPhp(callable $prepare): void
    {
        $peaks  = [];
        $states = [];
        foreach ([Issue2797Mirror::class, Issue2797::class] as $class) {
            $prepare($class)[0]();

            [$operation, $state] = $prepare($class);
            $peaks[$class]       = $this->peakOf($operation);
            $states[$class]      = $state();
        }

        $this->assertLessThanOrEqual(
            $peaks[Issue2797Mirror::class] + self::SLACK,
            $peaks[Issue2797::class],
            sprintf('PHP peaks at %d bytes, Zephir at %d', $peaks[Issue2797Mirror::class], $peaks[Issue2797::class])
        );
        $this->assertSame($states[Issue2797Mirror::class], $states[Issue2797::class]);
    }

    /**
     * The bytes allocated at the highest point of `$operation`, above what was
     * in use before it.
     */
    private function peakOf(callable $operation): int
    {
        gc_collect_cycles();
        $base = memory_get_usage();
        memory_reset_peak_usage();

        $operation();

        return memory_get_peak_usage() - $base;
    }

    /**
     * @return array<string, int>
     */
    private static function sharedArray(): array
    {
        $array = [];
        for ($i = 0; $i < self::SHARED_SIZE; $i++) {
            $array['k' . $i] = $i;
        }

        return $array;
    }
}
