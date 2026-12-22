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

use ArrayIterator;
use ArrayObject;
use Closure;
use Exception;
use PHPUnit\Framework\TestCase;
use RuntimeException;
use stdClass;
use Stub\Issue822;

use function spl_autoload_register;
use function spl_autoload_unregister;

/**
 * `x instanceof C` is false for every x that is not an object and for every C
 * that is not loaded: no warning, no autoload, no fatal error. Each case runs
 * against Stub\Issue822 and the same class written in PHP, and expects the
 * same value, diagnostics and exception.
 *
 * @see https://github.com/zephir-lang/zephir/issues/822
 */
final class Issue822Test extends TestCase
{
    use AssertsPhpParity;

    private const NOT_LOADED = 'Issue822NotLoaded';

    /**
     * @var list<string>
     */
    private array $autoloaded = [];

    private Closure $autoloader;

    protected function setUp(): void
    {
        $this->autoloader = function (string $class): void {
            $this->autoloaded[] = $class;
        };

        spl_autoload_register($this->autoloader, true, true);
    }

    protected function tearDown(): void
    {
        spl_autoload_unregister($this->autoloader);
    }

    public static function classChecks(): array
    {
        return [
            'this'               => ['isThis'],
            'own class'          => ['isOwnClass'],
            'self'               => ['isSelf'],
            'static'             => ['isStatic'],
            'internal class'     => ['isInternalClass'],
            'mixed parameter'    => ['isMixed'],
            'not loaded'         => ['isNotLoaded'],
            'literal name'       => ['isLiteralName'],
            'qualified literal'  => ['isQualifiedLiteralName'],
            'short literal'      => ['isShortLiteralName'],
            'empty literal'      => ['isEmptyLiteralName'],
            'constant name'      => ['isConstantName'],
        ];
    }

    /**
     * @dataProvider classChecks
     */
    public function testEveryValueAgainstAClass(string $method): void
    {
        foreach ([[new Issue822(), new Issue822Mirror()], [new Issue822Child(), new Issue822MirrorChild()]] as [$zephir, $php]) {
            foreach ($this->values() as $name => [$zephirValue, $phpValue]) {
                $this->assertMatchesPhp(
                    static fn () => $zephir->$method($zephirValue),
                    static fn () => $php->$method($phpValue),
                    "($name)"
                );
            }
        }
    }

    public static function typedValues(): array
    {
        return [
            'int'              => ['isInt', [5]],
            'zero'             => ['isInt', [0]],
            'long'             => ['isLong', [5]],
            'double'           => ['isDouble', [1.5]],
            'nan'              => ['isDouble', [NAN]],
            'true'             => ['isBool', [true]],
            'char'             => ['isChar', []],
            'string'           => ['isString', ['text']],
            'class name'       => ['isString', ['ArrayObject']],
            'array'            => ['isArray', [[1, 2]]],
            'literals'         => ['literals', []],
            'comparison'       => ['isComparison', [1, 2]],
            'comparison warns' => ['isComparison', [new ArrayObject(), 5]],
            'cast'             => ['isCast', ['5']],
            'cast warns'       => ['isCast', [new ArrayObject()]],
            'remainder'        => ['isRemainder', [5, 2]],
            'remainder throws' => ['isRemainder', [5, 0]],
        ];
    }

    /**
     * @dataProvider typedValues
     */
    public function testValueThatIsNeverAnObject(string $method, array $arguments): void
    {
        $this->assertMatchesPhp(
            static fn () => (new Issue822())->$method(...$arguments),
            static fn () => (new Issue822Mirror())->$method(...$arguments)
        );
    }

    public static function classReferences(): array
    {
        return [
            'isClassOf'      => ['isClassOf'],
            'isClassOfMixed' => ['isClassOfMixed'],
            'ifClassOf'      => ['ifClassOf'],
            'ifNotClassOf'   => ['ifNotClassOf'],
            'ternaryClassOf' => ['ternaryClassOf'],
            'caughtClassOf'  => ['caughtClassOf'],
        ];
    }

    /**
     * @dataProvider classReferences
     */
    public function testEveryValueAgainstARunTimeClass(string $method): void
    {
        foreach ($this->values() as $valueName => [$zephirValue, $phpValue]) {
            foreach ($this->types() as $typeName => [$zephirType, $phpType]) {
                $this->assertMatchesPhp(
                    static fn () => (new Issue822())->$method($zephirValue, $zephirType),
                    static fn () => (new Issue822Mirror())->$method($phpValue, $phpType),
                    "($valueName against $typeName)"
                );
            }
        }
    }

    public function testRunTimeClassFromAPropertyAnElementACallAndAClosure(): void
    {
        foreach ($this->types() as $name => [$zephirType, $phpType]) {
            $runs = [
                'property' => static function (object $test, $type): bool {
                    $test->type = $type;

                    return $test->isPropertyClass(new ArrayObject());
                },
                'element'  => static fn (object $test, $type) => $test->isElementClass(new ArrayObject(), ['key' => $type]),
                'call'     => static fn (object $test, $type) => $test->isReturnedClass(new ArrayObject(), $type),
                'closure'  => static fn (object $test, $type) => $test->closureIsClassOf($type)(new ArrayObject()),
                'int'      => static fn (object $test, $type) => $test->isIntClassOf(5, $type),
                'literal'  => static fn (object $test, $type) => $test->isLiteralClassOf($type),
                'or'       => static fn (object $test, $type) => $test->orClassOf(false, new ArrayObject(), $type),
                'no or'    => static fn (object $test, $type) => $test->orClassOf(true, new ArrayObject(), $type),
                'and'      => static fn (object $test, $type) => $test->andClassOf(true, new ArrayObject(), $type),
                'no and'   => static fn (object $test, $type) => $test->andClassOf(false, new ArrayObject(), $type),
                'while'    => static fn (object $test, $type) => $test->whileClassOf(
                    [new ArrayObject(), new ArrayObject(), 5, new ArrayObject()],
                    $type
                ),
            ];

            foreach ($runs as $run => $callback) {
                $this->assertMatchesPhp(
                    static fn () => $callback(new Issue822(), $zephirType),
                    static fn () => $callback(new Issue822Mirror(), $phpType),
                    "($run, $name)"
                );
            }
        }
    }

