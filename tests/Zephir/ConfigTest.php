<?php

declare(strict_types=1);

/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view
 * the LICENSE file that was distributed with this source code.
 */

namespace Zephir\Test;

use PHPUnit\Framework\TestCase;
use Zephir\Config;
use Zephir\Exception;
use Zephir\Os;

final class ConfigTest extends TestCase
{
    /**
     * Common directory.
     *
     * @var string
     */
    private string $pwd;

    private Config $config;

    protected function setUp(): void
    {
        /* Store the current directory before to be change */
        $this->pwd = getcwd();
        $this->config = new Config();
    }

    protected function tearDown(): void
    {
        if (getcwd() != $this->pwd) {
            chdir($this->pwd);
        }

        $this->cleanTmpConfigFile();
    }

    /**
     * Clean config.json file into tmp dir.
     */
    private function cleanTmpConfigFile(): void
    {
        /* clean config.json into tmp dir */
        $tmpConfigFile = sys_get_temp_dir().\DIRECTORY_SEPARATOR.'config.json';

        if (file_exists($tmpConfigFile)) {
            unlink($tmpConfigFile);
        }
    }

    /**
     * Returns Stubs banner for test suite.
     *
     * @return string
     */
    private function stubsBanner(): string
    {
        return <<<DOC
            /**
             * This file is part of the Zephir.
             *
             * (c) Phalcon Team <team@zephir-lang.com>
             *
             * For the full copyright and license information, please view
             * the LICENSE file that was distributed with this source code.
             */
            DOC;
    }

    /**
     * Test when we have a bad config.json file.
     */
    public function testConstructWithBadConfigFile(): void
    {
        $this->expectException(\Zephir\Exception::class);
        $this->expectExceptionMessage('The config.json file is invalid: Syntax error, malformed JSON');

        chdir(\constant('ZEPHIRPATH').'/tests/fixtures/badconfig');
        new Config();
    }

    /**
     * A setting Zephir does not know about is kept, so a project carrying
     * private keys still builds, but it is reported instead of vanishing.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2449
     */
    public function testShouldReportUnrecognizedSettings(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/unknownconfig');
        $config = new Config();

        $this->assertSame(
            ['ini' => null, 'gobals' => 'globals'],
            $config->getUnknownSettings()
        );

        /* Reporting it must not drop it */
        $this->assertIsArray($config->get('ini'));
    }

    public function testShouldReportNoUnrecognizedSettingsForAValidConfig(): void
    {
        $this->assertSame([], $this->config->getUnknownSettings());
    }

    /**
     * A `warnings` block used to replace the defaults wholesale, so every key
     * it left out was deleted rather than defaulted, and the warning went
     * dead. That is how `deprecated-strict-type` stopped working for any
     * build run from this repo's own root.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2727
     */
    public function testShouldKeepDefaultsForWarningsOmittedFromConfigJson(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/partialwarnings');
        $config = new Config();

        /* What the file says wins */
        $this->assertFalse($config->get('unused-variable', 'warnings'));

        /* What it does not mention keeps its default */
        $this->assertTrue($config->get('nonexistent-function', 'warnings'));
        $this->assertTrue($config->get('deprecated-strict-type', 'warnings'));
        $this->assertFalse($config->get('missing-optimizer', 'warnings'));
    }

    /**
     * An `optimizations` block that omitted a key deleted it, and the pass
     * read back as null, so it was off. cphalcon lists 5 of the 8 keys, which
     * turned `call-gatherer-pass` off there.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2731
     */
    public function testShouldKeepDefaultsForOptimizationsOmittedFromConfigJson(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/partialwarnings');
        $config = new Config();

        /* What the file says wins */
        $this->assertFalse($config->get('local-context-pass', 'optimizations'));

        /* What it does not mention keeps its default */
        $this->assertTrue($config->get('constant-folding', 'optimizations'));
        $this->assertTrue($config->get('call-gatherer-pass', 'optimizations'));
        $this->assertFalse($config->get('check-invalid-reads', 'optimizations'));

        /* A key Zephir does not read is kept, only reported */
        $this->assertTrue($config->get('local-contxt-pass', 'optimizations'));
    }

