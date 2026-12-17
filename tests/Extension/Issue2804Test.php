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

use PHPUnit\Framework\TestCase;
use RuntimeException;
use stdClass;
use Stringable;
use Stub\Issue2804;
use TypeError;

use function fopen;
use function json_decode;
use function json_last_error;
use function ob_get_clean;
use function ob_start;
use function sqrt;

use const JSON_BIGINT_AS_STRING;
use const JSON_OBJECT_AS_ARRAY;
use const JSON_PARTIAL_OUTPUT_ON_ERROR;
use const JSON_PRETTY_PRINT;
use const JSON_THROW_ON_ERROR;
use const NAN;
use const PHP_INT_MIN;
use const PHP_ROUND_HALF_UP;
use const PREG_OFFSET_CAPTURE;
use const PREG_PATTERN_ORDER;
use const PREG_SET_ORDER;
use const PREG_UNMATCHED_AS_NULL;

/**
 * The calls the compiler optimizes behave as PHP's functions do: whatever
 * pattern, subject, flags or offset preg_match() is given, json_encode() and
 * json_decode() honor depth and flags, a math function computes its argument
 * once, and a call with too many arguments throws PHP's ArgumentCountError.
 *
 * Zephir code is never a strict_types file, so PHP is called through the
 * weak-mode fixtures: this test file is strict and would reject the very
 * coercions under test.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2804
 */
final class Issue2804Test extends TestCase
{
    use AssertsPhpParity;

    private Issue2804 $test;

    /**
     * @var callable
     */
    private $call;

    /**
     * @var callable
     */
    private $capture;

    protected function setUp(): void
    {
        $this->test    = new Issue2804();
        $this->call    = require __DIR__ . '/../fixtures/weak-mode-call.php';
        $this->capture = require __DIR__ . '/../fixtures/weak-mode-capture-call.php';
    }

    /**
     * Factories rather than values: a resource cannot live in a data provider.
     */
    public static function valueProvider(): array
    {
        return [
            'string'              => [static fn () => '/1|b/'],
            'int'                 => [static fn () => 1],
            'float'               => [static fn () => 1.5],
            'true'                => [static fn () => true],
            'false'               => [static fn () => false],
            'null'                => [static fn () => null],
            'stringable'          => [static fn () => new class () implements Stringable {
                public function __toString(): string
                {
                    return '/1|b/';
                }
            }],
            'throwing stringable' => [static fn () => new class () {
                public function __toString(): string
                {
                    throw new RuntimeException('no string');
                }
            }],
            'array'               => [static fn () => ['/b/']],
            'plain object'        => [static fn () => new stdClass()],
            'resource'            => [static fn () => fopen('php://memory', 'r')],
        ];
    }

    public static function flagsProvider(): array
    {
        return [
            'zero'               => [0],
            'offset capture'     => [PREG_OFFSET_CAPTURE],
            'unmatched as null'  => [PREG_UNMATCHED_AS_NULL],
            'both'               => [PREG_OFFSET_CAPTURE | PREG_UNMATCHED_AS_NULL],
            'pattern order'      => [PREG_PATTERN_ORDER],
            'set order'          => [PREG_SET_ORDER],
            'set order captured' => [PREG_SET_ORDER | PREG_OFFSET_CAPTURE],
            'bad order'          => [3],
            'numeric string'     => ['256'],
            'leading space'      => [' 256'],
            'leading numeric'    => ['256x'],
            'non-numeric'        => ['abc'],
            'null'               => [null],
            'fractional float'   => [1.5],
            'integral float'     => [256.0],
            'true'               => [true],
            'false'              => [false],
            'array'              => [[]],
            'plain object'       => [new stdClass()],
        ];
    }

    public static function offsetProvider(): array
    {
        return [
            'zero'             => [0],
            'one'              => [1],
            'negative'         => [-1],
            'past the end'     => [100],
            'smallest int'     => [PHP_INT_MIN],
            'numeric string'   => ['1'],
            'non-numeric'      => ['x'],
            'null'             => [null],
            'fractional float' => [1.5],
            'true'             => [true],
            'array'            => [[]],
        ];
    }

    /**
     * @dataProvider valueProvider
     */
    public function testPatternMatchesPhp(callable $make): void
    {
        $this->assertMatchesPhp(
            fn () => $this->test->match($make(), 'abc'),
            fn () => ($this->call)('preg_match', $make(), 'abc')
        );
        $this->assertMatchesPhp(
            fn () => $this->test->matchCaptures($make(), 'abc'),
            fn () => ($this->capture)('preg_match', $make(), 'abc')
        );
    }

