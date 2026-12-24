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

namespace Zephir\Test\BlackBox;

use PHPUnit\Framework\TestCase;
use Zephir\Compiler;
use Zephir\Os;

/**
 * Building and installing on a system laid out like FreeBSD: no `gcc`, no
 * `sudo` or a root user who needs none, and no bash.
 *
 * The tools are stood in for by scripts placed ahead of the real ones in the
 * PATH. Each writes the arguments it got to a log of its own, so nothing is
 * installed for real.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1323
 *
 * @group slow
 */
final class Issue1323Test extends TestCase
{
    use RunsZephirCommands;

    private string $binDir = '';
    private string $cwd    = '';

    /** @var array<string, string|false> */
    private array $originalEnv = [];

    protected function setUp(): void
    {
        if (Os::isWindows()) {
            $this->markTestSkipped('Windows builds with MSVC and has no install command.');
        }

        $this->setUpZephirRunner();

        foreach (['PATH', 'CC', 'CFLAGS'] as $name) {
            $this->originalEnv[$name] = getenv($name);
        }
        putenv('CC');
        putenv('CFLAGS');

        $this->binDir = $this->outputDir() . '/issue1323-bin';
        $this->removePath($this->binDir);
        mkdir($this->binDir, 0755, true);
        $this->cleanupPath($this->binDir);

        $this->cwd = $this->fixturesDir() . '/devmode';
        $this->cleanupPath($this->cwd . '/.zephir');
        $this->cleanupPath($this->cwd . '/ext');

        $this->assertSame(0, $this->runZephir('generate', $this->cwd)['exitCode']);
    }

    protected function tearDown(): void
    {
        foreach ($this->originalEnv as $name => $value) {
            putenv(false === $value ? $name : $name . '=' . $value);
        }

        $this->tearDownZephirRunner();
    }

    public function testCompilesWithoutGcc(): void
    {
        $this->createTool('gcc', 'exit 127');
        $this->useTools();

        $compile = $this->runZephir('compile --no-dev', $this->cwd);

        $this->assertSame(0, $compile['exitCode'], $compile['stderr']);
        $this->assertFileExists($this->cwd . '/ext/modules/devmode.so');
        $this->assertMatchesRegularExpression('/^cc\b/', $this->makefileCompiler());
    }

    /**
     * `CC` may be more than a program, and it is the compiler of every
     * translation unit, not just of configure's checks.
     */
    public function testCompilesWithTheCompilerInTheCcVariable(): void
    {
        $this->createTool('mycc', 'exec cc "$@"');
        $this->useTools();
        putenv('CC=mycc -DZEPHIR_ISSUE_1323=1');

        $compile = $this->runZephir('compile --no-dev', $this->cwd);

        $this->assertSame(0, $compile['exitCode'], $compile['stderr']);
        $this->assertStringStartsWith('mycc -DZEPHIR_ISSUE_1323=1', $this->makefileCompiler());
        $this->assertMatchesRegularExpression('/ZEPHIR_ISSUE_1323=1 .*devmode\.c /', $this->logOf('mycc'));
    }

    /**
     * The compiler is baked into the Makefile, which is reused as long as
     * nothing it was made from changed.
     */
    public function testAnotherCompilerReconfiguresTheBuild(): void
    {
        $this->createTool('mycc', 'exec cc "$@"');
        $this->useTools();
        $this->assertSame(0, $this->runZephir('compile', $this->cwd)['exitCode']);

        putenv('CC=mycc');
        $this->assertSame(0, $this->runZephir('compile', $this->cwd)['exitCode']);

        $this->assertStringStartsWith('mycc', $this->makefileCompiler());
    }

    public function testRootInstallsWithoutSudo(): void
    {
        $this->compileThenPretendToBe(0);

        $install = $this->runZephir('install', $this->cwd);

        $this->assertSame(0, $install['exitCode'], $install['stderr']);
        $this->assertStringContainsString('install', $this->logOf('make'));
        $this->assertSame('', $this->logOf('sudo'));
    }

    public function testAnotherUserInstallsWithSudo(): void
    {
        $this->compileThenPretendToBe(1000);

        $install = $this->runZephir('install', $this->cwd);

        $this->assertSame(0, $install['exitCode'], $install['stderr']);
        $this->assertSame("make install\n", $this->logOf('sudo'));
    }

