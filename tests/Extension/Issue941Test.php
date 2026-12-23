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
use Exception;
use Issue941RunTimeMirror;
use PHPUnit\Framework\TestCase;
use ReflectionMethod;
use stdClass;
use Stub\Issue941;
use Stub\Issue941Child;
use Stub\Issue941SecondUser;
use Stub\Issue941Trait;
use Stub\Issue941User;

use function array_map;
use function class_exists;
use function iterator_to_array;
use function memory_get_usage;
use function range;

/**
 * Static variables: `static n = 0;` keeps its value between calls, as `static
 * $n = 0;` does in PHP. A scenario runs on the Zephir class and on the same
 * class in plain PHP, and both have to give the same result.
 *
 * @see https://github.com/zephir-lang/zephir/issues/941
 */
final class Issue941Test extends TestCase
{
    /**
     * PHP 8.0 copies the current static variables into a class when it
     * declares it, so the twins are declared before any scenario runs.
     */
    public static function setUpBeforeClass(): void
    {
        class_exists(Issue941MirrorChild::class);
    }

    /**
     * @dataProvider scenarios
     */
    public function testBehavesLikePhp(Closure $scenario): void
    {
        $this->assertEquals(
            $scenario(Issue941Mirror::class, Issue941MirrorChild::class, Issue941MirrorPhpChild::class),
            $scenario(Issue941::class, Issue941Child::class, Issue941PhpChild::class)
        );
    }

    /**
     * assertEquals() is loose about the type of a scalar.
     *
     * @dataProvider scalarScenarios
     */
    public function testKeepsTypesLikePhp(Closure $scenario): void
    {
        $this->assertSame($scenario(Issue941Mirror::class), $scenario(Issue941::class));
    }

