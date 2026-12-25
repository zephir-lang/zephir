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
use Zephir\Os;

use function dirname;
use function escapeshellarg;
use function exec;
use function file_get_contents;
use function file_put_contents;
use function implode;
use function is_dir;
use function json_encode;
use function mkdir;
use function rtrim;
use function shell_exec;
use function trim;

/**
 * An extension may take a sub namespace, such as `Main\First`, and share the
 * first segment with another one.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1883
 */
final class Issue1883Test extends TestCase
{
    use RunsZephirCommands;

    private string $workDir = '';

    protected function setUp(): void
    {
        $this->setUpZephirRunner();
        $this->workDir = $this->outputDir() . '/issue1883';
        $this->cleanupPath($this->workDir);
        $this->removePath($this->workDir);
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    /**
     * `main_` is also a part of `main_domain_item`, and `main` of
     * `Main\Domain`, where taking it out gave `Do`.
     */
    public function testTheExtensionNamespaceIsOnlyTakenOffTheFront(): void
    {
        $projectDir = $this->makeProject('tools', ['namespace' => 'main', 'extension-name' => 'tools'], [
            'main/domain/item.zep' => 'namespace Main\Domain; class Item {}',
            'main/do/item.zep'     => 'namespace Main\Do; interface Item {}',
        ]);

        $stubs = $this->runZephir('stubs --no-ansi', $projectDir);
        $this->assertSame(0, $stubs['exitCode'], $stubs['stdout'] . $stubs['stderr']);

        $this->assertFileExists($projectDir . '/ide/0.0.1/Main/Domain/Item.php');
        $this->assertFileExists($projectDir . '/ide/0.0.1/Main/Do/Item.php');

        $this->assertStringContainsString(
            'ZEPHIR_REGISTER_CLASS(Main\\\\Domain, Item, main, domain_item, NULL, 0);',
            (string) file_get_contents($projectDir . '/ext/main/domain/item.zep.c')
        );
    }

    /**
     * `--dev` exports the symbols of the kernel, which every extension has a
     * copy of. That build is linked to use its own copy on Linux only, as
     * `-Bsymbolic` is a flag of ELF linkers.
     *
     * @dataProvider modeProvider
     *
     * @group slow
     */
    public function testTwoExtensionsSharingTheFirstSegmentLoadTogether(string $mode): void
    {
        $this->requireBuildTools();
        if ('--dev' === $mode && 'Linux' !== PHP_OS_FAMILY) {
            $this->markTestSkipped('Only an ELF linker takes -Bsymbolic.');
        }

        $first  = $this->build($this->makeNumbers('First', 1), 'main-first', $mode);
        $second = $this->build($this->makeNumbers('Second', 2), 'main-second', $mode);

        $code = 'foreach (["Main\First\Numbers", "Main\Second\Numbers"] as $class) {'
            . ' $numbers = new $class();'
            . ' echo $numbers->name(), " ", get_class($numbers->count()), " ", $numbers->level(), "\n"; }'
            . ' var_dump(extension_loaded("main-first"), extension_loaded("main-second"));';

        $expected = "Main\\First\\Numbers closure Main\\First\\Generator 1 11\n"
            . "Main\\Second\\Numbers closure Main\\Second\\Generator 2 12\n"
            . "bool(true)\nbool(true)\n";

        $this->assertSame($expected, $this->runWith([$first, $second], $code), 'main-first loaded first');
        $this->assertSame($expected, $this->runWith([$second, $first], $code), 'main-second loaded first');
    }

    public static function modeProvider(): array
    {
        return ['release' => ['--no-dev'], 'development' => ['--dev']];
    }

    /**
     * The namespace went into a regular expression as it is, where `\F` is an
     * error, and the header was looked for in `ext/main`.
     *
     * @dataProvider modeProvider
     *
     * @group slow
     */
    public function testAClassMayExtendOneOfTheOtherExtension(string $mode): void
    {
        $this->requireBuildTools();

        $firstDir = $this->makeNumbers('First', 1, ['extra' => ['export-classes' => true]]);
        $first    = $this->build($firstDir, 'main-first', $mode);

        $root = $this->workDir . '/root';
        exec('cd ' . escapeshellarg($firstDir . '/ext') . ' && make install INSTALL_ROOT=' . escapeshellarg($root)
            . ' 2>&1', $output, $exit);
        $this->assertSame(0, $exit, implode("\n", $output));

        $secondDir = $this->makeProject('main-second', [
            'namespace'             => 'Main\Second',
            'extension-name'        => 'main-second',
            'external-dependencies' => ['Main\First' => '../main-first'],
            'extra-cflags'          => '-I' . $root . trim((string) shell_exec('php-config --include-dir')),
        ], [
            'main/second/more.zep' => 'namespace Main\Second; use Main\First\Numbers;'
                . ' class More extends Numbers { public function twice() -> string { return this->name() . " twice"; } }',
        ]);
        $second = $this->build($secondDir, 'main-second', $mode);

        $this->assertStringContainsString(
            '#include "ext/main_first/main/first/numbers.zep.h"',
            (string) file_get_contents($secondDir . '/ext/main/second/more.zep.c')
        );
        $this->assertSame(
            "Main\\First\\Numbers closure twice Main\\First\\Numbers\n",
            $this->runWith(
                [$first, $second],
                '$more = new Main\Second\More(); echo $more->twice(), " ", get_parent_class($more), "\n";'
            )
        );
    }

    private function makeNumbers(string $segment, int $level, array $config = []): string
    {
        $name = strtolower($segment);

        return $this->makeProject('main-' . $name, [
            'namespace'      => 'Main\\' . $segment,
            'extension-name' => 'main-' . $name,
            'globals'        => ['level' => ['type' => 'int', 'default' => $level]],
        ] + $config, [
            'main/' . $name . '/numbers.zep' => 'namespace Main\\' . $segment . ';' . <<<'ZEP'

                class Numbers
                {
                    public function name() -> string
                    {
                        var closure;
                        let closure = function () { return "closure"; };

                        return __CLASS__ . " " . {closure}();
                    }

                    public function level() -> string
                    {
                        var level;
                        let level = globals_get("level");
                        globals_set("level", level + 10);

                        return level . " " . globals_get("level");
                    }

                    public function count() -> <\Iterator>
                    {
                        yield 1;
                    }
                }

                ZEP,
        ]);
    }

    /**
     * @param array<string, string> $sources
     */
    private function makeProject(string $directory, array $config, array $sources): string
    {
        $projectDir = $this->workDir . '/' . $directory;
        mkdir($projectDir, 0777, true);

        file_put_contents(
            $projectDir . '/config.json',
            (string) json_encode($config + ['name' => $directory, 'version' => '0.0.1'])
        );

        foreach ($sources as $file => $source) {
            if (!is_dir(dirname($projectDir . '/' . $file))) {
                mkdir(dirname($projectDir . '/' . $file), 0777, true);
            }
            file_put_contents($projectDir . '/' . $file, rtrim($source) . "\n");
        }

        return $projectDir;
    }

    private function build(string $projectDir, string $extension, string $mode): string
    {
        $generate = $this->runZephir('generate --no-ansi', $projectDir);
        $this->assertSame(0, $generate['exitCode'], $generate['stdout'] . $generate['stderr']);

        $compile = $this->runZephir('compile ' . $mode, $projectDir);
        $this->assertSame(0, $compile['exitCode'], $compile['stdout'] . $compile['stderr']);

        $module = $projectDir . '/ext/modules/' . $extension . '.so';
        $this->assertFileExists($module);

        return $module;
    }

    /**
     * @param list<string> $modules
     */
    private function runWith(array $modules, string $code): string
    {
        $command = escapeshellarg($this->phpBin()) . ' -n';
        foreach ($modules as $module) {
            $command .= ' -d extension=' . escapeshellarg($module);
        }

        return (string) shell_exec($command . ' -r ' . escapeshellarg($code) . ' 2>&1');
    }

    private function requireBuildTools(): void
    {
        if (Os::isWindows()) {
            $this->markTestSkipped('compile invokes phpize/configure/make, which are not available on Windows.');
        }
    }
}