    /**
     * The generated script is for building the extension without Zephir, and
     * FreeBSD has no bash to run it with.
     */
    public function testInstallScriptNeedsNoBash(): void
    {
        $this->assertStringStartsWith("#!/bin/sh\n", (string)file_get_contents($this->cwd . '/ext/install'));
    }

    public function testInstallScriptUsesSudoOnlyForAnotherUser(): void
    {
        $this->runInstallScriptAs(0, 'mygcc', false);

        $this->assertStringContainsString('-s install', $this->logOf('make'));
        $this->assertSame('', $this->logOf('sudo'));

        $this->runInstallScriptAs(1000, 'mygcc', false);

        $this->assertSame("make -s install\n", $this->logOf('sudo'));
    }

    /**
     * @dataProvider installScriptCompilerProvider
     *
     * @see \Zephir\Test\CCompilerTest::testLinkTimeOptimization()
     */
    public function testInstallScriptConfiguresWithTheCompilerInTheCcVariable(bool $clang, bool $lto): void
    {
        $configured = $this->runInstallScriptAs(0, 'mycc', $clang);

        $this->assertStringContainsString('CC=mycc', $configured);
        $this->assertStringContainsString('-O2 -fvisibility=hidden', $configured);
        $this->assertStringContainsString('-DZEPHIR_RELEASE=1', $configured);
        $this->assertSame($lto, str_contains($configured, '-flto'), $configured);
    }

    public static function installScriptCompilerProvider(): array
    {
        return [
            'gcc'   => [false, true],
            'clang' => [true, 'Darwin' === PHP_OS_FAMILY],
        ];
    }

    /**
     * Builds with the real tools, so that only the install step runs into the
     * stand-ins: `make` is the real one for everything but `install`.
     */
    private function compileThenPretendToBe(int $uid): void
    {
        $compile = $this->runZephir('compile --no-dev', $this->cwd);
        $this->assertSame(0, $compile['exitCode'], $compile['stderr']);

        $make = trim((string)shell_exec('command -v make'));
        $this->createTool('id', 'echo ' . $uid);
        $this->createTool('sudo', 'exit 0');
        $this->createTool('make', 'case " $* " in *" install "*) exit 0 ;; esac; exec ' . $make . ' "$@"');
        $this->useTools();
    }

    /**
     * Runs ext/install with stand-ins for all it calls, and returns what its
     * `./configure` was given.
     */
    private function runInstallScriptAs(int $uid, string $cc, bool $clang): string
    {
        $extDir = $this->cwd . '/ext';
        @unlink($extDir . '/configured');
        file_put_contents($extDir . '/configure', "#!/bin/sh\necho \"CC=\$CC \$*\" > configured\n");
        chmod($extDir . '/configure', 0755);

        $this->createTool('id', 'echo ' . $uid);
        $this->createTool('sudo', 'exit 0');
        $this->createTool('make', 'exit 0');
        $this->createTool('phpize', 'exit 0');
        $this->createTool($cc, 'echo "' . ($clang ? '#define __clang__ 1' : '#define __GNUC__ 14') . '"');
        $this->useTools();
        putenv('CC=' . $cc);

        exec('cd ' . escapeshellarg($extDir) . ' && sh ./install 2>&1', $output, $exit);

        $this->assertSame(0, $exit, implode(PHP_EOL, $output));
        $this->assertSame([], $output);

        return (string)file_get_contents($extDir . '/configured');
    }

    private function makefileCompiler(): string
    {
        $makefile = (string)file_get_contents($this->cwd . '/ext/Makefile');

        return (string)Compiler::parseMakefileVariable($makefile, 'CC');
    }

    private function createTool(string $name, string $script): void
    {
        $path = $this->binDir . '/' . $name;
        @unlink($path . '.log');
        file_put_contents(
            $path,
            "#!/bin/sh\necho \"\$*\" >> " . escapeshellarg($path . '.log') . "\n" . $script . "\n"
        );
        chmod($path, 0755);
    }

    private function useTools(): void
    {
        putenv('PATH=' . $this->binDir . ':' . $this->originalEnv['PATH']);
    }

    private function logOf(string $tool): string
    {
        $log = $this->binDir . '/' . $tool . '.log';

        return is_file($log) ? (string)file_get_contents($log) : '';
    }
}
