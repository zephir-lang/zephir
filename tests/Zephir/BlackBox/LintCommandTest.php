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

/**
 * `zephir lint`, the syntax check of `php -l` for a Zephir project.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1333
 */
final class LintCommandTest extends TestCase
{
    use RunsZephirCommands;

    private const VALID = "namespace Demo;\n\nclass Valid\n{\n}\n";

    // The missing `;` of line 7 shows at the `return` of line 8, like in PHP.
    private const NO_SEMICOLON = "namespace Demo;\n\nclass Semi\n{\n    public function f()\n    {\n"
        . "        let a = 1\n        return a;\n    }\n}\n";

    private const UNCLOSED = "namespace Demo;\n\nclass Unclosed\n{\n";

    private string $cwd;

    protected function setUp(): void
    {
        $this->setUpZephirRunner();

        $this->cwd = sys_get_temp_dir() . '/zephir-lint-' . bin2hex(random_bytes(6));
        mkdir($this->cwd . '/demo/sub', 0777, true);
        $this->cleanupPath($this->cwd);

        file_put_contents($this->cwd . '/config.json', '{"namespace": "demo"}');
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    public function testReportsTheErrorOfEveryBrokenFileInTheProject(): void
    {
        $this->write('demo/semi.zep', self::NO_SEMICOLON);
        $this->write('demo/sub/unclosed.zep', self::UNCLOSED);
        $this->write('demo/valid.zep', self::VALID);
        $this->write('demo/readme.txt', 'not Zephir');
        $before = $this->tree();

        $result = $this->lint();

        $this->assertSame(1, $result['exitCode']);
        $this->assertSame(
            [
                'Parse error: Syntax error, unexpected token "return" in '
                    . $this->native('demo/semi.zep') . ' on line 8',
                'Parse error: Syntax error, unexpected end of file in '
                    . $this->native('demo/sub/unclosed.zep') . ' on line 5',
                'Errors parsing 2 of 3 files',
            ],
            $result['stdout']
        );
        $this->assertSame([], $result['stderr']);
        $this->assertSame($before, $this->tree(), 'lint must not write any file');
    }

    /** @see https://github.com/zephir-lang/zephir/issues/2275 */
    public function testSaysThatTheStrictTypeMarkIsGone(): void
    {
        $this->write('demo/marked.zep', "namespace Demo;\n\nclass Marked\n{\n    public function f(int! a) { }\n}\n");

        $this->assertSame(
            'Parse error: Syntax error, unexpected token "!", the strict type mark was removed in Zephir 2.0.0 in '
                . $this->native('demo/marked.zep') . ' on line 5',
            $this->lint()['stdout'][0]
        );
    }

    public function testAcceptsAProjectWithoutErrors(): void
    {
        $this->write('demo/other.zep', self::VALID);
        $this->write('demo/valid.zep', self::VALID);
        $before = $this->tree();

        $result = $this->lint();

        $this->assertSame(0, $result['exitCode']);
        $this->assertSame(['No syntax errors detected in 2 files'], $result['stdout']);
        $this->assertSame([], $result['stderr']);
        $this->assertSame($before, $this->tree(), 'lint must not write any file');
    }

    /**
     * The sources of `DEMO` may live in `demo/`, as for `generate`. See #1626.
     */
    public function testFindsTheSourcesInADirectoryOfAnotherCase(): void
    {
        file_put_contents($this->cwd . '/config.json', '{"namespace": "DEMO"}');
        $this->write('demo/other.zep', self::VALID);
        $this->write('demo/valid.zep', self::VALID);

        $result = $this->lint();

        $this->assertSame(['No syntax errors detected in 2 files'], $result['stdout']);
        $this->assertSame(0, $result['exitCode']);
    }

    /**
     * The syntax is all that is checked: `generate` rejects this class name.
     */
    public function testChecksTheSyntaxOnly(): void
    {
        $this->write('demo/other.zep', self::VALID);

        $this->assertSame(0, $this->lint()['exitCode']);
        $this->assertSame(1, $this->runZephir('generate', $this->cwd)['exitCode']);
    }

    /**
     * A cached parse of an older version of the file is not used.
     */
    public function testChecksTheFileAsItIsNow(): void
    {
        $this->write('demo/valid.zep', self::VALID);
        $this->runZephir('generate', $this->cwd);
        $this->assertDirectoryExists($this->cwd . '/.zephir');

        $mtime = filemtime($this->cwd . '/demo/valid.zep');
        $this->write('demo/valid.zep', self::UNCLOSED);
        touch($this->cwd . '/demo/valid.zep', $mtime);

        $this->assertSame(1, $this->lint()['exitCode']);
    }

    public function testChecksTheGivenFilesAndDirectories(): void
    {
        $this->write('demo/semi.zep', self::NO_SEMICOLON);
        $this->write('demo/sub/unclosed.zep', self::UNCLOSED);
        $this->write('demo/valid.zep', self::VALID);

        $result = $this->lint('demo/valid.zep');
        $this->assertSame(0, $result['exitCode']);
        $this->assertSame(['No syntax errors detected in demo/valid.zep'], $result['stdout']);

        $result = $this->lint('demo/valid.zep demo/sub');
        $this->assertSame(1, $result['exitCode']);
        $this->assertSame(
            [
                'Parse error: Syntax error, unexpected end of file in demo/sub'
                    . DIRECTORY_SEPARATOR . 'unclosed.zep on line 5',
                'Errors parsing 1 of 2 files',
            ],
            $result['stdout']
        );
    }

    public function testNeedsNoProjectForAGivenFile(): void
    {
        unlink($this->cwd . '/config.json');
        $this->write('buffer.tmp', self::NO_SEMICOLON);

        $result = $this->lint('buffer.tmp');

        $this->assertSame(1, $result['exitCode']);
        $this->assertSame(
            [
                'Parse error: Syntax error, unexpected token "return" in buffer.tmp on line 8',
                'Errors parsing 1 of 1 file',
            ],
            $result['stdout']
        );
    }

    public function testWithoutAProjectOrAPathSaysWhereToRunIt(): void
    {
        unlink($this->cwd . '/config.json');

        $result = $this->lint();

        $this->assertSame(1, $result['exitCode']);
        $this->assertSame([], $result['stdout']);
        $this->assertStringStartsWith('No config.json found in "', $result['stderr'][0]);
        $this->assertDirectoryDoesNotExist($this->cwd . '/.zephir');
    }

    public function testRejectsAPathItCannotCheck(): void
    {
        $result = $this->lint('demo/nope.zep');
        $this->assertSame(1, $result['exitCode']);
        $this->assertSame(['Could not open input file: demo/nope.zep'], $result['stderr']);

        $result = $this->lint('demo');
        $this->assertSame(1, $result['exitCode']);
        $this->assertSame(['No .zep files found in "demo".'], $result['stderr']);
    }

    public function testQuietPrintsOnlyErrors(): void
    {
        $this->write('demo/valid.zep', self::VALID);

        $result = $this->lint('--quiet');
        $this->assertSame(0, $result['exitCode']);
        $this->assertSame([], $result['stdout']);

        $this->write('demo/semi.zep', self::NO_SEMICOLON);

        $result = $this->lint('--quiet');
        $this->assertSame(1, $result['exitCode']);
        $this->assertCount(2, $result['stdout']);
    }

    public function testHelp(): void
    {
        $result = $this->lint('--help');
        $this->assertSame(0, $result['exitCode']);
        $this->assertContains('  lint [options] [<path>...]', $result['stdout']);

        $this->assertStringContainsString('  lint       Checks', $this->runZephir('help', $this->cwd)['stdout']);
    }

    /**
     * @return array{exitCode: int, stdout: list<string>, stderr: list<string>}
     */
    private function lint(string $args = ''): array
    {
        $result = $this->runZephir('lint ' . $args, $this->cwd);

        foreach (['stdout', 'stderr'] as $stream) {
            $output          = rtrim($result[$stream]);
            $result[$stream] = $output === '' ? [] : preg_split('/\R/', $output);
        }

        return $result;
    }

    private function write(string $path, string $contents): void
    {
        file_put_contents($this->cwd . '/' . $path, $contents);
    }

    private function native(string $path): string
    {
        return str_replace('/', DIRECTORY_SEPARATOR, $path);
    }

    /**
     * Every path below the project with the content of the files.
     *
     * @return array<string, string|null>
     */
    private function tree(): array
    {
        $tree  = [];
        $items = new \RecursiveIteratorIterator(
            new \RecursiveDirectoryIterator($this->cwd, \FilesystemIterator::SKIP_DOTS),
            \RecursiveIteratorIterator::SELF_FIRST
        );

        foreach ($items as $item) {
            $tree[$item->getPathname()] = $item->isDir() ? null : (string) file_get_contents($item->getPathname());
        }

        ksort($tree);

        return $tree;
    }
}
