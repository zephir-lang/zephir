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
use function getenv;
use function json_encode;
use function mkdir;
use function putenv;
use function shell_exec;
use function sprintf;

/**
 * The kernel classes behind `yield` and `kernel-classes.buffer` were named
 * after the root segment of the extension namespace. Two extensions such as
 * `Acme\One` and `Acme\Two` then both registered `Acme\Generator`, and PHP
 * replaces an internal class of the same name and frees the first entry, so
 * the first extension kept a pointer to freed memory. They are named after
 * the whole extension namespace now.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2895
 */
final class Issue2895Test extends TestCase
{
    use RunsZephirCommands;

    private string $previousLdflags = '';

    protected function setUp(): void
    {
        $this->setUpZephirRunner();
        $this->previousLdflags = (string) getenv('LDFLAGS');
    }

    protected function tearDown(): void
    {
        putenv('' === $this->previousLdflags ? 'LDFLAGS' : 'LDFLAGS=' . $this->previousLdflags);
        $this->tearDownZephirRunner();
    }

    public function testKernelClassesAreNamedAfterTheWholeExtensionNamespace(): void
    {
        $projectDir = $this->makeProject('one', 'One', 1);

        $generate = $this->runZephir('generate --no-ansi', $projectDir);
        $this->assertSame(0, $generate['exitCode'], $generate['stdout'] . $generate['stderr']);

        $header = (string) file_get_contents($projectDir . '/ext/php_one.h');
        $this->assertStringContainsString('#define ZEPHIR_GENERATOR_NAMESPACE "Acme\\\\One"', $header);
        $this->assertStringContainsString('#define ZEPHIR_BUFFER_NAMESPACE "Acme\\\\One"', $header);
    }

    public function testAUserClassNamedLikeTheGeneratorStillCollides(): void
    {
        $projectDir = $this->makeProject('one', 'One', 1);
        $this->writeClass($projectDir, 'one', 'generator.zep', 'namespace Acme\\One; class Generator {}');

        $generate = $this->runZephir('generate --no-ansi', $projectDir);
        $output   = $generate['stdout'] . $generate['stderr'];

        $this->assertNotSame(0, $generate['exitCode'], $output);
        $this->assertStringContainsString('Class "Acme\\One\\Generator" collides', $output);
    }

    /**
     * `-Wl,-Bsymbolic` keeps one `zephir_generator_ce` per extension, as it
     * has to be to load two Zephir extensions together on PHP 8.5. It is a
     * GNU ld flag, so this runs on Linux only.
     *
     * @group slow
     */
    public function testTwoExtensionsSharingARootNamespaceEachKeepTheirOwnClasses(): void
    {
        if ('Linux' !== PHP_OS_FAMILY) {
            $this->markTestSkipped('-Wl,-Bsymbolic is a GNU ld flag.');
        }

        putenv('LDFLAGS=-Wl,-Bsymbolic');

        $one = $this->buildExtension('one', 'One', 1);
        $two = $this->buildExtension('two', 'Two', 3);

        $expected = "Acme\\One\\Numbers::count() returned Acme\\One\\Generator\n  1\n  2\n"
            . "Acme\\Two\\Numbers::count() returned Acme\\Two\\Generator\n  3\n  4\n"
            . "Acme\\One\\Buffer Acme\\Two\\Buffer\ndone\n";

        $this->assertSame($expected, $this->runWith([$one, $two]), 'one loaded first');
        $this->assertSame($expected, $this->runWith([$two, $one]), 'two loaded first');
    }

    private function makeProject(string $name, string $segment, int $first): string
    {
        $projectDir = $this->outputDir() . '/issue2895-' . $name;
        $this->cleanupPath($projectDir);
        $this->removePath($projectDir);
        mkdir($projectDir . '/acme/' . $name, 0777, true);

        file_put_contents($projectDir . '/config.json', (string) json_encode([
            'namespace'      => 'acme\\' . $name,
            'name'           => $name,
            'extension-name' => $name,
            'version'        => '0.0.1',
            'kernel-classes' => ['buffer' => true],
        ]));

        $this->writeClass($projectDir, $name, 'numbers.zep', sprintf(
            'namespace Acme\\%s; class Numbers { public function count() -> <\\Iterator> { yield %d; yield %d; } }',
            $segment,
            $first,
            $first + 1,
        ));

        return $projectDir;
    }

    private function writeClass(string $projectDir, string $name, string $file, string $source): void
    {
        file_put_contents($projectDir . '/acme/' . $name . '/' . $file, $source . "\n");
    }

    private function buildExtension(string $name, string $segment, int $first): string
    {
        $projectDir = $this->makeProject($name, $segment, $first);

        $generate = $this->runZephir('generate --no-ansi', $projectDir);
        $this->assertSame(0, $generate['exitCode'], $generate['stdout'] . $generate['stderr']);

        $compile = $this->runZephir('compile --no-dev', $projectDir);
        $this->assertSame(0, $compile['exitCode'], $compile['stdout'] . $compile['stderr']);

        return $projectDir . '/ext/modules/' . $name . '.so';
    }

    /**
     * @param list<string> $modules
     */
    private function runWith(array $modules): string
    {
        $code = 'foreach (["Acme\\One\\Numbers", "Acme\\Two\\Numbers"] as $class) {'
            . ' $generator = (new $class())->count();'
            . ' echo $class, "::count() returned ", get_class($generator), "\n";'
            . ' foreach ($generator as $value) { echo "  ", $value, "\n"; } }'
            . ' echo get_class(new Acme\\One\\Buffer(1)), " ", get_class(new Acme\\Two\\Buffer(1)), "\n";'
            . ' echo "done\n";';

        $command = escapeshellarg($this->phpBin()) . ' -n';
        foreach ($modules as $module) {
            $command .= ' -d extension=' . escapeshellarg($module);
        }

        return (string) shell_exec($command . ' -r ' . escapeshellarg($code) . ' 2>&1');
    }
}
