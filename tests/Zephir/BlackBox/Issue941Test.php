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
use function json_decode;
use function json_encode;
use function shell_exec;
use function sprintf;

/**
 * What the compiler makes of a static variable PHP does not accept, with the
 * text of PHP 8.3, and of one it does.
 *
 * @see https://github.com/zephir-lang/zephir/issues/941
 */
final class Issue941Test extends TestCase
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

    /**
     * @dataProvider refusedByPhp
     */
    public function testCompilerRefusesWhatPhpRefuses(string $zephir, string $php, string $message): void
    {
        $this->assertStringContainsString($message, $this->compileError($zephir));
    }

    /**
     * @requires PHP 8.3
     *
     * @dataProvider refusedByPhp
     */
    public function testMessageIsTheOneOfPhp(string $zephir, string $php, string $message): void
    {
        $output = shell_exec(sprintf(
            '%s -n -d display_errors=1 -r %s 2>&1',
            $this->phpBin(),
            escapeshellarg('function f() { ' . $php . ' }')
        ));

        $this->assertStringContainsString($message, (string) $output);
    }

    public static function refusedByPhp(): array
    {
        $duplicate = 'Duplicate declaration of static variable $a';

        return [
            'twice in a statement'  => ['static a, a;', 'static $a, $a;', $duplicate],
            'twice in a block'      => ['static a; static a = 1;', 'static $a; static $a = 1;', $duplicate],
            'in two blocks'         => [
                'if true { static a; } else { static a; }',
                'if (true) { static $a; } else { static $a; }',
                $duplicate,
            ],
            'in a loop and outside' => [
                'loop { static a; break; } static a;',
                'while (true) { static $a; break; } static $a;',
                $duplicate,
            ],
            'twice in a closure'    => [
                'return function () { static a, a; };',
                'return function () { static $a, $a; };',
                $duplicate,
            ],
            'a captured variable'   => [
                'var a = 1; return function () use (a) { static a; };',
                '$a = 1; return function () use ($a) { static $a; };',
                $duplicate,
            ],
            'captured by reference' => [
                'var a = 1; return function () use (&a) { static a; };',
                '$a = 1; return function () use (&$a) { static $a; };',
                $duplicate,
            ],
            '$this'                 => [
                'static this;',
                'static $this;',
                'Cannot use $this as static variable',
            ],
        ];
    }

    /**
     * PHP lets a static variable take over a parameter or a local. In Zephir a
     * name is declared once, whichever statement declares it.
     *
     * @dataProvider nameTaken
     */
    public function testNameIsDeclaredOnce(string $zephir, string $message): void
    {
        $this->assertStringContainsString($message, $this->compileError($zephir));
    }

    public static function nameTaken(): array
    {
        return [
            'by a parameter' => ['static p;', "Variable 'p' was already declared as a parameter of method 'run'"],
            'by a local'     => ['var a; static a;', "Variable 'a' is already defined"],
            'by a static'    => ['static a; var a;', "Variable 'a' is already defined"],
        ];
    }

    /**
     * A closure is a function of its own.
     */
    public function testClosureCanDeclareTheNameOfTheMethod(): void
    {
        $result = $this->generate('static a = 1; let a++; return function () { static a = 2; let a++; return a; };');

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
    }

    /**
     * It keeps its value for the next call, so being only assigned or never
     * read is not a mistake.
     */
    public function testStaticVariableIsNeverReportedAsUnused(): void
    {
        $result = $this->generate('static a, b = 1; let b = 2;');

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
        $this->assertStringNotContainsString('unused-variable', $result['stdout'] . $result['stderr']);
    }

    /**
     * A second copy of the body, which `internal-call-transformation` makes,
     * would have static variables of its own.
     */
    public function testMethodIsNotCopiedForInternalCalls(): void
    {
        $result = $this->generate('static a = 1; let a++; return a;', ['internal-call-transformation' => true]);
        $source = (string) file_get_contents($this->outputDir() . '/probe/ext/probe/holder.zep.c');

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
        $this->assertStringNotContainsString('_zephir_internal_call', $source);
    }

    private function compileError(string $body): string
    {
        $result = $this->generate($body);
        $output = $result['stdout'] . $result['stderr'];

        $this->assertNotSame(0, $result['exitCode'], $output);

        return $output;
    }

    /**
     * @param array<string, bool> $optimizations
     *
     * @return array{exitCode: int, stdout: string, stderr: string}
     */
    private function generate(string $body, array $optimizations = []): array
    {
        $projectDir = $this->outputDir() . '/probe';
        $this->removePath($projectDir);
        $this->cleanupPath($projectDir);

        $this->assertSame(0, $this->runZephir('init probe', $this->outputDir())['exitCode']);
        file_put_contents(
            $projectDir . '/probe/holder.zep',
            "namespace Probe;\n\nclass Holder\n{\n    public function run(var p)\n    {\n        " . $body . "\n    }\n}\n"
        );

        if ([] !== $optimizations) {
            $config = json_decode((string) file_get_contents($projectDir . '/config.json'), true);
            $config['optimizations'] = $optimizations + ($config['optimizations'] ?? []);
            file_put_contents($projectDir . '/config.json', json_encode($config));
        }

        return $this->runZephir('generate --no-ansi', $projectDir);
    }
}
