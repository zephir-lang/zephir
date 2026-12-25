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

namespace Zephir\Compiler;

use Zephir\Exception;

use function count;
use function explode;
use function implode;
use function is_dir;
use function scandir;
use function sort;
use function sprintf;
use function strcasecmp;

use const DIRECTORY_SEPARATOR;

/**
 * Finds the directory holding the sources of an extension namespace.
 *
 * A namespace is case-insensitive in PHP and a directory is not on most
 * systems, so `AmaTeam` may live in `AmaTeam/` or in `amateam/`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1626
 */
final class SourceDirectory
{
    /**
     * The directory spelled like the namespace, else the only one spelled in
     * another case. Without any, the path expected is returned for the caller
     * to report.
     *
     * @throws Exception when several directories match
     */
    public static function locate(string $namespace): string
    {
        $segments = explode('\\', $namespace);
        $expected = implode(DIRECTORY_SEPARATOR, $segments);

        if (is_dir($expected)) {
            return $expected;
        }

        $matches = [''];
        foreach ($segments as $segment) {
            $matches = self::children($matches, $segment);
        }

        if (count($matches) > 1) {
            sort($matches);

            throw new Exception(sprintf(
                'Several directories match the namespace "%s": "%s". Keep one of them, or name one "%s".',
                $namespace,
                implode('", "', $matches),
                $expected
            ));
        }

        return $matches[0] ?? $expected;
    }

    /**
     * @param list<string> $parents
     *
     * @return list<string>
     */
    private static function children(array $parents, string $name): array
    {
        $children = [];
        foreach ($parents as $parent) {
            foreach (scandir('' === $parent ? '.' : $parent) ?: [] as $entry) {
                $path = '' === $parent ? $entry : $parent . DIRECTORY_SEPARATOR . $entry;

                if (0 === strcasecmp($entry, $name) && is_dir($path)) {
                    $children[] = $path;
                }
            }
        }

        return $children;
    }
}
