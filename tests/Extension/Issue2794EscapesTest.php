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
use stdClass;
use Stub\Issue2794Escapes;

use function array_key_exists;
use function bin2hex;
use function str_ends_with;
use function str_starts_with;

/**
 * A string literal is written with PHP's escapes, which C reads otherwise:
 * an unknown escape such as `\z` keeps its backslash, `\e` is ESC, `\x41BC`
 * is `\x41` and then `BC`, and `\u{41}` is UTF-8. Every literal key and every
 * string value must hold the string PHP makes, wherever it is written.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
final class Issue2794EscapesTest extends TestCase
{
    use AssertsPhpParity;

    private Issue2794Escapes $subject;

    protected function setUp(): void
    {
        $this->subject = new Issue2794Escapes();
    }

    public function testShouldKeepPhpEscapesInLiteralKeys(): void
    {
        $php = static fn () => ["\z" => 1, "\e" => 2, "x\x41BC" => 3, "\u{41}" => 4, "q\"q" => 5, "t\tn\n" => 6];

        $this->assertMatchesPhp(fn () => $this->subject->escapedKeys(), $php, 'array literal');
        $this->assertMatchesPhp(fn () => $this->subject->escapedUpdate(), $php, 'element writes');

        $array = $php();
        $this->assertMatchesPhp(
            fn () => $this->subject->escapedReads($array),
            static fn () => [
                $array["\z"],
                isset($array["\e"]),
                array_key_exists("x\x41BC", $array),
                $array["\u{41}"],
                $array["q\"q"],
                empty($array["t\tn\n"]),
            ],
            'reads',
        );
    }

    public function testShouldKeepPhpEscapesInConcatenationsAndNeedles(): void
    {
        foreach (["\\z|yABC", "z|yABC", "\\z|y\xBC"] as $haystack) {
            $this->assertMatchesPhp(
                fn () => $this->subject->escapedConcat($haystack),
                static fn () => [
                    "a\z|\e",
                    "b\z|\e",
                    str_starts_with($haystack, "\z"),
                    str_ends_with($haystack, "\x41BC"),
                ],
                bin2hex($haystack),
            );
        }
    }

    public function testShouldKeepPhpEscapesInStringValues(): void
    {
        $this->assertMatchesPhp(
            fn () => $this->subject->escapedValues(),
            static function () {
                $value = "\z|\e|x\x41BC|\u{41}|q\"q";

                $a           = [];
                $a['k']      = $value;
                $a[]         = $value;
                $a['x']['y'] = $value;

                $o      = new stdClass();
                $o->p   = $value;
                $o->{'q'} = $value;

                return [
                    $a,
                    $o->p,
                    $o->q,
                    $value . "\z|\e",
                    ['k' => $value, $value],
                    $value,
                    ['k' => $value],
                    [[$value], ['k' => $value]],
                ];
            },
        );
    }
}
