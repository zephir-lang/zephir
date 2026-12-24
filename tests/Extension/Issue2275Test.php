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
use PHPUnit\Framework\TestCase;
use ReflectionMethod;
use stdClass;
use Stub\Issue2275;
use Throwable;

use function Stub\issue2275_numbers;

/**
 * A parameter without the strict type mark accepts, converts and rejects an
 * argument as the same parameter written in PHP does, in both typing modes.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2275
 */
final class Issue2275Test extends TestCase
{
    private const SCALARS = ['intValue', 'doubleValue', 'boolValue', 'stringValue'];
    private const STRINGS = [
        'reassigned',
        'reassignedDefault',
        'constantDefault',
        'runTimeDefault',
        'captured',
        'staticReassigned',
    ];
    private const SCALAR_VARIADICS = [
        'intVariadic',
        'doubleVariadic',
        'boolVariadic',
        'stringVariadic',
        'unionVariadic',
        'staticVariadic',
    ];
    private const VARIADICS = [
        ...self::SCALAR_VARIADICS,
        'arrayVariadic',
        'objectVariadic',
        'callableVariadic',
        'classVariadic',
        'nullableVariadic',
        'mixedVariadic',
    ];

    /**
     * @dataProvider methodProvider
     */
    public function testStrictModeMatchesPhp(string $method): void
    {
        $this->assertArgumentsMatchPhp(
            $method,
            static fn (callable $callee, mixed ...$arguments): mixed => $callee(...$arguments)
        );
    }

    /**
     * @dataProvider methodProvider
     */
    public function testWeakModeMatchesPhp(string $method): void
    {
        $this->assertArgumentsMatchPhp($method, $this->weakCaller());
    }

    public function methodProvider(): array
    {
        $methods = [
            ...self::SCALARS,
            ...self::STRINGS,
            'arrayValue',
            'objectValue',
            'reassignedOptional',
            'callableValue',
            'callableReassigned',
            'callableOptional',
            'callableOptionalReassigned',
            'staticCallable',
            'objectOptional',
            'mixedOptional',
            'mixedDefault',
            'mixedRunTimeDefault',
        ];

        return array_combine($methods, array_map(static fn (string $method): array => [$method], $methods));
    }

    /**
     * Like any internal function, a weak-mode null reaching a scalar parameter
     * is converted, with a deprecation from PHP 8.1, whether or not the method
     * assigns the parameter.
     *
     * @dataProvider stringMethodProvider
     */
    public function testWeakNullIsConvertedLikeForAnInternalFunction(string $method, string $expected): void
    {
        $call = $this->weakCaller();

        $deprecation = PHP_VERSION_ID >= 80100
            ? 'CLASS::' . $method . '(): Passing null to parameter #1 ($a) of type string is deprecated => '
            : '';

        $this->assertSame(
            $deprecation . $expected,
            $this->outcome(static fn () => $call([new Issue2275(), $method], null))
        );
        $this->assertSame(
            'TypeError: CLASS::' . $method . '(): Argument #1 ($a) must be of type string, null given',
            $this->outcome(static fn () => (new Issue2275())->{$method}(null))
        );
    }

    public function stringMethodProvider(): array
    {
        return [
            'not assigned'     => ['stringValue', "''"],
            'assigned'         => ['reassigned', "'!'"],
            'default assigned' => ['reassignedDefault', "'!'"],
            'constant default' => ['constantDefault', "''"],
            'run-time default' => ['runTimeDefault', "'!'"],
            'captured'         => ['captured', "'!'"],
        ];
    }

    /**
     * @dataProvider variadicProvider
     */
    public function testStrictModeVariadicMatchesPhp(string $method): void
    {
        $this->assertVariadicMatchesPhp(
            $method,
            static fn (callable $callee, mixed ...$arguments): mixed => $callee(...$arguments)
        );
    }

    /**
     * @dataProvider variadicProvider
     */
    public function testWeakModeVariadicMatchesPhp(string $method): void
    {
        $this->assertVariadicMatchesPhp($method, $this->weakCaller());
    }

    public function variadicProvider(): array
    {
        return array_combine(
            self::VARIADICS,
            array_map(static fn (string $method): array => [$method], self::VARIADICS)
        );
    }

