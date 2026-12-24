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
use Zephir\Exception\InvalidArgumentException;
use Zephir\Linter;
use Zephir\Parser\Parser;

use function bin2hex;
use function file_put_contents;
use function mkdir;
use function random_bytes;
use function rmdir;
use function sys_get_temp_dir;
use function unlink;

use const DIRECTORY_SEPARATOR;

/**
 * @see https://github.com/zephir-lang/zephir/issues/1333
 */
final class LinterTest extends TestCase
{
    private string $dir;

    private Linter $linter;

    protected function setUp(): void
    {
        $this->linter = new Linter(new Parser());
        $this->dir    = sys_get_temp_dir() . DIRECTORY_SEPARATOR . 'zephir-linter-' . bin2hex(random_bytes(6));

        mkdir($this->path('sub'), 0777, true);
        file_put_contents($this->path('b.zep'), "namespace T;\nclass B {}\n");
        file_put_contents($this->path('sub', 'a.zep'), "namespace T;\nclass A {\n");
        file_put_contents($this->path('notes.txt'), 'not Zephir');
    }

    protected function tearDown(): void
    {
        unlink($this->path('b.zep'));
        unlink($this->path('sub', 'a.zep'));
        unlink($this->path('notes.txt'));
        rmdir($this->path('sub'));
        rmdir($this->dir);
    }

    public function testADirectoryStandsForItsZepFiles(): void
    {
        $this->assertSame(
            [$this->path('b.zep'), $this->path('sub', 'a.zep')],
            $this->linter->files([$this->dir])
        );
    }

    public function testAFileIsTakenWhateverItsExtension(): void
    {
        $files = [$this->path('notes.txt'), $this->path('b.zep')];

        $this->assertSame($files, $this->linter->files($files));
    }

    public function testAMissingPathIsRejected(): void
    {
        $this->expectException(InvalidArgumentException::class);
        $this->expectExceptionMessage('Could not open input file: ' . $this->path('nope.zep'));

        $this->linter->files([$this->path('nope.zep')]);
    }

    public function testADirectoryWithoutZepFilesIsRejected(): void
    {
        mkdir($this->path('empty'));

        try {
            $this->expectException(InvalidArgumentException::class);
            $this->expectExceptionMessage('No .zep files found in "' . $this->path('empty') . '".');

            $this->linter->files([$this->path('empty')]);
        } finally {
            rmdir($this->path('empty'));
        }
    }

    public function testReturnsTheErrorOrNull(): void
    {
        $file  = $this->path('sub', 'a.zep');
        $error = $this->linter->lint($file);

        $this->assertNotNull($error);
        $this->assertSame("Syntax error, unexpected end of file in $file on line 3", $error->getMessage());
        $this->assertNull($this->linter->lint($this->path('b.zep')));
    }

    private function path(string ...$parts): string
    {
        return $this->dir . DIRECTORY_SEPARATOR . implode(DIRECTORY_SEPARATOR, $parts);
    }
}
