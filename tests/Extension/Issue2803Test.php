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

use AllowDynamicProperties;
use ArrayIterator;
use ArrayObject;
use Closure;
use Exception;
use Iterator;
use IteratorAggregate;
use PHPUnit\Framework\TestCase;
use ReflectionClass;
use stdClass;
use Stub\Issue2803;
use Stub\Issue2803Props;
use Traversable;

use function array_keys;
use function array_reverse;
use function count;
use function debug_zval_dump;
use function iterator_to_array;
use function memory_get_usage;
use function ob_get_clean;
use function ob_start;
use function restore_error_handler;
use function set_error_handler;

/**
 * A `for` loop over a value of unknown type iterates it like PHP's `foreach`:
 * each case runs the Zephir method and the same loop written in PHP on fresh
 * sources and compares the result, the warnings and the calls made on the
 * iterator.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2803
 */
final class Issue2803Test extends TestCase
{
    private Issue2803 $zep;

    protected function setUp(): void
    {
        $this->zep = new Issue2803();
    }

    /**
     * @return array<string, array{0: Closure(): mixed}>
     */
    public static function sourceProvider(): array
    {
        return [
            'empty array'        => [static fn () => []],
            'packed array'       => [static fn () => [1, 2, 3]],
            'packed with a hole' => [static function () {
                $a = [1, 2, 3];
                unset($a[1]);

                return $a;
            }],
            'hash array'         => [static fn () => ['a' => 1, 5 => 'x', 'b' => null]],
            'Iterator'           => [static fn () => new Issue2803LoggingIterator(['a' => 1, 'b' => 2])],
            'empty Iterator'     => [static fn () => new Issue2803LoggingIterator([])],
            'IteratorAggregate'  => [static fn () => new Issue2803Aggregate(['x' => 1, 'y' => 2])],
            'ArrayIterator'      => [static fn () => new ArrayIterator(['a' => 1, 'b' => 2])],
            'ArrayObject'        => [static fn () => new ArrayObject([3 => 'c', 4 => 'd'])],
            'Generator'          => [static fn () => (static function () {
                yield 'g' => 1;
                yield 'h' => 2;
            })()],
            'stdClass'           => [static function () {
                $o    = new stdClass();
                $o->a = 1;
                $o->b = [2];

                return $o;
            }],
            'object with hidden and unset properties' => [static fn () => new Issue2803PhpProps()],
            'Zephir object seen from another class'   => [static fn () => new Issue2803Props()],
        ];
    }

    /**
     * @return array<string, array{0: Closure(): mixed}>
     */
    public static function nonIterableProvider(): array
    {
        return [
            'null'  => [static fn () => null],
            'int'   => [static fn () => 5],
            'float' => [static fn () => 1.5],
            'true'  => [static fn () => true],
            'false' => [static fn () => false],
        ];
    }

    /**
     * @dataProvider sourceProvider
     * @dataProvider nonIterableProvider
     */
    public function testKeysAndValues(Closure $source): void
    {
        $this->assertSameRun(
            $this->loop(static function ($s): array {
                $out = [];
                foreach ($s as $k => $v) {
                    $out[] = [$k, $v];
                }

                return $out;
            }, $source),
            $this->loop(fn ($s) => $this->zep->pairs($s), $source)
        );
    }

    /**
     * @dataProvider sourceProvider
     * @dataProvider nonIterableProvider
     */
    public function testValues(Closure $source): void
    {
        $this->assertSameRun(
            $this->loop(static function ($s): array {
                $out = [];
                foreach ($s as $v) {
                    $out[] = $v;
                }

                return $out;
            }, $source),
            $this->loop(fn ($s) => $this->zep->values($s), $source)
        );
    }

    /**
     * `for _, v in x` is `foreach ($x as $v)`: the key is never fetched.
     *
     * @dataProvider sourceProvider
     */
    public function testDiscardedKeyIsNotFetched(Closure $source): void
    {
        $this->assertSameRun(
            $this->loop(static function ($s): array {
                $out = [];
                foreach ($s as $v) {
                    $out[] = $v;
                }

                return $out;
            }, $source),
            $this->loop(fn ($s) => $this->zep->discardKey($s), $source)
        );
    }

