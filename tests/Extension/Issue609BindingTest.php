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
use stdClass;
use Stub\Issue609Binding;

use const PHP_INT_MAX;
use const PHP_VERSION_ID;

/**
 * `let x = &y` and the other places a reference is bound.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
final class Issue609BindingTest extends Issue609TestCase
{
    protected function setUp(): void
    {
        self::resetGlobals();
    }

    /**
     * @dataProvider locals
     * @dataProvider containers
     * @dataProvider properties
     * @dataProvider typedProperties
     * @dataProvider errors
     */
    public function testBehavesLikePhp(Closure $scenario): void
    {
        $this->assertBehavesLike(Issue609BindingMirror::class, Issue609Binding::class, $scenario);
    }

    /**
     * @dataProvider locals
     * @dataProvider containers
     * @dataProvider properties
     * @dataProvider typedProperties
     * @dataProvider errors
     */
    public function testRepeatedCallsKeepNoMemory(Closure $scenario): void
    {
        $this->assertKeepsNoMemory(static function () use ($scenario) {
            self::resetGlobals();
            self::outcome($scenario, Issue609Binding::class);
        });
    }

    public static function locals(): array
    {
        return self::callsTwice([
            'locals'            => [],
            'rebinds'           => [],
            'toItself'          => [],
            'undefined'         => [],
            'operators'         => [],
            'typedLocals'       => [],
            'parameters'        => [[1], 'text', 1],
            'inBranch'          => [true],
            'inBranch: not run' => [false],
            'unsets'            => [],
            'captured'          => [],
            'staticVariable'    => [],
            'borrowedRead'      => [['k' => 'old']],
        ]) + [
            'destroysOldValue' => [static function ($c) {
                $log    = new ArrayObject();
                $object = new class ($log) {
                    public function __construct(private ArrayObject $log)
                    {
                    }

                    public function __destruct()
                    {
                        $this->log[] = 'destroyed';
                    }
                };
                $run    = static function ($object) use ($c, $log) {
                    return (new $c())->destroysOldValue($object, static function ($what) use ($log) {
                        $log[] = $what;
                    });
                };

                return [$run($object), $log];
            }],
        ];
    }

    public static function containers(): array
    {
        return self::callsTwice([
            'elements'                 => [[1, 2]],
            'createsElements'          => [],
            'path'                     => [['a', 'b', 1], 'value'],
            'path: empty'              => [[], 'value'],
            'tree'                     => [[
                ['id' => 1, 'parent' => 0, 'name' => 'root'],
                ['id' => 3, 'parent' => 2, 'name' => 'leaf'],
                ['id' => 2, 'parent' => 1, 'name' => 'branch'],
            ]],
            'inLoop'                   => [[1, 2, 3]],
            'toElements'               => [],
            'replacesElement'          => [['k' => 'old']],
            'literal'                  => [],
            'callsWithLiteral'         => [static function (&$a, &$b) {
                $a = 'a';
                $b = 'b';
            }],
            'order'                    => [],
            'takeElement'              => [['k' => 1], 'k', 2],
            'takeElement: new'         => [[], 'k', 2],
            'takeElement: null'        => [null, 'k', 2],
            'takeElement: by value'    => [new ArrayObject(['k' => 1]), 'k', 2],
            'bindElement'              => [['k' => 1], 'k'],
            'bindElement: numeric key' => [[], '5'],
            'bindElement: null'        => [null, 'k'],
            'appendElement'            => [[1]],
            'appendElement: null'      => [null],
        ]) + [
            'superglobals'             => [static function ($c) {
                self::resetGlobals();

                return (new $c())->superglobals('given');
            }],
            'takeElement: by reference' => [static function ($c) {
                $container = new Issue609Offsets();

                return [(new $c())->takeElement($container, 'k', 2)[0], $container->items];
            }],
        ];
    }

    public static function properties(): array
    {
        $child = static function () {
            $object               = new stdClass();
            $object->child        = new stdClass();
            $object->child->value = 1;

            return $object;
        };

        return self::callsTwice([
            'property'              => [],
            'propertyByName'        => ['value', 2],
            'propertyByName: added' => ['value', [2]],
            'propertyByLiteralName' => [],
            'staticProperty'        => [],
            'betweenProperties'     => [],
        ]) + [
            'toProperties'     => [static function ($c) {
                $x      = 1;
                $object = new $c();
                $result = $object->toProperties($x);
                $x      = 6;

                return [$result, $object];
            }],
            'objectProperty'   => [static fn ($c) => (new $c())->objectProperty($child(), 2)],
            'toObjectProperty' => [static fn ($c) => (new $c())->toObjectProperty($child())],
            'undefined'        => [static fn ($c) => (new $c())->take($object = new stdClass(), 'new', 2) + [1 => $object]],
            '__get()'          => [static fn ($c) => (new $c())->take(new Issue609Magic(), 'value', 2)],
            '&__get()'         => [static function ($c) {
                $object = new Issue609MagicReference();

                return [(new $c())->take($object, 'value', 2), $object];
            }],
            'copied object'    => [static function ($c) {
                $object = $child = new stdClass();
                (new $c())->take($object, 'p', 1);
                $copy    = clone $object;
                $copy->p = 2;

                return [$object, $copy];
            }],
        ];
    }

    /**
     * No write through a reference leaves a typed property with a value of
     * another type.
     */
    public static function typedProperties(): array
    {
        $typed = static fn (...$call) => self::leaves(static fn () => new Issue609Typed(), ...$call);

        return self::callsTwice([
            'typedProperty'                       => [5],
            'typedProperty: coerced'              => ['5'],
            'typedProperty: wrong'                => ['abc'],
            'toTypedProperty'                     => ['5', 6],
            'toTypedProperty: wrong'              => ['abc', 6],
            'toTypedProperty: wrong later'        => [5, 'abc'],
            'typedStaticProperty'                 => ['5'],
            'typedStaticProperty: null'           => [null],
            'typedStaticProperty: wrong'          => ['abc'],
            'toTypedStaticProperty'               => ['5', 6],
            'toTypedStaticProperty: wrong'        => [[], 6],
            'toTypedStaticProperty: wrong later'  => [null, []],
        ]) + [
            'taken'              => $typed('takeInt', '5'),
            'taken: wrong'       => $typed('takeInt', 'abc'),
            'taken by name'      => $typed('take', 'list', 'abc'),
            'taken as an object' => $typed('take', 'child', new stdClass()),
            'offset taken'       => $typed('takesOffsetOfProperty'),
            'bound'              => $typed('bind', 'integer', '5', 6),
            'bound: wrong'       => $typed('bind', 'integer', 'abc', 6),
            'bound: wrong later' => $typed('bind', 'integer', 5, 'abc'),
            'bound twice'        => $typed('bindsToBoth', 5),
            'offset bound'       => $typed('bindsOffsetOfProperty'),
            'freed'              => [static fn ($c) => (new $c())->survivesTheObject(new Issue609Typed())],
            'caught'             => $typed('caught'),
            'rebound'            => [static function ($c) {
                $object = new Issue609Typed();
                (new $c())->bind($object, 'integer', 1, 2);
                (new $c())->bind($object, 'integer', 3, 4);
                $object->integer = '5';

                return $object;
            }],
            'uninitialized'      => [static fn ($c) => (new $c())->take(new Issue609Uninitialized(), 'integer', 1)],
            'uninitialized null' => [static function ($c) {
                $object = new Issue609Uninitialized();
                (new $c())->take($object, 'nullable', 1);

                return $object;
            }],
        ];
    }

    public static function errors(): array
    {
        $errors = self::callsTwice([
            'takeElement: of a string'         => ['text', 0, 2],
            'takeElement: of a scalar'         => [5, 'k', 2],
            'takeElement: of an object'        => [new stdClass(), 'k', 2],
            'takeElement: false'               => [false, 'k', 2],
            'takeElement: illegal key'         => [[], [], 2],
            'bindElement: of a string'         => ['text', 0],
            'bindElement: of a scalar'         => [5, 'k'],
            'bindElement: of an object'        => [new stdClass(), 'k'],
            'bindElement: of an ArrayAccess'   => [new Issue609Offsets(), 'k'],
            'bindElement: of an ArrayObject'   => [new ArrayObject(['k' => 1]), 'k'],
            'bindElement: false'               => [false, 'k'],
            'bindElement: illegal key'         => [[], []],
            'appendElement: to a string'       => ['text'],
            'appendElement: no place left'     => [[PHP_INT_MAX => 1]],
            'appendElement: to an ArrayAccess' => [new Issue609Offsets()],
            'take: of null'                    => [null, 'value', 2],
            'bind: of null'                    => [null, 'value', 1, 2],
        ]) + [
            'bind: __get()' => [static fn ($c) => @(new $c())->bind(new Issue609Magic(), 'value', 1, 2)],
        ];

        if (PHP_VERSION_ID >= 80100) {
            $readonly = eval('return new class (1) { public function __construct(public readonly int $value) {} };');
            $errors  += self::callsTwice([
                'take: readonly' => [$readonly, 'value', 2],
                'bind: readonly' => [$readonly, 'value', 1, 2],
            ]);
        }

        return $errors;
    }

    protected static function statics(string $class): array
    {
        return [$class::$shared, $class::$count];
    }

    /**
     * Unbinds what a scenario bound to the static properties and superglobals.
     */
    private static function resetGlobals(): void
    {
        $_GET  = ['int' => 1, 'list' => [1, 2]];
        $_POST = [];

        foreach ([Issue609Binding::class, Issue609BindingMirror::class] as $class) {
            $fresh = [1];
            $class::$shared = &$fresh;
            $class::$shared = [1];
            $count = 1;
            $class::$count = &$count;
            unset($fresh, $count);
        }
    }
}
