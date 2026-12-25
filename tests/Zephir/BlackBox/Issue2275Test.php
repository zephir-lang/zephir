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

use function bin2hex;
use function file_get_contents;
use function file_put_contents;
use function json_encode;
use function mkdir;
use function random_bytes;
use function sprintf;
use function str_replace;
use function str_starts_with;
use function sys_get_temp_dir;

/**
 * `zephir generate` refuses the strict type mark, such as `int! a`, with an
 * error that names it, and compiles the null and literal defaults of
 * the types that only failed to compile them.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2275
 */
final class Issue2275Test extends TestCase
{
    use RunsZephirCommands;

    private string $projectDir;

    protected function setUp(): void
    {
        $this->setUpZephirRunner();

        $this->projectDir = sys_get_temp_dir() . '/zephir-2275-' . bin2hex(random_bytes(6));
        $this->cleanupPath($this->projectDir);
        mkdir($this->projectDir . '/stub', 0777, true);
        file_put_contents(
            $this->projectDir . '/config.json',
            json_encode(['namespace' => 'stub', 'name' => 'stub'])
        );
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    /**
     * @dataProvider strictMarkProvider
     */
    public function testShouldRefuseTheStrictMark(string $method): void
    {
        $result = $this->generate($method);
        $output = $result['stdout'] . $result['stderr'];

        $this->assertNotSame(0, $result['exitCode'], $output);
        $this->assertStringContainsString(
            'Syntax error, unexpected token "!", the strict type mark was removed in Zephir 2.0.0',
            $output
        );
        $this->assertMatchesRegularExpression('~stub/marked\.zep on line 5\b~', str_replace('\\', '/', $output));
    }

    public function strictMarkProvider(): array
    {
        return [
            'parameter'   => ['public function run(int! value) { }'],
            'return type' => ['public function run() -> int! { return 1; }'],
        ];
    }

    /**
     * @dataProvider defaultProvider
     */
    public function testShouldCompileTheDefault(string $parameter, string $parsed, string $default): void
    {
        $result = $this->generate('public function run(' . $parameter . ' = ' . $default . ') { return a; }');

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
        $this->assertStringContainsString("\t" . $parsed . "\n", $this->generated('c'));
        $this->assertStringContainsString(
            'ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, a, "' . $default . '")',
            $this->generated('h')
        );
    }

    public function defaultProvider(): array
    {
        return [
            'object'    => ['object a', 'Z_PARAM_OBJECT_OR_NULL(a)', 'null'],
            'callable'  => ['callable a', 'ZEPHIR_Z_PARAM_CALLABLE_OR_NULL(a)', 'null'],
            'resource'  => ['resource a', 'Z_PARAM_RESOURCE_OR_NULL(a)', 'null'],
            'mixed'     => ['mixed a', 'Z_PARAM_ZVAL_OR_NULL(a)', 'null'],
            'mixed int' => ['mixed a', 'Z_PARAM_ZVAL(a)', '5'],
        ];
    }

    /**
     * PHP refuses them as well: "Cannot use int as default value for parameter
     * $a of type object".
     *
     * @dataProvider wrongDefaultProvider
     */
    public function testShouldRefuseADefaultOfAnotherType(string $parameter, string $message): void
    {
        foreach (['public function run(%s) { return a; }', 'abstract public function run(%s);'] as $method) {
            $result = $this->generate(sprintf($method, $parameter));

            $this->assertNotSame(0, $result['exitCode'], $method);
            $this->assertStringContainsString(
                'Default parameter value type: ' . $message,
                $result['stdout'] . $result['stderr'],
                $method
            );
        }
    }

    public function wrongDefaultProvider(): array
    {
        return [
            'object'             => ['object a = 5', 'int cannot be assigned to variable(object)'],
            'callable'           => ['callable a = "strlen"', 'string cannot be assigned to variable(callable)'],
            'resource'           => ['resource a = []', 'empty-array cannot be assigned to variable(resource)'],
            'extension constant' => ['callable a = self::NAME', 'string cannot be assigned to variable(callable)'],
            'null constant'      => ['object a = self::NOTHING', 'null cannot be assigned to variable(object)'],
            'unknown constant'   => ['callable a = NOT_KNOWN', 'constant cannot be assigned to variable(callable)'],
        ];
    }

    /**
     * @return array{exitCode: int, stdout: string, stderr: string}
     */
    private function generate(string $method): array
    {
        file_put_contents(
            $this->projectDir . '/stub/marked.zep',
            "namespace Stub;\n\n" . (str_starts_with($method, 'abstract') ? 'abstract ' : '')
            . "class Marked\n{ const NAME = \"strlen\"; const NOTHING = null;\n    " . $method . "\n}\n"
        );

        return $this->runZephir('generate --no-ansi', $this->projectDir);
    }

    private function generated(string $extension): string
    {
        $file = $this->projectDir . '/ext/stub/marked.zep.' . $extension;
        $this->assertFileExists($file);

        return str_replace("\r\n", "\n", (string) file_get_contents($file));
    }
}
