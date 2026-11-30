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
 * A generator method's visible creator has no statements of its own, so it
 * must not take the static context of the method compiled before it: an
 * instance generator declared after a static method failed to compile, and a
 * static one after an instance method bound `$this`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2785
 */
final class Issue2785Test extends TestCase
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

    public function testInstanceGeneratorAfterStaticMethodBindsThis(): void
    {
        $generated = $this->generate(
            'genorder',
            'order.zep',
            <<<'ZEP'
                namespace Genorder;

                class Order
                {
                    public static function first() -> int
                    {
                        return 1;
                    }

                    public function gen()
                    {
                        yield 1;
                    }
                }
                ZEP
        );

        $this->assertStringContainsString(
            'zephir_generator_create(return_value, this_ptr, genorder_order_ce,',
            $generated
        );
    }

    public function testStaticGeneratorAfterInstanceMethodBindsNoThis(): void
    {
        $generated = $this->generate(
            'genorderstatic',
            'order.zep',
            <<<'ZEP'
                namespace Genorderstatic;

                class Order
                {
                    public function first() -> int
                    {
                        return 1;
                    }

                    public static function gen()
                    {
                        yield 1;
                    }
                }
                ZEP
        );

        $this->assertStringContainsString(
            'zephir_generator_create(return_value, NULL, genorderstatic_order_ce,',
            $generated
        );
    }

    /**
     * Scaffolds a throwaway project, drops a single `.zep` in it, runs
     * `zephir generate` and returns the generated C source.
     */
    private function generate(string $project, string $fileName, string $source): string
    {
        $projectDir = $this->outputDir() . '/' . $project;
        $this->cleanupPath($projectDir);

        $this->assertSame(
            0,
            $this->runZephir('init ' . $project, $this->outputDir())['exitCode'],
        );

        file_put_contents($projectDir . '/' . $project . '/' . $fileName, $source . "\n");

        $result = $this->runZephir('generate --no-ansi', $projectDir);
        $this->assertSame(0, $result['exitCode'], $result['stderr']);

        $generatedFile = sprintf(
            '%s/ext/%s/%s.c',
            $projectDir,
            $project,
            basename($fileName, '.zep') . '.zep',
        );
        $this->assertFileExists($generatedFile);

        return (string) file_get_contents($generatedFile);
    }
}
