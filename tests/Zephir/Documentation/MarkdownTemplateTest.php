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

namespace Zephir\Test\Documentation;

use PHPUnit\Framework\TestCase;
use Zephir\Documentation\MarkdownTemplate;
use Zephir\Documentation\Theme;

final class MarkdownTemplateTest extends TestCase
{
    private MarkdownTemplate $template;

    protected function setUp(): void
    {
        $this->template = new MarkdownTemplate($this->createMock(Theme::class), [], 'none.phtml');
    }

    /**
     * @return iterable<string, array{0: string, 1: string}>
     */
    public static function docTextProvider(): iterable
    {
        yield 'markdown'        => ["**Bold**\n\n- `a`\n- b", "**Bold**\n\n- `a`\n- b"];
        yield 'a tag'           => ['A <label> or </a> or <!-- x', 'A &lt;label> or &lt;/a> or &lt;!-- x'];
        yield 'not a tag'       => ['a < b <3', 'a < b <3'];
        yield 'an autolink'     => ['<https://example.com>', '<https://example.com>'];
        yield 'a code span'     => ['`<label>` <b>', '`<label>` &lt;b>'];
        yield 'a double span'   => ['``a ` <b>`` <b>', '``a ` <b>`` &lt;b>'];
        yield 'a lone backtick' => ["a ` <b>\n\n<c> ` d", "a ` &lt;b>\n\n&lt;c> ` d"];
        yield 'a fence'         => ["```php\n<b>\n```\n<b>", "```php\n<b>\n```\n&lt;b>"];
        yield 'a code element'  => ["Text:\n<code>\n\$a < 1;\n</code>\nmore", "Text:\n\n```php\n\$a < 1;\n```\n\nmore"];
        yield 'a short element' => ['Is <code>a|b</code>.', 'Is `a|b`.'];
    }

    /**
     * @dataProvider docTextProvider
     */
    public function testDocTextKeepsMarkdownAndEscapesTags(string $text, string $expected): void
    {
        $this->assertSame($expected, $this->template->docText($text));
    }

    /**
     * @return iterable<string, array{0: string, 1: string}>
     */
    public static function cellProvider(): iterable
    {
        yield 'a pipe'     => ['`a|b` | c', '`a\|b` \| c'];
        yield 'lines'      => ["one\ntwo\n\nthree", 'one two<br><br>three'];
        yield 'a list'     => ["one:\n- a\n- b\n1. c", 'one:<br>- a<br>- b<br>1. c'];
        yield 'a fence'    => ["See\n```php\n\$a = 1;\n\n\$b;\n```\nend", 'See<br><br>`$a = 1;`<br><br>`$b;`<br><br>end'];
        yield 'surrounded' => ["\n text \n", 'text'];
    }

    /**
     * @dataProvider cellProvider
     */
    public function testCellIsOneLine(string $markdown, string $expected): void
    {
        $this->assertSame($expected, $this->template->cell($markdown));
    }

    /**
     * @return iterable<string, array{0: string, 1: string}>
     */
    public static function codeProvider(): iterable
    {
        yield 'plain'               => ['a', '`a`'];
        yield 'a backtick inside'   => ['a`b', '``a`b``'];
        yield 'a backtick at start' => ['``a', '``` ``a ```'];
    }

    /**
     * @dataProvider codeProvider
     */
    public function testCodeUsesAFenceTheTextDoesNotHold(string $text, string $expected): void
    {
        $this->assertSame($expected, $this->template->code($text));
    }

    /**
     * @return iterable<string, array{0: string, 1: string}>
     */
    public static function escapeProvider(): iterable
    {
        yield 'a class'      => ['Acme\Foo_Bar', 'Acme\Foo_Bar'];
        yield 'underscores'  => ['__construct', '\_\_construct'];
        yield 'a backslash'  => ['Acme\_Foo', 'Acme\\\\\_Foo'];
        yield 'a generic'    => ['array<int, T*>', 'array&lt;int, T\*>'];
        yield 'an ampersand' => ['A&B', 'A&amp;B'];
    }

    /**
     * @dataProvider escapeProvider
     */
    public function testEscapeLeavesNoFormatting(string $text, string $expected): void
    {
        $this->assertSame($expected, $this->template->escape($text));
    }

    public function testLinkKeepsItsUrlWhole(): void
    {
        $this->assertSame('[a\_](x%28y%29.md)', $this->template->link('a_', 'x(y).md'));
    }
}