    public static function classNames(): array
    {
        return [
            'loaded'            => ['ArrayObject'],
            'other case'        => ['arrayOBJECT'],
            'leading backslash' => ['\\ArrayObject'],
            'interface'         => ['Countable'],
            'other class'       => ['ArrayIterator'],
            'not loaded'        => [self::NOT_LOADED],
            'keyword'           => ['self'],
            'empty'             => [''],
            'backslash'         => ['\\'],
            'not a name'        => ["Array\0Object"],
        ];
    }

    /**
     * @dataProvider classNames
     */
    public function testStringVariableNamesAClass(string $className): void
    {
        foreach ([new ArrayObject(), 5] as $value) {
            $this->assertMatchesPhp(
                static fn () => (new Issue822())->isNamed($value, $className),
                static fn () => (new Issue822Mirror())->isNamed($value, $className)
            );
        }
    }

    public function testRightOperandRunsOnceForAValueThatIsNeverAnObject(): void
    {
        $test = new Issue822();

        $test->isIntReturnedClass(5, 'ArrayObject');

        $this->assertSame(1, $test->calls);
    }

    public function testClosureThisIsTheObjectThatMadeIt(): void
    {
        foreach ($this->values() as $name => [$zephirValue, $phpValue]) {
            $this->assertMatchesPhp(
                static fn () => (new Issue822Child())->closureIsThis()($zephirValue),
                static fn () => (new Issue822MirrorChild())->closureIsThis()($phpValue),
                "($name)"
            );
        }
    }

    public function testSelfInATraitIsTheClassThatUsesIt(): void
    {
        $this->assertTrue((new Issue822TraitUser())->isSelf(new Issue822TraitUser()));
    }

    public function testSelfInATraitIsNotAnotherClass(): void
    {
        $this->assertFalse((new Issue822TraitUser())->isSelf(new stdClass()));
    }

    public function testSelfInAClosureInATraitIsTheClassThatUsesIt(): void
    {
        $user = new Issue822TraitUser();

        $this->assertSame([true, false], [$user->closureIsSelf()($user), $user->closureIsSelf()(new stdClass())]);
    }

    public static function catches(): array
    {
        return [
            'only class'      => ['catchNotLoaded'],
            'not the only one' => ['catchAfterNotLoaded'],
        ];
    }

    /**
     * @dataProvider catches
     */
    public function testCatchOfAClassThatIsNotLoaded(string $method): void
    {
        foreach ([new RuntimeException('runtime'), new Exception('other')] as $exception) {
            $this->assertMatchesPhp(
                static fn () => (new Issue822())->$method($exception),
                static fn () => (new Issue822Mirror())->$method($exception)
            );
        }
    }

    public function testNothingIsAutoloaded(): void
    {
        $test             = new Issue822();
        $object           = new ArrayObject();
        $this->autoloaded = [];

        $test->isNotLoaded($object);
        $test->isClassOf($object, self::NOT_LOADED);
        $test->isNamed($object, self::NOT_LOADED);
        $test->catchAfterNotLoaded(new RuntimeException('runtime'));

        $this->assertSame([], $this->autoloaded);
    }

    /**
     * Each value as the extension and as its PHP mirror get it.
     *
     * @return array<string, array{mixed, mixed}>
     */
    private function values(): array
    {
        $object = new stdClass();

        return [
            'null'       => [null, null],
            'int'        => [5, 5],
            'double'     => [1.5, 1.5],
            'false'      => [false, false],
            'string'     => ['ArrayObject', 'ArrayObject'],
            'array'      => [[1], [1]],
            'resource'   => [STDIN, STDIN],
            'stdClass'   => [$object, $object],
            'internal'   => [new ArrayObject(), new ArrayObject()],
            'iterator'   => [new ArrayIterator(), new ArrayIterator()],
            'own object' => [new Issue822(), new Issue822Mirror()],
            'own child'  => [new Issue822Child(), new Issue822MirrorChild()],
        ];
    }

    /**
     * Each value on the right of `instanceof`, for both sides.
     *
     * @return array<string, array{mixed, mixed}>
     */
    private function types(): array
    {
        return [
            'name'         => ['ArrayObject', 'ArrayObject'],
            'own name'     => [Issue822::class, Issue822Mirror::class],
            'not loaded'   => [self::NOT_LOADED, self::NOT_LOADED],
            'keyword'      => ['self', 'self'],
            'empty'        => ['', ''],
            'object'       => [new ArrayObject(), new ArrayObject()],
            'own object'   => [new Issue822(), new Issue822Mirror()],
            'own child'    => [new Issue822Child(), new Issue822MirrorChild()],
            'closure'      => [static fn () => 1, static fn () => 1],
            'null'         => [null, null],
            'int'          => [5, 5],
            'double'       => [1.5, 1.5],
            'false'        => [false, false],
            'array'        => [['ArrayObject'], ['ArrayObject']],
        ];
    }
}