    /**
     * Every section with built-in defaults had the same defect: `stubs`
     * without `path` or `extra` without `indent` broke `zephir stubs`, and
     * `api` without `theme` broke `zephir api`.
     *
     * @dataProvider partialSectionProvider
     *
     * @see https://github.com/zephir-lang/zephir/issues/2731
     */
    public function testShouldKeepDefaultsForSectionKeysOmittedFromConfigJson(
        string $section,
        string $key,
        $expected
    ): void {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/partialsections');
        $config = new Config();

        $this->assertSame($expected, $config->get($key, $section));
    }

    public function partialSectionProvider(): array
    {
        return [
            'stubs path, omitted' => ['stubs', 'path', 'ide/%version%/%namespace%/'],
            'stubs run-after, omitted' => ['stubs', 'stubs-run-after-generate', false],
            'stubs banner, from the file' => ['stubs', 'banner', '/* partial */'],
            'extra indent, omitted' => ['extra', 'indent', 'spaces'],
            'extra export-classes, from the file' => ['extra', 'export-classes', true],
            'api path, omitted' => ['api', 'path', 'doc/%version%'],
            'call-gatherer-pass, omitted' => ['optimizations', 'call-gatherer-pass', true],
            'check-invalid-reads, omitted' => ['optimizations', 'check-invalid-reads', false],
            'internal-call-transformation, omitted' => ['optimizations', 'internal-call-transformation', false],
            'static-type-inference, from the file' => ['optimizations', 'static-type-inference', true],
        ];
    }

    /**
     * `api.theme.options` sits two levels down, so a theme that only names
     * itself still needs the default options under it.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2731
     */
    public function testShouldKeepDefaultsNestedInsideAnOmittedThemeKey(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/partialsections');
        $config = new Config();

        $theme = $config->get('theme', 'api');

        $this->assertSame('zephir', $theme['name']);
        $this->assertSame('https://example.org', $theme['options']['github']);
        $this->assertSame('#3E6496', $theme['options']['main_color']);
    }

    /**
     * `--indent` is only taken when `extra.indent` reads non-null, so an
     * `extra` block that omitted it made the flag a silent no-op.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2731
     */
    public function testShouldApplyTheIndentFlagWhenExtraOmitsIt(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/partialsections');

        $config = $this->configFromArgv(['zephir', 'stubs', '--indent=tabs']);

        $this->assertSame('tabs', $config->get('indent', 'extra'));
    }

    public function testTheExtensionFileNameIsTheConfiguredExtensionName(): void
    {
        $this->config->set('namespace', 'my\\ext');
        $this->config->set('extension-name', 'custom');

        $this->assertSame('custom', $this->config->getExtensionFileName());
    }

    public function testTheExtensionFileNameIsTheNamespaceWithUnderscores(): void
    {
        $this->config->set('namespace', 'my\\ext');
        $this->config->set('extension-name', '');

        $this->assertSame('my_ext', $this->config->getExtensionFileName());
    }

    public function testInterfaceParentsDefaultsToNone(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/partialsections');

        $this->assertSame('none', (new Config())->get('interface-parents', 'extra'));
    }

    public function testInterfaceParentsReadsConfigJson(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/interfaceparents-flatten');

        $this->assertSame('flatten', (new Config())->get('interface-parents', 'extra'));
    }

    public function testInterfaceParentsReadsTheCommandLine(): void
    {
        $config = $this->configFromArgv(['zephir', 'generate', '--interface-parents=flatten']);

        $this->assertSame('flatten', $config->get('interface-parents', 'extra'));
    }

    public function testInterfaceParentsRejectsAnUnknownValueInConfigJson(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/interfaceparents-invalid');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Invalid value "bogus" for the extra.interface-parents setting');

