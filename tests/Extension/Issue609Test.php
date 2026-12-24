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
use ErrorException;
use ReflectionFunction;
use ReflectionMethod;
use SQLite3;
use Stub\Issue609;
use Throwable;
use TypeError;

use function array_map;
use function extension_loaded;
use function fopen;
use function memory_get_usage;
use function range;
use function restore_error_handler;
use function set_error_handler;

/**
 * References, `&x`. A scenario runs on the Zephir class and on the same class
 * in plain PHP, and both have to give the same result.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
final class Issue609Test extends Issue609TestCase
{
    protected function setUp(): void
    {
        Issue609::$shared       = [1];
        Issue609Mirror::$shared = [1];
    }

    /**
     * @dataProvider parameters
     * @dataProvider calls
     * @dataProvider typedProperties
     */
    public function testBehavesLikePhp(Closure $scenario): void
    {
        $this->assertBehavesLike(Issue609Mirror::class, Issue609::class, $scenario);
    }

    public static function parameters(): array
    {
        return [
            'assign'                    => [static fn ($c) => self::after($c, 'assign', [1, [], null, 's'], 'new')],
            'assign to undefined'       => [static function ($c) {
                (new $c())->assign($undefined, 1);

                return $undefined;
            }],
            'assign to an element'      => [static function ($c) {
                $a = ['k' => 1];
                (new $c())->assign($a['k'], 2);
                (new $c())->assign($a['n']['m'], 3);

                return $a;
            }],
            'append'                    => [static fn ($c) => self::after($c, 'append', [[], [1]], 2)],
            'append shares no copy'     => [static function ($c) {
                $a    = [1];
                $copy = $a;
                (new $c())->append($a, 2);

                return [$a, $copy];
            }],
            'array of the wrong type'   => [static fn ($c) => self::after($c, 'append', ['s'], 2)],
            'nested write'              => [static fn ($c) => self::after($c, 'path', [[], ['gone' => 1, 'k' => 1]], 2)],
            'int'                       => [static fn ($c) => self::after($c, 'increment', [1, 1.0, '5', true], 2)],
            'int without its default'   => [static fn ($c) => self::after($c, 'increment', [1])],
            'int of the wrong type'     => [static fn ($c) => self::after($c, 'increment', ['abc'])],
            'decrement'                 => [static fn ($c) => self::after($c, 'decrement', [1, 1.5, null, PHP_INT_MIN, 'a'])],
            'string'                    => [static fn ($c) => self::after($c, 'concat', ['s', 12, 1.5, ''], 'x')],
            'arithmetic'                => [static fn ($c) => self::after($c, 'arithmetic', [1, 5, 12])],
            'bits'                      => [static fn ($c) => self::after($c, 'bits', [1, 255])],
            'only read'                 => [static fn ($c) => self::after($c, 'read', [1, [1]])],
            'empty'                     => [static fn ($c) => self::after($c, 'isEmpty', [0, [1]])],
            'defaults'                  => [static function ($c) {
                $x    = 1;
                $rest = [2];

                return [
                    (new $c())->withDefault(),
                    (new $c())->withDefault($x),
                    (new $c())->withDefault($x, $rest),
                    $x,
                    $rest,
                ];
            }],
            'typed'                     => [static function ($c) {
                $x      = 1;
                $y      = 'yes';
                $result = issue609_weak(new $c(), 'typed', $x, $y);

                return [$result, $x, $y];
            }],
            'class'                     => [static function ($c) {
                $x = 1.0;
                $y = false;
                $z = new ArrayObject([1]);

                return (new $c())->typed($x, $y, $z);
            }],
            'class of the wrong type'   => [static function ($c) {
                $x = 1.0;
                $y = false;
                $z = [1];

                return (new $c())->typed($x, $y, $z);
            }],
            'union'                     => [static fn ($c) => self::after($c, 'union', [1, 's'])],
            'union of the wrong type'   => [static fn ($c) => self::after($c, 'union', [[]])],
            'nullable'                  => [static fn ($c) => self::after($c, 'nullable', [null, new ArrayObject()])],
            'callable'                  => [static fn ($c) => self::after($c, 'callableParameter', ['max'])],
            'callable of a wrong type'  => [static fn ($c) => self::after($c, 'callableParameter', [5])],
            'callable, unknown'         => [static fn ($c) => self::after($c, 'callableParameter', ['no_such'])],
            'callable, null'            => [static fn ($c) => self::after($c, 'callableParameter', [null])],
            'callable, private'         => [static fn ($c) => (new $c())->callsWithCallable()],
            'callable, optional'        => [static fn ($c) => [
                (new $c())->callableOptional(),
                self::after($c, 'callableOptional', [null, 'max']),
            ]],
            'callable, optional, wrong' => [static fn ($c) => self::after($c, 'callableOptional', [5.5])],
            'object'                    => [static fn ($c) => self::after($c, 'objectParameter', [new ArrayObject()])],
            'object of a wrong type'    => [static fn ($c) => self::after($c, 'objectParameter', ['s'])],
            'object, null'              => [static fn ($c) => self::after($c, 'objectParameter', [null])],
            'object, optional'          => [static fn ($c) => [
                (new $c())->objectOptional(),
                self::after($c, 'objectOptional', [null, new ArrayObject()]),
            ]],
            'object, optional, wrong'   => [static fn ($c) => self::after($c, 'objectOptional', [[]])],
            'mixed'                     => [static fn ($c) => [
                (new $c())->mixedParameter(),
                self::after($c, 'mixedParameter', [null, 1, []]),
            ]],
            'variadic'                  => [static function ($c) {
                $a = 1;
                $b = 2;

                return [(new $c())->variadic(9, $a, $b), (new $c())->variadic(9), $a, $b];
            }],
            'swap'                      => [static function ($c) {
                $a = [1];
                $b = 'b';
                (new $c())->swap($a, $b);

                return [$a, $b];
            }],
            'the same variable twice'   => [static function ($c) {
                $a = [1];
                (new $c())->same($a, $a);

                return $a;
            }],
            'unset'                     => [static fn ($c) => self::after($c, 'unsetParameter', [1])],
            'loop variables'            => [static function ($c) {
                $k      = null;
                $v      = null;
                $object = new $c();
                $object->loops($k, $v, ['a' => 1, 'b' => [2]]);
                $first = [$k, $v];
                $object->range($v);

                return [$first, $v];
            }],
            'caught'                    => [static fn ($c) => self::after($c, 'caught', [null], 'message')[0][0]],
            'fetched'                   => [static function ($c) {
                $x = ['k' => 5];

                return [(new $c())->fetched($x, $x, 'k'), $x, (new $c())->fetched($x, [], 'none'), $x];
            }],
            'destructured'              => [static function ($c) {
                (new $c())->destructured($a, $b, [1, [2]]);

                return [$a, $b];
            }],
            'matched'                   => [static fn ($c) => self::after($c, 'matched', [null, [1], 'x'], 'a12')],
            'passed to a PHP function'  => [static fn ($c) => self::after($c, 'sorted', [[3, 1, 2]])],
            'captured'                  => [static function ($c) {
                $a       = 1;
                $closure = (new $c())->captured($a);
                $first   = $closure();
                $a       = 10;

                return [$first, $closure(), $a];
            }],
            'passed on'                 => [static fn ($c) => self::after($c, 'passesOn', [1])],
            'passed on by value'        => [static fn ($c) => self::after($c, 'passesToValueParameter', [[2, 1]])],
            'closure parameter'         => [static function ($c) {
                $a       = 1;
                $closure = (new $c())->closureParameter();
                $closure($a, 2);

                return $a;
            }],
        ];
    }

    public static function calls(): array
    {
        return [
            'methods'                  => [static fn ($c) => (new $c())->callsMethods()],
            'operator written'         => [static fn ($c) => (new $c())->callsWithWrittenOperator()],
            'function'                 => [static fn ($c) => (new $c())->callsFunction()],
            'constructor'              => [static fn ($c) => (new $c())->callsConstructor()],
            'typed locals'             => [static fn ($c) => (new $c())->callsWithUndeclaredType(1, [2])],
            'properties'               => [static fn ($c) => (new $c())->passesProperties()],
            'elements'                 => [static fn ($c) => (new $c())->passesElements()],
            'named arguments'          => [static fn ($c) => (new $c())->passesNamed()],
            'loop'                     => [static fn ($c) => (new $c())->inLoop([1, 2, 3])],
            'local of a block'         => [static fn ($c) => [(new $c())->blockLocal(true), (new $c())->blockLocal(false)]],
            'callable'                 => [static fn ($c) => (new $c())->callsCallable(static function (&$x) {
                $x = 5;
            })],
            'callable by value'        => [static fn ($c) => (new $c())->callsCallable(static function ($x) {
                $x = 5;
            })],
            'callable function name'   => [static fn ($c) => (new $c())->callsCallable('gettype')],
            'callable with an element' => [static fn ($c) => (new $c())->callsCallableWithElement(static function (&$x) {
                ++$x;
            })],
            'object'                   => [static fn ($c) => (new $c())->callsObject(new Issue609Target(), 'other')],
            'own method by its name'   => [static function ($c) {
                $form = Issue609::class === $c
                    ? new class () extends Issue609 {
                        public function beforeValidation(&$data, $entity)
                        {
                            $data['added'] = $entity;
                        }
                    }
                    : new class () extends Issue609Mirror {
                        public function beforeValidation(&$data, $entity)
                        {
                            $data['added'] = $entity;
                        }
                    };

                return [$form->callsOwnMethodByName(['a' => 1]), (new $c())->callsOwnMethodByName(['a' => 1])];
            }],
            'static by its class name' => [static fn ($c) => (new $c())->callsStaticByName(Issue609Target::class)],
            '__call() gets the value'  => [static fn ($c) => (new $c())->callsMagic(new Issue609Target())],
            'reference returned'       => [static fn ($c) => (new $c())->callsReturningReference(new Issue609Target())],
            'reference kept'           => [static fn ($c) => (new $c())->bindsParameter(new Issue609Target())],
            'optimized functions'      => [static fn ($c) => (new $c())->optimizers()],
            'parentheses'              => [static fn ($c) => (new $c())->parentheses()],
            'variadic PHP function'    => [static fn ($c) => (new $c())->scans('12 34')],
        ];
    }

    /**
     * No write through a reference leaves a typed property with a value of
     * another type.
     */
    public static function typedProperties(): array
    {
        $write = static fn (string $property, string $method, ...$arguments) => [
            static function ($c) use ($property, $method, $arguments) {
                $typed = new Issue609Typed();
                $value = null;

                try {
                    $value = (new $c())->$method($typed->$property, ...$arguments);
                } catch (Throwable $e) {
                    $value = self::thrown($e, $c);
                }

                return [$value, $typed];
            },
        ];

        return [
            'typed: assigned'              => $write('integer', 'assign', 5),
            'typed: coerced'               => $write('integer', 'assign', '5'),
            'typed: wrong value'           => $write('integer', 'assign', 'abc'),
            'typed: null'                  => $write('integer', 'assign', null),
            'typed: nullable'              => $write('nullable', 'assign', null),
            'typed: array'                 => $write('list', 'append', 2),
            'typed: wrong array'           => $write('list', 'assign', 'abc'),
            'typed: null becomes no array' => $write('nullable', 'path', 1),
            'typed: scalar path'           => $write('integer', 'path', 1),
            'typed: added'                 => $write('integer', 'increment', 2),
            'typed: decremented'           => $write('nullable', 'decrement'),
            'typed: divided'               => $write('integer', 'arithmetic'),
            'typed: past the limit'        => $write('number', 'addOne'),
            'typed: concatenated'          => $write('text', 'concat', 'x'),
            'typed: concatenated int'      => [static function ($c) {
                $typed = new Issue609Typed();
                issue609_weak(new $c(), 'union', $typed->integer);

                return $typed;
            }],
            'typed: object'                => $write('child', 'nullable'),
            'typed: loop value'            => [static function ($c) {
                $typed = new Issue609Typed();
                $k     = null;

                try {
                    (new $c())->loops($k, $typed->integer, [1, 'abc', 3]);
                } catch (Throwable $e) {
                    return [$e->getMessage(), $typed, $k];
                }

                return $typed;
            }],
            'typed: range value'           => $write('text', 'range'),
            'typed: caught'                => $write('integer', 'caught', 'message'),
            'typed: fetched'               => $write('integer', 'fetched', ['k' => 'abc'], 'k'),
            'typed: destructured'          => $write('integer', 'destructured', 1, ['abc', 2]),
            'typed: matched'               => $write('integer', 'matched', '12'),
            'typed: matched array'         => $write('list', 'matched', '12'),
            'typed: sorted'                => $write('list', 'sorted'),
            'typed: captured'              => [static function ($c) {
                $typed   = new Issue609Typed();
                $closure = (new $c())->captured($typed->text);

                try {
                    $closure();
                } catch (Throwable $e) {
                    return [$e->getMessage(), $typed];
                }

                return $typed;
            }],
            'typed: past the int limit'    => [static function ($c) {
                $typed    = new Issue609Typed();
                $messages = [];

                foreach (['decrement' => PHP_INT_MIN, 'addOne' => PHP_INT_MAX] as $method => $limit) {
                    $typed->integer = $limit;

                    try {
                        (new $c())->$method($typed->integer);
                    } catch (Throwable $e) {
                        $messages[] = [$e->getMessage(), $typed->integer];
                    }
                }

                return $messages;
            }],
        ];
    }

    /**
     * @dataProvider methodsWithReferences
     */
    public function testReflectionSeesTheReferences(string $method): void
    {
        $describe = static fn ($class) => array_map(
            static fn ($parameter) => [
                $parameter->getName(),
                $parameter->isPassedByReference(),
                $parameter->isVariadic(),
                $parameter->isOptional(),
                (string) $parameter->getType(),
            ],
            (new ReflectionMethod($class, $method))->getParameters()
        );

        $this->assertSame($describe(Issue609Mirror::class), $describe(Issue609::class));
    }

    public static function methodsWithReferences(): array
    {
        return [['assign'], ['append'], ['increment'], ['withDefault'], ['typed'], ['nullable'], ['variadic']];
    }

    /**
     * PHP has no `resource` type, so this follows its functions.
     */
    public function testResourceParameterIsChecked(): void
    {
        $x = fopen('php://memory', 'r');
        $y = fopen('php://memory', 'r');

        $this->assertFalse((new Issue609())->resourceParameter($x, $y));
        $this->assertSame(1, $x);

        $this->expectException(TypeError::class);
        $this->expectExceptionMessage(
            'Stub\Issue609::resourceParameter(): Argument #1 ($x) must be of type resource, int given'
        );
        (new Issue609())->resourceParameter($x);
    }

    public function testFunctionTakesAReference(): void
    {
        $a = 1;
        \Stub\issue609_assign($a, 2);

        $this->assertSame(2, $a);
        $this->assertTrue((new ReflectionFunction('Stub\issue609_assign'))->getParameters()[0]->isPassedByReference());
    }

    /**
     * SQLite3Stmt::bindParam() keeps a reference to the variable.
     */
    public function testParameterBoundToAStatementIsNotFreed(): void
    {
        if (!extension_loaded('sqlite3')) {
            $this->markTestSkipped('The sqlite3 extension is not loaded');
        }

        $statement = (new SQLite3(':memory:'))->prepare('SELECT :a');

        $this->assertSame('2', (new Issue609())->bindsStatement($statement));
    }

    /**
     * @dataProvider repeatedCalls
     */
    public function testRepeatedCallsKeepNoMemory(Closure $call): void
    {
        $this->assertKeepsNoMemory($call);
    }

    public static function repeatedCalls(): array
    {
        $calls = [];
        foreach (self::parameters() + self::calls() + self::typedProperties() as $name => [$scenario]) {
            $calls[$name] = [static function () use ($scenario) {
                Issue609::$shared = [1];
                self::outcome($scenario, Issue609::class);
            }];
        }

        return $calls;
    }

    /**
     * PHP refuses to compile a value where a function takes a reference.
     */
    public function testAValueIsPassedToAPhpFunctionInAReferenceOfItsOwn(): void
    {
        set_error_handler(static fn (int $level, string $message) => throw new ErrorException($message));

        try {
            $this->assertSame([2, 4, 3], (new Issue609())->values(null));
        } finally {
            restore_error_handler();
        }
    }

    /**
     * The control: memory that is kept is seen.
     */
    public function testAccumulatingValueIsSeenByTheMeasure(): void
    {
        $kept   = [];
        $object = new Issue609();
        $before = memory_get_usage();
        foreach (range(1, 1000) as $i) {
            $object->append($kept, $i);
        }

        $this->assertGreaterThan(10000, memory_get_usage() - $before);
    }
}
