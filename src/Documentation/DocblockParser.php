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

use function array_fill;
use function explode;
use function implode;
use function ltrim;
use function max;
use function preg_match;
use function preg_replace;
use function str_split;
use function str_starts_with;
use function substr;
use function trim;

use const PREG_OFFSET_CAPTURE;

/**
 * Splits a docblock into its summary, its description and its tags.
 *
 * A tag starts a line. An `@` further on, as in an email address, and anything
 * inside a fenced code sample are text.
 */
class DocblockParser
{
    private ?Docblock $docblock = null;

    /**
     * @param string $annotation the docblock, with or without the slashes of
     *                           its delimiters: the parser drops them
     */
    public function __construct(protected string $annotation)
    {
    }

    /**
     * The lines of a text that belong to a fenced code sample, fences
     * included, as keys. A fence may be the first thing in a list item, and
     * one that never closes is text.
     *
     * @param list<string> $lines
     *
     * @return array<int, true>
     */
    public static function fencedLines(array $lines): array
    {
        $fenced = [];
        $open   = null;
        foreach ($lines as $i => $line) {
            if (1 !== preg_match('/^\s*(?:[-*+]\s+|\d+[.)]\s+)?```/', $line)) {
                continue;
            }

            if (null === $open) {
                $open = $i;
                continue;
            }

            $fenced += array_fill($open, $i - $open + 1, true);
            $open    = null;
        }

        return $fenced;
    }

    /**
     * The parsed docblock, or null until parse() has run.
     */
    public function getParsedDocblock(): ?Docblock
    {
        return $this->docblock;
    }

    public function parse(): Docblock
    {
        $docblock = new Docblock();
        $lines    = $this->lines();
        $fenced   = self::fencedLines($lines);
        $prose    = [];

        /** @var array{name: string, value: string, depth: int}|null $tag */
        $tag = null;

        foreach ($lines as $i => $line) {
            $trimmed = trim($line);

            if (!isset($fenced[$i]) && 1 === preg_match('/^@(\S+)(.*)$/', $trimmed, $matches)) {
                $this->addTag($docblock, $tag);
                $tag = [
                    'name'  => $matches[1],
                    'value' => $matches[2],
                    'depth' => $this->bracketDepth($matches[2], 0),
                ];
                continue;
            }

            if (null !== $tag && ('' !== $trimmed || $tag['depth'] > 0 || isset($fenced[$i]))) {
                /**
                 * A tag goes on until the next one or a blank line. While a
                 * bracket of a PHPStan type, such as `array{`, is open, blank
                 * lines don't end it and the lines become one.
                 */
                $tag['value'] .= ($tag['depth'] > 0 ? ' ' : "\n") . $trimmed;
                $tag['depth'] = $this->bracketDepth($trimmed, $tag['depth']);
                continue;
            }

            $this->addTag($docblock, $tag);
            $tag     = null;
            $prose[] = $line;
        }

        $this->addTag($docblock, $tag);

        [$summary, $description] = $this->splitProse($prose);

        $docblock->setText(implode("\n", $lines));
        $docblock->setSummary($summary);
        $docblock->setDescription($description);

        return $this->docblock = $docblock;
    }

    /**
     * @param array{name: string, value: string, depth: int}|null $tag
     */
    private function addTag(Docblock $docblock, ?array $tag): void
    {
        if (null === $tag) {
            return;
        }

        ['name' => $name, 'value' => $value] = $tag;

        switch ($name) {
            case 'link':
                $annotation = new Annotation\Link($name, $value);
                $annotation->getLinkText();
                break;

            case 'return':
                $annotation = new Annotation\ReturnAnnotation($name, $value);
                $annotation->getReturnType();
                break;

            case 'see':
                $annotation = new Annotation\See($name, $value);
                $annotation->getResource();
                break;

            default:
                $annotation = new Annotation($name, $value);
        }

        $docblock->addAnnotation($annotation);
    }

    /**
     * How many brackets are still open after the text, never below zero: a
     * stray closing one opens nothing.
     */
    private function bracketDepth(string $text, int $depth): int
    {
        foreach (str_split($text) as $char) {
            $depth = match ($char) {
                '{', '(', '[', '<' => $depth + 1,
                '}', ')', ']', '>' => max(0, $depth - 1),
                default            => $depth,
            };
        }

        return $depth;
    }

    /**
     * The lines of the comment, without its delimiters and the `*` each line
     * after the first starts with. Indentation after that is kept.
     *
     * @return list<string>
     */
    private function lines(): array
    {
        $comment = preg_replace(['#^[\s/]*\*\*+#', '#\*+[\s/]*$#'], '', $this->annotation);

        $lines = [];
        foreach (explode("\n", $comment) as $i => $line) {
            $line = trim($line);
            if (0 === $i) {
                $lines[] = $line;
                continue;
            }

            if (str_starts_with($line, '* ')) {
                $line = substr($line, 2);
            } elseif (str_starts_with($line, '*')) {
                $line = ltrim(substr($line, 1));
            }

            $lines[] = $line;
        }

        return explode("\n", trim(implode("\n", $lines), "\n"));
    }

    /**
     * The summary is the first paragraph, up to a code sample.
     *
     * @param list<string> $lines
     *
     * @return array{0: string, 1: string}
     */
    private function splitProse(array $lines): array
    {
        $prose = trim(implode("\n", $lines), "\n");
        $end   = preg_match('/^\s*(?:$|```)/m', $prose, $matches, PREG_OFFSET_CAPTURE)
            ? $matches[0][1]
            : null;

        $summary     = null === $end ? $prose : substr($prose, 0, $end);
        $description = null === $end ? '' : substr($prose, $end);

        return [
            trim($summary),
            trim(preg_replace("/\n{3,}/", "\n\n", $description), "\n"),
        ];
    }
}
