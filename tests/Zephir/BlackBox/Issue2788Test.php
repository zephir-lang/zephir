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

namespace Zephir\Test\BlackBox;

use PHPUnit\Framework\TestCase;

use function basename;
use function file_get_contents;
use function file_put_contents;
use function glob;
use function sprintf;
use function str_replace;
use function strpos;
use function substr;

/**
 * PHP looks a call up before it evaluates the arguments, so a call that
 * cannot be made throws before any of them runs. A call whose arguments can
 * be observed resolves its target first, unless it is known at compile time
 * to reach it; one whose arguments are literals or variables needs nothing.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2788
 */
final class Issue2788Test extends TestCase
{
    use RunsZephirCommands;

    private const CALLER = <<<'ZEP'
        namespace I2788;

        class Caller
        {
            public p;

            public function effect()
            {
                return 1;
            }

            public function own(var a)
            {
                return a;
            }

            private function hidden(var a)
            {
                return a;
            }

            public function onVariable(var o)
            {
                return o->m(this->effect());
            }

            public function pureArguments(var o, var a)
            {
                return o->m(a, 1, "s", null, []);
            }

            public function onThis()
            {
                return this->own(this->effect());
            }

            public function onThisPrivate()
            {
                return this->hidden(this->effect());
            }

            public function inClosure()
            {
                return function () {
                    return this->own(this->effect());
                };
            }

            public function constructs()
            {
                return new Other(this->effect());
            }

            public function onProperty()
            {
                return this->p->m(this->effect());
            }

            public function onPropertyPure(var a)
            {
                return this->p->m(a);
            }

            public function dynamicName(var o, var name)
            {
                return o->{name}(this->effect());
            }

            public function knownFunction()
            {
                return strtoupper(this->effect());
            }

            public function unknownFunction()
            {
                return \unknown_fn_2788(this->effect());
            }

            public function dynamicFunction(var f)
            {
                return {f}(this->effect());
            }

            public function qualifiedCallUserFunc(var f)
            {
                return \call_user_func(f, this->effect());
            }

            public function unqualifiedCallUserFunc(var f)
            {
                return call_user_func(f, this->effect());
            }

            public function staticFound()
            {
                return Other::sm(this->effect());
            }

            public function staticNonStatic()
            {
                return Other::inst(this->effect());
            }

            public function inTry(var o)
            {
                var e;

                try {
                    return o->m(this->effect());
                } catch \Exception, e {
                    return null;
                }
            }

            public function heldReceiver()
            {
                var o, swap;

                let o = new Other(1);
                let swap = function () use (&o) {
                    let o = null;

                    return 1;
                };

                return o->inst({swap}());
            }

            public function heldArgument()
            {
                return this->own(this->p, this->effect());
            }

            public function declaredProperties()
            {
                return strpos(this->p, this->p);
            }

            public function bundledStatic()
            {
                return \DateTime::createFromFormat("Y", this->effect());
            }
        }
        ZEP;

    private const OTHER = <<<'ZEP'
        namespace I2788;

        class Other
        {
            public function __construct(var a)
            {
            }

            public static function sm(var a)
            {
                return a;
            }

            public function inst(var a)
            {
                return a;
            }

            private static function priv(var a)
            {
                return a;
            }

            public static function viaStatic()
            {
                return static::priv(self::sm(1));
            }

            public static function viaSelf()
            {
                return self::sm(self::sm(1));
            }
        }
        ZEP;

    private const CHILD = <<<'ZEP'
        namespace I2788;

        class Child extends Other
        {
            public function __construct()
            {
                parent::__construct(this->inst(1));
            }

            public function viaParent()
            {
                return parent::inst(this->inst(1));
            }
        }
        ZEP;

    private const TRAIT = <<<'ZEP'
        namespace I2788;

        trait Helper
        {
            public function effect()
            {
                return 1;
            }

            public function own(var a)
            {
                return a;
            }

            public function onThisInTrait()
            {
                return this->own(this->effect());
            }
        }
        ZEP;

    private static ?array $generated = null;