        new Config();
    }

    public function testInterfaceParentsRejectsAnUnknownValueOnTheCommandLine(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('expected one of none, flatten, embed, drop');

        $this->configFromArgv(['zephir', 'generate', '--interface-parents=bogus']);
    }

    public function testInterfaceParentsRejectsAFlagWithoutAValue(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Invalid value true for the extra.interface-parents setting');

        $this->configFromArgv(['zephir', 'generate', '--interface-parents']);
    }

    public function testInterfaceParentsAcceptsEmbed(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/interfaceparents-embed');

        $this->assertSame('embed', (new Config())->get('interface-parents', 'extra'));
    }

    public function testInterfaceParentsAcceptsDrop(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/interfaceparents-drop');

        $this->assertSame('drop', (new Config())->get('interface-parents', 'extra'));
    }

    public function testInterfaceParentsAcceptsDropOnTheCommandLine(): void
    {
        $config = $this->configFromArgv(['zephir', 'generate', '--interface-parents=drop']);

        $this->assertSame('drop', $config->get('interface-parents', 'extra'));
    }

    public function testOptionalInterfacesDefaultToAnEmptyList(): void
    {
        $this->assertSame([], $this->config->get('optional-interfaces', 'extra'));
        $this->assertSame([], $this->config->getOptionalInterfaces());
    }

    public function testOptionalInterfacesReadConfigJson(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/optionalinterfaces');

        $this->assertSame(
            ['Psr\\Log\\LoggerInterface', '\\Vendor\\Contract'],
            (new Config())->get('optional-interfaces', 'extra')
        );
    }

    public function testOptionalInterfacesAreNormalised(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/optionalinterfaces');

        $this->assertSame(['psr\\log\\loggerinterface', 'vendor\\contract'], (new Config())->getOptionalInterfaces());
    }

    public function testOptionalInterfacesRejectAStringInConfigJson(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/optionalinterfaces-invalid');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            'Invalid value "Psr\\\\Log\\\\LoggerInterface" for the extra.optional-interfaces setting: '
            . 'expected a list of interface names'
        );

        new Config();
    }

    public function testOptionalInterfacesRejectAFlagWithoutAValue(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Invalid value true for the extra.optional-interfaces setting');

        $this->configFromArgv(['zephir', 'generate', '--optional-interfaces']);
    }

    public function testOptionalInterfacesRejectANonStringName(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/optionalinterfaces-number');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage('expected a list of interface names');

        new Config();
    }

    public function testOptionalInterfacesRejectAnEmptyName(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/optionalinterfaces-empty');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage('expected a list of interface names');

        new Config();
    }

    public function testInterfaceParentsExcludeDefaultsToAnEmptyList(): void
    {
        $this->assertSame([], $this->config->get('interface-parents-exclude', 'extra'));
    }

    public function testInterfaceParentsExcludeReadsConfigJson(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/interfaceparents-exclude');

        $this->assertSame(
            ['Psr\\Log\\LoggerInterface', '\\Vendor\\Contract'],
            (new Config())->get('interface-parents-exclude', 'extra')
        );
    }

    public function testInterfaceParentsExcludeRejectsAStringInConfigJson(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/interfaceparents-exclude-invalid');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            'Invalid value "Psr\\\\Log\\\\LoggerInterface" for the extra.interface-parents-exclude setting: '
            . 'expected a list of interface names'
        );

        new Config();
    }

    public function testInterfaceParentsExcludeRejectsAFlagWithoutAValue(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Invalid value true for the extra.interface-parents-exclude setting');

        $this->configFromArgv(['zephir', 'generate', '--interface-parents-exclude']);
    }

    public function testInterfaceParentsExcludeRejectsANonStringName(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/interfaceparents-exclude-number');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage('expected a list of interface names');

        new Config();
    }

    public function testOptionalExtensionsDefaultToAnEmptyList(): void
    {
        $this->assertSame([], $this->config->get('optional-extensions', 'requires'));
    }

    public function testOptionalExtensionsReadConfigJson(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/optionalextensions');

        $config = new Config();

        $this->assertSame(['psr', 'phalcon'], $config->get('optional-extensions', 'requires'));
        $this->assertSame([], $config->get('extensions', 'requires'));
    }

    public function testOptionalExtensionsRejectAStringInConfigJson(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/optionalextensions-invalid');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            'Invalid value "psr" for the requires.optional-extensions setting: expected a list of extension names'
        );

        new Config();
    }

    public function testOptionalExtensionsRejectANonStringName(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/optionalextensions-number');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage('expected a list of extension names');

        new Config();
    }

    public function testOptionalExtensionsRejectAnEmptyName(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/optionalextensions-empty');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage('expected a list of extension names');

        new Config();
    }

    public function testOptionalExtensionsRejectANameThatIsNotAnIdentifier(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/optionalextensions-quote');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage('expected a list of extension names');

        new Config();
    }

    public function testShouldReportUnrecognizedKeysInsideASection(): void
    {
        chdir(\constant('ZEPHIRPATH') . '/tests/fixtures/partialwarnings');
        $config = new Config();

        $this->assertSame(
            [
                'warnings'      => ['unusd-variable' => 'unused-variable', 'zzz' => null],
                'optimizations' => ['local-contxt-pass' => 'local-context-pass'],
            ],
            $config->getUnknownSectionKeys()
        );

        /* Reporting it must not drop it */
        $this->assertTrue($config->get('unusd-variable', 'warnings'));
    }

    public function testShouldReportNoUnrecognizedSectionKeysForAValidConfig(): void
    {
        $this->assertSame([], $this->config->getUnknownSectionKeys());
    }

    /**
     * `-W<key>` and `-w<key>` took any string and created the entry, so a
     * misspelled key silently turned nothing on or off.
     */
    public function testShouldReportAnUnrecognizedWarningFlag(): void
    {
        $config = $this->configFromArgv(['zephir', 'build', '-Wunusd-variable']);

        $this->assertSame(
            ['warnings' => ['unusd-variable' => 'unused-variable']],
            $config->getUnknownSectionKeys()
        );

        /* A key nothing reads must not be invented */
        $this->assertNull($config->get('unusd-variable', 'warnings'));
    }

    public function testShouldReportAnUnrecognizedOptimizationFlag(): void
    {
        $config = $this->configFromArgv(['zephir', 'build', '-fno-local-contxt-pass']);

        $this->assertSame(
            ['optimizations' => ['local-contxt-pass' => 'local-context-pass']],
            $config->getUnknownSectionKeys()
        );
    }

    public function testShouldApplyARecognizedWarningFlag(): void
    {
        $config = $this->configFromArgv(['zephir', 'build', '-Wunused-variable', '-wmissing-optimizer']);

        $this->assertFalse($config->get('unused-variable', 'warnings'));
        $this->assertTrue($config->get('missing-optimizer', 'warnings'));
        $this->assertSame([], $config->getUnknownSectionKeys());
    }

    /**
     * The generic `--<name>` branch used to `continue` past the switch that
     * handles `--quiet` and `--verbose`, so only `-q` and `-v` worked.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2728
     */
    public function testShouldApplyTheLongQuietFlag(): void
    {
        $config = $this->configFromArgv(['zephir', 'generate', '--quiet']);

        $this->assertTrue($config->get('silent'));
    }

    /**
     * The repo's own config.json sets `verbose`, so `-V` goes first: a
     * `--verbose` that is ignored then reads back false, not true.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2728
     */
    public function testShouldApplyTheLongVerboseFlag(): void
    {
        $config = $this->configFromArgv(['zephir', 'generate', '-V', '--verbose']);

        $this->assertTrue($config->get('verbose'));
    }

    /**
     * @see https://github.com/zephir-lang/zephir/issues/2728
     */
    public function testShouldLetTheLastVerbosityFlagWin(): void
    {
        $config = $this->configFromArgv(['zephir', 'generate', '--verbose', '-V']);

        $this->assertFalse($config->get('verbose'));
    }

    private function configFromArgv(array $argv): Config
    {
        $argvBackup = $_SERVER['argv'];
        $argcBackup = $_SERVER['argc'];

        $_SERVER['argv'] = $argv;
        $_SERVER['argc'] = count($argv);

        try {
            return Config::fromServer();
        } finally {
            $_SERVER['argv'] = $argvBackup;
            $_SERVER['argc'] = $argcBackup;
        }
    }

    /**
     * Test data provider.
     *
     * [
     *     'test name' => [
     *          [$key, $value, $namespace], $expected,
     *      ],
     *      ...
     * ]
     *
     * @return array
     */
    public function setConfigProvider(): array
    {
        return [
            'set with namespace' => [
                ['unused-variable', false, 'warnings'], false,
            ],
            'set without namespace' => [
                ['config', true, null], true,
            ],
            'get with namespace' => [
                ['unused-variable', true, 'warnings'], true,
            ],
            'get without namespace' => [
                ['verbose', false, null], false,
            ],
            'directive don`t have duplicates with namespace' => [
                ['ext.some_key', 'some_value', 'test'], 'some_value',
            ],
            'directive don`t have duplicates without namespace' => [
                ['test.my_setting_1', 'test', null], 'test',
            ],
        ];
    }

    /**
     * @dataProvider setConfigProvider
     *
     * @param array $test
     * @param mixed $expected
     */
    public function testShouldSetConfigParams(array $test, $expected): void
    {
        [$key, $value, $namespace] = $test;
        $this->config->set($key, $value, $namespace);

        $actual = $this->config->get($key, $namespace);

        $this->assertSame($expected, $actual);
    }

    public function defaultConfigProvider(): array
    {
        return [
            // 'test suite name' => [$namespace, $key, $expected,]
            'not existing param' => ['test.my_setting_1', 'test', null],
            'stubs path' => ['stubs', 'path', 'ide/%version%/%namespace%/'],
            'stubs run' => ['stubs', 'stubs-run-after-generate', false],
            'stubs banner' => ['stubs', 'banner', $this->stubsBanner()],
            'api path' => ['api', 'path', 'doc/%version%'],
            'warnings unused-variable' => ['warnings', 'unused-variable', true],
            'optimizations static-type-inference' => ['optimizations', 'static-type-inference', true],
            'extra indent' => ['extra', 'indent', 'spaces'],
            'namespace' => [null, 'namespace', 'stub'],
            'name' => [null, 'name', 'Test Extension'],
            'author' => [null, 'author', 'Phalcon Team and contributors'],
            'globals test_setting_1' => ['globals', 'test_setting_1', ['type' => 'bool', 'default' => true]],
            'globals db.my_setting_1' => ['globals', 'db.my_setting_1', ['type' => 'bool', 'default' => false]],
        ];
    }

    /**
     * @dataProvider defaultConfigProvider
     *
     * @param mixed  $namespace
     * @param string $key
     * @param mixed  $expected
     */
    public function testShouldGetDefaultConfigParams($namespace, string $key, $expected): void
    {
        if (Os::isWindows()) {
            $this->markTestSkipped('Warning: Strings contain different line endings!');
        }

        $actual = $this->config->get($key, $namespace);

        $this->assertSame($expected, $actual);
    }

    public function offsetConfigProvider(): array
    {
        return [
            // 'test suite name' => [$key, $expected,]
            'globals test_setting_1 with namespace' => [
                ['globals' => 'test_setting_1'], ['type' => 'bool', 'default' => true],
            ],
            'globals test_setting_1 without namespace' => [
                ['globals' => 'test_setting_1'], ['type' => 'bool', 'default' => true],
            ],
            'info header without namespace' => [
                ['requires' => 'extensions'], ['PDO', 'SPL', 'standard', 'hash', 'json'],
            ],
        ];
    }

    /**
     * @dataProvider offsetConfigProvider
     *
     * @param array $key
     * @param array $expected
     */
    public function testShouldGetWithOffsetConfigParams(array $key, array $expected): void
    {
        $actual = $this->config->offsetGet($key);

        $this->assertSame($expected, $actual);
    }

    public function testShouldUnsetConfigParams(): void
    {
        $initials = $this->config->get('test_setting_1', 'globals');

        $this->assertTrue($this->config->offsetExists('globals'));
        $this->assertSame(
            [
                'type' => 'bool',
                'default' => true,
            ],
            $initials
        );

        $this->config->offsetUnset('globals');
        $actual = $this->config->get('test_setting_1', 'globals');

        $this->assertFalse($this->config->offsetExists('globals'));
        $this->assertNull($actual);
    }

    public function testShouldGetBannerFromConfig(): void
    {
        if (Os::isWindows()) {
            $this->markTestSkipped('Warning: Strings contain different line endings!');
        }

        $this->assertSame($this->stubsBanner(), $this->config->get('banner', 'stubs'));

        unset($this->config['stubs']);
        $this->assertNull($this->config->get('banner', 'stubs'));
    }

    public function testShouldSaveConfig(): void
    {
        chdir(sys_get_temp_dir());

        $this->config->set('name', 'foo');
        $this->config->dumpToFile();

        $configJson = json_decode(file_get_contents('config.json'), true);

        $this->assertIsArray($configJson);
        $this->assertSame($configJson['name'], 'foo');

        $this->cleanTmpConfigFile();
    }
}
