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

use FilesystemIterator;
use PHPUnit\Framework\TestCase;
use RecursiveDirectoryIterator;
use RecursiveIteratorIterator;
use Zephir\Test\Fixture\Flatten\Lazy\Countdown;
use Zephir\Test\Fixture\Flatten\Lazy\Root;

use function file_get_contents;
use function file_put_contents;
use function is_dir;
use function json_decode;
use function json_encode;
use function ksort;
use function mkdir;
use function sprintf;
use function str_replace;
use function strlen;
use function substr;

use const PHP_VERSION_ID;

/**
 * Leaving a parent interface out of the source gives the same C as writing it and
 * having it dropped, for every shape of definition that names a parent.
 */
final class DroppedInterfaceTest extends TestCase
{
    use RunsZephirCommands;

    private const ABSENT = 'Vendor\\Absent\\Contract';

    protected function setUp(): void
    {
        $this->setUpZephirRunner();
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    public function testAnInterfaceExtendingADroppedParent(): void
    {
        $this->assertSameExt(
            ['compiled' => $this->source('interface Compiled extends \\%s', Root::class)],
            ['compiled' => $this->source('interface Compiled')],
            'drop'
        );
    }

    public function testAClassImplementingADroppedParent(): void
    {
        $this->assertSameExt(
            ['impl' => $this->classSource('implements \\' . Root::class)],
            ['impl' => $this->classSource('')],
            'drop'
        );
    }

    public function testAClassImplementingAnInterfaceWhoseParentWasDropped(): void
    {
        $with    = [
            'compiled' => $this->source('interface Compiled extends \\%s', Root::class),
            'impl'     => $this->classSource('implements Compiled'),
        ];
        $without = [
            'compiled' => $this->source('interface Compiled'),
            'impl'     => $this->classSource('implements Compiled'),
        ];

        $this->assertSameExt($with, $without, 'drop');
    }

    public function testAKeptCountableAndAKeptZephirParentNextToADroppedOne(): void
    {
        $with    = [
            'other'    => $this->source('interface Other'),
            'compiled' => $this->source('interface Compiled extends \\%s, \\Countable, Other', Root::class),
        ];
        $without = [
            'other'    => $this->source('interface Other'),
            'compiled' => $this->source('interface Compiled extends \\Countable, Other'),
        ];

        $this->assertSameExt($with, $without, 'drop');
    }

    public function testAnImportedAndAFullyQualifiedSpelling(): void
    {
        $with    = [
            'compiled' => sprintf("namespace Emb;\n\nuse %s;\n\ninterface Compiled extends Root\n{\n}\n", Root::class),
            'impl'     => $this->classSource('implements \\' . Root::class),
        ];
        $without = [
            'compiled' => $this->source('interface Compiled'),
            'impl'     => $this->classSource(''),
        ];

        $this->assertSameExt($with, $without, 'drop');
    }

    public function testADroppedParentTakesItsInternalAncestorsWithIt(): void
    {
        $this->assertSameExt(
            ['compiled' => $this->source('interface Compiled extends \\%s', Countdown::class)],
            ['compiled' => $this->source('interface Compiled')],
            'drop'
        );
    }

    public function testACallThroughTheInterfaceToAMethodOnlyTheDroppedParentDeclares(): void
    {
        $caller = "namespace Emb;\n\nclass Caller\n{\n    public function run(<Compiled> value)\n    {\n"
            . "        return value->root(1);\n    }\n}\n";

        $this->assertSameExt(
            ['compiled' => $this->source('interface Compiled extends \\%s', Root::class), 'caller' => $caller],
            ['compiled' => $this->source('interface Compiled'), 'caller' => $caller],
            'drop'
        );
    }

    public function testAListedAbsentParentInEveryMode(): void
    {
        foreach (['none', 'flatten', 'embed', 'drop'] as $mode) {
            $this->assertSameExt(
                [
                    'compiled' => $this->source('interface Compiled extends \\%s', self::ABSENT),
                    'impl'     => $this->classSource('implements \\' . self::ABSENT),
                ],
                ['compiled' => $this->source('interface Compiled'), 'impl' => $this->classSource('')],
                $mode,
                ['optional-interfaces' => [self::ABSENT]]
            );
        }
    }

    public function testTheComparisonSeesAParentThatIsNotDropped(): void
    {
        $this->generate('emb', ['compiled' => $this->source('interface Compiled extends \\%s', Root::class)], 'none');
        $this->generate('embb', ['compiled' => $this->source('interface Compiled')], 'none');

        $this->assertNotSame($this->readTree('emb'), $this->readTree('embb'));
    }

    public function testTheDropIsWarnedAboutUnderItsKey(): void
    {
        $result = $this->generate(
            'emb',
            ['compiled' => $this->source('interface Compiled extends \\%s', Root::class)],
            'drop'
        );

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
        $this->assertStringContainsString('[optional-interface-dropped]', $result['stdout'] . $result['stderr']);
        $this->assertStringContainsString(
            'Interface "' . Root::class . '" is left out of "Emb\\Compiled"',
            $result['stdout'] . $result['stderr']
        );
    }

    public function testTheWarningCanBeSwitchedOff(): void
    {
        $result = $this->generate(
            'emb',
            ['compiled' => $this->source('interface Compiled extends \\%s', Root::class)],
            'drop',
            [],
            ['warnings' => ['optional-interface-dropped' => false]]
        );

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
        $this->assertStringNotContainsString('optional-interface-dropped', $result['stdout'] . $result['stderr']);
    }

    public function testAnUnlistedAbsentParentStillFailsInEveryMode(): void
    {
        foreach (['none', 'flatten', 'embed', 'drop'] as $mode) {
            $result = $this->generate(
                'emb',
                ['compiled' => $this->source('interface Compiled extends \\%s', self::ABSENT)],
                $mode
            );

            $this->assertNotSame(0, $result['exitCode'], $mode);
            $this->assertStringContainsString(
                'Cannot locate interface ' . self::ABSENT . ' when implementing interfaces on Emb\\Compiled',
                $result['stdout'] . $result['stderr'],
                $mode
            );
        }
    }

    public function testAListedInternalParentGivesTheSameCAsAnUnlistedOne(): void
    {
        $sources = [
            'compiled' => $this->source('interface Compiled extends \\Countable'),
            'impl'     => "namespace Emb;\n\nclass Impl implements \\Countable\n{\n    public function count() -> int\n"
                . "    {\n        return 0;\n    }\n}\n",
        ];

        foreach (['none', 'drop'] as $mode) {
            $this->assertSameExt($sources, $sources, $mode, [], [], ['optional-interfaces' => ['\\Countable']]);
        }

        $result = $this->generate('emb', $sources, 'drop', ['optional-interfaces' => ['Countable']]);

        $this->assertStringNotContainsString('optional-interface-dropped', $result['stdout'] . $result['stderr']);
    }

    public function testAMismatchAgainstAnInternalParentFailsInEveryMode(): void
    {
        $sources = ['compiled' => $this->arrayAccess('offsetExists(string offset) -> bool;')];

        foreach (['none', 'flatten', 'embed', 'drop'] as $mode) {
            $result = $this->generate('emb', $sources, $mode);

            $this->assertNotSame(0, $result['exitCode'], $mode);
            $this->assertStringContainsString(
                'Method Emb\\Compiled::offsetExists() is not compatible with ArrayAccess::offsetExists(): '
                . 'parameter $offset narrows mixed to string',
                $result['stdout'] . $result['stderr'],
                $mode
            );
        }
    }

    public function testAClassMismatchNamesTheClassTheMethodAndTheInterface(): void
    {
        $result = $this->generate(
            'emb',
            [
                'impl' => "namespace Emb;\n\nclass Impl implements \\ArrayAccess\n{\n"
                    . "    public function offsetExists(string offset) -> bool\n    {\n        return true;\n    }\n\n"
                    . "    public function offsetGet(offset)\n    {\n        return null;\n    }\n\n"
                    . "    public function offsetSet(offset, value) -> void\n    {\n    }\n\n"
                    . "    public function offsetUnset(offset) -> void\n    {\n    }\n}\n",
            ],
            'none'
        );

        $this->assertNotSame(0, $result['exitCode']);
        $this->assertStringContainsString(
            'Method Emb\\Impl::offsetExists() is not compatible with ArrayAccess::offsetExists(): '
            . 'parameter $offset narrows mixed to string',
            $result['stdout'] . $result['stderr']
        );
    }

    public function testATentativeReturnMismatchFails(): void
    {
        if (PHP_VERSION_ID < 80100) {
            $this->markTestSkipped('Tentative return types need PHP 8.1');
        }

        $result = $this->generate(
            'emb',
            [
                'impl' => "namespace Emb;\n\nclass Impl implements \\Countable\n{\n    public function count() -> string\n"
                    . "    {\n        return \"\";\n    }\n}\n",
            ],
            'none'
        );

        $this->assertNotSame(0, $result['exitCode']);
        $this->assertStringContainsString(
            'Method Emb\\Impl::count() is not compatible with Countable::count(): return type string widens '
            . 'the tentative return type int of the interface method',
            $result['stdout'] . $result['stderr']
        );
    }

    public function testAMismatchOnAnInterfaceFails(): void
    {
        $result = $this->generate('emb', ['compiled' => $this->arrayAccess('offsetExists(string offset) -> bool;')], 'none');

        $this->assertNotSame(0, $result['exitCode']);
        $this->assertStringContainsString(
            'Method Emb\\Compiled::offsetExists() is not compatible with ArrayAccess::offsetExists()',
            $result['stdout'] . $result['stderr']
        );
    }

    public function testATentativeReturnTypeMayChangeWithTheAttribute(): void
    {
        $result = $this->generate(
            'emb',
            [
                'impl' => "namespace Emb;\n\nclass Impl implements \\Countable\n{\n    #[\\ReturnTypeWillChange]\n"
                    . "    public function count()\n    {\n        return 0;\n    }\n}\n",
            ],
            'none'
        );

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
    }

    /**
     * Generates both source sets and requires the generated `ext/` trees to be byte-identical.
     *
     * @param array<string, string> $with
     * @param array<string, string> $without
     * @param array<string, mixed>  $settings
     */
    private function assertSameExt(
        array $with,
        array $without,
        string $mode,
        array $settings = [],
        array $config = [],
        array $withoutSettings = []
    ): void {
        $first  = $this->generate('emb', $with, $mode, $settings, $config);
        $second = $this->generate('embb', $without, $mode, $withoutSettings ?: $settings, $config);

        $this->assertSame(0, $first['exitCode'], $first['stdout'] . $first['stderr']);
        $this->assertSame(0, $second['exitCode'], $second['stdout'] . $second['stderr']);
        $this->assertSame(
            $this->readTree('emb'),
            $this->readTree('embb'),
            'ext/ differs between the source with the parent and without it (' . $mode . ')'
        );
    }

    /**
     * Initialises a project, writes its sources and generates it.
     *
     * @param array<string, string> $sources
     * @param array<string, mixed>  $settings extra.* settings
     * @param array<string, mixed>  $config   top-level settings
     *
     * @return array{exitCode: int, stdout: string, stderr: string}
     */
    private function generate(
        string $project,
        array $sources,
        string $mode,
        array $settings = [],
        array $config = []
    ): array {
        $cwd        = $this->outputDir();
        $projectDir = $cwd . '/' . $project;
        $this->cleanupPath($projectDir);

        $this->assertSame(0, $this->runZephir('init ' . $project, $cwd)['exitCode']);

        $json                                = json_decode((string) file_get_contents($projectDir . '/config.json'), true);
        $json['namespace']                   = 'emb';
        $json['name']                        = 'emb';
        $json['extra']['interface-parents'] = $mode;

        foreach ($settings as $name => $value) {
            $json['extra'][$name] = $value;
        }

        foreach ($config as $name => $value) {
            $json[$name] = $value + ($json[$name] ?? []);
        }

        file_put_contents($projectDir . '/config.json', json_encode($json));

        if (!is_dir($projectDir . '/emb')) {
            mkdir($projectDir . '/emb', 0755, true);
        }

        foreach ($sources as $file => $source) {
            file_put_contents($projectDir . '/emb/' . $file . '.zep', $source);
        }

        return $this->runZephir('generate --no-ansi', $projectDir);
    }

    /**
     * Returns every generated file of the project by its path in `ext/`.
     *
     * @return array<string, string>
     */
    private function readTree(string $project): array
    {
        $root  = $this->outputDir() . '/' . $project . '/ext';
        $files = [];
        $items = new RecursiveIteratorIterator(new RecursiveDirectoryIterator($root, FilesystemIterator::SKIP_DOTS));

        foreach ($items as $item) {
            if ($item->isFile()) {
                $files[substr($item->getPathname(), strlen($root))] = str_replace(
                    $this->outputDir() . '/' . $project,
                    '<project>',
                    (string) file_get_contents($item->getPathname())
                );
            }
        }

        ksort($files);

        return $files;
    }

    private function arrayAccess(string $method): string
    {
        return "namespace Emb;\n\ninterface Compiled extends \\ArrayAccess\n{\n    public function " . $method . "\n}\n";
    }

    private function source(string $declaration, string ...$names): string
    {
        return "namespace Emb;\n\n" . sprintf($declaration, ...$names) . "\n{\n}\n";
    }

    private function classSource(string $implements): string
    {
        return "namespace Emb;\n\nclass Impl " . $implements . "\n{\n    public function root(int a) -> string\n"
            . "    {\n        return \"\";\n    }\n}\n";
    }
}
