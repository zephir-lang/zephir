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

namespace Zephir\Parser;

use Zephir\Exception\InvalidArgumentException;
use Zephir\Exception\ParseException;
use Zephir\Parser\Php\PhpParser;

use function file_get_contents;
use function is_file;
use function is_readable;

class Parser
{
    /**
     * Parses a file and returning an intermediate representation (IR).
     *
     * @param string $filePath Absolute path to the *.zep file
     *
     * @return array
     *
     * @throws InvalidArgumentException
     * @throws ParseException
     */
    public function parse(string $filePath): array
    {
        if (!is_file($filePath) || !is_readable($filePath)) {
            throw new InvalidArgumentException('Unable to locate source file to parse.');
        }

        $content = file_get_contents($filePath);

        if (false === $content) {
            throw new ParseException('Unable to read source file to parse.');
        }

        return (new PhpParser())->parse($content, $filePath);
    }
}
