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

namespace Zephir\Test\Parser;

use PHPUnit\Framework\TestCase;
use Zephir\Exception\InvalidArgumentException;
use Zephir\Parser\Parser;
use Zephir\Parser\Php\PhpParser;

use function file_put_contents;
use function sys_get_temp_dir;
use function tempnam;
use function unlink;

/**
 * Zephir always parses with its built-in parser: `ext-zephir_parser` is not
 * used, whether or not it is loaded.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2912
 */
final class ParserTest extends TestCase
{
    private string $file;

    protected function setUp(): void
    {
        $this->file = (string) tempnam(sys_get_temp_dir(), 'zephir-parser-');
    }

    protected function tearDown(): void
    {
        @unlink($this->file);
    }

    public function testParsesWithTheBuiltInParser(): void
    {
        // An ext-zephir_parser older than 2.13.0 rejects the visibility.
        $source = "namespace Probe;\n\nclass Holder\n{\n    protected name { protected get };\n}\n";
        file_put_contents($this->file, $source);

        $ir = (new Parser())->parse($this->file);

        $this->assertSame((new PhpParser())->parse($source, $this->file), $ir);
        $this->assertSame('class', $ir[1]['type']);
        $this->assertSame('get', $ir[1]['definition']['properties'][0]['shortcuts'][0]['name']);
    }

    public function testRejectsAMissingFile(): void
    {
        unlink($this->file);

        $this->expectException(InvalidArgumentException::class);

        (new Parser())->parse($this->file);
    }
}