    /**
     * @dataProvider sourceProvider
     */
    public function testKeysOnly(Closure $source): void
    {
        $this->assertSameRun(
            $this->loop(static function ($s): array {
                $out = [];
                foreach ($s as $k => $v) {
                    $out[] = $k;
                }

                return $out;
            }, $source),
            $this->loop(fn ($s) => $this->zep->keysOnly($s), $source)
        );
    }

    /**
     * The key and the value keep the last element, and what they held when the
     * loop does not run.
     *
     * @dataProvider sourceProvider
     * @dataProvider nonIterableProvider
     */
    public function testLastKeyAndValueStay(Closure $source): void
    {
        $this->assertSameRun(
            $this->loop(static function ($s): array {
                $k = 'before';
                $v = 'before';
                foreach ($s as $k => $v) {
                }

                return [$k, $v];
            }, $source),
            $this->loop(fn ($s) => $this->zep->last($s), $source)
        );
    }

    /**
     * A generator step keeps its place in the loop across each `yield`.
     *
     * @dataProvider sourceProvider
     */
    public function testGeneratorYieldsEachElement(Closure $source): void
    {
        $this->assertSameRun(
            $this->loop(static function ($s): array {
                $pairs     = [];
                $generator = (static function () use ($s) {
                    foreach ($s as $k => $v) {
                        yield $k => $v;
                    }
                })();
                foreach ($generator as $k => $v) {
                    $pairs[] = [$k, $v];
                }

                return $pairs;
            }, $source),
            $this->loop(function ($s): array {
                $pairs = [];
                foreach ($this->zep->generated($s) as $k => $v) {
                    $pairs[] = [$k, $v];
                }

                return $pairs;
            }, $source)
        );
    }

    public function testReverseWalksArraysFromTheEnd(): void
    {
        $a = [1, 2, 3, 4];
        unset($a[2]);
        $h = ['a' => 1, 'b' => 2];

        foreach ([[], [1, 2, 3], $a, $h] as $array) {
            $expected = [];
            foreach (array_reverse($array, true) as $k => $v) {
                $expected[] = [$k, $v];
            }

            $this->assertSame($expected, $this->zep->reversed($array));
        }
    }

    public function testContinueAndBreak(): void
    {
        $this->assertSame([1, 3], $this->zep->skipAndStop([1, 2, 3, 4, 5], 2, 4));
        $this->assertSame([1, 3], $this->zep->skipAndStop(new ArrayIterator([1, 2, 3, 4, 5]), 2, 4));
        $this->assertSame([2], $this->zep->skipAndStop(new Issue2803Aggregate([1, 2, 3]), 1, 3));
    }

    public function testNestedLoops(): void
    {
        $outer = ['p' => [1, 2], 'q' => new ArrayIterator([3]), 'r' => new Issue2803Aggregate([4, 5])];

        $this->assertSame([['p', 1], ['p', 2], ['q', 3], ['r', 4], ['r', 5]], $this->zep->nested($outer));
        $this->assertSame(
            [['p', 1], ['p', 2], ['q', 3], ['r', 4], ['r', 5]],
            $this->zep->nested(new ArrayIterator($outer))
        );
    }

    /**
     * An exception from the iterator in a `try` is caught there.
     */
    public function testIteratorExceptionIsCaughtByTheEnclosingTry(): void
    {
        foreach (['rewind', 'valid', 'current', 'key', 'next'] as $method) {
            $expected = (static function (Issue2803LoggingIterator $s): string {
                $out = '';
                try {
                    foreach ($s as $v) {
                        $out .= $v;
                    }
                } catch (Exception $e) {
                    return $out . '|caught:' . $e->getMessage();
                }

                return $out . '|done';
            })(new Issue2803LoggingIterator(['a', 'b'], $method));

            $this->assertSame(
                $expected,
                $this->zep->caught(new Issue2803LoggingIterator(['a', 'b'], $method)),
                $method
            );
        }

        $this->assertSame('|caught:no iterator', $this->zep->caught(new Issue2803ThrowingAggregate()));
    }

