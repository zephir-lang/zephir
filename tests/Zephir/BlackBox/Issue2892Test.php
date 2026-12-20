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
 * A protected property declared in an ancestor the compiler only knows
 * through the running PHP, above the class the code extends, is reachable
 * from the subclass, as in PHP: `UnexpectedValueException` inherits `message`
 * from `Exception`, its grandparent, like `Phalcon\Image\Adapter\Imagick`
 * inherits `image` from `AbstractAdapter`.
 *
 * The runtime half is tests/Extension/Issue2892Test.php.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2892
 */
final class Issue2892Test extends TestCase
{
    use RunsZephirCommands;

    private string $projectDir = '';

    public static function accessibleProvider(): array
    {
        return [
            'grandparent property returned through this' => [[
                'probe.zep' => self::probe(
                    'extends \UnexpectedValueException',
                    'public function run() { return this->message; }'
                ),
            ]],
            'grandparent property assigned to a local' => [[
                'probe.zep' => self::probe(
                    'extends \UnexpectedValueException',
                    'public function run() { var v; let v = this->code; return v; }'
                ),
            ]],
            'grandparent property on a typed receiver' => [[
                'probe.zep' => self::probe(
                    'extends \UnexpectedValueException',
                    'public function run(<Probe> o) { return o->line; }'
                ),
            ]],
            'grandparent property in a closure' => [[
                'probe.zep' => self::probe(
                    'extends \UnexpectedValueException',
                    'public function run() { return function (<Probe> o) { return o->file; }; }'
                ),
            ]],
            'great-grandparent property through a class of the extension' => [[
                'base.zep'  => "namespace Stub;\n\nclass Base extends \\RuntimeException\n{\n}\n",
                'probe.zep' => self::probe('extends Base', 'public function run() { return this->message; }'),
            ]],
        ];
    }

    /**
     * @dataProvider accessibleProvider
     */
    public function testReadPhpAllowsCompiles(array $files): void
    {
        $result = $this->generate($files);

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
    }

    public function testReadFromAnUnrelatedClassIsStillACompileError(): void
    {
        $result = $this->generate([
            'base.zep'  => "namespace Stub;\n\nclass Base extends \\RuntimeException\n{\n}\n",
            'probe.zep' => self::probe('', 'public function run(<Base> o) { return o->message; }'),
        ]);
        $output = $result['stdout'] . $result['stderr'];

        $this->assertStringContainsString("Attempt to access protected property 'message'", $output);
        $this->assertNotSame(0, $result['exitCode']);
    }

    protected function setUp(): void
    {
        $this->setUpZephirRunner();

        $this->projectDir = sys_get_temp_dir() . '/zephir-issue2892-' . bin2hex(random_bytes(6));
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

    private static function probe(string $extends, string $members): string
    {
        return "namespace Stub;\n\nclass Probe " . $extends . "\n{\n    " . $members . "\n}\n";
    }

    /**
     * @param array<string, string> $files
     *
     * @return array{exitCode: int, stdout: string, stderr: string}
     */
    private function generate(array $files): array
    {
        foreach ($files as $name => $source) {
            file_put_contents($this->projectDir . '/stub/' . $name, $source);
        }

        return $this->runZephir('generate --no-ansi', $this->projectDir);
    }
}
