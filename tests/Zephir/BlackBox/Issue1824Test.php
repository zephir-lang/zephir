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

use function escapeshellarg;
use function shell_exec;
use function sprintf;
use function str_replace;
use function strpos;
use function substr;
use function substr_count;
use function unlink;

/**
 * What the compiler makes of `??` and `??=`: the errors PHP has for them too,
 * and what the generated C must not do.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
final class Issue1824Test extends TestCase
{
    use GeneratesStubProject;

    protected function setUp(): void
    {
        $this->setUpStubProject();
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    /**
     * @dataProvider appendTargets
     */
    public function testAppendingWithItHasThePhpError(string $zephir, string $php): void
    {
        $message = 'Cannot use [] for reading';

        $this->assertStringContainsString($message, $this->compileError($zephir));
        $this->assertStringContainsString($message, (string) shell_exec(sprintf(
            '%s -n -d display_errors=1 -r %s 2>&1',
            $this->phpBin(),
            escapeshellarg('function f($a) { ' . $php . ' }')
        )));
    }

    public static function appendTargets(): array
    {
        return [
            'a variable'      => ['let a[] ??= 1;', '$a[] ??= 1;'],
            'an offset'       => ['let a["k"][] ??= 1;', '$a["k"][] ??= 1;'],
            'a property'      => ['let a->p[] ??= 1;', '$a->p[] ??= 1;'],
            'a static one'    => ['let self::s[] ??= 1;', 'A::$s[] ??= 1;'],
        ];
    }

    /**
     * @dataProvider constants
     */
    public function testConstantThatCannotBeEvaluatedIsACompileError(string $value, string $message): void
    {
        $result = $this->generate([
            'probe.zep' => "namespace Stub;\n\nclass Probe\n{\n    const ARR = [\"a\": 1];\n    const A = $value;\n}",
        ]);

        $this->assertSame(1, $result['exitCode'], $result['stdout']);
        $this->assertStringContainsString($message, $result['stderr']);
    }

    public static function constants(): array
    {
        return [
            'a missing offset'       => ['self::ARR["none"]', 'Undefined array key "none"'],
            'a call on the right'    => ['null ?? strlen("a")', 'not a compile-time constant expression'],
            'an unknown constant'    => ['self::NOPE ?? 1', "does not have a constant called: 'NOPE'"],
        ];
    }

    /**
     * @dataProvider defaults
     */
    public function testDefaultPhpWouldRefuseIsACompileError(string $parameter, string $message): void
    {
        $result = $this->generate(['probe.zep' => $this->withParameter($parameter)]);

        $this->assertSame(1, $result['exitCode'], $result['stdout']);
        $this->assertStringContainsString($message, $result['stderr']);
    }

    public static function defaults(): array
    {
        $type = 'Default parameter value type: %s cannot be assigned to variable(%s)';

        return [
            'a folded string for an int'  => ['int p = "a" . "b"', sprintf($type, 'string', 'int')],
            'a folded float for an int'   => ['int p = 1.5 + 1', sprintf($type, 'double', 'int')],
            'a constant string for an int' => ['int p = self::S . "x"', sprintf($type, 'string', 'int')],
            'a constant null for an int'  => ['int p = self::N', sprintf($type, 'null', 'int')],
            'an int for an array'         => ['array p = self::A', sprintf($type, 'int', 'array')],
            'a foreign string for an int' => ['int p = \DateTimeInterface::ATOM', sprintf($type, 'string', 'int')],
            'a constant null for a class' => ['<\ArrayObject> p = self::N', 'only can have "null" as default parameter'],
            'an unknown constant'         => ['var p = self::NOPE | 1', "does not have a constant called: 'NOPE'"],
            'an unknown class'            => ['var p = \Nope\Nope::A', "Cannot locate class 'Nope\Nope'"],
            'static'                      => ['var p = static::A', '"static::" is not allowed in compile-time constants'],
            'a variable'                  => ['var p = a', 'type "variable" is not a compile-time constant expression'],
            'a call'                      => ['var p = strlen("a")', 'type "fcall" is not a compile-time constant expression'],
            'an object'                   => ['var p = new \ArrayObject()', 'type "new" is not a compile-time constant'],
            'a division by zero'          => ['var p = 1 / 0', 'Division by zero'],
            'a missing offset'            => ['var p = self::ARR["none"]', 'Undefined array key "none"'],
        ];
    }

    public function testDefaultTheExtensionKnowsIsFolded(): void
    {
        $code = $this->generateOk('probe.zep', $this->withParameter('int p = self::A | 2'));

        $this->assertStringContainsString('zend_long p = 3;', $code);
        $this->assertStringNotContainsString('zephir_default_value(', $code);
    }

    /**
     * What only the PHP that runs the extension knows is asked for, and only
     * when the argument is missing.
     *
     * @dataProvider runTimeConstants
     */
    public function testDefaultOnlyTheRunningPhpKnowsIsEvaluatedByIt(string $constant): void
    {
        $this->assertMatchesRegularExpression(
            '/if \(!p\) \{\R[^}]*zephir_default_value\(p, "[^"]+", stub_probe_ce, MAY_BE_ANY, 1\)/',
            $this->generateOk('probe.zep', $this->withParameter("var p = $constant"))
        );
    }

    public static function runTimeConstants(): array
    {
        return [
            'of a foreign class' => ['\DateTimeInterface::ATOM'],
            'the version of PHP' => ['PHP_VERSION'],
            'the system'         => ['PHP_OS'],
        ];
    }

    /**
     * Reflection and named arguments read the default in the scope of the
     * closure, which is not the class that uses the trait.
     */
    public function testClosureInATraitCannotNameTheUserInADefault(): void
    {
        foreach (['self::class', '__CLASS__'] as $index => $name) {
            $result = $this->generate([
                "probe$index.zep" => "namespace Stub;\n\ntrait Probe$index\n{\n    public function run()\n    {\n"
                    . "        return function (var p = $name) {\n            return p;\n        };\n    }\n}",
            ]);

            $this->assertSame(1, $result['exitCode'], $result['stdout']);
            $this->assertStringContainsString("'$name' cannot be the default of a closure's parameter", $result['stderr']);
            unlink($this->projectDir . "/stub/probe$index.zep");
        }
    }

    public function testDefaultOfAnUndefinedConstantIsWarnedAbout(): void
    {
        $result = $this->generate(['probe.zep' => $this->withParameter('int p = ISSUE1824_NOPE')]);

        $this->assertSame(0, $result['exitCode'], $result['stderr']);
        $this->assertStringContainsString(
            "Constant 'ISSUE1824_NOPE' does not exist at compile time",
            $result['stdout'] . $result['stderr']
        );
    }

    /**
     * An index of `??=` is evaluated once, for the read and for the write.
     */
    public function testIndexOfTheTargetIsEvaluatedOnce(): void
    {
        $code = $this->body('let a[strtoupper(b)][strtolower(b)] ??= 1; return a;');

        $this->assertSame(1, substr_count($code, 'zephir_fast_strtoupper('));
        $this->assertSame(1, substr_count($code, 'zephir_fast_strtolower('));
    }

    /**
     * The right side runs only when the left is null: it is inside the `if`.
     */
    public function testRightSideIsInsideTheCheck(): void
    {
        $code  = $this->body('return a["k"] ?? strtoupper(b);');
        $check = strpos($code, 'if (Z_TYPE_P(');

        $this->assertNotFalse($check, $code);
        $this->assertGreaterThan($check, strpos($code, 'zephir_fast_strtoupper('), $code);
    }

    private function body(string $statements): string
    {
        $code = $this->generateOk('probe.zep', $this->source($statements));

        return substr($code, (int) strpos($code, "PHP_METHOD(Stub_Probe, run)\n{"));
    }

    private function compileError(string $statements): string
    {
        $result = $this->generate(['probe.zep' => $this->source($statements)]);

        $this->assertSame(1, $result['exitCode'], $result['stdout']);

        return $result['stderr'];
    }

    private function withParameter(string $parameter): string
    {
        return "namespace Stub;\n\nclass Probe\n{\n    const A = 1;\n    const S = \"s\";\n    const N = null;\n"
            . "    const ARR = [\"a\": 1];\n\n    public static function run($parameter)\n    {\n        return p;\n    }\n}";
    }

    private function source(string $statements): string
    {
        return str_replace(
            'STATEMENTS',
            $statements,
            "namespace Stub;\n\nclass Probe\n{\n    public static s;\n\n"
            . "    public static function run(var a, var b)\n    {\n        STATEMENTS\n    }\n}"
        );
    }
}