    public static function scenarios(): array
    {
        return [
            'the code of the issue'    => [static fn ($c) => self::calls($c, 'issue', [], [])],
            'keeps its value'          => [static fn ($c) => self::calls($c, 'counter', [], [], [])],
            'shared by instances'      => [static function ($c) {
                $first  = new $c();
                $second = new $c();

                return [$first->counter(), $second->counter(), $first->counter()];
            }],
            'static method'            => [static fn ($c) => [$c::staticCounter(), $c::staticCounter()]],
            'one per method'           => [static fn ($c) => [
                (new $c())->sameNameElsewhere(),
                (new $c())->counter(),
                (new $c())->sameNameElsewhere(),
            ]],
            'inherited method'         => [static fn ($c, $child) => [
                $child::staticCounter(),
                $c::staticCounter(),
                $child::staticCounter(),
                (new $child())->counter(),
                (new $c())->counter(),
                (new $child())->counter(),
            ]],
            'parent call'              => [static fn ($c, $child) => [
                (new $child())->sameNameElsewhere(),
                (new $c())->sameNameElsewhere(),
                (new $child())->sameNameElsewhere(),
            ]],
            'inherited by a PHP class' => [static fn ($c, $child, $phpChild) => [
                $phpChild::staticCounter(),
                $c::staticCounter(),
                $child::staticCounter(),
                $phpChild::staticCounter(),
                (new $phpChild())->counter(),
                (new $c())->counter(),
                (new $phpChild())->counter(),
            ]],
            'unset offset'             => [static fn ($c) => self::calls($c, 'unsetOffset', [], [], [])],
            'object'                   => [static function ($c) {
                $object = new $c();
                $first  = $object->sameObject();
                $second = $object->sameObject();

                return [$first === $second, $second->hits];
            }],
            'object of another class'  => [static fn ($c) => self::calls(
                $c,
                'objectOfAnotherClass',
                [new ArrayObject([1])],
                [new ArrayObject([2])],
                [null]
            )],
            'never used'               => [static fn ($c) => self::calls($c, 'neverUsed', [], [])],
            'recursion'                => [static fn ($c) => self::calls($c, 'recursive', [3], [0], [2])],
            'in a loop'                => [static fn ($c) => self::calls($c, 'inLoop', [], [])],
            'in an if'                 => [static fn ($c) => self::calls($c, 'inIf', [true], [false], [true])],
            'in a switch'              => [static fn ($c) => self::calls($c, 'inSwitch', [1], [2], [3], [2], [1])],
            'in a try'                 => [static fn ($c) => self::calls($c, 'inTry', [false], [true], [false])],
            'captured by value'        => [static function ($c) {
                $first  = (new $c())->captureValue();
                $second = (new $c())->captureValue();

                return [$first(), $first(), $second()];
            }],
            'captured by reference'    => [static function ($c) {
                $first  = (new $c())->captureReference();
                $second = (new $c())->captureReference();

                return [$first(), $second(), $first()];
            }],
            'closure'                  => [static function ($c) {
                $first  = (new $c())->closure();
                $second = (new $c())->closure();

                return [$first(), $first(), $second(), $first()];
            }],
            'closure with a capture'   => [static function ($c) {
                $first  = (new $c())->closureWithCapture(2);
                $second = (new $c())->closureWithCapture(5);

                return [$first(), $first(), $second(), $first()];
            }],
            'closure with $this'       => [static function ($c) {
                $closure = (new $c())->closureWithThis();

                return [$closure('a'), $closure('b')];
            }],
            'closure without a value'  => [static function ($c) {
                $closure = (new $c())->closureWithoutValue();

                return [$closure('a'), $closure(null), $closure('b'), $closure('c')];
            }],
            'closure in static method' => [static function ($c) {
                $closure = $c::closureInStatic();

                return [$closure(), $closure()];
            }],
            'nested closures'          => [static function ($c) {
                $closure           = (new $c())->nestedClosures();
                [$first, $inner]   = $closure();
                [$second, $other]  = $closure();

                return [$first, $second, $inner(), $inner(), $other(), $inner()];
            }],
            'callback'                 => [static fn ($c) => self::calls($c, 'callback', [[1, 2, 3]], [[1, 2, 3]])],
            'cloned closure'           => [static function ($c) {
                $closure = (new $c())->closure();
                $calls   = [$closure(), $closure()];
                $clone   = clone $closure;

                return [$calls, $clone(), $clone(), $closure(), $clone()];
            }],
            'cloned with $this'        => [static function ($c) {
                $closure = (new $c())->closureWithThis();
                $calls   = [$closure('a')];
                $clone   = clone $closure;

                return [$calls, $clone('b'), $closure('c'), $clone('d')];
            }],
            'bound closure'            => [static function ($c) {
                $object       = new $c();
                $object->name = 'bound';
                $closure      = (new $c())->closureWithThis();
                $calls        = [$closure('a')];
                $bound        = Closure::bind($closure, $object);
                $boundTo      = $closure->bindTo($object);

                return [$calls, $bound('b'), $closure('c'), $boundTo('d'), $bound('e')];
            }],
            'bound without a call'     => [static function ($c) {
                $closure = (new $c())->closure();
                $bound   = $closure->bindTo(new $c());

                return [$bound(), $closure(), $closure(), $bound()];
            }],
            'Closure::call()'          => [static function ($c) {
                $object       = new $c();
                $object->name = 'called';
                $closure      = (new $c())->closureWithThis();

                return [$closure->call($object, 'a'), $closure->call($object, 'b'), $closure('c')];
            }],
            'call() after a call'      => [static function ($c) {
                $closure = (new $c())->closure();

                return [$closure(), $closure->call(new $c()), $closure(), $closure->call(new $c())];
            }],
            'call() own reference'     => [static function ($c) {
                $closure = (new $c())->ownReference();

                return [$closure(1), $closure->call(new $c(), 2), $closure->call(new $c(), 3), $closure(4)];
            }],
            'bind own reference'       => [static function ($c) {
                $closure = (new $c())->ownReference();
                $calls   = [$closure(1)];
                $bound   = $closure->bindTo(new $c());

                return [$calls, $bound(2), $bound(3), $closure(4)];
            }],
            'cloned own reference'     => [static function ($c) {
                $closure = (new $c())->ownReference();
                $calls   = [$closure(1)];
                $clone   = clone $closure;

                return [$calls, $clone(2), $clone(3), $closure(4)];
            }],
            'generator'                => [static function ($c) {
                $object = new $c();

                return [
                    iterator_to_array($object->generator()),
                    iterator_to_array($object->generator()),
                ];
            }],
            'inherited generator'      => [static fn ($c, $child, $phpChild) => [
                iterator_to_array((new $child())->generator()),
                iterator_to_array((new $c())->generator()),
                iterator_to_array((new $phpChild())->generator()),
                iterator_to_array((new $child())->generator()),
            ]],
            'interleaved generators'   => [static function ($c) {
                $first  = (new $c())->generator();
                $second = (new $c())->generator();
                $seen   = [$first->current(), $second->current()];
                $first->next();
                $seen[] = $first->current();
                $second->next();
                $seen[] = $second->current();

                return $seen;
            }],
            'generator declares late'  => [static function ($c) {
                $object = new $c();

                return [
                    iterator_to_array($object->generatorDeclaresLate()),
                    iterator_to_array($object->generatorDeclaresLate()),
                ];
            }],
            'reference over a yield'   => [static fn ($c) => iterator_to_array((new $c())->generatorReference())],
            'internal method'          => [static fn ($c) => self::calls($c, 'throughInternal', [], [], [])],
            'magic method'             => [static fn ($c) => [(string) new $c(), (string) new $c()]],
            'through reflection'       => [static function ($c) {
                $method = new ReflectionMethod($c, 'counter');

                return [$method->invoke(new $c()), (new $c())->counter(), $method->invoke(new $c())];
            }],
            'through a callable'       => [static fn ($c) => [
                array_map([$c, 'staticCounter'], []),
                array_map([new $c(), 'recursive'], [1, 1]),
            ]],
        ];
    }