    /**
     * @dataProvider valueProvider
     */
    public function testSubjectMatchesPhp(callable $make): void
    {
        $this->assertMatchesPhp(
            fn () => $this->test->match('/1|b/', $make()),
            fn () => ($this->call)('preg_match', '/1|b/', $make())
        );
        $this->assertMatchesPhp(
            fn () => $this->test->matchCaptures('/1|b/', $make()),
            fn () => ($this->capture)('preg_match', '/1|b/', $make())
        );
    }

    /**
     * @dataProvider valueProvider
     */
    public function testSubjectOfLiteralPatternMatchesPhp(callable $make): void
    {
        $this->assertMatchesPhp(
            fn () => $this->test->matchLiteral($make()),
            fn () => ($this->capture)('preg_match', '/^issue(\d+)$/', $make())
        );
    }

    /**
     * @dataProvider flagsProvider
     */
    public function testFlagsMatchPhp(mixed $flags): void
    {
        $this->assertMatchesPhp(
            fn () => $this->test->matchFlags('/(b)(x)?/', 'abc', $flags),
            fn () => ($this->capture)('preg_match', '/(b)(x)?/', 'abc', $flags)
        );
    }

    /**
     * @dataProvider flagsProvider
     */
    public function testMatchAllFlagsMatchPhp(mixed $flags): void
    {
        $this->assertMatchesPhp(
            fn () => $this->test->matchAll('/(a)(b)?/', 'abab a', $flags),
            fn () => ($this->capture)('preg_match_all', '/(a)(b)?/', 'abab a', $flags)
        );
    }

    /**
     * @dataProvider offsetProvider
     */
    public function testOffsetMatchesPhp(mixed $offset): void
    {
        $this->assertMatchesPhp(
            fn () => $this->test->matchOffset('/b/', 'abcb', 0, $offset),
            fn () => ($this->capture)('preg_match', '/b/', 'abcb', 0, $offset)
        );
    }

    public function testLiteralPatternMatchesPhp(): void
    {
        $this->assertMatchesPhp(
            fn () => $this->test->matchLiteral('issue2804'),
            fn () => ($this->capture)('preg_match', '/^issue(\d+)$/', 'issue2804')
        );
        $this->assertMatchesPhp(
            fn () => $this->test->matchAllSetOrder('abab a'),
            fn () => ($this->capture)('preg_match_all', '/(a)(b)?/', 'abab a', PREG_SET_ORDER)
        );
        $this->assertSame(2, $this->test->countLiteral(['abc', 'a1', 'xyz', 5]));
    }

    public function testCodeAfterAThrowingCallDoesNotRun(): void
    {
        ob_start();
        try {
            $this->test->stopsAfterThrow('/a/', []);
            $this->fail('preg_match() with an array subject must throw');
        } catch (TypeError) {
        } finally {
            $output = ob_get_clean();
        }

        $this->assertSame('', $output);
    }

    public function testThrowInsideTryReachesTheCatch(): void
    {
        ob_start();
        $caught = $this->test->catchesInTry('/a/', []);
        $output = ob_get_clean();

        $this->assertSame('TypeError', $caught);
        $this->assertSame('', $output);
    }

    public static function jsonDecodeProvider(): array
    {
        return [
            'depth exceeded'   => ['[[1]]', false, 1, 0],
            'depth enough'     => ['[[1]]', false, 2, 0],
            'depth zero'       => ['1', false, 0, 0],
            'bigint as string' => ['12345678901234567890', false, 512, JSON_BIGINT_AS_STRING],
            'object as array'  => ['{"a":1}', null, 512, JSON_OBJECT_AS_ARRAY],
            'assoc false wins' => ['{"a":1}', false, 512, JSON_OBJECT_AS_ARRAY],
            'assoc true'       => ['{"a":1}', true, 512, 0],
            'throw on error'   => ['{', false, 512, JSON_THROW_ON_ERROR],
            'syntax error'     => ['{', false, 512, 0],
            'empty'            => ['', false, 512, 0],
            'null json'        => [null, false, 512, 0],
            'array json'       => [[], false, 512, 0],
            'flags string'     => ['1', false, 512, 'abc'],
            'phalcon default'  => ['{"big":12345678901234567890}', false, 512, 79],
        ];
    }