    /**
     * Returning from inside the loop releases the iterator.
     */
    public function testReturnInsideTheLoop(): void
    {
        $this->assertSame(1, $this->zep->returnsFirst([1, 2]));
        $this->assertSame('a', $this->zep->returnsFirst(new Issue2803LoggingIterator(['a', 'b'])));
        $this->assertSame(1, $this->zep->returnsFirst(new Issue2803PhpProps()));
        $this->assertNull($this->zep->returnsFirst([]));
    }

    /**
     * Leaving a loop early releases what it holds: an unreleased hash iterator
     * of a property loop would grow the engine's iterator table on each call.
     */
    public function testLeavingTheLoopEarlyReleasesTheIterator(): void
    {
        $props    = new Issue2803PhpProps();
        $iterator = new ArrayIterator(['a', 'b']);
        $array    = [1, 2];
        $throws   = new Issue2803ThrowingAggregate();

        foreach ([false, true] as $measured) {
            $before = memory_get_usage();
            for ($i = 0; $i < 2000; ++$i) {
                $this->zep->returnsFirst($props);
                $this->zep->returnsFirst($iterator);
                $this->zep->returnsFirst($array);
                $this->zep->skipAndStop($props, null, 1);
                $this->zep->caught($throws);
            }

            if ($measured) {
                $this->assertSame($before, memory_get_usage());
            }
        }
    }

    public function testPropertiesSeenFromTheirOwnClass(): void
    {
        $this->assertSame([['pub', 1], ['prot', 2], ['priv', 3]], (new Issue2803Props())->walk());
        $this->assertSame([['pub', 1], ['prot', 2], ['priv', 3]], (new Issue2803Props())->walkOther(new Issue2803Props()));
        $this->assertSame([['pub', 1]], (new Issue2803Props())->walkOther(new Issue2803PhpProps()));
    }

    /**
     * In the scope of the class, PHP shows its private property and hides a
     * dynamic one of a subclass that has the same name.
     */
    public function testDynamicPropertyNamedLikeAPrivateOne(): void
    {
        $object       = new Issue2803DynamicProps();
        $object->priv = 'dynamic';

        $this->assertSame([['pub', 1], ['prot', 2], ['priv', 3]], $object->walk());
    }

    /**
     * The loop walks the live property table, as PHP does: a property added in
     * the body is reached, one removed ahead of the cursor is not.
     */
    public function testPropertiesChangedDuringTheLoop(): void
    {
        $make = static function (): stdClass {
            $o    = new stdClass();
            $o->a = 1;
            $o->b = 2;

            return $o;
        };

        $o        = $make();
        $expected = [];
        foreach ($o as $k => $v) {
            if ('a' === $k) {
                $o->c = 3;
                unset($o->b);
            }
            $expected[] = $k;
        }

        $this->assertSame($expected, $this->zep->renameDuring($make()));
    }

    /**
     * The value is copied out of a reference, so writing the referenced
     * variable later leaves what the loop collected alone.
     */
    public function testReferenceElementsAreCopiedOut(): void
    {
        $y   = 1;
        $z   = 2;
        $arr = [&$y, &$z];

        $values = $this->zep->values($arr);
        $pairs  = $this->zep->pairs($arr);
        $y      = 10;
        $z      = 20;

        $this->assertSame([1, 2], $values);
        $this->assertSame([[0, 1], [1, 2]], $pairs);
    }

    /**
     * A loop over references gives every reference back.
     */
    public function testReferenceElementsAreReleased(): void
    {
        $y   = 1;
        $arr = [&$y, &$y, &$y];

        $before = $this->refcounts($arr);
        $this->zep->countLoops($arr, 3);
        $this->zep->values($arr);

        $this->assertSame($before, $this->refcounts($arr));
    }

    public function testStringsIterateTheirCharacters(): void
    {
        $this->assertSame(['a', 'b'], $this->zep->values('ab'));
        $this->assertSame([[1, 'b'], [0, 'a']], $this->zep->reversed('ab'));
        $this->assertSame(['x', 'y'], iterator_to_array($this->zep->generated('xy')));
    }

    public function testIteratorBuiltinCallsCurrentBeforeKey(): void
    {
        $php = new Issue2803LoggingIterator(['a' => 1, 'b' => 2]);
        $out = [];
        foreach ($php as $k => $v) {
            $out[] = [$k, $v];
        }

        $zep = new Issue2803LoggingIterator(['a' => 1, 'b' => 2]);

        $this->assertSame($out, $this->zep->viaIterator($zep));
        $this->assertSame($php->log, $zep->log);
        $this->assertSame([['x', 1], ['y', 2]], $this->zep->viaIterator(new Issue2803Aggregate(['x' => 1, 'y' => 2])));
    }

