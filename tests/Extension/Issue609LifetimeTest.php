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
use Fiber;
use ReflectionClass;
use ReflectionMethod;
use stdClass;
use Stub\Issue609Holder;
use Stub\Issue609Lifetime;
use Throwable;

use function array_shift;
use function class_exists;
use function end;
use function in_array;
use function str_repeat;

use const PHP_VERSION_ID;

/**
 * What holds a reference, and until when. A copy of an array stays tied to it
 * for as long as anything else holds a reference to an element.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
final class Issue609LifetimeTest extends Issue609TestCase
{
    protected function setUp(): void
    {
        self::resetStatics();
    }

    /**
     * @dataProvider elements
     * @dataProvider temporaries
     * @dataProvider arguments
     * @dataProvider unassigned
     * @dataProvider receivers
     * @dataProvider exceptions
     * @dataProvider variadics
     * @dataProvider fibers
     * @dataProvider lazyObjects
     * @dataProvider hooks
     * @dataProvider replaced
     * @dataProvider borrowed
     * @dataProvider replacedWhileUsed
     */
    public function testBehavesLikePhp(Closure $scenario): void
    {
        $this->assertBehavesLike(Issue609LifetimeMirror::class, Issue609Lifetime::class, $scenario);
    }

    /**
     * @dataProvider elements
     * @dataProvider temporaries
     * @dataProvider arguments
     * @dataProvider unassigned
     * @dataProvider receivers
     * @dataProvider exceptions
     * @dataProvider variadics
     * @dataProvider fibers
     * @dataProvider lazyObjects
     * @dataProvider hooks
     * @dataProvider replaced
     * @dataProvider borrowed
     * @dataProvider replacedWhileUsed
     */
    public function testRepeatedCallsKeepNoMemory(Closure $scenario): void
    {
        $this->assertKeepsNoMemory(static function () use ($scenario) {
            self::resetStatics();
            self::outcome($scenario, Issue609Lifetime::class);
        });
    }

    /**
     * Only the element is a reference, not the arrays it is in.
     */
    public static function elements(): array
    {
        return self::callsTwice([
            'nestedElement'    => [],
            'nestedNewElement' => [],
            'nestedProperty'   => [],
            'nestedStatic'     => [],
            'nestedSort'       => [],
            'nestedBinding'    => [],
            'nestedLoop'       => [],
            'nestedOrder'      => [],
        ]);
    }

    /**
     * A temporary lets go of a reference when what it was made for is over.
     */
    public static function temporaries(): array
    {
        return self::callsTwice([
            'inLiteral'           => [],
            'inUserFunctionArray' => [],
            'inNewObject'         => [],
            'inClosure'           => [],
            'inPassedClosure'     => [],
            'inResult'            => [],
            'inReceiver'          => [],
            'inAssigned'          => [],
            'inLaterArgument'     => [],
            'inCondition'         => [],
            'inSecondCondition'   => [],
            'inLoopCondition'     => [],
            'inSwitch'            => [],
            'inTernary'           => [],
            'inLoopSubject'       => [],
            'inTry'               => [],
            'results'             => [],
        ]);
    }

    /**
     * An argument is the value from before a later one writes the variable.
     */
    public static function arguments(): array
    {
        return self::callsTwice([
            'laterWrite'        => [],
            'laterWriteOfInt'   => [],
            'laterWriteOfArray' => [[3, 1, 2]],
        ]);
    }

    public static function unassigned(): array
    {
        return self::callsTwice([
            'neverAssigned'                  => [],
            'neverAssignedThenLet'           => [],
            'neverAssignedInBranch'          => [true],
            'neverAssignedInBranch: not run' => [false],
            'neverAssignedRead'              => [true],
            'neverAssignedRead: not run'     => [false],
            'nullDefault'                    => [],
            'nullDefault: null'              => [null],
            'nullDefault: array'             => [[1]],
            'boolDefault'                    => [],
            'boolDefault: array'             => [[2]],
        ]);
    }

    public static function receivers(): array
    {
        return self::callsTwice([
            'newReceiver' => [],
            'newByName'   => [Issue609Holder::class],
        ]) + [
            'declaredReceiver' => [static fn ($c) => (new $c())->declaredReceiver(new $c())],
        ];
    }

    /**
     * What a reference replaces is destroyed, and that may throw.
     */
    public static function exceptions(): array
    {
        $scenarios = [];
        foreach (['bindsAfterThrow', 'loopsAfterThrow'] as $method) {
            $scenarios[$method] = [static function ($c) use ($method) {
                $thrower = new Issue609Thrower();

                return (new $c())->$method($thrower);
            }];
        }

        return $scenarios;
    }

    public static function variadics(): array
    {
        $object = new ArrayObject();
        $calls  = [
            'integers'              => ['integers', '5', 1.0, true],
            'integers: none'        => ['integers'],
            'integers: wrong'       => ['integers', '5', 'x'],
            'lists'                 => ['lists', 'x', [], [1]],
            'lists: wrong'          => ['lists', 'x', [], 5],
            'callables'             => ['callables', 'strlen'],
            'callables: wrong'      => ['callables', 'strlen', 'no_such'],
            'objects'               => ['objects', $object, new stdClass()],
            'objects: wrong'        => ['objects', $object, null],
            'classes'               => ['classes', $object],
            'classes: wrong'        => ['classes', $object, new stdClass()],
            'union'                 => ['union', '5', 5, 1.5],
            'union: wrong'          => ['union', '5', []],
            'unionWithClass'        => ['unionWithClass', $object, '5'],
            'unionWithClass: wrong' => ['unionWithClass', '5', 'x'],
        ];
        if (PHP_VERSION_ID >= 80100) {
            $calls += [
                'integers: named'        => ['integers', '5', 'k' => '6'],
                'integers: wrong, named' => ['integers', '5', 'k' => 'x'],
            ];
        }

        $scenarios = [];
        foreach ($calls as $name => $arguments) {
            $method           = array_shift($arguments);
            $scenarios[$name] = [static function ($c) use ($method, $arguments) {
                try {
                    $result = issue609_spread(new $c(), $method, $arguments);
                } catch (Throwable $e) {
                    $result = self::thrown($e, $c);
                }

                return [$result, $arguments];
            }];
        }

        return $scenarios;
    }

    /**
     * Two calls that return a reference, the second made while the first is
     * suspended.
     */
    public static function fibers(): array
    {
        if (PHP_VERSION_ID < 80100) {
            return [];
        }

        return ['suspended' => [static function ($c) {
            $objects = [new Issue609Suspending('first'), new Issue609Suspending('second')];
            $fibers  = [];
            foreach ($objects as $object) {
                $fibers[] = $fiber = new Fiber(static fn () => (new $c())->suspended($object));
                $fiber->start();
            }
            foreach ($fibers as $fiber) {
                $fiber->resume();
            }

            return [$objects, $fibers[0]->getReturn(), $fibers[1]->getReturn()];
        }]];
    }

    /**
     * The property of a lazy proxy is the one of the object it stands for.
     */
    public static function lazyObjects(): array
    {
        if (PHP_VERSION_ID < 80400) {
            return [];
        }

        $methods   = [
            'passesProperties',
            'passesWrongProperty',
            'bindsLocal',
            'bindsTyped',
            'loopsProperties',
            'concatenates',
            'adds',
        ];
        $scenarios = [];
        foreach ($methods as $method) {
            foreach (['newLazyProxy', 'newLazyGhost'] as $create) {
                $scenarios[$method . ': ' . $create] = [static function ($c) use ($method, $create) {
                    $lazy = (new ReflectionClass(Issue609Typed::class))->$create(
                        static fn () => 'newLazyProxy' === $create ? new Issue609Typed() : null
                    );

                    try {
                        $result = (new $c())->$method($lazy);
                    } catch (Throwable $e) {
                        $result = self::thrown($e, $c);
                    }

                    return [$result, $lazy->integer, $lazy->text, $lazy->list];
                }];
            }
        }

        return $scenarios;
    }

    /**
     * What PHP says when a property with a hook, or one that cannot be written
     * here, is bound.
     */
    public static function hooks(): array
    {
        if (PHP_VERSION_ID < 80400) {
            return [];
        }

        $scenarios = [];
        foreach (['plain', 'backed', 'virtual', 'reference', 'guarded'] as $name) {
            $scenarios['bindsProperty: ' . $name] = [static function ($c) use ($name) {
                try {
                    return (new $c())->bindsProperty(self::hooked(), $name);
                } catch (Throwable $e) {
                    return [self::thrown($e, $c), $e->getPrevious() ? self::thrown($e->getPrevious(), $c) : null];
                }
            }];
        }

        return $scenarios;
    }

    /**
     * An offset runs code that frees what the statement read before it. PHP
     * runs every offset first, in the order they are written in.
     */
    public static function replaced(): array
    {
        $scenarios = [];
        $methods   = [
            'offsetOfInner'         => [],
            'offsetsOfInner'        => [],
            'offsetOfInnerBound'    => [],
            'offsetOfInnerLoop'     => [],
            'offsetOfHeld'          => [],
            'offsetOfElement'       => [],
            'offsetOfProperty'      => [],
            'offsetOfShared'        => [],
            'offsetsInOrder'        => [],
            'offsetReadLate'        => [],
            'offsetsOfTypes'        => [1, 1.5, true],
            'keyInCompound'         => [],
            'keyInCompoundShared'   => [],
            'keyInLocal'            => [],
            'keyInLocalAppend'      => [],
            'keyInBinding'          => [],
            'keyInUnset'            => [],
            'keyInUnsetShared'      => [],
            'offsetInUnsetProperty' => [],
        ];
        foreach ($methods as $method => $arguments) {
            $scenarios[$method] = [static function ($c) use ($method, $arguments) {
                $object = (new $c())->prepared();
                try {
                    $result = $object->$method(...$arguments);
                } catch (Throwable $e) {
                    $result = self::thrown($e, $c);
                }

                return [$result, $object, $c::$shared];
            }];
        }

        return $scenarios;
    }

    /**
     * A value read from an array and used after a reference replaced it there.
     */
    public static function borrowed(): array
    {
        return self::callsTwice([
            'borrowedByConcat'        => [],
            'borrowedByComparison'    => [],
            'borrowedBySwitch'        => [],
            'borrowedByOffset'        => [],
            'borrowedByIsset'         => [],
            'borrowedByFunction'      => [],
            'borrowedByConstructor'   => [],
            'borrowedByLocal'         => [],
            'borrowedPropertyByLocal' => [],
            'borrowedFromLiteral'     => [],
            'borrowedFromBinding'     => [],
            'borrowedFromCast'        => [],
            'callsBack'               => [],
        ]) + [
            'borrowedFromParameter' => [static function ($c) {
                $x = str_repeat('l', 40);

                return [(new $c())->borrowedFromParameter(['k' => &$x], $x), $x];
            }],
            'callsBackByReference'  => [static function ($c) {
                $object = new $c();
                $result = @$object->callsBackByReference();

                return [$result, $object, self::outcome(static fn () => $object->callsBackByReference(), $c)];
            }],
        ];
    }

    /**
     * A value whose own code replaces it where it is stored.
     */
    public static function replacedWhileUsed(): array
    {
        $scenarios = [
            'boundWhileUsed' => [
                static fn ($c) => (new $c())->boundWhileUsed([Issue609Replacing::class, 'fill']),
            ],
            'castWhileUsed'  => [static function ($c) {
                Issue609Replacing::fill($slot);

                return [(new $c())->castWhileUsed(['k' => &$slot]), $slot];
            }],
            'unsetWhileUsed' => [static function ($c) {
                Issue609Replacing::$unset = null;

                $result = (new $c())->unsetWhileUsed([Issue609Replacing::class, 'fill']);

                return [$result, Issue609Replacing::$unset];
            }],
        ];
        $uses = ['method', 'implode', 'in_array', 'switch', 'offsetGet', 'offsetUnset', 'property', 'reference'];
        foreach ($uses as $how) {
            $fill = in_array($how, ['implode', 'in_array'], true) ? 'fillList' : 'fill';

            $scenarios['borrowedWhileUsed: ' . $how] = [static function ($c) use ($fill, $how) {
                Issue609Replacing::$unset = null;

                $result = (new $c())->borrowedWhileUsed([Issue609Replacing::class, $fill], $how);

                return [$result, Issue609Replacing::$unset];
            }];
        }
        foreach (['method', 'implode', 'in_array', 'count', 'offsetGet'] as $how) {
            $fill = in_array($how, ['implode', 'in_array'], true) ? 'fillList' : 'fill';

            $scenarios['parameterWhileUsed: ' . $how] = [static function ($c) use ($fill, $how) {
                Issue609Replacing::$fill($slot);

                return [(new $c())->parameterWhileUsed(['k' => &$slot], $how), $slot];
            }];
        }
        $scenarios['parameterWhileUsed: concat'] = [static function ($c) {
            Issue609Replacing::fill($slot);
            $first = $slot;
            $slot  = str_repeat('s', 40);

            return [(new $c())->parameterWhileUsed(['k' => $first, 'other' => &$slot], 'concat'), $slot];
        }];

        return $scenarios;
    }

    /**
     * @dataProvider variadicMethods
     */
    public function testReflectionSeesTheTypeOfAVariadicReference(string $method): void
    {
        $describe = static function (string $class) use ($method): array {
            $parameters = (new ReflectionMethod($class, $method))->getParameters();
            $last       = end($parameters);

            return [$last->isPassedByReference(), $last->isVariadic(), (string) $last->getType()];
        };

        $this->assertSame($describe(Issue609LifetimeMirror::class), $describe(Issue609Lifetime::class));
    }

    /**
     * PHP has no `char`: it is not checked, like a `char` taken by value.
     */
    public function testACharacterIsNotChecked(): void
    {
        $target = new Issue609Lifetime();
        $first  = 'a';
        $second = [];

        $this->assertSame('a', $target->character($first));
        $this->assertSame(['a', []], $target->characters($first, $second));
        $this->assertSame(['a', []], [$first, $second]);
    }

    public static function variadicMethods(): array
    {
        return [['integers'], ['lists'], ['classes'], ['union'], ['unionWithClass']];
    }

    protected static function statics(string $class): array
    {
        return $class::$shared;
    }

    private static function resetStatics(): void
    {
        Issue609Lifetime::$shared       = [[1], [2]];
        Issue609LifetimeMirror::$shared = [[1], [2]];
        Issue609Lifetime::$held         = null;
        Issue609LifetimeMirror::$held   = null;
    }

    /**
     * Its syntax is not PHP 8.0's.
     */
    private static function hooked(): object
    {
        if (!class_exists('Extension\Issue609Hooked', false)) {
            eval(<<<'PHP'
                namespace Extension;

                class Issue609Hooked
                {
                    public $plain = 1;

                    public $backed = 1 {
                        get => $this->backed;
                        set => $value;
                    }

                    public $virtual {
                        get => 1;
                    }

                    public $reference {
                        &get => $this->plain;
                    }

                    public private(set) int $guarded = 1;
                }
                PHP);
        }

        return new Issue609Hooked();
    }
}
