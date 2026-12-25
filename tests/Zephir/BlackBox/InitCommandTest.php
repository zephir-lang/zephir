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

/**
 * Equivalent of sharness `t0003-init-errors.sh` and `t0003-init-success.sh`.
 */
final class InitCommandTest extends TestCase
{
    use RunsZephirCommands;

    protected function setUp(): void
    {
        $this->setUpZephirRunner();
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    public function testInitFailsWhenNamespaceMissing(): void
    {
        $result = $this->runZephir('init', $this->outputDir());

        $this->assertSame(1, $result['exitCode']);
        $this->assertSame(
            'Not enough arguments (missing: "namespace").',
            trim($result['stderr']),
        );
    }

    public function testVersionFlagDoesNotDumpConfig(): void
    {
        $cwd = $this->outputDir();
        $configPath = $cwd . '/config.json';
        $this->cleanupPath($configPath);

        $result = $this->runZephir('--version -Wunused-variable', $cwd);

        $this->assertSame(0, $result['exitCode']);
        $this->assertFileDoesNotExist($configPath);
    }

    public function testInitGeneratesProjectAndDumpsConfig(): void
    {
        $cwd = $this->outputDir();
        $projectDir = $cwd . '/success';
        $this->cleanupPath($projectDir);

        $result = $this->runZephir('init success', $cwd);

        $this->assertSame(0, $result['exitCode'], $result['stderr']);
        $this->assertDirectoryExists($projectDir);
        $this->assertDirectoryExists($projectDir . '/success');
        $this->assertDirectoryExists($projectDir . '/ext');
        $this->assertFileExists($projectDir . '/config.json');
    }

    public function testInitWritesTheNamespaceInLowerCase(): void
    {
        $projectDir = $this->outputDir() . '/amateam';
        $this->cleanupPath($projectDir);

        $result = $this->runZephir('init AmaTeam', $this->outputDir());

        $this->assertSame(0, $result['exitCode'], $result['stderr']);
        $this->assertDirectoryExists($projectDir . '/amateam');
        $this->assertNames('amateam', 'amateam', $projectDir);
    }

    /**
     * The backslash used to be dropped, which made a `mainfirst` project.
     *
     * @see https://github.com/zephir-lang/zephir/issues/1883
     */
    public function testInitSupportsASubNamespace(): void
    {
        $projectDir = $this->initSubNamespace();

        $this->assertDirectoryDoesNotExist($this->outputDir() . '/mainfirst');
        $this->assertDirectoryExists($projectDir . '/main/first');
        $this->assertDirectoryExists($projectDir . '/ext/kernel');
        $this->assertNames('main\first', 'main_first', $projectDir);
    }

    /**
     * @group slow
     */
    public function testAProjectWithASubNamespaceBuildsAsCreated(): void
    {
        if (Os::isWindows()) {
            $this->markTestSkipped('compile invokes phpize/configure/make, which are not available on Windows.');
        }

        $projectDir = $this->initSubNamespace();
        file_put_contents(
            $projectDir . '/main/first/hello.zep',
            "namespace Main\\First;\n\nclass Hello\n{\n"
            . "    public static function say() -> string\n    {\n        return __CLASS__;\n    }\n}\n"
        );

        foreach (['generate', 'compile'] as $command) {
            $result = $this->runZephir($command, $projectDir);
            $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
        }

        $this->assertSame('Main\First\Hello', shell_exec(sprintf(
            '%s -n -d extension=%s -r %s 2>&1',
            escapeshellarg($this->phpBin()),
            escapeshellarg($projectDir . '/ext/modules/main_first.so'),
            escapeshellarg('echo Main\First\Hello::say();')
        )));
    }

    private function initSubNamespace(): string
    {
        $projectDir = $this->outputDir() . '/main_first';
        $this->cleanupPath($projectDir);
        $this->removePath($projectDir);

        $result = $this->runZephir('init ' . escapeshellarg('Main\First'), $this->outputDir());
        $this->assertSame(0, $result['exitCode'], $result['stderr']);

        return $projectDir;
    }

    private function assertNames(string $namespace, string $name, string $projectDir): void
    {
        $config = json_decode((string) file_get_contents($projectDir . '/config.json'), true);

        $this->assertSame($namespace, $config['namespace']);
        $this->assertSame($name, $config['name']);
    }
}
