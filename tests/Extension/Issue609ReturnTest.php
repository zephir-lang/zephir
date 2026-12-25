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

use Closure;
use Generator;
use ReflectionClass;
use ReflectionMethod;
use Stub\Issue609Return;
use Stub\Issue609ReturnInterface;

use function Stub\issue609_counter as zephir_counter;

/**
 * `function &f()`, and what takes the reference it returns.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
final class Issue609ReturnTest extends Issue609TestCase
{
    protected function setUp(): void
    {
        self::resetStatics();
    }

    /**
     * @dataProvider returned
     * @dataProvider taken
     * @dataProvider typedProperties
     */
    public function testBehavesLikePhp(Closure $scenario): void
    {
        $this->assertBehavesLike(Issue609ReturnMirror::class, Issue609Return::class, $scenario);
    }

    /**
     * @dataProvider returned
     * @dataProvider taken
     * @dataProvider typedProperties
     */
    public function testRepeatedCallsKeepNoMemory(Closure $scenario): void
    {
        $this->assertKeepsNoMemory(static function () use ($scenario) {
            self::resetStatics();
            self::outcome($scenario, Issue609Return::class);
        });
    }

    public function testReflectionTellsWhatReturnsByReference(): void
    {
        foreach ((new ReflectionClass(Issue609ReturnMirror::class))->getMethods() as $method) {
            $zephir = new ReflectionMethod(Issue609Return::class, $method->getName());

            $this->assertSame($method->returnsReference(), $zephir->returnsReference(), $method->getName());
        }

        $this->assertTrue((new ReflectionMethod(Issue609ReturnInterface::class, 'property'))->returnsReference());
        $this->assertTrue((new \ReflectionFunction('Stub\issue609_counter'))->returnsReference());
        $this->assertTrue((new \ReflectionFunction(@(new Issue609Return())->closure()))->returnsReference());
    }

    public function testPhpTakesTheReferenceAFunctionReturns(): void
    {
        $counter = &zephir_counter();
        $counter = 5;

        $this->assertSame(5, zephir_counter());
    }

    public static function returned(): Generator
    {
        foreach (
            [
                'nothing',
                'returnsNothing',
                'literal',
                'itself',
                'created',
                'property',
                'undefined',
                'local',
                'nativeLocal',
                'plainResult',
                'returnedReference',
                'overloaded',
                'ternary',
                'parentheses',
                'staticProperty',
                'typedReturn',
                'inBranch',
                'items',
                'fromTrait',
                'throws',
            ] as $method
        ) {
            yield $method => [static fn ($c) => self::written($c, $method, false)];
            yield $method . ': silenced' => [static fn ($c) => @self::written($c, $method, true)];
        }

        yield 'as a value' => [static function ($c) {
            $object        = new $c();
            $object->value = ['a', 'b'];

            return [
                gettype($object->property()),
                is_array($object->parentheses()),
                implode(',', $object->parentheses()),
                is_object($object->itself()),
                $object->property() + 1,
                [$object->property()],
            ];
        }];
        yield 'closure' => [static function ($c) {
            $object = new $c();
            $f      = @$object->closure();
            $a      = &$f();
            $a      = 'written';

            return $object->value;
        }];
        yield 'element' => [static function ($c) {
            $object = new $c();
            $a      = &$object->element('k');
            $a      = 'written';

            return $object;
        }];
        yield 'parameter' => [static function ($c) {
            $b = 1;
            $a = &(new $c())->parameter($b);
            $a = 2;

            return $b;
        }];
        yield 'typedReturn: wrong' => [static function ($c) {
            $object        = new $c();
            $object->value = 'text';

            return $object->typedReturn();
        }];
        yield '__get()' => [static function ($c) {
            $object       = new $c();
            $object->k   += 1;
            $object->m[]  = 'new';
            $a            = &$object->k;
            $a            = 'written';

            return $object;
        }];
        yield 'offsetGet()' => [static function ($c) {
            $object        = new $c();
            $object['m'][] = 'new';
            $a             = &$object['k'];
            $a             = 'written';

            return $object;
        }];
        yield 'fromFunction' => [static function ($c) {
            $a = &(new $c())->fromFunction(3);
            $a++;

            return (new $c())->fromFunction($a);
        }];
    }

    public static function taken(): array
    {
        $value     = 1;
        $reference = static function &() use (&$value) {
            return $value;
        };
        $plain     = static function () use (&$value) {
            return $value;
        };

        $scenarios = self::callsTwice([
            'byValue'                      => [],
            'takes'                        => [],
            'takeStatic'                   => [],
            'takeForStaticProperty'        => [],
            'loopsOwn'                     => [],
            'takeNested'                   => [],
            'takeDynamic: a property'      => ['property'],
            'takeDynamic: static'          => ['staticProperty'],
            'passesToTrait'                => [3],
            'passesReference'              => [],
            'passesToStatic'               => [],
            'passesToFunctions'            => [[3, 1, 2]],
            'passesWhereAValueIsTaken'     => [[3, 1, 2]],
            'passesPlain: warns'           => [],
            'passesNested: warns'          => [],
            'passesPlainToFunction: warns' => [],
            'takePlain: warns'             => [],
            'takeForElements: warns'       => [],
            'takeForProperty: warns'       => [],
            'takeDynamic: warns'           => ['plain'],
        ]);

        foreach (['takePlain', 'takeForElements', 'takeForProperty', 'passesPlain', 'passesNested'] as $method) {
            $scenarios[$method] = [static function ($c) use ($method) {
                $object = new $c();

                return [@$object->$method(), $object, @$object->$method()];
            }];
        }

        foreach (['takeCallable', 'takeInvoke', 'loops', 'survivesNesting', 'passesCallable'] as $method) {
            foreach (['reference' => $reference, 'value' => $plain] as $kind => $callable) {
                $scenarios["$method: $kind"] = [static function ($c) use ($method, $callable, &$value) {
                    $value  = 'loops' === $method ? [1, 2] : 1;
                    $object = new $c();

                    return [@$object->$method($callable), $value, $object];
                }];
            }
        }

        return $scenarios;
    }

    public static function typedProperties(): array
    {
        $typed = static fn () => new Issue609Typed();
        $text  = static fn () => 'abc';

        return [
            'written'              => self::leaves($typed, 'writesTypedProperty', '5'),
            'written: wrong'       => self::leaves($typed, 'writesTypedProperty', 'abc'),
            'read'                 => self::leaves($typed, 'typedProperty'),
            'assigned: wrong'      => [static function ($c) use ($typed, $text) {
                $object = $typed();
                $bound  = &$object->integer;

                try {
                    return @(new $c())->assignsTypedProperty($object, $text);
                } catch (\TypeError $e) {
                    return [self::thrown($e, $c), $object];
                }
            }],
            'assigned a reference' => [static function ($c) use ($typed) {
                $value  = 3;
                $object = (new $c())->assignsTypedProperty($typed(), static function &() use (&$value) {
                    return $value;
                });
                $value  = 4;

                return [$object, $value];
            }],
        ];
    }

    /**
     * PHP leaves the wrong type in the property here, unless the property is a
     * reference already.
     */
    public function testAValueNeverGoesUncheckedIntoATypedProperty(): void
    {
        $object = new Issue609Typed();

        try {
            @(new Issue609Return())->assignsTypedProperty($object, static fn () => 'abc');
            $this->fail('A TypeError was expected');
        } catch (\TypeError $e) {
            $this->assertStringContainsString('of type int', $e->getMessage());
        }

        $this->assertSame(1, $object->integer);
        $this->assertSame(5, @(new Issue609Return())->assignsTypedProperty($object, static fn () => '5')->integer);
    }

    protected static function statics(string $class): array
    {
        return [$class::$shared];
    }

    /**
     * What is left once the reference a method returned is written.
     */
    private static function written(string $class, string $method, $argument): array
    {
        $object = new $class();
        $result = &$object->$method($argument);
        $first  = $result;
        $result = 'written';

        return [$first === $object, $first, $object, $class::$shared];
    }

    private static function resetStatics(): void
    {
        foreach ([Issue609Return::class, Issue609ReturnMirror::class] as $class) {
            $shared        = 1;
            $class::$shared = &$shared;
            unset($shared);
        }

        $counter = &zephir_counter();
        $counter = 0;
        $counter = &issue609_counter();
        $counter = 0;
    }
}
