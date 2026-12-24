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

use function sprintf;

/**
 * `x instanceof C` compiles for every type of x, as PHP's does, and is false
 * for the ones that are never an object. What C may be is limited to what can
 * name a class.
 *
 * @see https://github.com/zephir-lang/zephir/issues/822
 */
final class Issue822Test extends TestCase
{
    use GeneratesStubProject;

    private const NOT_A_CLASS = 'Class name must be a valid object or a string';

    protected function setUp(): void
    {
        $this->setUpStubProject();
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    public static function neverObjects(): array
    {
        return [
            'int'            => ['int a', 'a'],
            'uint'           => ['uint a', 'a'],
            'long'           => ['long a', 'a'],
            'ulong'          => ['ulong a', 'a'],
            'double'         => ['double a', 'a'],
            'bool'           => ['bool a', 'a'],
            'char'           => ['char a', 'a'],
            'uchar'          => ['uchar a', 'a'],
            'string'         => ['string a', 'a'],
            'array'          => ['array a', 'a'],
            'string literal' => ['', '"text"'],
            'int literal'    => ['', '5'],
            'null literal'   => ['', 'null'],
            'array literal'  => ['', '[1]'],
            'empty array'    => ['', '[]'],
            'class constant' => ['', 'self::TEXT'],
        ];
    }

    /**
     * @dataProvider neverObjects
     */
    public function testValueThatIsNeverAnObjectCompiles(string $parameter, string $left): void
    {
        $generated = $this->generateOk('probe.zep', $this->probe($parameter, $left . ' instanceof \stdClass'));

        $this->assertStringNotContainsString('stdClass', $generated);
    }

    /**
     * PHP does not look at the right operand when the left one is a literal.
     */
    public function testLiteralLeavesTheRightOperandOut(): void
    {
        $generated = $this->generateOk('probe.zep', $this->probe('var b', '5 instanceof b'));

        $this->assertStringNotContainsString('zephir_fetch_class', $generated);
    }

    public static function notClasses(): array
    {
        return [
            'int'         => ['var a, int b', 'b'],
            'double'      => ['var a, double b', 'b'],
            'bool'        => ['var a, bool b', 'b'],
            'array'       => ['var a, array b', 'b'],
            'int literal' => ['var a', '5'],
            'null'        => ['var a', 'null'],
        ];
    }

    /**
     * @dataProvider notClasses
     */
    public function testRightOperandThatCannotNameAClassDoesNotCompile(string $parameters, string $right): void
    {
        $result = $this->generate(['probe.zep' => $this->probe($parameters, 'a instanceof ' . $right)]);

        $this->assertStringContainsString(self::NOT_A_CLASS, $result['stdout'] . $result['stderr']);
    }

    public static function keywords(): array
    {
        return [
            'self'   => ['self'],
            'static' => ['static'],
            'parent' => ['parent'],
        ];
    }

    /**
     * A string literal is a full name, which a keyword cannot be.
     *
     * @dataProvider keywords
     */
    public function testKeywordInAStringLiteralDoesNotCompile(string $keyword): void
    {
        $result = $this->generate(['probe.zep' => $this->probe('var a', 'a instanceof "' . $keyword . '"')]);

        $this->assertStringContainsString(
            "'\\" . $keyword . "' is an invalid class name",
            $result['stdout'] . $result['stderr']
        );
    }

    private function probe(string $parameters, string $expression): string
    {
        return sprintf(
            <<<'ZEP'
                namespace Stub;

                class Probe
                {
                    const TEXT = "text";

                    public function run(%s) -> bool
                    {
                        return %s;
                    }
                }
                ZEP,
            $parameters,
            $expression
        );
    }
}