    public static function scalarScenarios(): array
    {
        return [
            'without a value'      => [static fn ($c) => self::calls($c, 'withoutValue', ['a'], [2], [null], [1.5])],
            'several variables'    => [static fn ($c) => self::calls($c, 'several', [], [], [])],
            'literal values'       => [static fn ($c) => self::calls($c, 'literals', [], [], [])],
            'arithmetic'           => [static fn ($c) => self::calls($c, 'arithmetic', [], [], [])],
            'string append'        => [static fn ($c) => self::calls($c, 'concat', ['a'], ['b'], [''])],
            'array writes'         => [static fn ($c) => self::calls($c, 'appendTo', ['k', 1], [5, 'x'], ['k', null])],
            'nested array writes'  => [static fn ($c) => self::calls($c, 'nested', ['x'], ['y'], ['b'])],
            'array copy on write'  => [static fn ($c) => self::calls($c, 'shareThenWrite', [], [], [])],
            'fetch target'         => [static fn ($c) => self::calls(
                $c,
                'fetchInto',
                [['key' => [1]]],
                [[]],
                [['key' => 'x']],
                [[]]
            )],
            'loop variable'        => [static fn ($c) => self::calls($c, 'loopVariable', [[1, 'two']], [[]], [[[3]]], [[]])],
            'destructuring'        => [static fn ($c) => self::calls($c, 'destructure', [['a', [1]]], [[2, 3]], [[0, 0]])],
            'by-reference call'    => [static fn ($c) => self::calls($c, 'referenceArgument', ['ab1'], ['1'], ['cd'])],
            'sorted by reference'  => [static fn ($c) => self::calls($c, 'sorted', [3], [1], [2])],
            'isset, empty, typeof' => [static fn ($c) => self::calls($c, 'checks', [], [])],
        ];
    }

    /**
     * @dataProvider traitScenarios
     */
    public function testTraitBehavesLikePhp(Closure $scenario): void
    {
        $this->assertSame(
            $scenario(
                Issue941MirrorUser::class,
                Issue941MirrorAliasUser::class,
                Issue941MirrorUserChild::class,
                Issue941MirrorUserAgain::class
            ),
            $scenario(
                Issue941PhpUser::class,
                Issue941PhpAliasUser::class,
                Issue941PhpUserChild::class,
                Issue941PhpUserAgain::class
            )
        );
    }

