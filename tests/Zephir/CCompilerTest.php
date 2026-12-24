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

namespace Zephir\Test;

use PHPUnit\Framework\TestCase;
use Zephir\CCompiler;
use Zephir\Os;

/**
 * The C compiler is picked the way PHP's own `phpize` picks it: `CC` when it is
 * set, then `cc`, then `gcc` (`AC_PROG_CC([cc gcc])`). It used to be `gcc`
 * unconditionally, which FreeBSD does not have.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1323
 */
final class CCompilerTest extends TestCase
{
    private string $binDir;
    private string $originalPath;
    private string|false $originalCc;

    protected function setUp(): void
    {
        if (Os::isWindows()) {
            $this->markTestSkipped('Windows builds with MSVC through configure.js.');
        }

        $this->originalPath = (string)getenv('PATH');
        $this->originalCc   = getenv('CC');
        $this->binDir       = sys_get_temp_dir() . '/zephir-cc-' . uniqid('', true);
        mkdir($this->binDir);
        putenv('CC');
    }

    protected function tearDown(): void
    {
        if (Os::isWindows()) {
            return;
        }

        putenv('PATH=' . $this->originalPath);
        putenv(false === $this->originalCc ? 'CC' : 'CC=' . $this->originalCc);
        array_map('unlink', glob($this->binDir . '/*'));
        rmdir($this->binDir);
    }

    public function testCcIsPreferredOverGcc(): void
    {
        $this->createCompiler('cc');
        $this->createCompiler('gcc');
        putenv('PATH=' . $this->binDir);

        $this->assertSame('cc', CCompiler::fromEnvironment()->name());
    }

    public function testGccIsUsedWhereThereIsNoCc(): void
    {
        $this->createCompiler('gcc');
        putenv('PATH=' . $this->binDir);

        $this->assertSame('gcc', CCompiler::fromEnvironment()->name());
    }

    /**
     * Something has to be named in the errors of a system without a compiler.
     */
    public function testCcIsAssumedWhereThereIsNoCompiler(): void
    {
        putenv('PATH=' . $this->binDir);

        $this->assertSame('cc', CCompiler::fromEnvironment()->name());
    }

    public function testCcVariableWins(): void
    {
        putenv('CC=clang');

        $this->assertSame('clang', CCompiler::fromEnvironment()->name());
    }

    /**
     * autoconf looks for a compiler itself when `CC` is empty.
     */
    public function testEmptyCcVariableIsNoChoice(): void
    {
        $this->createCompiler('cc');
        putenv('PATH=' . $this->binDir);
        putenv('CC= ');

        $this->assertSame('cc', CCompiler::fromEnvironment()->name());
    }

    /**
     * `CC` is a command, not just a program: configure and make split it into
     * words, and so does every command Zephir runs itself.
     *
     * @dataProvider commandProvider
     */
    public function testCommandKeepsTheWordsOfTheCcVariable(string $cc, string $expected): void
    {
        putenv('CC=' . $cc);

        $this->assertSame($expected, CCompiler::fromEnvironment()->command());
    }

    public static function commandProvider(): array
    {
        return [
            'program'          => ['clang', "'clang'"],
            'wrapper'          => ['ccache gcc', "'ccache' 'gcc'"],
            'flags'            => ['clang -m64 -std=gnu17', "'clang' '-m64' '-std=gnu17'"],
            'spare whitespace' => ["  ccache \t gcc ", "'ccache' 'gcc'"],
            'shell characters' => ['gcc;id $(id)', "'gcc;id' '\$(id)'"],
        ];
    }

    public function testVersionIsAskedOfTheWholeCommand(): void
    {
        $wrapper = $this->binDir . '/wrapper';
        file_put_contents($wrapper, "#!/bin/sh\nexec \"\$@\"\n");
        chmod($wrapper, 0755);
        $compiler = $this->createCompiler('mycc', '5.4.0');
        putenv(sprintf('CC=%s %s -m64', $wrapper, $compiler));

        $this->assertSame(['5.4.0'], CCompiler::fromEnvironment()->dumpVersion());
    }

    public function testMissingCompilerHasNoVersion(): void
    {
        putenv('CC=zephir-no-such-compiler');

        $this->assertSame([], CCompiler::fromEnvironment()->dumpVersion());
    }

    /**
     * Clang's `-flto` objects are LLVM bitcode, which Apple's linker reads and
     * GNU ld does not ("file not recognized"): PHP's libtool drops the `-flto`
     * that would make clang load the linker plugin.
     *
     * @dataProvider ltoProvider
     */
    public function testLinkTimeOptimization(bool $clang, string $osFamily, bool $expected): void
    {
        putenv('CC=' . $this->createCompiler('mycc', '19.1.7', $clang));

        $this->assertSame($expected, CCompiler::fromEnvironment()->canLinkLto($osFamily));
    }

    public static function ltoProvider(): array
    {
        return [
            'gcc on Linux'     => [false, 'Linux', true],
            'gcc on FreeBSD'   => [false, 'BSD', true],
            'clang on Linux'   => [true, 'Linux', false],
            'clang on FreeBSD' => [true, 'BSD', false],
            'clang on macOS'   => [true, 'Darwin', true],
        ];
    }

    private function createCompiler(string $name, string $version = '14', bool $clang = false): string
    {
        $path = $this->binDir . '/' . $name;
        file_put_contents($path, implode("\n", [
            '#!/bin/sh',
            'case "$*" in',
            '  *-dumpversion*) echo "' . $version . '" ;;',
            '  *-dM*) echo "#define __GNUC__ 4"; ' . ($clang ? 'echo "#define __clang__ 1"' : ':') . ' ;;',
            'esac',
            '',
        ]));
        chmod($path, 0755);

        return $path;
    }
}