    public function testIteratorBuiltinExceptionIsCaughtByTheEnclosingTry(): void
    {
        foreach (['rewind', 'valid', 'current', 'next'] as $method) {
            $this->assertStringContainsString(
                '|caught:' . $method,
                $this->zep->viaIteratorCaught(new Issue2803LoggingIterator(['a', 'b'], $method)),
                $method
            );
        }
    }

    /**
     * @requires PHP >= 8.4
     */
    public function testLazyObjectIsInitializedFirst(): void
    {
        $make = static fn () => (new ReflectionClass(Issue2803PhpProps::class))->newLazyGhost(
            static function (Issue2803PhpProps $o): void {
                $o->pub = 'ready';
            }
        );

        $expected = [];
        foreach ($make() as $k => $v) {
            $expected[] = [$k, $v];
        }

        $this->assertSame([['pub', 'ready']], $expected);
        $this->assertSame($expected, $this->zep->pairs($make()));
    }

    /**
     * @param Closure(mixed): mixed $loop
     * @param Closure(): mixed      $source
     *
     * @return array{result: mixed, errors: list<string>, log: list<string>|null}
     */
    private function loop(Closure $loop, Closure $source): array
    {
        $s      = $source();
        $errors = [];
        set_error_handler(static function (int $no, string $message) use (&$errors): bool {
            $errors[] = $no . ': ' . $message;

            return true;
        });

        try {
            $result = $loop($s);
        } finally {
            restore_error_handler();
        }

        return [
            'result' => $result,
            'errors' => $errors,
            'log'    => $s instanceof Issue2803LoggingIterator ? $s->log : null,
        ];
    }

    private function assertSameRun(array $expected, array $actual): void
    {
        $this->assertSame($expected, $actual);
    }

    private function refcounts(array $arr): string
    {
        ob_start();
        debug_zval_dump($arr);

        return (string) ob_get_clean();
    }
}

/**
 * Records every call PHP's `foreach` makes on it, and throws from one method
 * when asked to.
 */
final class Issue2803LoggingIterator implements Iterator
{
    /** @var list<string> */
    public array $log = [];

    private array $keys;

    private int $position = 0;

    public function __construct(private array $items, private string $throwIn = '')
    {
        $this->keys = array_keys($items);
    }

    public function rewind(): void
    {
        $this->record('rewind');
        $this->position = 0;
    }

    public function valid(): bool
    {
        $this->record('valid');

        return $this->position < count($this->keys);
    }

    public function current(): mixed
    {
        $this->record('current');

        return $this->items[$this->keys[$this->position]];
    }

    public function key(): mixed
    {
        $this->record('key');

        return $this->keys[$this->position];
    }

    public function next(): void
    {
        $this->record('next');
        ++$this->position;
    }

    /**
     * `rewind`, `valid` and `next` throw on their first call, `current` and
     * `key` on the second element.
     */
    private function record(string $method): void
    {
        $this->log[] = $method;
        if ($method !== $this->throwIn) {
            return;
        }

        if (('current' === $method || 'key' === $method) && 1 !== $this->position) {
            return;
        }

        throw new Exception($method);
    }
}

final class Issue2803Aggregate implements IteratorAggregate
{
    public function __construct(private array $items)
    {
    }

    public function getIterator(): Traversable
    {
        return new ArrayIterator($this->items);
    }
}

final class Issue2803ThrowingAggregate implements IteratorAggregate
{
    public function getIterator(): Traversable
    {
        throw new Exception('no iterator');
    }
}

/**
 * Only `pub` is visible from outside, and `typed` is never initialized.
 */
class Issue2803PhpProps
{
    public $pub = 1;

    public int $typed;

    protected $prot = 2;

    private $priv = 3;
}

/**
 * Assigning `priv` from outside adds a dynamic property, since the parent's
 * private `priv` is not visible there.
 */
#[AllowDynamicProperties]
final class Issue2803DynamicProps extends Issue2803Props
{
}
