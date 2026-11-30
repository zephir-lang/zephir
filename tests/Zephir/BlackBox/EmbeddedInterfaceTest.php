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
use Zephir\Test\Fixture\Flatten\Lazy\Loadable;
use Zephir\Test\Fixture\Flatten\Lazy\Middle;

use function extension_loaded;
use function file_get_contents;
use function file_put_contents;
use function escapeshellarg;
use function getmypid;
use function in_array;
use function is_dir;
use function json_decode;
use function json_encode;
use function mkdir;
use function preg_match;
use function sprintf;
use function sys_get_temp_dir;
use function time;
use function touch;
use function unlink;
use function strpos;

/**
 * The C that `extra.interface-parents` = `embed` generates for an interface or a
 * class whose parent is declared only by userland PHP, found by the autoloader
 * of the process that runs Zephir.
 */
final class EmbeddedInterfaceTest extends TestCase
{
    use RunsZephirCommands;

    private const EMBEDDED = 'emb_embedded_zephir_test_fixture_flatten_lazy_';

    protected function setUp(): void
    {
        $this->setUpZephirRunner();
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    public function testRegistersTheCopyThroughTheKernelHelper(): void
    {
        $this->generate();

        $middle = $this->read('emb/embedded/zephir/test/fixture/flatten/lazy/middle.zep.c');

        $this->assertStringContainsString('#include "kernel/embed.h"', $middle);
        $this->assertStringContainsString('ZEPHIR_INIT_CLASS(emb_Embedded_Zephir_Test_Fixture_Flatten_Lazy_Middle)', $middle);
        $this->assertStringContainsString(
            'zend_class_entry *zephir_embed_parents[] = {' . self::EMBEDDED . 'root_ce};',
            $middle
        );
        $this->assertStringContainsString(
            'int zephir_embed_status = zephir_embed_interface(&' . self::EMBEDDED . 'middle_ce, '
            . 'SL("Zephir\\\\Test\\\\Fixture\\\\Flatten\\\\Lazy\\\\Middle"), ' . self::EMBEDDED . 'middle_method_entry, '
            . 'emb_Embedded_Zephir_Test_Fixture_Flatten_Lazy_Middle_declare_constants, zephir_embed_parents, 1);',
            $middle
        );
        $this->assertStringContainsString(
            "if (ZEPHIR_EMBED_FAILED == zephir_embed_status) {\n\t\treturn FAILURE;\n\t}",
            $middle
        );
        $this->assertStringNotContainsString('ZEPHIR_REGISTER_INTERFACE', $middle);
    }

    public function testDeclaresTheConstantsThroughAFunctionTheHelperCalls(): void
    {
        $this->generate();

        $middle = $this->read('emb/embedded/zephir/test/fixture/flatten/lazy/middle.zep.c');

        $this->assertStringContainsString(
            "static void emb_Embedded_Zephir_Test_Fixture_Flatten_Lazy_Middle_declare_constants(void)\n{\n"
            . "\tzephir_declare_class_constant_string(" . self::EMBEDDED . 'middle_ce, SL("MIDDLE"), "middle");',
            $middle
        );
        $this->assertStringNotContainsString('ZEPHIR_EMBED_REGISTERED', $middle);

        $this->assertSame(1, preg_match('/ZEPHIR_INIT_CLASS\(emb_Embedded_[A-Za-z_]+_Middle\)\n\{.*?\n\}\n/s', $middle, $init));
        $this->assertStringNotContainsString(
            'zephir_declare_class_constant',
            $init[0],
            'Only the constants function declares them, the initializer does not'
        );
        $this->assertStringNotContainsString(
            'zephir_declare_class_constant',
            $this->readClass('emb/compiled'),
            'The interface that links to the copy does not redeclare its constants'
        );
    }

    public function testEveryListedOptionalExtensionLoadsBeforeTheExtension(): void
    {
        $this->generate(
            ['compiled' => "namespace Emb;\n\ninterface Compiled extends \\Countable\n{\n}\n"],
            'embed',
            ['requires' => ['optional-extensions' => ['psr', 'phalcon']]]
        );

        $project = $this->read('emb.c');

        $this->assertStringContainsString('ZEND_MOD_OPTIONAL("psr")', $project);
        $this->assertStringContainsString('ZEND_MOD_OPTIONAL("phalcon")', $project);
        $this->assertStringNotContainsString('ZEND_MOD_REQUIRED', $project);
    }

    public function testNoModuleDependencyIsListedByDefault(): void
    {
        $this->generate();

        $this->assertStringNotContainsString('ZEND_MOD_OPTIONAL', $this->read('emb.c'));
    }

    public function testEmbeddingAPsrInterfaceListsNoDependencyOnItsOwn(): void
    {
        $prepend = sys_get_temp_dir() . '/zephir-psr-fixture-' . getmypid() . '.php';
        file_put_contents(
            $prepend,
            "<?php\nnamespace Psr\\Fixture;\n\ninterface Thing\n{\n    public function thing(): void;\n}\n"
        );

        try {
            $this->generate(
                ['compiled' => "namespace Emb;\n\ninterface Compiled extends \\Psr\\Fixture\\Thing\n{\n}\n"],
                'embed',
                [],
                true,
                'emb',
                '-d auto_prepend_file=' . escapeshellarg($prepend)
            );
        } finally {
            unlink($prepend);
        }

        $this->assertFileExists($this->outputDir() . '/emb/ext/emb/embedded/psr/fixture/thing.zep.c');
        $this->assertStringNotContainsString('ZEND_MOD_OPTIONAL', $this->read('emb.c'));
    }

    public function testStoppingToEmbedRemovesTheKernelHelperFromTheBuild(): void
    {
        $this->generate();
        $this->assertFileExists($this->outputDir() . '/emb/ext/kernel/embed.c');
        $this->assertStringContainsString('kernel/embed.c', $this->read('config.m4'));

        $projectDir = $this->outputDir() . '/emb';
        $source     = $projectDir . '/emb/compiled.zep';
        file_put_contents($source, "namespace Emb;\n\ninterface Compiled extends \\Countable\n{\n}\n");
        touch($source, time() + 10);
        unlink($projectDir . '/emb/impl.zep');

        $config                                = json_decode((string) file_get_contents($projectDir . '/config.json'), true);
        $config['extra']['interface-parents'] = 'none';
        file_put_contents($projectDir . '/config.json', json_encode($config));

        $result = $this->runZephir('generate --no-ansi', $projectDir);

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
        $this->assertFileDoesNotExist($projectDir . '/ext/kernel/embed.c');
        $this->assertFileDoesNotExist($projectDir . '/ext/kernel/embed.h');
        $this->assertStringNotContainsString('embed', $this->read('config.m4'));
        $this->assertStringNotContainsString('embed', $this->read('config.w32'));
    }

    public function testTheKernelHelperIsCopiedOnlyWhenEmbedding(): void
    {
        $this->generate();

        $this->assertFileExists($this->outputDir() . '/emb/ext/kernel/embed.c');
        $this->assertFileExists($this->outputDir() . '/emb/ext/kernel/embed.h');
        $this->assertStringContainsString('kernel/embed.c', $this->read('config.m4'));
        $this->assertStringContainsString('"embed.c"', $this->read('config.w32'));
    }

    public function testTheKernelHelperIsLeftOutByDefault(): void
    {
        $this->generate(['compiled' => "namespace Emb;\n\ninterface Compiled extends \\Countable\n{\n}\n"], 'none');

        $this->assertFileDoesNotExist($this->outputDir() . '/emb/ext/kernel/embed.c');
        $this->assertFileDoesNotExist($this->outputDir() . '/emb/ext/kernel/embed.h');
        $this->assertStringNotContainsString('embed', $this->read('config.m4'));
        $this->assertStringNotContainsString('embed', $this->read('config.w32'));
    }

    public function testAStaleKernelHelperIsRemovedWhenTheExtensionDoesNotEmbed(): void
    {
        $this->generate(['compiled' => "namespace Emb;\n\ninterface Compiled extends \\Countable\n{\n}\n"], 'none');

        $projectDir = $this->outputDir() . '/emb';
        file_put_contents($projectDir . '/ext/kernel/embed.c', '/* stale */');
        file_put_contents($projectDir . '/ext/kernel/embed.h', '/* stale */');

        $result = $this->runZephir('generate --no-ansi', $projectDir);

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
        $this->assertFileDoesNotExist($projectDir . '/ext/kernel/embed.c');
        $this->assertFileDoesNotExist($projectDir . '/ext/kernel/embed.h');
    }

    public function testTheHelperDoesNotReceiveTheExtensionName(): void
    {
        $this->generate(
            ['compiled' => sprintf("namespace Tf\\Shared;\n\ninterface Compiled extends \\%s\n{\n}\n", Middle::class)],
            'embed',
            ['namespace' => 'tf\\shared', 'extension-name' => 'tf_shared'],
            true,
            'tf/shared'
        );

        $middle = $this->read('tf/shared/embedded/zephir/test/fixture/flatten/lazy/middle.zep.c');

        $this->assertStringContainsString('zephir_embed_interface(&tf_shared_embedded_zephir_test_fixture_flatten_lazy_middle_ce', $middle);
        $this->assertStringNotContainsString('"tf', $middle);
    }

    public function testTheCopyKeepsTheRealReturnTypes(): void
    {
        $this->generate();

        $root = $this->read('emb/embedded/zephir/test/fixture/flatten/lazy/root.zep.c')
            . $this->read('emb/embedded/zephir/test/fixture/flatten/lazy/root.zep.h');

        $this->assertStringContainsString(
            'ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_' . self::EMBEDDED . 'root_root, 0, 1, IS_STRING, 0)',
            $root
        );
        $this->assertStringContainsString('ZEND_ARG_TYPE_INFO(0, a, IS_LONG, 0)', $root);
        $this->assertStringContainsString(
            'PHP_ABSTRACT_ME(emb_Embedded_Zephir_Test_Fixture_Flatten_Lazy_Root, root, arginfo_' . self::EMBEDDED . 'root_root)',
            $root
        );
    }

    public function testRegistersEveryCopyBeforeTheInterfacesAndClassesOfTheExtensionAncestorsFirst(): void
    {
        $this->generate();

        $project = $this->read('emb.c');
        $inits   = [
            'ZEPHIR_INIT(emb_Embedded_Zephir_Test_Fixture_Flatten_Lazy_Root);',
            'ZEPHIR_INIT(emb_Embedded_Zephir_Test_Fixture_Flatten_Lazy_Middle);',
            'ZEPHIR_INIT(Emb_Compiled);',
            'ZEPHIR_INIT(Emb_Impl);',
        ];

        $previous = -1;
        foreach ($inits as $init) {
            $position = strpos($project, $init);

            $this->assertNotFalse($position, $init . ' is not in emb.c');
            $this->assertGreaterThan($previous, $position, $init . ' is registered out of order');

            $previous = $position;
        }
    }

    public function testEveryGeneratedSymbolOfTheCopyCarriesTheExtensionName(): void
    {
        $this->generate();

        $project = $this->read('emb.c');

        $this->assertStringContainsString('zend_class_entry *' . self::EMBEDDED . 'root_ce;', $project);
        $this->assertStringContainsString('zend_class_entry *' . self::EMBEDDED . 'middle_ce;', $project);
        $this->assertSame(0, preg_match('/zend_class_entry \*(zephir|psr)[a-z_]*(root|middle)_ce/', $project));

        foreach (['root', 'middle'] as $name) {
            $c = $this->read('emb/embedded/zephir/test/fixture/flatten/lazy/' . $name . '.zep.c')
                . $this->read('emb/embedded/zephir/test/fixture/flatten/lazy/' . $name . '.zep.h');

            $this->assertSame(
                0,
                preg_match('/\b(?<!emb_)(?<!embedded_)zephir_test_fixture_flatten_lazy_/i', $c),
                'An unprefixed symbol in the copy of ' . $name
            );
        }
    }

    public function testTheInterfaceAndTheClassLinkToTheCopy(): void
    {
        $this->generate();

        $this->assertStringContainsString(
            'zend_class_implements(emb_compiled_ce, 1, ' . self::EMBEDDED . 'middle_ce);',
            $this->readClass('emb/compiled')
        );
        $this->assertStringContainsString(
            'zend_class_implements(emb_impl_ce, 1, ' . self::EMBEDDED . 'middle_ce);',
            $this->readClass('emb/impl')
        );
        $this->assertStringContainsString(
            'PHP_ABSTRACT_ME(Emb_Compiled, root, ',
            $this->readClass('emb/compiled'),
            'The interface keeps its own copy of the methods'
        );
    }

    public function testTheCopyIsAddedToTheBuild(): void
    {
        $this->generate();

        $this->assertStringContainsString(
            'emb/embedded/zephir/test/fixture/flatten/lazy/middle.zep.c',
            $this->read('config.m4')
        );
        $this->assertStringContainsString('kernel/embed.c', $this->read('config.m4'));
        $this->assertStringContainsString('embed.c', $this->read('config.w32'));
    }

    public function testNothingIsEmbeddedForAnInternalParent(): void
    {
        $this->generate([
            'compiled' => "namespace Emb;\n\ninterface Compiled extends \\Countable\n{\n}\n",
            'impl'     => "namespace Emb;\n\nclass Impl implements \\Countable\n{\n    public function count() -> int\n    {\n        return 0;\n    }\n}\n",
        ]);

        $this->assertFalse(is_dir($this->outputDir() . '/emb/ext/emb/embedded'));
        $this->assertStringNotContainsString('zephir_embed_interface', $this->read('emb.c'));
        $this->assertStringNotContainsString('kernel/embed.h', $this->readClass('emb/impl'));
        $this->assertStringContainsString('zend_class_implements(emb_impl_ce, 1, zend_ce_countable);', $this->readClass('emb/impl'));
    }

    public function testTheCopyCarriesTheInternalGrandparent(): void
    {
        $this->generate([
            'compiled' => "namespace Emb;\n\ninterface Compiled extends \\Zephir\\Test\\Fixture\\Flatten\\Lazy\\Countdown\n{\n}\n",
        ]);

        $this->assertStringContainsString(
            'zend_class_entry *zephir_embed_parents[] = {zend_ce_countable};',
            $this->read('emb/embedded/zephir/test/fixture/flatten/lazy/countdown.zep.c')
        );
    }

    public function testAnExcludedParentFallsBackToFlattening(): void
    {
        $this->generate(
            ['compiled' => sprintf("namespace Emb;\n\ninterface Compiled extends \\%s\n{\n}\n", Loadable::class)],
            'embed',
            ['interface-parents-exclude' => [Loadable::class]]
        );

        $compiled = $this->readClass('emb/compiled');

        $this->assertFalse(is_dir($this->outputDir() . '/emb/ext/emb/embedded'));
        $this->assertStringContainsString('PHP_ABSTRACT_ME(Emb_Compiled, ping, ', $compiled);
        $this->assertStringContainsString('zephir_declare_class_constant_string(emb_compiled_ce, SL("LOADABLE"), "loadable");', $compiled);
        $this->assertStringNotContainsString('zend_class_implements', $compiled);
    }

    public function testAClassCannotImplementAnExcludedParent(): void
    {
        $result = $this->generate(
            [
                'impl' => sprintf("namespace Emb;\n\nclass Impl implements \\%s\n{\n    public function ping() -> void\n    {\n    }\n}\n", Loadable::class),
            ],
            'embed',
            ['interface-parents-exclude' => [Loadable::class]],
            false
        );

        $this->assertNotSame(0, $result['exitCode']);
        $this->assertStringContainsString(
            'Class "Emb\Impl" cannot implement "' . Loadable::class . '": the interface is on the '
            . 'extra.interface-parents-exclude list',
            $result['stdout'] . $result['stderr']
        );
    }

    public function testWarnsAboutAnInternalParentAnExtensionProvidesThatIsNotRequired(): void
    {
        if (!extension_loaded('psr')) {
            $this->markTestSkipped('The psr extension is not loaded');
        }

        $source = ['compiled' => "namespace Emb;\n\ninterface Compiled extends \\Psr\\Log\\LoggerInterface\n{\n}\n"];

        $result = $this->generate($source);
        $this->assertStringContainsString(
            'Interface "Psr\Log\LoggerInterface" extended by "Emb\Compiled" is provided by the extension "psr", '
            . 'which is not listed in requires.extensions',
            $result['stdout'] . $result['stderr']
        );
        $this->assertStringContainsString('[extension-not-required]', $result['stdout'] . $result['stderr']);
        $this->assertStringNotContainsString('ZEND_MOD_REQUIRED("psr")', $this->read('emb.c'));
        $this->assertFalse(is_dir($this->outputDir() . '/emb/ext/emb/embedded'));
    }

    public function testNoWarningAndARequiredModuleWhenTheExtensionIsRequired(): void
    {
        if (!extension_loaded('psr')) {
            $this->markTestSkipped('The psr extension is not loaded');
        }

        $result = $this->generate(
            ['compiled' => "namespace Emb;\n\ninterface Compiled extends \\Psr\\Log\\LoggerInterface\n{\n}\n"],
            'embed',
            ['requires' => ['extensions' => ['psr']]]
        );

        $this->assertStringNotContainsString('extension-not-required', $result['stdout'] . $result['stderr']);
        $this->assertStringContainsString('ZEND_MOD_REQUIRED("psr")', $this->read('emb.c'));
    }

    public function testNoWarningWithoutEmbedding(): void
    {
        if (!extension_loaded('psr')) {
            $this->markTestSkipped('The psr extension is not loaded');
        }

        $result = $this->generate(
            ['compiled' => "namespace Emb;\n\ninterface Compiled extends \\Psr\\Log\\LoggerInterface\n{\n}\n"],
            'none'
        );

        $this->assertStringNotContainsString('extension-not-required', $result['stdout'] . $result['stderr']);
    }

    public function testTheDefaultSettingEmbedsNothing(): void
    {
        $this->generate(
            ['compiled' => "namespace Emb;\n\ninterface Compiled extends \\Countable\n{\n}\n"],
            'none'
        );

        $this->assertFalse(is_dir($this->outputDir() . '/emb/ext/emb/embedded'));
        $this->assertStringNotContainsString('embed', $this->read('emb.c'));
        $this->assertStringNotContainsString('embed', $this->readClass('emb/compiled'));
    }

    /**
     * Generates the project `emb` and returns the outcome. Without sources it holds an
     * interface and a class that refer to the fixture `Middle`.
     *
     * @param array<string, string> $sources  the sources by file name, which replace those
     * @param array<string, mixed>  $settings the settings of config.json to set, in `extra` unless named `requires`,
     *                                        `namespace` or `extension-name`
     *
     * @return array{exitCode: int, stdout: string, stderr: string}
     */
    private function generate(
        array $sources = [],
        string $mode = 'embed',
        array $settings = [],
        bool $assertSuccess = true,
        string $sourceDir = 'emb',
        string $phpOptions = ''
    ): array {
        if ([] === $sources) {
            $sources = [
                'compiled' => sprintf("namespace Emb;\n\ninterface Compiled extends \\%s\n{\n}\n", Middle::class),
                'impl'     => sprintf(
                    "namespace Emb;\n\nclass Impl implements \\%s\n{\n    public function root(int a) -> string\n    {\n"
                    . "        return \"\";\n    }\n\n    public function middle() -> void\n    {\n    }\n}\n",
                    Middle::class
                ),
            ];
        }

        $cwd        = $this->outputDir();
        $projectDir = $cwd . '/emb';
        $this->cleanupPath($projectDir);

        $this->assertSame(0, $this->runZephir('init emb', $cwd)['exitCode']);

        $config                                = json_decode((string) file_get_contents($projectDir . '/config.json'), true);
        $config['extra']['interface-parents'] = $mode;

        foreach ($settings as $name => $value) {
            if (in_array($name, ['requires', 'namespace', 'extension-name'], true)) {
                $config[$name] = $value;

                continue;
            }

            $config['extra'][$name] = $value;
        }

        file_put_contents($projectDir . '/config.json', json_encode($config));

        if ('emb' !== $sourceDir) {
            mkdir($projectDir . '/' . $sourceDir, 0755, true);
        }

        foreach ($sources as $file => $source) {
            if ('' !== $source) {
                file_put_contents($projectDir . '/' . $sourceDir . '/' . $file . '.zep', $source);
            }
        }

        $result = $this->runZephir('generate --no-ansi', $projectDir, $phpOptions);

        if ($assertSuccess) {
            $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
        }

        return $result;
    }

    /**
     * Returns a generated file of the project `emb`, relative to its `ext` folder; a
     * class file is named without its extension.
     */
    private function readClass(string $file): string
    {
        return $this->read($file . '.zep.c') . $this->read($file . '.zep.h');
    }

    private function read(string $file): string
    {
        $path = $this->outputDir() . '/emb/ext/' . $file;

        return (string) file_get_contents($path);
    }
}