    public static function traitScenarios(): array
    {
        return [
            'one per class'      => [static fn ($user, $other) => [
                (new $user())->traitCounter(),
                (new $user())->traitCounter(),
                (new $other())->traitCounter(),
                (new $user())->traitCounter(),
            ]],
            'one per alias'      => [static fn ($user, $other) => [
                (new $other())->aliased(),
                (new $other())->aliased(),
                (new $other())->traitCounter(),
                (new $other())->aliased(),
            ]],
            'inherited'          => [static fn ($user, $other, $child) => [
                (new $child())->traitCounter(),
                (new $user())->traitCounter(),
                (new $child())->traitCounter(),
            ]],
            'used again'         => [static fn ($user, $other, $child, $again) => [
                (new $again())->traitCounter(),
                (new $user())->traitCounter(),
                (new $again())->traitCounter(),
            ]],
            'static method'      => [static fn ($user, $other) => [
                $user::traitStatic(),
                $other::traitStatic(),
                $other::aliasedStatic(),
                $user::traitStatic(),
            ]],
            'generator'          => [static fn ($user, $other) => [
                iterator_to_array((new $user())->traitGenerator()),
                iterator_to_array((new $other())->traitGenerator()),
                iterator_to_array((new $user())->traitGenerator()),
            ]],
            'closure'            => [static function ($user, $other) {
                $first  = (new $user())->traitClosure();
                $second = (new $other())->traitClosure();

                return [$first(), $first(), $second()];
            }],
        ];
    }

    public function testZephirClassesUsingOneTraitHaveTheirOwn(): void
    {
        $this->assertSame(
            [1, 1, 2, 1, 2, 2],
            [
                (new Issue941User())->traitCounter(),
                (new Issue941SecondUser())->traitCounter(),
                (new Issue941User())->traitCounter(),
                Issue941User::traitStatic(),
                Issue941User::traitStatic(),
                (new Issue941SecondUser())->traitCounter(),
            ]
        );
    }

    /**
     * On PHP 8.0 a closure of a method has a copy of its static variables.
     *
     * @requires PHP 8.1
     */
    public function testClosureOfAMethodSharesWithTheMethod(): void
    {
        $scenario = static function ($class) {
            $closure = Closure::fromCallable([new $class(), 'counter']);
            $start   = $closure();

            return [$closure() - $start, (new $class())->counter() - $start, $closure() - $start];
        };

        $this->assertSame($scenario(Issue941Mirror::class), $scenario(Issue941::class));
    }

    /**
     * PHP computes an initial value when the statement first runs, and
     * accepts one that is not constant from 8.3 on. Zephir always does.
     *
     * @dataProvider runTimeValues
     */
    public function testRunTimeInitialValue(Closure $scenario, array $expected): void
    {
        $this->assertSame($expected, $scenario(Issue941::class));
    }

    /**
     * @requires PHP 8.3
     *
     * @dataProvider runTimeValues
     */
    public function testRunTimeInitialValueIsWhatPhpGives(Closure $scenario, array $expected): void
    {
        $this->assertSame($expected, $scenario(Issue941RunTimeMirror::class));
    }

    public static function runTimeValues(): array
    {
        return [
            'computed once'      => [
                static fn ($c) => self::calls($c, 'runTimeValue', ['abc'], ['a']),
                [3, 3],
            ],
            'uses an earlier one' => [
                static fn ($c) => self::calls($c, 'dependentValues', [], []),
                [[2, 3], [3, 4]],
            ],
            'object'             => [
                static fn ($c) => self::calls($c, 'objectValue', [], []),
                [2, 3],
            ],
            'inner value wins'   => [
                static fn ($c) => self::calls($c, 'recursiveValue', [3], [0], [5]),
                [100, 100, 100],
            ],
            'tried again after an exception' => [
                static function ($c) {
                    try {
                        (new $c())->throwingValue(true);
                        $message = 'not thrown';
                    } catch (Exception $e) {
                        $message = $e->getMessage();
                    }

                    return [$message, (new $c())->throwingValue(false), (new $c())->throwingValue(true)];
                },
                ['no value yet', 7, 7],
            ],
        ];
    }

