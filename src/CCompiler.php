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

use function array_map;
use function exec;
use function getenv;
use function implode;
use function is_string;
use function preg_split;
use function str_contains;
use function trim;

use const PHP_OS_FAMILY;

/**
 * The C compiler an extension is built with outside Windows.
 *
 * It is chosen the way the `configure` made by `phpize` chooses it, which has
 * `AC_PROG_CC([cc gcc])`: the `CC` environment variable, then `cc`, then `gcc`.
 * FreeBSD only has the first two.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1323
 */
final class CCompiler
{
    private function __construct(private string $name)
    {
    }

    public static function fromEnvironment(): self
    {
        $name = getenv('CC');

        if (is_string($name) && '' !== trim($name)) {
            return new self(trim($name));
        }

        if (!Os::isWindows()) {
            foreach (['cc', 'gcc'] as $candidate) {
                exec('command -v ' . $candidate . ' 2>/dev/null', $output, $exit);

                if (0 === $exit) {
                    return new self($candidate);
                }
            }
        }

        return new self('cc');
    }

    /**
     * The compiler as `CC` spells it, which can be more than a program, such as
     * `ccache gcc` or `clang -m64`.
     */
    public function name(): string
    {
        return $this->name;
    }

    /**
     * The compiler ready for interpolation into a shell command. It is split
     * into the same words as an unquoted `$CC`.
     */
    public function command(): string
    {
        return implode(' ', array_map('escapeshellarg', preg_split('/\s+/', $this->name)));
    }

    /**
     * What `-dumpversion` prints, or nothing when the compiler cannot be run.
     *
     * @return string[]
     */
    public function dumpVersion(): array
    {
        exec($this->command() . ' -dumpversion 2>/dev/null', $output, $exit);

        return 0 === $exit ? $output : [];
    }

    /**
     * Whether objects compiled with `-flto` can be linked.
     *
     * Clang writes LLVM bitcode, which GNU ld only reads through a plugin that
     * the libtool of PHP does not ask for: it drops `-flto` when linking. The
     * linker of macOS reads bitcode by itself.
     */
    public function canLinkLto(string $osFamily = PHP_OS_FAMILY): bool
    {
        return 'Darwin' === $osFamily || !$this->isClang();
    }

    private function isClang(): bool
    {
        exec($this->command() . ' -dM -E -x c /dev/null 2>/dev/null', $output);

        return str_contains(implode("\n", $output), '__clang__');
    }
}