    /** Null follows the rule of a parameter of the type that is not variadic. */
    public function testNullInAVariadic(): void
    {
        $call     = $this->weakCaller();
        $expected = [
            'intVariadic'    => ['int', '0'],
            'staticVariadic' => ['int', '0'],
            'doubleVariadic' => ['float', '0.0'],
            'boolVariadic'   => ['bool', 'false'],
            'stringVariadic' => ['string', "''"],
            'unionVariadic'  => ['string|int', '0'],
        ];

        foreach ($expected as $method => [$type, $converted]) {
            $deprecation = PHP_VERSION_ID >= 80100
                ? 'CLASS::' . $method . '(): Passing null to parameter #1 of type ' . $type . ' is deprecated => '
                : '';

            $this->assertSame(
                $deprecation . '[' . $converted . ']',
                $this->outcome(static fn () => $call([new Issue2275(), $method], null))
            );
            $this->assertSame(
                'TypeError: CLASS::' . $method . '(): Argument #1 must be of type ' . $type . ', null given',
                $this->outcome(static fn () => (new Issue2275())->{$method}(null))
            );
        }
    }

    /**
     * @dataProvider variadicAfterOthersProvider
     */
    public function testVariadicAfterOtherParametersMatchesPhp(array $arguments): void
    {
        $this->assertMatchesPhp(static fn (object $target): mixed => $target->variadicAfterOthers(...$arguments));

        $call = $this->weakCaller();
        $this->assertMatchesPhp(
            static fn (object $target): mixed => $call([$target, 'variadicAfterOthers'], ...$arguments)
        );
    }

    public function variadicAfterOthersProvider(): array
    {
        return [
            'none left out'       => [['a', 1, 2, 3]],
            'no variadic'         => [['a', 1]],
            'no optional'         => [['a']],
            'numeric string'      => [['a', 1, '2', 3]],
            'first wrong'         => [[[], 'x', 'x']],
            'second wrong'        => [['a', 'x', 'x']],
            'third wrong'         => [['a', 1, 'x', []]],
            'fourth wrong'        => [['a', 1, 2, 'x']],
            'named'               => [['a', 1, 2, 'more' => '3']],
            'named wrong'         => [['a', 1, 2, 'more' => 'x']],
            'named only'          => [['first' => 'a', 'more' => '3', 'last' => 4]],
            'named only, wrong'   => [['first' => 'a', 'more' => 3, 'last' => 'x']],
            'named, left out'     => [['a', 'more' => 'x']],
        ];
    }

    /**
     * PHP has no type for these two: a `char` is not checked, like one that is
     * not variadic, and a `resource` follows PHP's functions.
     */
    public function testVariadicsOfTypesPhpDoesNotHave(): void
    {
        $target = new Issue2275();

        $this->assertSame(['a', 98, []], $target->charVariadic('a', 98, []));
        $this->assertSame([STDIN, STDOUT], $target->resourceVariadic(STDIN, STDOUT));
        $this->assertSame(
            'TypeError: CLASS::resourceVariadic(): Argument #2 must be of type resource, int given',
            $this->outcome(static fn () => $target->resourceVariadic(STDIN, 5))
        );
    }

    /**
     * PHP judges a callable parameter from inside the method that takes it.
     *
     * @dataProvider scopedCallableProvider
     */
    public function testCallableIsJudgedInTheMethodThatTakesIt(string|array|Closure $callable): void
    {
        $methods = ['callableValue', 'callableOptional', 'staticCallable', 'baseCallable', 'callableVariadic'];
        foreach ($methods as $method) {
            $this->assertMatchesPhp(static function (object $target) use ($method, $callable): mixed {
                return $target->{$method}($callable instanceof Closure ? $callable($target) : $callable);
            });
        }
    }

    public function scopedCallableProvider(): array
    {
        return [
            'private method of the caller'    => [[$this, 'ownPrivate']],
            'static private of the caller'    => [self::class . '::ownStatic'],
            'self of the caller'              => ['self::ownStatic'],
            'private method of the target'    => [static fn (object $target): array => [$target, 'hidden']],
            'protected method of the target'  => [static fn (object $target): string => $target::class . '::guarded'],
            'self'                            => ['self::visible'],
            'self protected'                  => ['self::guarded'],
            'static'                          => ['static::visible'],
            'parent'                          => ['parent::visible'],
            'object and parent'               => [
                static fn (object $target): array => [$target, 'parent::visible'],
            ],
            'instance method named statically' => [
                static fn (object $target): string => $target::class . '::callableValue',
            ],
            'missing method'                  => [static fn (object $target): array => [$target, 'missing']],
            'class that does not exist'       => ['Issue2275Missing::run'],
        ];
    }