    /**
     * @dataProvider repeatedCalls
     */
    public function testRepeatedCallsDoNotLeak(Closure $call): void
    {
        $object = new Issue941();
        for ($i = 0; $i < 10; ++$i) {
            $call($object);
        }

        $before = memory_get_usage();
        for ($i = 0; $i < 1000; ++$i) {
            $call($object);
        }

        $this->assertSame(0, memory_get_usage() - $before);
    }

    public static function repeatedCalls(): array
    {
        return [
            'scalar'                => [static function ($o) {
                $o->counter();
            }],
            'refcounted value'      => [static function ($o) {
                $o->withoutValue([1, new stdClass()]);
            }],
            'changing types'        => [static function ($o) {
                $o->literals();
            }],
            'fetch'                 => [static function ($o) {
                $o->fetchInto(['key' => range(1, 5)]);
            }],
            'reference argument'    => [static function ($o) {
                $o->referenceArgument('abc');
            }],
            'loop variable'         => [static function ($o) {
                $o->loopVariable([range(1, 3), range(1, 4)]);
            }],
            'in a loop'             => [static function ($o) {
                $o->inLoop();
            }],
            'exception'             => [static function ($o) {
                $o->inTry(true);
            }],
            'closure'               => [static function ($o) {
                $closure = $o->closureWithCapture(1);
                $closure();
                $closure();
            }],
            'closure never called'  => [static function ($o) {
                $o->closureWithThis();
            }],
            'cloned closure'        => [static function ($o) {
                $closure = $o->closureWithThis();
                $closure('a');
                $clone = clone $closure;
                $clone('b');
            }],
            'bound closure'         => [static function ($o) {
                $closure = $o->closureWithThis();
                $bound   = $closure->bindTo(new Issue941());
                $bound('b');
            }],
            'Closure::call()'       => [static function ($o) {
                $closure = $o->closureWithThis();
                $closure->call(new Issue941(), 'a');
                $closure->call(new Issue941(), 'b');
            }],
            'nested closures'       => [static function ($o) {
                $closure = $o->nestedClosures();
                $closure()[1]();
            }],
            'generator'             => [static function ($o) {
                iterator_to_array($o->generator());
            }],
            'abandoned generator'   => [static function ($o) {
                $o->generator()->current();
            }],
            'generator reference'   => [static function ($o) {
                iterator_to_array($o->generatorReference());
            }],
        ];
    }

    /**
     * The control: memory a static variable does keep is seen.
     */
    public function testAccumulatingValueIsSeenByTheMeasure(): void
    {
        $object = new Issue941();
        $object->appendTo('k', 'warm up');

        $before = memory_get_usage();
        for ($i = 0; $i < 1000; ++$i) {
            $object->appendTo('k', $i);
        }

        $this->assertGreaterThan(10000, memory_get_usage() - $before);
    }

    /**
     * The results of calling a method once for each list of arguments, each
     * time on a new object.
     */
    private static function calls(string $class, string $method, array ...$arguments): array
    {
        return array_map(static fn (array $list) => (new $class())->$method(...$list), $arguments);
    }
}

class Issue941PhpChild extends Issue941
{
}

class Issue941MirrorPhpChild extends Issue941Mirror
{
}

class Issue941PhpUser
{
    use Issue941Trait;
}

class Issue941PhpAliasUser
{
    use Issue941Trait {
        traitCounter as aliased;
        traitStatic as aliasedStatic;
    }
}

class Issue941PhpUserChild extends Issue941PhpUser
{
}

class Issue941PhpUserAgain extends Issue941PhpUser
{
    use Issue941Trait;
}

class Issue941MirrorUser
{
    use Issue941MirrorTrait;
}

class Issue941MirrorAliasUser
{
    use Issue941MirrorTrait {
        traitCounter as aliased;
        traitStatic as aliasedStatic;
    }
}

class Issue941MirrorUserChild extends Issue941MirrorUser
{
}

class Issue941MirrorUserAgain extends Issue941MirrorUser
{
    use Issue941MirrorTrait;
}