    /**
     * Each side starts after a failed decode, so a decode that succeeds has
     * to clear json_last_error() as PHP does.
     *
     * @dataProvider jsonDecodeProvider
     */
    public function testJsonDecodeMatchesPhp(mixed $json, mixed $assoc, mixed $depth, mixed $flags): void
    {
        $this->assertMatchesPhp(
            fn () => $this->afterJsonError(fn () => $this->test->jsonDecode($json, $assoc, $depth, $flags)),
            fn () => $this->afterJsonError(fn () => [
                ($this->call)('json_decode', $json, $assoc, $depth, $flags),
                json_last_error(),
            ])
        );
    }

    public static function jsonDecodeOneProvider(): array
    {
        return [
            'object' => ['{"a":1}'],
            'int'    => ['1'],
            'error'  => ['{'],
            'empty'  => [''],
            'array'  => [[1]],
        ];
    }

    /**
     * @dataProvider jsonDecodeOneProvider
     */
    public function testJsonDecodeOneMatchesPhp(mixed $json): void
    {
        $this->assertMatchesPhp(
            fn () => $this->afterJsonError(fn () => $this->test->jsonDecodeOne($json)),
            fn () => $this->afterJsonError(fn () => [($this->call)('json_decode', $json), json_last_error()])
        );
    }

    public static function jsonEncodeProvider(): array
    {
        return [
            'nan'            => [NAN, 0, 512],
            'nan partial'    => [NAN, JSON_PARTIAL_OUTPUT_ON_ERROR, 512],
            'nan throw'      => [NAN, JSON_THROW_ON_ERROR, 512],
            'depth exceeded' => [[[1]], 0, 1],
            'depth enough'   => [[[1]], 0, 2],
            'depth zero'     => [1, 0, 0],
            'pretty'         => [['a' => 1], JSON_PRETTY_PRINT, 512],
            'bad utf-8'      => ["\xB1\x31", 0, 512],
            'flags string'   => [[1], 'abc', 512],
        ];
    }

    /**
     * @dataProvider jsonEncodeProvider
     */
    public function testJsonEncodeMatchesPhp(mixed $value, mixed $flags, mixed $depth): void
    {
        $this->assertMatchesPhp(
            fn () => $this->afterJsonError(fn () => $this->test->jsonEncode($value, $flags, $depth)),
            fn () => $this->afterJsonError(fn () => [
                ($this->call)('json_encode', $value, $flags, $depth),
                json_last_error(),
            ])
        );
    }

    public static function jsonEncodeOneProvider(): array
    {
        return [
            'array'     => [[1, 2]],
            'nan'       => [NAN],
            'bad utf-8' => ["\xB1\x31"],
            'object'    => [new stdClass()],
        ];
    }

    /**
     * @dataProvider jsonEncodeOneProvider
     */
    public function testJsonEncodeOneMatchesPhp(mixed $value): void
    {
        $this->assertMatchesPhp(
            fn () => $this->afterJsonError(fn () => $this->test->jsonEncodeOne($value)),
            fn () => $this->afterJsonError(fn () => [($this->call)('json_encode', $value), json_last_error()])
        );
    }

    public static function intvalProvider(): array
    {
        return [
            'plain object'   => [new stdClass()],
            'numeric string' => ['9'],
            'float'          => [9.7],
            'array'          => [[1]],
            'null'           => [null],
        ];
    }

    /**
     * The argument of sqrt() is computed once: an object converted to int
     * warns once, as in PHP.
     *
     * @dataProvider intvalProvider
     */
    public function testMathArgumentIsComputedOnce(mixed $value): void
    {
        $this->assertMatchesPhp(
            fn () => $this->test->sqrtOfIntval($value),
            fn () => sqrt(($this->call)('intval', $value))
        );
    }

    public static function extraArgumentsProvider(): array
    {
        return [
            'microtime'        => ['microtimeExtra', 'microtime', [true, 1]],
            'round'            => ['roundExtra', 'round', [1.5, 0, PHP_ROUND_HALF_UP, 1]],
            'strpos'           => ['strposExtra', 'strpos', ['abc', 'b', 0, 1]],
            'explode'          => ['explodeExtra', 'explode', [',', 'a,b', 2, 1]],
            'class_exists'     => ['classExistsExtra', 'class_exists', ['stdClass', true, 1]],
            'interface_exists' => ['interfaceExistsExtra', 'interface_exists', ['Countable', true, 1]],
        ];
    }

    /**
     * @dataProvider extraArgumentsProvider
     */
    public function testExtraArgumentsMatchPhp(string $method, string $function, array $arguments): void
    {
        $this->assertMatchesPhp(
            fn () => $this->test->{$method}(...$arguments),
            fn () => ($this->call)($function, ...$arguments)
        );
    }

    private function afterJsonError(callable $subject): mixed
    {
        json_decode('{');

        return $subject();
    }
}