    /**
     * @dataProvider innerCallProvider
     */
    public function testCallsFromTheExtensionMatchPhp(string $method): void
    {
        $this->assertMatchesPhp(static fn (object $target): mixed => $target->{$method}());
    }

    public function innerCallProvider(): array
    {
        return [
            'own private method' => ['passHidden'],
            'own self'           => ['passSelf'],
            'not a callable'     => ['passNumber'],
            'array for a string' => ['passArray'],
            'int for a string'   => ['passInt'],
            'own private method in a variadic' => ['passHiddenToVariadic'],
        ];
    }

    public function testPrivateMethodDoesNotReachAnotherClass(): void
    {
        $this->assertSame(
            'TypeError: CLASS::baseCallable(): Argument #1 ($a) must be of type callable, array given',
            $this->outcome(static fn () => (new Issue2275())->passToAnother(new \Stub\Issue2275Base()))
        );
        $this->assertSame(
            'TypeError: CLASS::baseCallable(): Argument #1 ($a) must be of type callable, array given',
            $this->outcome(static fn () => (new Issue2275Mirror())->passToAnother(new Issue2275MirrorBase()))
        );
    }

    /**
     * @dataProvider functionProvider
     */
    public function testAFunctionJudgesACallableInNoClass(string $name, mixed $text): void
    {
        $this->assertMatchesPhp(static fn (object $target): mixed => $target->passToFunction($name, $text));
    }

    public function functionProvider(): array
    {
        return [
            'public method'      => ['callableValue', 'b'],
            'private method'     => ['hidden', 'b'],
            'array for a string' => ['callableValue', []],
        ];
    }

    public function testAFunctionChecksAVariadic(): void
    {
        $this->assertSame([1, 5], $this->weakCaller()('Stub\issue2275_numbers', 1, '5'));
        $this->assertSame(
            'TypeError: CLASS_numbers(): Argument #2 must be of type int, string given',
            $this->outcome(static fn () => issue2275_numbers(1, '5'))
        );
    }

    /**
     * @dataProvider orderProvider
     */
    public function testTheFirstWrongArgumentIsReported(mixed ...$arguments): void
    {
        $this->assertMatchesPhp(static fn (object $target): mixed => $target->order(...$arguments));
    }

    public function orderProvider(): array
    {
        return [
            'all right'      => ['strlen', 'b', 2],
            'first'          => [1, 2, 'x'],
            'second'         => ['strlen', 2, 'x'],
            'third'          => ['strlen', 'b', 'x'],
            'third left out' => ['strlen', 'b'],
        ];
    }

    public function testANamedCallSkipsTheDefaults(): void
    {
        $this->assertMatchesPhp(static fn (object $target): mixed => $target->optionals(third: 'x'));
        $this->assertMatchesPhp(static fn (object $target): mixed => $target->optionals(second: 'strlen'));
        $this->assertMatchesPhp(static fn (object $target): mixed => $target->optionals(second: 'nothing'));
    }

    public function testReflectionReadsTheDefaults(): void
    {
        foreach (['callableOptional' => null, 'objectOptional' => null, 'mixedDefault' => 5] as $method => $default) {
            $parameter = (new ReflectionMethod(Issue2275::class, $method))->getParameters()[0];

            $this->assertTrue($parameter->isDefaultValueAvailable(), $method);
            $this->assertSame($default, $parameter->getDefaultValue(), $method);
            $this->assertTrue($parameter->allowsNull(), $method);
        }

        foreach (['runTimeDefault' => 'PHP_VERSION', 'mixedRunTimeDefault' => 'PHP_VERSION_ID'] as $method => $name) {
            $parameter = (new ReflectionMethod(Issue2275::class, $method))->getParameters()[0];

            $this->assertSame(\constant($name), $parameter->getDefaultValue(), $method);
        }
    }

