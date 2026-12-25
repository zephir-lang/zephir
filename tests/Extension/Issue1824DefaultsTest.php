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

use DateTimeInterface;
use Error;
use PHPUnit\Framework\TestCase;
use ReflectionFunction;
use ReflectionFunctionAbstract;
use ReflectionMethod;
use Stub\Issue1824Base;
use Stub\Issue1824Defaults;
use Stub\Issue1824Interface;
use Stub\Issue1824Trait;
use Traversable;
use TypeError;

use function define;
use function defined;
use function memory_get_usage;
use function preg_replace;
use function sprintf;
use function str_contains;
use function str_replace;
use function Stub\issue1824_defaults;

/**
 * The default of a parameter may be a constant expression, as in PHP: the same
 * value for a plain call and for one with named arguments that skips it, and
 * the same answers from Reflection, which names the constants in it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
final class Issue1824DefaultsTest extends TestCase
{
    use AssertsPhpParity;

    /**
     * Its default reads a constant nobody has defined when the stubs are built.
     */
    private const LATE = 'constantDefinedLater';

    /**
     * @dataProvider methods
     */
    public function testCallsUseTheDefaultPhpUses(string $method): void
    {
        $this->defineLateConstant();

        $extension = [new Issue1824Defaults(), $method];
        $php       = [new Issue1824DefaultsMirror(), $method];

        $this->assertMatchesPhp(
            fn () => $this->plain($extension()),
            fn () => $this->plain($php()),
            "in $method()"
        );
        $this->assertMatchesPhp(
            fn () => $this->plain($extension(z: 5)),
            fn () => $this->plain($php(z: 5)),
            "in $method(z: 5)"
        );
        $this->assertMatchesPhp(
            fn () => $this->plain($extension(...['z' => null])),
            fn () => $this->plain($php(...['z' => null])),
            "in $method(z: null)"
        );
    }

    /**
     * @dataProvider methods
     */
    public function testReflectionAnswersAsForPhp(string $method): void
    {
        $this->defineLateConstant();

        $this->assertSame(
            $this->describe(new ReflectionMethod(Issue1824DefaultsMirror::class, $method)),
            $this->describe(new ReflectionMethod(Issue1824Defaults::class, $method))
        );
    }

    public static function methods(): array
    {
        $names = [
            'viaInterface',
            'inherited',
            'constant',
            'stringConstant',
            'untypedConstant',
            'nullConstant',
            'escapedConstant',
            'arrayConstant',
            'intConstantForADouble',
            'sum',
            'flags',
            'partlyFolded',
            'concatenation',
            'concatenatedConstants',
            'reassignedString',
            'reassignedInt',
            'reassignedVariable',
            'ternary',
            'shortTernary',
            'coalesce',
            'coalesceKeepsTheLeft',
            'coalesceOfAMissingOffset',
            'offset',
            'arrayOfExpressions',
            'arrayOfConstants',
            'arrayUnion',
            'emptyArray',
            'intForADouble',
            'division',
            'negative',
            'negation',
            'comparison',
            'nullExpression',
            'nullFromATernary',
            'phpConstant',
            'phpVersion',
            'phpFlags',
            'phpString',
            self::LATE,
            'foreignConstant',
            'foreignString',
            'foreignInAnArray',
            'foreignComparison',
            'foreignIntForADouble',
            'versionDependentFlags',
            'versionDependentSum',
            'versionDependentConstant',
            'className',
            'parentConstant',
            'grouped',
            'groupedCoalesce',
            'groupedSigns',
            'union',
            'generator',
        ];

        $rows = [];
        foreach ($names as $name) {
            $rows[$name] = [$name];
        }

        return $rows;
    }

    public function testAConstantNobodyDefinedIsAnError(): void
    {
        $this->assertMatchesPhp(
            static fn () => Issue1824Defaults::neverDefined(),
            static fn () => Issue1824DefaultsMirror::neverDefined()
        );

        // The argument is passed: PHP does not evaluate the default.
        $this->assertSame(['given', 9], Issue1824Defaults::neverDefined('given'));

        $this->expectException(Error::class);
        $this->expectExceptionMessage('Undefined constant "ISSUE1824_NEVER_DEFINED"');
        Issue1824Defaults::neverDefined();
    }

    /**
     * A constant may turn out to have another type. PHP converts the default as
     * it converts an argument: for a caller without strict types, if it can.
     */
    public function testDefaultOfAnotherTypeIsConvertedAsAnArgumentIs(): void
    {
        define('ISSUE1824_LATER_NUMBER', '7');
        define('ISSUE1824_LATER_WORD', 'seven');

        // This file has strict types, Reflection does not.
        $weakly = static fn (string $class, string $method) => (new ReflectionMethod($class, $method))->invoke(null);

        $this->assertSame([7, 9], $weakly(Issue1824DefaultsMirror::class, 'laterNumber'));
        $this->assertSame([7, 9], $weakly(Issue1824Defaults::class, 'laterNumber'));

        $given = '::%s(): Argument #1 ($p) must be of type int, string given';
        $calls = [
            'laterNumber' => static fn () => Issue1824Defaults::laterNumber(),
            'laterWord'   => static fn () => $weakly(Issue1824Defaults::class, 'laterWord'),
        ];

        foreach ($calls as $method => $call) {
            try {
                $call();
                $this->fail("$method() must throw");
            } catch (TypeError $e) {
                $this->assertSame(Issue1824Defaults::class . sprintf($given, $method), $e->getMessage());
            }
        }
    }

    public function testDefaultOfATraitNamesTheClassThatUsesIt(): void
    {
        $user  = new class () {
            use Issue1824Trait;
        };
        $trait = Issue1824Trait::class;

        foreach ([$user, new Issue1824Defaults()] as $object) {
            $class = $object::class;

            $this->assertSame(["$class!", $class, $trait, 9], $object->user());
            $this->assertSame([DateTimeInterface::ATOM . '!', "$trait::inTrait", 9], $object->inTrait());
            $this->assertSame([DateTimeInterface::ATOM . '!', "$trait::inTrait", 5], $object->inTrait(z: 5));

            $defaults = (new ReflectionMethod($object, 'user'))->getParameters();
            if (PHP_VERSION_ID < 80100 && $object === $user) {
                // PHP 8.0 cannot evaluate `self::class` in an internal function.
                $this->assertFalse($defaults[0]->isDefaultValueAvailable());
                $this->assertFalse($defaults[1]->isDefaultValueAvailable());
                continue;
            }

            $this->assertSame(["$class!", $class, $trait, 5], $object->user(z: 5));
            $this->assertSame("$class!", $defaults[0]->getDefaultValue());
            $this->assertSame($class, $defaults[1]->getDefaultValue());
        }
    }

    public function testClosures(): void
    {
        foreach (['closure', 'closureWithAForeignConstant'] as $method) {
            $extension = Issue1824Defaults::$method();
            $php       = Issue1824DefaultsMirror::$method();

            $this->assertMatchesPhp($extension, $php, "in the closure of $method()");
            $this->assertMatchesPhp(
                static fn () => $extension(z: 5),
                static fn () => $php(z: 5),
                "in the closure of $method(), called with named arguments"
            );
            $this->assertSame(
                (new ReflectionFunction($php))->getParameters()[0]->getDefaultValue(),
                (new ReflectionMethod($extension, '__invoke'))->getParameters()[0]->getDefaultValue()
            );
        }
    }

    public function testCallsFromZephirAndFromAChild(): void
    {
        $this->defineLateConstant();

        $this->assertSame(Issue1824DefaultsMirror::calledFromZephir(), Issue1824Defaults::calledFromZephir());

        $child = new class () extends Issue1824Defaults {
            public static function flags(int $p = 8, $z = 9)
            {
                return [$p, parent::flags()];
            }
        };

        $this->assertSame([8, [3, 9]], $child::flags());
    }

    public function testFunction(): void
    {
        $this->assertSame([3, PHP_VERSION_ID, 'in stub\issue1824_defaults', 9], $this->lower(issue1824_defaults()));
        $this->assertSame([3, PHP_VERSION_ID, 'in stub\issue1824_defaults', 5], $this->lower(issue1824_defaults(z: 5)));

        $parameter = (new ReflectionFunction('Stub\issue1824_defaults'))->getParameters()[1];
        $this->assertSame('PHP_VERSION_ID', $parameter->getDefaultValueConstantName());
    }

    public function testInterfaceAndParent(): void
    {
        $this->assertSame(
            $this->describe(new ReflectionMethod(Issue1824InterfaceMirror::class, 'viaInterface')),
            $this->describe(new ReflectionMethod(Issue1824Interface::class, 'viaInterface'))
        );
        $this->assertSame(
            $this->describe(new ReflectionMethod(Issue1824BaseMirror::class, 'inherited')),
            $this->describe(new ReflectionMethod(Issue1824Base::class, 'inherited'))
        );
    }

    public function testNothingIsLeaked(): void
    {
        $this->defineLateConstant();

        $calls = static function (int $times): void {
            for ($i = 0; $i < $times; $i++) {
                Issue1824Defaults::foreignString();
                Issue1824Defaults::foreignInAnArray();
                Issue1824Defaults::foreignIntForADouble();
                Issue1824Defaults::versionDependentSum();
                Issue1824Defaults::constantDefinedLater();
                Issue1824Defaults::concatenatedConstants();
                Issue1824Defaults::arrayOfExpressions();
            }
        };

        $calls(10);
        $before = memory_get_usage();
        $calls(1000);

        $this->assertLessThan(1000, memory_get_usage() - $before);
    }

    private function defineLateConstant(): void
    {
        if (!defined('ISSUE1824_LATE_CONSTANT')) {
            define('ISSUE1824_LATE_CONSTANT', 'late');
        }
    }

    /**
     * What Reflection says about the optional parameters.
     */
    private function describe(ReflectionFunctionAbstract $function): array
    {
        $described = [];

        foreach ($function->getParameters() as $parameter) {
            $source = preg_replace('/^.* = (.*) \]$/s', '$1', (string) $parameter);

            $described[$parameter->getName()] = [
                'value'         => $parameter->getDefaultValue(),
                'is constant'   => $parameter->isDefaultValueConstant(),
                'constant name' => $parameter->getDefaultValueConstantName(),
                'allows null'   => $parameter->allowsNull(),
                'type'          => (string) $parameter->getType(),
                /**
                 * PHP 8.0 prints the value of a user function's default, not
                 * its source; the escapes of a line break differ by version,
                 * and `NULL` is how a user function spells its own null.
                 */
                'source'        => PHP_VERSION_ID < 80100 || str_contains($source, "\n") || str_contains($source, '\n')
                    ? ''
                    : str_replace('NULL', 'null', $source),
            ];
        }

        return $described;
    }

    /**
     * A generator as the values it gives.
     */
    private function plain(mixed $value): mixed
    {
        return $value instanceof Traversable ? iterator_to_array($value, false) : $value;
    }

    /**
     * __FUNCTION__ names the function as Zephir registers it.
     */
    private function lower(array $values): array
    {
        $values[2] = strtolower($values[2]);

        return $values;
    }
}
