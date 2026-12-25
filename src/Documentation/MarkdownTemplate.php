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

namespace Zephir\Documentation;

use function array_map;
use function explode;
use function file_put_contents;
use function implode;
use function max;
use function preg_match_all;
use function preg_replace;
use function preg_replace_callback;
use function str_contains;
use function str_repeat;
use function str_replace;
use function str_starts_with;
use function strlen;
use function substr;
use function trim;

use const PREG_OFFSET_CAPTURE;

/**
 * Renders one template of a Markdown theme: the same helpers, for Markdown,
 * and code() and cell() on top.
 *
 * PHP drops a newline right after its closing tag. Where that matters, a
 * template ends the line with more text or leaves a blank line, and the page
 * is written without runs of blank lines.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1798
 */
class MarkdownTemplate extends Template
{
    /**
     * A fenced code sample, a `<code>` element or a code span, captured.
     */
    private const CODE = '#(^\h*(?:(?:[-*+]|\d+[.)])\h+)?```.*?^\h*```\h*$'
        . '|<code>.*?</code>'
        . '|(?<!`)(`+)(?!`)(?:(?!\n\h*\n).)+?(?<!`)\2(?!`))#ms';

    /**
     * Markdown for one cell of a table, where a line break ends the row and a
     * pipe the cell.
     */
    public function cell(string $markdown): string
    {
        $markdown = preg_replace_callback(
            '#^\h*```\w*\n(.*?)^\h*```\h*$#ms',
            fn (array $matches): string => "\n" . implode('<br>', array_map(
                fn (string $line): string => '' === trim($line) ? '' : $this->code($line),
                explode("\n", trim($matches[1], "\n"))
            )) . "\n",
            $markdown
        );

        return preg_replace(
            ['/\n\s*\n\s*/', '/\n(?=\h*(?:[-*+]|\d+[.)])\h)\s*/', '/\s*\n\s*/', '/\|/'],
            ['<br><br>', '<br>', ' ', '\|'],
            trim($markdown)
        );
    }

    /**
     * A code span.
     */
    public function code(string $text): string
    {
        preg_match_all('/`+/', $text, $runs);

        $fence = str_repeat('`', max([0, ...array_map('strlen', $runs[0])]) + 1);
        $space = str_starts_with($text, '`') || '`' === substr($text, -1) ? ' ' : '';

        return $fence . $space . $text . $space . $fence;
    }

    /**
     * The text of a docblock, which is Markdown already but for the `<code>`
     * elements some projects use and a `<`, which would start an HTML tag.
     */
    public function docText(string $text): string
    {
        $markdown = '';
        foreach ($this->splitCode($text) as [$part, $isCode]) {
            if (!$isCode) {
                $markdown .= preg_replace('#<(?=[a-z/!?])(?!https?://)#i', '&lt;', $part);
                continue;
            }

            if (!str_starts_with($part, '<code>')) {
                $markdown .= $part;
                continue;
            }

            $code      = substr($part, strlen('<code>'), -strlen('</code>'));
            $markdown .= str_contains($code, "\n")
                ? "\n```php\n" . trim($code, "\n") . "\n```\n"
                : $this->code($code);
        }

        return trim($markdown);
    }

    /**
     * Plain text, with what Markdown would read as formatting escaped.
     */
    public function escape(string $text): string
    {
        return preg_replace(
            ['/\\\\(?=[[:punct:]])|(?<![a-z0-9])_|_(?![a-z0-9])|[*`]/i', '/&/', '/</'],
            ['\\\\$0', '&amp;', '&lt;'],
            $text
        );
    }

    public function link(string $text, string $url): string
    {
        return '[' . $this->escape($text) . '](' . str_replace([' ', '(', ')'], ['%20', '%28', '%29'], $url) . ')';
    }

    public function write($outputFile): void
    {
        // A theme from a Windows checkout may have its line endings.
        $markdown = str_replace("\r\n", "\n", $this->parse());

        $page = '';
        foreach ($this->splitCode($markdown) as [$part, $isCode]) {
            $page .= $isCode ? $part : preg_replace(['/\h+(?=\n)/', '/\n{3,}/'], ['', "\n\n"], $part);
        }

        file_put_contents($outputFile, trim($page) . "\n");
    }

    /**
     * @return list<array{0: string, 1: bool}> each part, and whether it is code
     */
    private function splitCode(string $text): array
    {
        $parts  = [];
        $offset = 0;
        preg_match_all(self::CODE, $text, $matches, PREG_OFFSET_CAPTURE);
        foreach ($matches[1] as [$code, $start]) {
            $parts[] = [substr($text, $offset, $start - $offset), false];
            $parts[] = [$code, true];
            $offset  = $start + strlen($code);
        }

        $parts[] = [substr($text, $offset), false];

        return $parts;
    }
}