    /**
     * Reflection names no `object` or `callable` for any parameter.
     *
     * @dataProvider variadicProvider
     */
    public function testReflectionReadsTheTypeOfAVariadic(string $method): void
    {
        $types = [];
        foreach ([Issue2275::class, Issue2275Mirror::class] as $class) {
            $parameter = (new ReflectionMethod($class, $method))->getParameters()[0];

            $this->assertTrue($parameter->isVariadic());
            $this->assertTrue($parameter->isOptional());
            $types[] = preg_replace('/.*Issue2275(Mirror)?Base$/', 'CLASS', (string) $parameter->getType());
        }

        if (in_array($method, ['objectVariadic', 'callableVariadic', 'mixedVariadic'], true)) {
            $this->assertSame('', $types[0]);
        } else {
            $this->assertSame($types[1], $types[0]);
        }
    }

    /** Spelled out like testGeneratorParametersAreChecked(). */
    public function testGeneratorVariadicIsChecked(): void
    {
        $target = new Issue2275();

        $this->assertSame([1, 2], iterator_to_array($this->weakCaller()([$target, 'variadicSteps'], 1, '2')));
        $this->assertSame(
            'TypeError: CLASS::variadicSteps(): Argument #2 must be of type int, string given',
            $this->outcome(static fn () => $target->variadicSteps(1, 'x'))
        );
    }

    public function testClosureParameterIsChecked(): void
    {
        $this->assertSame(['strlen', [5]], (new Issue2275())->inClosure('strlen', '5'));

        $this->expectException(\TypeError::class);
        $this->expectExceptionMessage('__invoke(): Argument #1 ($a) must be of type callable, int given');

        (new Issue2275())->inClosure(5);
    }

    public function testClosureVariadicIsChecked(): void
    {
        $this->expectException(\TypeError::class);
        $this->expectExceptionMessage('__invoke(): Argument #2 must be of type int, string given');

        (new Issue2275())->inClosure('strlen', 'x');
    }

    /** PHP checks the arguments when the generator is made, not when it runs. */
    public function testGeneratorParametersAreChecked(): void
    {
        $this->assertMatchesPhp(static fn (object $target): mixed => iterator_to_array($target->steps('a', 'strlen')));

        /**
         * The errors are spelled out: on PHP 8.1 Xdebug crashes once a
         * generator written in PHP has refused an argument.
         */
        $target = new Issue2275();
        $this->assertSame(
            'TypeError: CLASS::steps(): Argument #1 ($a) must be of type string, array given',
            $this->outcome(static fn () => $target->steps([], 'strlen'))
        );
        $this->assertSame(
            'TypeError: CLASS::steps(): Argument #2 ($b) must be of type callable, string given',
            $this->outcome(static fn () => $target->steps('a', 'nothing'))
        );
    }

    /** The argument is converted for the method only. */
    public function testTheCallersVariableIsNotConverted(): void
    {
        $number = 5;
        $this->weakCaller()([new Issue2275(), 'reassigned'], $number);
        $this->assertSame(5, $number);

        $text = str_repeat('ab', 2);
        $this->assertSame('abab!', (new Issue2275())->reassigned($text));
        $this->assertSame('abab', $text);

        $digits = str_repeat('5', 2);
        $list   = [$digits, 'more' => $digits];
        $call   = $this->weakCaller();

        $this->assertSame([55], $call([new Issue2275(), 'intVariadic'], $digits));
        $this->assertSame([55, 'more' => 55], $call([new Issue2275(), 'intVariadic'], ...$list));
        $this->assertSame([55], $call('call_user_func_array', [new Issue2275(), 'intVariadic'], [&$digits]));
        $this->assertSame([[55]], $call('array_map', [new Issue2275(), 'intVariadic'], [$digits]));
        $this->assertSame(['55', ['55', 'more' => '55']], [$digits, $list]);
    }

    /** An error handler that throws for the deprecation of "self" stops the call. */
    public function testAThrowingErrorHandlerStopsTheCall(): void
    {
        $results = [];
        foreach ([new Issue2275(), new Issue2275Mirror()] as $target) {
            set_error_handler(static function (int $code, string $message): bool {
                throw new \ErrorException($message);
            });

            try {
                $results[] = $target->callableValue('self::visible');
            } catch (\ErrorException $e) {
                $results[] = $e->getMessage();
            } finally {
                restore_error_handler();
            }
        }

        $this->assertSame($results[1], $results[0]);
        $this->assertSame(
            PHP_VERSION_ID >= 80200 ? 'Use of "self" in callables is deprecated' : 'self::visible',
            $results[0]
        );
    }

    private function ownPrivate(): void
    {
    }

    private static function ownStatic(): void
    {
    }

