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

namespace Zephir\Test\Parser;

use PHPUnit\Framework\TestCase;
use Zephir\Parser\Php\PhpParser;

use function json_encode;
use function str_repeat;

/**
 * What the parser says about a syntax error, and where. The wording is PHP's
 * (`zend_yytnamerr()` in Zend/zend_language_parser.y), after "Syntax error".
 *
 * @see https://github.com/zephir-lang/zephir/issues/1333
 */
final class SyntaxErrorTest extends TestCase
{
    /** @return array<string, array{0: string, 1: string}> */
    public static function unexpectedTokenProvider(): array
    {
        return [
            'keyword'                => ['let a = 1 return a;', 'token "return"'],
            'keyword as written'     => ['let a = 1 RETURN a;', 'token "RETURN"'],
            'operator'               => ['return 1 +;', 'token ";"'],
            'longer operator'        => ['return 1 + ===;', 'token "==="'],
            'identifier'             => ['return a b;', 'identifier "b"'],
            'identifier with dollar' => ['return a $b;', 'identifier "$b"'],
            'constant'               => ['return a FOO;', 'identifier "FOO"'],
            'integer'                => ['return a 2;', 'integer "2"'],
            'double'                 => ['return a 1.5;', 'floating-point number "1.5"'],
            'string'                 => ['return a "b c";', 'double-quoted string "b c"'],
            'char'                   => ["return a 'c';", 'single-quoted string "c"'],
            'interned string'        => ['return a ~"b";', 'interned string "b"'],
            'longest whole string'   => ['return a "' . str_repeat('b', 33) . '";', 'double-quoted string "' . str_repeat('b', 33) . '"'],
            'long string'            => ['return a "' . str_repeat('b', 34) . '";', 'double-quoted string "' . str_repeat('b', 30) . '..."'],
            'long UTF-8 string'      => ['return a "' . str_repeat('é', 34) . '";', 'double-quoted string "' . str_repeat('é', 30) . '..."'],
            'string of two lines'    => ["return a \"b\r\nc\";", 'double-quoted string "b"'],
            'string not in UTF-8'    => ["return a \"\xE9\";", 'double-quoted string'],
            'unclosed string'        => ['return "b;', 'string content "b; } }"'],
            'unclosed char'          => ["return 'b;", 'string content "b; } }"'],
            'unknown character'      => ['return `a`;', 'character "`"'],
            'unknown byte'           => ["return \x01;", 'character 0x01'],
            'multibyte character'    => ['return €;', 'character 0xE2'],
        ];
    }

    /**
     * @dataProvider unexpectedTokenProvider
     */
    public function testNamesTheUnexpectedToken(string $body, string $unexpected): void
    {
        $ir = $this->parse("namespace T;\nclass C { public function f() { $body } }");

        $this->assertSame('error', $ir['type']);
        $this->assertSame('Syntax error, unexpected ' . $unexpected, $ir['message']);
        $this->assertNotFalse(json_encode($ir), 'the parse cache stores the error as JSON');
    }

    /** @return array<string, array{0: string, 1: string, 2: int}> */
    public static function locationProvider(): array
    {
        return [
            'end of file'                => ["namespace T;\nclass C {\n", 'unexpected end of file', 3],
            'unclosed comment'           => ["namespace T;\n/* a\nb\n", 'unterminated comment starting line 2', 2],
            'unclosed C block'           => ["namespace T;\n\n%{\nint a;\n", 'unterminated C block starting line 3', 3],
            'byte order mark'            => ["\xEF\xBB\xBFnamespace T;\n", 'unexpected character 0xEF', 1],
            'error before a bad string'  => ["namespace T;\nclass 1 {\nconst A = \"b;\n}", 'unexpected integer "1"', 2],
            'string closed further down' => [
                "namespace T;\nclass C {\nconst A = \"a;\nconst B = \"b\";\n}\n",
                'unexpected identifier "b"',
                4,
            ],
        ];
    }

    /**
     * @dataProvider locationProvider
     */
    public function testReportsTheFirstErrorOfTheFile(string $source, string $message, int $line): void
    {
        $ir = $this->parse($source);

        $this->assertSame('error', $ir['type']);
        $this->assertSame('Syntax error, ' . $message, $ir['message']);
        $this->assertSame($line, $ir['line']);
    }

    /** @return array<string, array{0: string}> */
    public static function multilineTokenProvider(): array
    {
        return [
            'string'                   => ["const A = \"a\nb\nc\";"],
            'string ending in newline' => ["const A = \"a\nb\n\";"],
            'escaped newline'          => ["const A = \"a\\\nb\nc\";"],
            'char'                     => ["const A = 'a\nb\nc';"],
            'interned string'          => ["const A = ~\"a\nb\nc\";"],
            'comment'                  => ["/* a\nb\n*/"],
            'docblock'                 => ["/** a\nb\n*/"],
            'C block'                  => ["public function f() { %{ a\nb\nc }% }"],
            'C block on its own lines' => ["public function f() { %{\na;\n}% }"],
        ];
    }

    /**
     * Each token starts on line 3 and holds two newlines.
     *
     * @dataProvider multilineTokenProvider
     */
    public function testCountsTheNewlinesInsideAToken(string $token): void
    {
        $ir = $this->parse("namespace T;\nclass C {\n$token\npublic function g()\n{\nreturn 1 +;\n}\n}\n");

        $this->assertSame('Syntax error, unexpected token ";"', $ir['message']);
        $this->assertSame(8, $ir['line']);

        $ir = $this->parse("namespace T;\nclass C {\n$token\npublic function g()\n{\nreturn 1;\n}\n}\n");

        $methods = $ir[1]['definition']['methods'];
        $this->assertSame(6, $methods[count($methods) - 1]['line']);
    }

    public function testColumnRestartsAfterTheLastNewlineOfAString(): void
    {
        $ir = $this->parse("namespace T;\nclass C { const A = \"a\nbc\" 1; }");

        $this->assertSame([3, 5], [$ir['line'], $ir['char']]);
    }

    private function parse(string $source): array
    {
        return (new PhpParser())->parse($source, 'test.zep');
    }
}
