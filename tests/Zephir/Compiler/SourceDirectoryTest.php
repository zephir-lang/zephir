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

namespace Zephir\Test\Compiler;

use PHPUnit\Framework\TestCase;
use Zephir\Compiler\SourceDirectory;
use Zephir\Exception;

use function chdir;
use function file_exists;
use function getcwd;
use function mkdir;
use function rmdir;
use function str_replace;
use function sys_get_temp_dir;
use function uniqid;

use const DIRECTORY_SEPARATOR;

/**
 * @see https://github.com/zephir-lang/zephir/issues/1626
 */
final class SourceDirectoryTest extends TestCase
{
    private string $originalCwd;
    private string $projectDir;

    /** @var list<string> */
    private array $directories = [];

    protected function setUp(): void
    {
        $this->originalCwd = getcwd();
        $this->projectDir  = sys_get_temp_dir() . '/zephir-srcdir-' . uniqid('', true);
        mkdir($this->projectDir);
        chdir($this->projectDir);
    }

    protected function tearDown(): void
    {
        foreach (array_reverse($this->directories) as $directory) {
            @rmdir($directory);
        }
        chdir($this->originalCwd);
        rmdir($this->projectDir);
    }

    /**
     * @dataProvider singleMatchProvider
     */
    public function testFindsTheDirectoryInAnyCase(string $namespace, string $directory): void
    {
        $this->makeDirectory($directory);

        // A case-insensitive file system answers for the spelling asked for.
        $expected = $this->isCaseSensitive() ? $directory : str_replace('\\', '/', $namespace);

        $this->assertSame($this->path($expected), SourceDirectory::locate($namespace));
    }

    public static function singleMatchProvider(): array
    {
        return [
            'same case'                 => ['AmaTeam', 'AmaTeam'],
            'lower-case directory'      => ['AmaTeam', 'amateam'],
            'lower-case namespace'      => ['amateam', 'AmaTeam'],
            'sub namespace, same case'  => ['Main\First', 'Main/First'],
            'sub namespace, lower case' => ['Main\First', 'main/first'],
            'sub namespace, mixed case' => ['main\first', 'Main/first'],
        ];
    }

    public function testPrefersTheSameCase(): void
    {
        $this->requireCaseSensitivity();
        $this->makeDirectory('amateam');
        $this->makeDirectory('AmaTeam');
        $this->makeDirectory('AMATEAM');

        $this->assertSame('AmaTeam', SourceDirectory::locate('AmaTeam'));
    }

    public function testIgnoresAParentWithoutTheSubDirectory(): void
    {
        $this->requireCaseSensitivity();
        $this->makeDirectory('Main');
        $this->makeDirectory('main/first');

        $this->assertSame($this->path('main/first'), SourceDirectory::locate('Main\First'));
    }

    public function testRejectsSeveralDirectories(): void
    {
        $this->requireCaseSensitivity();
        $this->makeDirectory('main/First');
        $this->makeDirectory('MAIN/first');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            'Several directories match the namespace "Main\First": "'
            . $this->path('MAIN/first') . '", "' . $this->path('main/First') . '".'
        );

        SourceDirectory::locate('Main\First');
    }

    public function testReturnsTheExpectedPathWhenThereIsNone(): void
    {
        $this->makeDirectory('main');

        $this->assertSame($this->path('Main/First'), SourceDirectory::locate('Main\First'));
    }

    private function path(string $path): string
    {
        return str_replace('/', DIRECTORY_SEPARATOR, $path);
    }

    private function makeDirectory(string $path): void
    {
        $current = '';
        foreach (explode('/', $path) as $segment) {
            $current .= '' === $current ? $segment : '/' . $segment;
            if (!file_exists($current)) {
                mkdir($current);
                $this->directories[] = $current;
            }
        }
    }

    private function isCaseSensitive(): bool
    {
        $this->makeDirectory('probe');

        return !file_exists('PROBE');
    }

    private function requireCaseSensitivity(): void
    {
        if (!$this->isCaseSensitive()) {
            $this->markTestSkipped('Needs a case-sensitive file system.');
        }
    }
}