    /**
     * Passes every kind of value to a method of both classes.
     */
    private function assertArgumentsMatchPhp(string $method, callable $call): void
    {
        $values = $this->values();

        if (!in_array($method, [...self::SCALARS, ...self::STRINGS], true)) {
            $values[] = null;
        }

        foreach ($values as $index => $value) {
            $this->assertMatchesPhp(
                static fn (object $target): mixed => $call([$target, $method], $value),
                'value ' . $index . ' (' . get_debug_type($value) . ')'
            );
        }

        if (str_contains($method, 'Optional') || str_contains($method, 'Default')) {
            $this->assertMatchesPhp(static fn (object $target): mixed => $call([$target, $method]), 'left out');
        }
    }

    /**
     * Passes every kind of value as the first argument, after another one and
     * by name.
     */
    private function assertVariadicMatchesPhp(string $method, callable $call): void
    {
        $values = $this->values();
        if (!in_array($method, self::SCALAR_VARIADICS, true)) {
            $values[] = null;
        }

        $this->assertMatchesPhp(static fn (object $target): mixed => $call([$target, $method]), 'none');

        $first = match ($method) {
            'arrayVariadic'    => [],
            'objectVariadic'   => new stdClass(),
            'callableVariadic' => 'strlen',
            'stringVariadic'   => 'first',
            'doubleVariadic'   => 1.5,
            'boolVariadic'     => true,
            'nullableVariadic' => null,
            default            => 1,
        };

        foreach ([...$values, 'target'] as $index => $value) {
            $message = 'value ' . $index . ' (' . get_debug_type($value) . ')';
            $cases   = [
                'alone' => static fn (array $callee, mixed $value): mixed => $call($callee, $value),
                'after' => static fn (array $callee, mixed $value): mixed => $call(
                    $callee,
                    'classVariadic' === $method ? $callee[0] : $first,
                    $value
                ),
                'named' => static fn (array $callee, mixed $value): mixed => $call($callee, name: $value),
            ];

            foreach ($cases as $name => $case) {
                $this->assertMatchesPhp(
                    static fn (object $target): mixed => $case(
                        [$target, $method],
                        'target' === $value ? $target : $value
                    ),
                    $message . ', ' . $name
                );
            }
        }
    }

    private function values(): array
    {
        return [
            true, false, 0, 7, -3, 1.0, 1.5, NAN, '12', ' 12', '12a', 'text', '', 'strlen', [], [1],
            new stdClass(), new Issue2275Text(), static fn (): int => 1, STDIN, [Issue2275Text::class, 'magic'],
            [new Issue2275Text(), 'magic'], [new Issue2275Text(), '__toString'],
        ];
    }

    private function assertMatchesPhp(callable $case, string $message = ''): void
    {
        $extension = new Issue2275();
        $php       = new Issue2275Mirror();

        $this->assertSame(
            $this->outcome(static fn () => $case($php)),
            $this->outcome(static fn () => $case($extension)),
            $message
        );
    }

    private function weakCaller(): callable
    {
        return require \constant('ZEPHIRPATH') . '/tests/fixtures/weak-mode-call.php';
    }

    /**
     * The diagnostics and the value or exception of a call, without the names
     * of the two sides and where PHP says the call was made.
     */
    private function outcome(callable $call): string
    {
        $diagnostics = '';
        set_error_handler(static function (int $code, string $message) use (&$diagnostics): bool {
            $diagnostics .= $message . ' => ';

            return true;
        });

        try {
            $result = $this->describe($call());
        } catch (Throwable $e) {
            $result = $e::class . ': ' . $e->getMessage();
        } finally {
            restore_error_handler();
        }

        return preg_replace(
            ['/, called in .* on line \d+$/', '/(Stub|Extension)\\\\Issue2275(Mirror)?(Base)?(?!Text)/i'],
            ['', 'CLASS'],
            $diagnostics . $result
        );
    }

    private function describe(mixed $value): string
    {
        return match (true) {
            is_object($value)   => $value::class,
            is_string($value)   => "'" . $value . "'",
            is_resource($value) => 'resource',
            is_array($value)    => '[' . implode(', ', array_map(
                fn (int|string $key, mixed $item): string => (is_int($key) ? '' : $key . ': ') . $this->describe($item),
                array_keys($value),
                $value
            )) . ']',
            default             => var_export($value, true),
        };
    }
}