    protected function setUp(): void
    {
        $this->setUpZephirRunner();

        if (null === self::$generated) {
            self::$generated = $this->generate();
        }

        $this->assertSame(0, self::$generated['exitCode'], self::$generated['output']);
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    public function testCallOnAVariableResolvesBeforeItsArguments(): void
    {
        $body = $this->methodBody('caller', 'Caller', 'onVariable');

        $this->assertOrder(
            $body,
            'ZEPHIR_RESOLVE_METHOD_CACHED(o, "m", &_zephir_call_cache[0]);',
            'zephir_check_call_status();',
            'ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "effect"',
            'ZEPHIR_RETURN_CALL_METHOD_CACHED(o, "m", &_zephir_call_cache[0], &_0);'
        );
    }

    public function testLiteralAndVariableArgumentsNeedNoResolveStep(): void
    {
        $this->assertStringNotContainsString('ZEPHIR_RESOLVE_', $this->methodBody('caller', 'Caller', 'pureArguments'));
    }

    public function testMethodOfThisNeedsNoResolveStep(): void
    {
        $this->assertStringNotContainsString('ZEPHIR_RESOLVE_', $this->methodBody('caller', 'Caller', 'onThis'));
        $this->assertStringNotContainsString('ZEPHIR_RESOLVE_', $this->methodBody('caller', 'Caller', 'onThisPrivate'));
    }

    public function testMethodOfThisInAClosureOrATraitResolves(): void
    {
        $closure = $this->generatedCode('0__closure');
        $this->assertStringContainsString('ZEPHIR_RESOLVE_METHOD_CACHED(', $closure);

        $this->assertStringContainsString(
            'ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "own"',
            $this->methodBody('helper', 'Helper', 'onThisInTrait')
        );
    }

    public function testConstructorOfNewNeedsNoResolveStep(): void
    {
        $this->assertStringNotContainsString('ZEPHIR_RESOLVE_', $this->methodBody('caller', 'Caller', 'constructs'));
    }

    public function testReceiverReadFromAPropertyIsOwnedAcrossEffectfulArguments(): void
    {
        $body = $this->methodBody('caller', 'Caller', 'onProperty');
        $this->assertMatchesRegularExpression('/zephir_read_property_cached\(&_0, this_ptr, [^;]*, PH_NOISY_CC\);/', $body);
        $this->assertOrder($body, 'ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "m"', 'ZEPHIR_INIT_NVAR(&_0);');

        $this->assertStringContainsString('PH_NOISY_CC | PH_READONLY', $this->methodBody('caller', 'Caller', 'onPropertyPure'));
    }

    public function testDynamicMethodNameResolves(): void
    {
        $this->assertOrder(
            $this->methodBody('caller', 'Caller', 'dynamicName'),
            'ZEPHIR_RESOLVE_METHOD_ZVAL(o, name, NULL, 0);',
            '"effect"'
        );
    }

    public function testOnlyAFunctionUnknownAtCompileTimeResolves(): void
    {
        $this->assertStringNotContainsString('ZEPHIR_RESOLVE_', $this->methodBody('caller', 'Caller', 'knownFunction'));
        $this->assertOrder(
            $this->methodBody('caller', 'Caller', 'unknownFunction'),
            'ZEPHIR_RESOLVE_FUNCTION("unknown_fn_2788", NULL, 0);',
            '"effect"'
        );
        $this->assertOrder(
            $this->methodBody('caller', 'Caller', 'dynamicFunction'),
            'ZEPHIR_RESOLVE_ZVAL_FUNCTION(f, NULL, 0);',
            '"effect"'
        );
    }

    public function testOnlyAFullyQualifiedCallUserFuncChecksItsCallbackFirst(): void
    {
        $this->assertOrder(
            $this->methodBody('caller', 'Caller', 'qualifiedCallUserFunc'),
            'ZEPHIR_RESOLVE_USER_FUNC("call_user_func", ',
            '"effect"'
        );
        $this->assertStringNotContainsString(
            'ZEPHIR_RESOLVE_',
            $this->methodBody('caller', 'Caller', 'unqualifiedCallUserFunc')
        );
    }

    public function testStaticCallsResolveUnlessTheyReachTheirMethod(): void
    {
        $this->assertStringNotContainsString('ZEPHIR_RESOLVE_', $this->methodBody('caller', 'Caller', 'staticFound'));
        $this->assertStringContainsString(
            'ZEPHIR_RESOLVE_CE_STATIC_THIS_CACHED(i2788_other_ce, getThis(), "inst"',
            $this->methodBody('caller', 'Caller', 'staticNonStatic')
        );
        $this->assertStringContainsString(
            'ZEPHIR_RESOLVE_STATIC_CACHED("priv"',
            $this->methodBody('other', 'Other', 'viaStatic')
        );
        $this->assertStringNotContainsString('ZEPHIR_RESOLVE_', $this->methodBody('other', 'Other', 'viaSelf'));
        $this->assertStringNotContainsString('ZEPHIR_RESOLVE_', $this->methodBody('child', 'Child', '__construct'));
        $this->assertStringNotContainsString('ZEPHIR_RESOLVE_', $this->methodBody('child', 'Child', 'viaParent'));
    }

    public function testResolveStepInsideTryJumpsToTheCatch(): void
    {
        $this->assertMatchesRegularExpression(
            '/ZEPHIR_RESOLVE_METHOD_CACHED\(o, "m", [^;]+\);\s*zephir_check_call_status_or_jump\(try_end_1\);/',
            $this->methodBody('caller', 'Caller', 'inTry')
        );
    }

    public function testVariableAClosureCapturesByReferenceIsHeld(): void
    {
        $body = $this->methodBody('caller', 'Caller', 'heldReceiver');

        $this->assertMatchesRegularExpression('/ZEPHIR_CPY_WRT\((&_\d+), Z_REFVAL_P\(&o\)\);/', $body);
        $this->assertDoesNotMatchRegularExpression('/ZEPHIR_[A-Z_]+\(Z_REFVAL_P\(&o\), "inst"/', $body);
    }

    public function testArgumentFollowedByAnEffectfulOneIsOwned(): void
    {
        $this->assertStringNotContainsString('PH_READONLY', $this->methodBody('caller', 'Caller', 'heldArgument'));
    }

    public function testDeclaredPropertyReadIsNoReasonToOwnAnEarlierArgument(): void
    {
        $this->assertStringContainsString('PH_NOISY_CC | PH_READONLY', $this->methodBody('caller', 'Caller', 'declaredProperties'));
    }

    public function testBundledClassMissingAtRunTimeStopsBeforeTheArguments(): void
    {
        $this->assertOrder(
            $this->methodBody('caller', 'Caller', 'bundledStatic'),
            'zephir_fetch_class_str_ex(SL("DateTime")',
            'if (UNEXPECTED(EG(exception))) {',
            '"effect"'
        );
    }

    private function assertOrder(string $code, string ...$needles): void
    {
        $offset = 0;
        foreach ($needles as $needle) {
            $position = strpos($code, $needle, $offset);
            $this->assertNotFalse($position, sprintf("'%s' missing after offset %d in:\n%s", $needle, $offset, $code));
            $offset = $position + 1;
        }
    }

    private function methodBody(string $file, string $class, string $method): string
    {
        $code  = $this->generatedCode($file);
        $start = strpos($code, sprintf('PHP_METHOD(I2788_%s, %s)', $class, $method));
        $this->assertNotFalse($start, sprintf('PHP_METHOD(I2788_%s, %s) not generated', $class, $method));

        $end = strpos($code, "\n}\n", $start);
        $this->assertNotFalse($end, sprintf('end of PHP_METHOD(I2788_%s, %s) not found', $class, $method));

        return substr($code, $start, $end - $start);
    }

    private function generatedCode(string $file): string
    {
        $this->assertArrayHasKey($file, self::$generated['files'], self::$generated['output']);

        return self::$generated['files'][$file];
    }

    private function generate(): array
    {
        $projectDir = $this->outputDir() . '/i2788';
        $this->cleanupPath($projectDir);

        $this->assertSame(0, $this->runZephir('init i2788', $this->outputDir())['exitCode']);

        foreach (['caller' => self::CALLER, 'other' => self::OTHER, 'child' => self::CHILD, 'helper' => self::TRAIT] as $name => $source) {
            file_put_contents($projectDir . '/i2788/' . $name . '.zep', $source . "\n");
        }

        $result = $this->runZephir('generate --no-ansi', $projectDir);

        /* The project is removed after each test; its C files are kept here. */
        $files = [];
        foreach ((array) glob($projectDir . '/ext/i2788/*.zep.c') as $path) {
            $files[basename($path, '.zep.c')] = str_replace("\r\n", "\n", (string) file_get_contents($path));
        }

        return [
            'exitCode' => $result['exitCode'],
            'output'   => $result['stdout'] . $result['stderr'],
            'files'    => $files,
        ];
    }
}
