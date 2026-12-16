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

use function substr_count;

/**
 * An optimized call converts each argument once and uses what it converted:
 * a literal `preg_match()` pattern is one interned string, not two new
 * strings on each call, a math function does not box an argument it passes
 * natively, and a call with more arguments than the optimizer handles is left
 * to the engine, which rejects it as PHP does.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2804
 */
final class Issue2804Test extends TestCase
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

    public function testLiteralPatternIsOneInternedString(): void
    {
        $generated = $this->generateOk(
            'pattern.zep',
            <<<'ZEP'
                namespace Stub;

                class Pattern
                {
                    public function count(array items) -> int
                    {
                        var item;
                        int n = 0;

                        for item in items {
                            if preg_match("/issue2804-[a-z]+/", item) {
                                let n++;
                            }
                        }

                        return n;
                    }
                }
                ZEP,
        );

        $this->assertSame(1, substr_count($generated, '"/issue2804-[a-z]+/"'));
        $this->assertStringContainsString('ZVAL_INTERNED_STR(', $generated);
        $this->assertStringNotContainsString('ZVAL_STRING(', $generated);
    }

    /**
     * PHP's own preg_match() throws for an argument it cannot take, and so
     * does the call made for it: the code after the call must not run.
     */
    public function testPregMatchChecksForAnException(): void
    {
        $generated = $this->generateOk(
            'checked.zep',
            <<<'ZEP'
                namespace Stub;

                class Checked
                {
                    public function run(var pattern, var subject)
                    {
                        var result;

                        let result = preg_match(pattern, subject);
                        echo "after";

                        return result;
                    }
                }
                ZEP,
        );

        $this->assertMatchesRegularExpression(
            '/zephir_preg_match\([^;]*\);\s*if \(UNEXPECTED\(EG\(exception\)\)\)/',
            $generated
        );
    }

    /**
     * The flags and the offset reach the kernel as they are, so that a value
     * PHP rejects is rejected, instead of being read as an int on the way.
     */
    public function testFlagsAndOffsetArePassedAsValues(): void
    {
        $generated = $this->generateOk(
            'flags.zep',
            <<<'ZEP'
                namespace Stub;

                class Flags
                {
                    public function both(var pattern, var subject, var matches, var flags, var offset)
                    {
                        return preg_match(pattern, subject, matches, flags, offset);
                    }

                    public function none(var pattern, var subject)
                    {
                        return preg_match(pattern, subject);
                    }

                    public function literal(var pattern, var subject, var matches)
                    {
                        return preg_match_all(pattern, subject, matches, 2);
                    }
                }
                ZEP,
        );

        $this->assertStringNotContainsString('zephir_get_intval(', $generated);
        $this->assertMatchesRegularExpression('/zephir_preg_match\([^;]*, 0, flags, offset\);/', $generated);
        $this->assertMatchesRegularExpression('/zephir_preg_match\([^;]*, 0, NULL, NULL\);/', $generated);
        $this->assertMatchesRegularExpression('/ZVAL_LONG\((&_\d+), 2\);\s*zephir_preg_match\([^;]*, 1, \1, NULL\);/', $generated);
    }

    /**
     * A local declared in a nested block is named `x$$N` in C; assigning it
     * the result of a call or a concatenation must not copy it to itself.
     */
    public function testBlockLocalIsNotCopiedToItself(): void
    {
        $generated = $this->generateOk(
            'selfcopy.zep',
            <<<'ZEP'
                namespace Stub;

                class SelfCopy
                {
                    public function flip(array marks, bool flag) -> array
                    {
                        if flag {
                            var reversed;

                            let reversed = array_reverse(array_keys(marks));

                            return reversed;
                        }

                        return [];
                    }

                    public function label(array items) -> string
                    {
                        var item;
                        string out = "";

                        for item in items {
                            var label;

                            let label = "<" . item . ">";
                            let out .= label;
                        }

                        return out;
                    }
                }
                ZEP,
        );

        $this->assertStringContainsString('reversed$$', $generated);
        $this->assertStringContainsString('label$$', $generated);
        $this->assertDoesNotMatchRegularExpression('/ZEPHIR_CPY_WRT\((&[\w$]+), \1\)/', $generated);
    }

    /**
     * A math function on a native value calls C directly; the value is
     * neither boxed nor computed a second time.
     */
    public function testMathArgumentIsUsedOnce(): void
    {
        $generated = $this->generateOk(
            'math.zep',
            <<<'ZEP'
                namespace Stub;

                class Math
                {
                    public function root(int n) -> double
                    {
                        return sqrt(n);
                    }

                    public function rootOfIntval(var value) -> double
                    {
                        return sqrt(intval(value));
                    }
                }
                ZEP,
        );

        $this->assertStringNotContainsString('ZVAL_LONG(', $generated);
        $this->assertSame(1, substr_count($generated, 'zephir_get_intval('));
    }

    public function testSubstrLiteralBoundsAreNotBoxed(): void
    {
        $generated = $this->generateOk(
            'cut.zep',
            <<<'ZEP'
                namespace Stub;

                class Cut
                {
                    public function middle(string s)
                    {
                        return substr(s, 1, 2);
                    }

                    public function tail(string s, var length)
                    {
                        return substr(s, -1, length);
                    }
                }
                ZEP,
        );

        $this->assertStringNotContainsString('ZVAL_LONG(', $generated);
        $this->assertStringContainsString('zephir_substr(return_value, &s_zv, 1 , 2 , 0);', $generated);
        $this->assertStringContainsString('zephir_substr(return_value, &s_zv, -1 , zephir_get_intval(length), 0);', $generated);
    }

    /**
     * json_encode() and json_decode() are PHP's own functions.
     */
    public function testJsonCallsPhp(): void
    {
        $generated = $this->generateOk(
            'json.zep',
            <<<'ZEP'
                namespace Stub;

                class Json
                {
                    public function decode(var json, var assoc, var depth, var flags)
                    {
                        return json_decode(json, assoc, depth, flags);
                    }

                    public function encode(var value)
                    {
                        return json_encode(value);
                    }
                }
                ZEP,
        );

        $this->assertStringNotContainsString('zephir_json_', $generated);
        $this->assertStringContainsString('"json_decode"', $generated);
        $this->assertStringContainsString('"json_encode"', $generated);
    }

    /**
     * @dataProvider extraArgumentsProvider
     */
    public function testExtraArgumentsAreLeftToTheEngine(string $call, string $name, string $kernel): void
    {
        $generated = $this->generateOk(
            'extra.zep',
            <<<ZEP
                namespace Stub;

                class Extra
                {
                    public function call(var a, var b, var c, var d)
                    {
                        return {$call};
                    }
                }
                ZEP,
        );

        $this->assertStringContainsString('"' . $name . '"', $generated);
        $this->assertStringNotContainsString($kernel, $generated);
    }

    public static function extraArgumentsProvider(): array
    {
        return [
            'microtime'        => ['microtime(a, b)', 'microtime', 'zephir_microtime('],
            'round'            => ['round(a, b, c, d)', 'round', 'zephir_round('],
            'strpos'           => ['strpos(a, b, c, d)', 'strpos', 'zephir_fast_strpos('],
            'explode'          => ['explode(a, b, c, d)', 'explode', 'zephir_fast_explode('],
            'class_exists'     => ['class_exists(a, b, c)', 'class_exists', 'zephir_class_exists('],
            'interface_exists' => ['interface_exists(a, b, c)', 'interface_exists', 'zephir_interface_exists('],
        ];
    }
}
