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
 * An internal class may provide methods through its get_method handler that
 * reflection does not list, such as the inner-iterator methods an
 * IteratorIterator forwards. A call the compiler cannot find on a receiver of
 * such a class is left to the run time, as PHP leaves it, with a warning.
 * Zephir classes keep the compile-time error.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2786
 */
final class Issue2786Test extends TestCase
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

    public function testTypedReceiverOfAnInternalClassWarns(): void
    {
        $result = $this->generate(
            'i2786typed',
            'caller.zep',
            <<<'ZEP'
                namespace I2786typed;

                class Caller
                {
                    public function copy(<\IteratorIterator> it)
                    {
                        return it->getArrayCopy();
                    }
                }
                ZEP
        );

        $this->assertSame(0, $result['exitCode'], $result['output']);
        $this->assertStringContainsString('nonexistent-method', $result['output']);
        $this->assertStringContainsString('getArrayCopy', $result['output']);
    }

    public function testThisInASubclassOfAnInternalClassWarns(): void
    {
        $result = $this->generate(
            'i2786this',
            'wrapper.zep',
            <<<'ZEP'
                namespace I2786this;

                class Wrapper extends \IteratorIterator
                {
                    public function copy()
                    {
                        return this->getArrayCopy();
                    }
                }
                ZEP
        );

        $this->assertSame(0, $result['exitCode'], $result['output']);
        $this->assertStringContainsString('nonexistent-method', $result['output']);
        $this->assertStringContainsString('getArrayCopy', $result['output']);
    }

    /**
     * A receiver typed both as a class and as a Zephir interface never failed
     * to compile for a method neither declares, so it stays silent, such as in
     * Phalcon's Query: `let o = new Row(); (<ModelInterface> o)->getResultsetClass()`.
     */
    public function testReceiverAlsoTypedAsAZephirInterfaceStaysSilent(): void
    {
        $result = $this->generate(
            'i2786mixed',
            'caller.zep',
            <<<'ZEP'
                namespace I2786mixed;

                class Caller
                {
                    public function size()
                    {
                        var obj;

                        let obj = new \ArrayObject([]);

                        return (<Sized> obj)->getSize();
                    }
                }
                ZEP,
            [],
            [
                'sized.zep' => <<<'ZEP'
                    namespace I2786mixed;

                    interface Sized
                    {
                    }
                    ZEP,
            ]
        );

        $this->assertSame(0, $result['exitCode'], $result['output']);
        $this->assertStringNotContainsString('nonexistent-method', $result['output']);
    }

    public function testTypedReceiverOfAZephirClassStillFails(): void
    {
        $result = $this->generate(
            'i2786zephir',
            'box.zep',
            <<<'ZEP'
                namespace I2786zephir;

                class Box
                {
                    public function open(<Box> other)
                    {
                        return other->nope();
                    }
                }
                ZEP
        );

        $this->assertNotSame(0, $result['exitCode']);
        $this->assertStringContainsString("Class 'I2786zephir\\Box' does not implement method: 'nope'", $result['output']);
    }

    public function testThisInAZephirClassStillFails(): void
    {
        $result = $this->generate(
            'i2786own',
            'box.zep',
            <<<'ZEP'
                namespace I2786own;

                class Box
                {
                    public function open()
                    {
                        return this->nope();
                    }
                }
                ZEP
        );

        $this->assertNotSame(0, $result['exitCode']);
        $this->assertStringContainsString("Class 'I2786own\\Box' does not implement method: 'nope'", $result['output']);
    }

    /**
     * A C copy of a method runs in place of PHP's call only for an object
     * whose class looks methods up the standard way: an internal ancestor may
     * give it a get_method handler that refuses the call.
     */
    public function testDirectCallOnThisChecksTheHandlerUnderAnInternalAncestor(): void
    {
        $result = $this->generate(
            'i2786twin',
            'file.zep',
            <<<'ZEP'
                namespace I2786twin;

                class File extends \SplFileObject
                {
                    public function run(string path) -> string
                    {
                        return this->normalize(path);
                    }

                    private function normalize(string path) -> string
                    {
                        return path;
                    }
                }
                ZEP,
            ['optimizations' => ['internal-call-transformation' => true]]
        );

        $this->assertSame(0, $result['exitCode'], $result['output']);
        $this->assertStringContainsString('zephir_has_std_get_method(this_ptr)', $result['code']);
    }

    public function testDirectCallOnThisSkipsTheHandlerCheckWithoutAnInternalAncestor(): void
    {
        $result = $this->generate(
            'i2786plain',
            'box.zep',
            <<<'ZEP'
                namespace I2786plain;

                class Box
                {
                    public function run(string path) -> string
                    {
                        return this->normalize(path);
                    }

                    private function normalize(string path) -> string
                    {
                        return path;
                    }
                }
                ZEP,
            ['optimizations' => ['internal-call-transformation' => true]]
        );

        $this->assertSame(0, $result['exitCode'], $result['output']);
        $this->assertStringContainsString('zephir_has_stack_for_direct_call()', $result['code']);
        $this->assertStringNotContainsString('zephir_has_std_get_method', $result['code']);
    }

    /**
     * Scaffolds a throwaway project, drops a single `.zep` in it, runs
     * `zephir generate` and returns its output and the generated C source.
     *
     * @param array<string, mixed>  $settings   merged into the project's config.json
     * @param array<string, string> $extraFiles more `.zep` sources by file name
     *
     * @return array{exitCode: int, output: string, code: string}
     */
    private function generate(
        string $project,
        string $fileName,
        string $source,
        array $settings = [],
        array $extraFiles = [],
    ): array {
        $projectDir = $this->outputDir() . '/' . $project;
        $this->cleanupPath($projectDir);

        $this->assertSame(
            0,
            $this->runZephir('init ' . $project, $this->outputDir())['exitCode'],
        );

        if ([] !== $settings) {
            $config = json_decode((string) file_get_contents($projectDir . '/config.json'), true);
            file_put_contents($projectDir . '/config.json', json_encode(array_replace_recursive($config, $settings)));
        }

        foreach ([$fileName => $source] + $extraFiles as $name => $code) {
            file_put_contents($projectDir . '/' . $project . '/' . $name, $code . "\n");
        }

        $result = $this->runZephir('generate --no-ansi', $projectDir);

        $generatedFile = sprintf('%s/ext/%s/%s.zep.c', $projectDir, $project, basename($fileName, '.zep'));

        return [
            'exitCode' => $result['exitCode'],
            'output'   => $result['stdout'] . $result['stderr'],
            'code'     => is_file($generatedFile) ? (string) file_get_contents($generatedFile) : '',
        ];
    }
}
