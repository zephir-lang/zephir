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

use function escapeshellarg;
use function file_get_contents;
use function file_put_contents;
use function glob;

/**
 * A constant of a class the project does not compile, read where Zephir
 * needs a literal (a class constant or a parameter default), is folded into
 * the generated C as the value PHP holds.
 */
final class BundledConstantFoldTest extends TestCase
{
    use RunsZephirCommands;

    private const SOURCE = <<<'ZEP'
namespace Folded;

class Folded
{
    const CT = \Zephir\Test\Fixture\Reflected\FoldConstants::T;
    const CF = \Zephir\Test\Fixture\Reflected\FoldConstants::F;
    const CTHIRD = \Zephir\Test\Fixture\Reflected\FoldConstants::THIRD;
    const CTWO = \Zephir\Test\Fixture\Reflected\FoldConstants::TWO;

    public function defaultFalse(var x = \Zephir\Test\Fixture\Reflected\FoldConstants::F)
    {
        return x;
    }

    public function defaultTrue(var x = \Zephir\Test\Fixture\Reflected\FoldConstants::T)
    {
        return x;
    }
}
ZEP;

    protected function setUp(): void
    {
        $this->setUpZephirRunner();
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    public function testTrueAndFalseFoldToTheirValues(): void
    {
        $c = $this->generate();

        $this->assertStringContainsString('SL("CT"), 1)', $c);
        $this->assertStringContainsString('SL("CF"), 0)', $c);
    }

    public function testFloatFoldsAtFullPrecision(): void
    {
        $this->assertStringContainsString('SL("CTHIRD"), 0.3333333333333333)', $this->generate());
    }

    public function testIntegralFloatFoldsWithItsDecimalPoint(): void
    {
        $this->assertStringContainsString('SL("CTWO"), 2.0)', $this->generate());
    }

    public function testBoolParameterDefaultsAreSpelledInArgInfo(): void
    {
        $c = $this->generate();

        $this->assertMatchesRegularExpression('/arginfo_folded_folded_defaultfalse, [^)]*\)\s+ZEND_ARG_INFO_WITH_DEFAULT_VALUE\(0, x, "false"\)/', $c);
        $this->assertMatchesRegularExpression('/arginfo_folded_folded_defaulttrue, [^)]*\)\s+ZEND_ARG_INFO_WITH_DEFAULT_VALUE\(0, x, "true"\)/', $c);
    }

    /**
     * Generates the project and returns the C source and header of its class.
     */
    private function generate(): string
    {
        $cwd        = $this->outputDir();
        $projectDir = $cwd . '/folded';
        $this->cleanupPath($projectDir);

        $this->assertSame(0, $this->runZephir('init folded', $cwd)['exitCode']);

        file_put_contents($projectDir . '/folded/folded.zep', self::SOURCE);

        $result = $this->runZephir(
            'generate --no-ansi',
            $projectDir,
            '-d auto_prepend_file=' . escapeshellarg(__DIR__ . '/../Fixture/Reflected/FoldConstants.php')
        );
        $this->assertSame(0, $result['exitCode'], $result['stderr']);

        $files = glob($projectDir . '/ext/folded/folded.zep.[ch]');
        $this->assertCount(2, $files);

        return (string) file_get_contents($files[0]) . (string) file_get_contents($files[1]);
    }
}
