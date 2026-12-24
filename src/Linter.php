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

namespace Zephir;

use Zephir\Exception\InvalidArgumentException;
use Zephir\Exception\ParseException;
use Zephir\Parser\Parser;

use function array_push;
use function is_dir;
use function is_file;
use function is_readable;
use function sprintf;

/**
 * Checks the syntax of .zep files, like `php -l` does for PHP.
 *
 * Only the parser runs: no C code is generated and no file is written, not
 * even the parse cache in `.zephir`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1333
 */
final class Linter
{
    public function __construct(private Parser $parser)
    {
    }

    /**
     * The files to check: a file is taken whatever its extension, a directory
     * stands for the .zep files below it.
     *
     * @param list<string> $paths
     *
     * @return list<string>
     *
     * @throws InvalidArgumentException when a path does not exist, or is a directory without .zep files
     */
    public function files(array $paths): array
    {
        $files = [];

        foreach ($paths as $path) {
            if (!is_dir($path)) {
                $files[] = $this->assertReadable($path);
                continue;
            }

            $found = Compiler::sourceFiles($path);
            if ([] === $found) {
                throw new InvalidArgumentException(sprintf('No .zep files found in "%s".', $path));
            }

            array_push($files, ...$found);
        }

        return $files;
    }

    /**
     * The first syntax error of a file, where the parser stops, or null.
     *
     * @throws InvalidArgumentException when the file cannot be read
     */
    public function lint(string $file): ?ParseException
    {
        $ir = $this->parser->parse($this->assertReadable($file));

        return 'error' === ($ir['type'] ?? null) ? new ParseException($ir['message'], $ir) : null;
    }

    private function assertReadable(string $file): string
    {
        if (!is_file($file) || !is_readable($file)) {
            throw new InvalidArgumentException(sprintf('Could not open input file: %s', $file));
        }

        return $file;
    }
}
