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

use function array_diff;
use function array_filter;
use function array_values;
use function escapeshellarg;
use function exec;
use function file_get_contents;
use function file_put_contents;
use function implode;
use function json_encode;
use function mkdir;
use function preg_match;
use function scandir;
use function shell_exec;
use function str_contains;
use function str_replace;

/**
 * The namespace, the source directory and the name of the extension used to be
 * one lower-case word: anything else generated C that did not compile.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1626
 */
final class Issue1626Test extends TestCase
{
    use RunsZephirCommands;

    private const HELLO = <<<'ZEP'
        function hello_function() -> string
        {
            return "function";
        }

        namespace %s;

        class Hello
        {
            public static function levels() -> array
            {
                array levels = [];
                let levels[] = globals_get("level");
                globals_set("level", 7);
                let levels[] = globals_get("level");

                return levels;
            }

            public function hi() -> string
            {
                var closure;
                let closure = function () { return "closure"; };

                return __CLASS__ . " " . {closure}() . " " . hello_function();
            }

            public function count() -> <\Iterator>
            {
                yield 1;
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

    /**
     * @dataProvider namingProvider
     */
    public function testGeneratedFilesFollowTheExtensionName(
        string $namespace,
        string $directory,
        ?string $extensionName,
        string $name,
        string $symbol,
    ): void {
        $projectDir = $this->makeProject($namespace, $directory, $extensionName);
        $this->generate($projectDir);

        // scandir(), as a case-insensitive file system finds a file in any case.
        $files = array_values(array_filter(
            scandir($projectDir . '/ext'),
            static fn (string $file): bool => 1 === preg_match('/^(?!ext\.|php_ext\.).*\.[ch]$/', $file)
                && 'ext_config.h' !== $file
        ));
        $this->assertEqualsCanonicalizing([$symbol . '.c', $symbol . '.h', 'php_' . $symbol . '.h'], $files);

        $this->assertStringContainsString('#include "php_' . $symbol . '.h"', $this->read($projectDir, 'php_ext.h'));
        $this->assertStringContainsString('#include "' . $symbol . '.h"', $this->read($projectDir, 'ext.h'));

        $header = $this->read($projectDir, 'php_' . $symbol . '.h');
        $this->assertStringContainsString('_EXTNAME     "' . $name . '"', $header);
        $this->assertStringContainsString('ZEND_BEGIN_MODULE_GLOBALS(' . $symbol . ')', $header);

        $project = $this->read($projectDir, $symbol . '.c');
        $this->assertStringContainsString('STD_PHP_INI_ENTRY("' . $name . '.level", ', $project);
        $this->assertStringContainsString('zend_' . $symbol . '_globals, ' . $symbol . '_globals)', $project);

        $m4 = $this->read($projectDir, 'config.m4');
        $this->assertStringContainsString('PHP_ARG_ENABLE(' . $name . ', ', $m4);
        $this->assertStringContainsString('PHP_NEW_EXTENSION(' . $symbol . ', ', $m4);
        $this->assertStringContainsString('PHP_INSTALL_HEADERS([ext/' . $symbol . '], [php_' . $symbol . '.h])', $m4);
        $this->assertSame($name !== $symbol, str_contains($m4, 'm4_pushdef([PHP_SHARED_MODULE]'));

        $w32 = $this->read($projectDir, 'config.w32');
        $this->assertStringContainsString('ARG_ENABLE("' . $name . '", ', $w32);
        $this->assertStringContainsString('EXTENSION("' . $symbol . '", "' . $symbol . '.c", ', $w32);
        $this->assertStringContainsString('"php_' . $name . '.dll"', $w32);

        $this->assertStringContainsString('--enable-' . $name . ' ', $this->read($projectDir, 'install'));
    }

    public static function namingProvider(): array
    {
        return [
            'lower case, as before'         => ['amateam', 'amateam', null, 'amateam', 'amateam'],
            'any case'                      => ['AmaTeam', 'amateam', null, 'amateam', 'amateam'],
            'any case, also the directory'  => ['AmaTeam', 'AmaTeam', null, 'amateam', 'amateam'],
            'only the directory'            => ['amateam', 'AmaTeam', null, 'amateam', 'amateam'],
            'extension name'                => ['AmaTeam', 'amateam', 'tools', 'tools', 'tools'],
            'extension name in any case'    => ['AmaTeam', 'amateam', 'AmaTools', 'amatools', 'amatools'],
            'extension name with a hyphen'  => ['AmaTeam', 'amateam', 'ama-team', 'ama-team', 'ama_team'],
        ];
    }

    /**
     * `zend.c` would clash with PHP's own, and config.w32 named that file.
     */
    public function testTheWindowsBuildNamesTheFileOfAnExtensionCalledZend(): void
    {
        $projectDir = $this->makeProject('AmaTeam', 'amateam', 'zend');
        $this->generate($projectDir);

        $this->assertFileExists($projectDir . '/ext/zend_.c');
        $this->assertStringContainsString('EXTENSION("zend", "zend_.c", ', $this->read($projectDir, 'config.w32'));
    }

    public function testAnInvalidExtensionNameIsReportedBeforeAnythingIsGenerated(): void
    {
        $projectDir = $this->makeProject('AmaTeam', 'amateam', 'ama.team');
        $result     = $this->runZephir('generate --no-ansi', $projectDir);

        $this->assertSame(1, $result['exitCode'], $result['stdout']);
        $this->assertStringContainsString('Invalid extension name "ama.team".', $result['stderr']);
        $this->assertStringNotContainsString('Internal error', $result['stderr']);
        $this->assertDirectoryDoesNotExist($projectDir . '/ext');
    }

    public function testKernelClassesAndStubsFollowTheCaseOfTheSource(): void
    {
        $projectDir = $this->makeProject('amateam', 'amateam', null);

        $stubs = $this->runZephir('stubs --no-ansi', $projectDir);
        $this->assertSame(0, $stubs['exitCode'], $stubs['stdout'] . $stubs['stderr']);

        $this->assertStringContainsString(
            '#define ZEPHIR_GENERATOR_NAMESPACE "AmaTeam"',
            $this->read($projectDir, 'php_amateam.h')
        );
        $this->assertSame(['AmaTeam'], array_values(array_diff(scandir($projectDir . '/ide/0.0.1'), ['.', '..'])));
        $this->assertFileExists($projectDir . '/ide/0.0.1/AmaTeam/Hello.php');
    }

    /**
     * @dataProvider buildProvider
     *
     * @group slow
     */
    public function testTheExtensionBuildsAndLoads(
        string $namespace,
        string $directory,
        ?string $extensionName,
        string $name,
        string $symbol,
    ): void {
        if (Os::isWindows()) {
            $this->markTestSkipped('compile invokes phpize/configure/make, which are not available on Windows.');
        }

        $projectDir = $this->makeProject($namespace, $directory, $extensionName);
        $this->generate($projectDir);

        $compile = $this->runZephir('compile --no-dev', $projectDir);
        $this->assertSame(0, $compile['exitCode'], $compile['stdout'] . $compile['stderr']);

        $code = '$hello = new AmaTeam\Hello();'
            . ' echo $hello->hi(), "\n", implode(" ", $hello::levels()), "\n";'
            . ' echo get_class($hello->count()), "\n";'
            . ' echo ini_get("' . $name . '.level"), " ", (new ReflectionClass($hello))->getExtensionName(), "\n";'
            . ' var_dump(extension_loaded("' . $name . '"));';

        $this->assertSame(
            "AmaTeam\\Hello closure function\n5 7\nAmaTeam\\Generator\n5 {$name}\nbool(true)\n",
            shell_exec(
                escapeshellarg($this->phpBin()) . ' -n -d extension='
                . escapeshellarg($projectDir . '/ext/modules/' . $name . '.so') . ' -d ' . $name . '.level=5'
                . ' -r ' . escapeshellarg($code) . ' 2>&1'
            )
        );

        // The header was listed as php_AMATEAM.h, which exists only where the case does not matter.
        $root = $projectDir . '/root';
        exec('cd ' . escapeshellarg($projectDir . '/ext') . ' && make install INSTALL_ROOT=' . escapeshellarg($root)
            . ' 2>&1', $output, $exit);
        $this->assertSame(0, $exit, implode("\n", $output));

        $installed = (string) shell_exec('find ' . escapeshellarg($root) . ' -type f');
        $this->assertStringContainsString('/' . $name . '.so', $installed);
        $this->assertStringContainsString('/ext/' . $symbol . '/php_' . $symbol . '.h', $installed);
    }

    public static function buildProvider(): array
    {
        return [
            'any case'                     => ['AmaTeam', 'amateam', null, 'amateam', 'amateam'],
            'extension name with a hyphen' => ['AmaTeam', 'AmaTeam', 'ama-team', 'ama-team', 'ama_team'],
        ];
    }

    private function makeProject(string $namespace, string $directory, ?string $extensionName): string
    {
        $projectDir = $this->outputDir() . '/issue1626';
        $this->cleanupPath($projectDir);
        $this->removePath($projectDir);
        mkdir($projectDir . '/' . $directory, 0777, true);

        $config = [
            'namespace' => $namespace,
            'name'      => 'Issue 1626',
            'version'   => '0.0.1',
            'globals'   => ['level' => ['type' => 'int', 'default' => 3]],
        ];
        if (null !== $extensionName) {
            $config['extension-name'] = $extensionName;
        }

        file_put_contents($projectDir . '/config.json', (string) json_encode($config));
        file_put_contents(
            $projectDir . '/' . $directory . '/hello.zep',
            str_replace('%s', 'AmaTeam', self::HELLO)
        );

        return $projectDir;
    }

    private function generate(string $projectDir): void
    {
        $generate = $this->runZephir('generate --no-ansi', $projectDir);
        $this->assertSame(0, $generate['exitCode'], $generate['stdout'] . $generate['stderr']);
    }

    private function read(string $projectDir, string $file): string
    {
        return (string) file_get_contents($projectDir . '/ext/' . $file);
    }
}
