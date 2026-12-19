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
use Zephir\Parser\Php\PhpParser;

use function dirname;
use function file_get_contents;
use function file_put_contents;
use function function_exists;
use function is_array;
use function is_dir;
use function mkdir;
use function putenv;
use function sprintf;
use function strtolower;
use function zephir_parse_file;

/**
 * A property shortcut takes a visibility, such as `protected get`, and the
 * accessor it makes has that visibility, exactly as a hand-written method.
 * Without one, the accessor stays public.
 *
 * The pure-PHP parser is forced until an ext-zephir_parser release parses
 * the syntax; testExtensionParserAgrees covers the extension once it does.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2872
 */
final class Issue2872Test extends TestCase
{
    use RunsZephirCommands;

    private const HOLDER = <<<'ZEP'
        namespace Probe;

        class Holder
        {
            protected config { protected get, protected set };

            protected name { get, protected set };

            private secret { private get };

            protected int count = 0 { protected get };

            /** @var string */
            protected label = "" { public get };
        }
        ZEP;

    protected function setUp(): void
    {
        $this->setUpZephirRunner();
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
        putenv('ZEPHIR_FORCE_PHP_PARSER');
    }

    public function testProtectedGetterAndSetterAreProtected(): void
    {
        $stub = $this->stubFor('Holder', self::HOLDER);

        $this->assertStringContainsString('protected function getConfig()', $stub);
        $this->assertStringContainsString('protected function setConfig($config)', $stub);
    }

    public function testShortcutWithoutVisibilityStaysPublic(): void
    {
        $stub = $this->stubFor('Holder', self::HOLDER);

        $this->assertStringContainsString('public function getName()', $stub);
        $this->assertStringContainsString('protected function setName($name)', $stub);
    }

    public function testPrivateGetterIsPrivate(): void
    {
        $stub = $this->stubFor('Holder', self::HOLDER);

        $this->assertStringContainsString('private function getSecret()', $stub);
    }

    public function testProtectedGetterKeepsItsReturnType(): void
    {
        $stub = $this->stubFor('Holder', self::HOLDER);

        $this->assertStringContainsString('protected function getCount(): int', $stub);
    }

    public function testExplicitPublicGetterIsPublic(): void
    {
        $stub = $this->stubFor('Holder', self::HOLDER);

        $this->assertStringContainsString('public function getLabel(): string', $stub);
    }

    public function testFunctionEntriesCarryTheVisibility(): void
    {
        $header = (string) file_get_contents($this->generateProject('Holder', self::HOLDER) . '/ext/probe/holder.zep.h');

        $this->assertStringContainsString('PHP_ME(Probe_Holder, getConfig, arginfo_probe_holder_getconfig, ZEND_ACC_PROTECTED)', $header);
        $this->assertStringContainsString('PHP_ME(Probe_Holder, setName, arginfo_probe_holder_setname, ZEND_ACC_PROTECTED)', $header);
        $this->assertStringContainsString('PHP_ME(Probe_Holder, getSecret, arginfo_probe_holder_getsecret, ZEND_ACC_PRIVATE)', $header);
        $this->assertStringContainsString('PHP_ME(Probe_Holder, getName, arginfo_probe_holder_getname, ZEND_ACC_PUBLIC)', $header);
    }

    public function testNonPublicToStringIsACompileError(): void
    {
        $result = $this->generateFailing('Named', <<<'ZEP'
            namespace Probe;

            class Named
            {
                protected name = "" { protected toString };
            }
            ZEP);

        // PHP's own text, from zend_check_magic_method_public().
        $this->assertStringContainsString(
            'The magic method Probe\Named::__toString() must have public visibility',
            $result['stdout'] . $result['stderr']
        );
    }

    public function testPublicToStringCompiles(): void
    {
        $stub = $this->stubFor('Named', <<<'ZEP'
            namespace Probe;

            class Named
            {
                protected name = "" { public toString };
            }
            ZEP);

        $this->assertStringContainsString('public function __toString(): string', $stub);
    }

    public function testTraitShortcutTypeResolvesInTheTraitFile(): void
    {
        // PHP resolves a trait method's names in the trait's file, whichever
        // class uses it, so `Collaborator` is Probe\Traits\Collaborator.
        $projectDir = $this->generateProject('User', <<<'ZEP'
            namespace Probe;

            use Probe\Traits\HoldsThing;

            class User
            {
                use HoldsThing;
            }
            ZEP, true, [
            'traits/collaborator.zep' => "namespace Probe\\Traits;\n\nclass Collaborator\n{\n}",
            'traits/holdsthing.zep'   => <<<'ZEP'
                namespace Probe\Traits;

                trait HoldsThing
                {
                    protected <Collaborator> thing { get, protected set };
                }
                ZEP,
        ]);
        $header = (string) file_get_contents($projectDir . '/ext/probe/user.zep.h');

        $this->assertStringContainsString(
            'ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_probe_user_getthing, 0, 0, Probe\\\\Traits\\\\Collaborator, 0)',
            $header
        );
        $this->assertStringContainsString('ZEND_ARG_OBJ_INFO(0, thing, Probe\\\\Traits\\\\Collaborator, 0)', $header);
    }

    public function testExtensionParserAgrees(): void
    {
        if (!$this->extensionParsesShortcutVisibility()) {
            $this->markTestSkipped('Needs an ext-zephir_parser that parses a visibility on a property shortcut.');
        }

        $this->assertSame(
            (new PhpParser())->parse(self::HOLDER, 'holder.zep'),
            zephir_parse_file(self::HOLDER, 'holder.zep')
        );

        $fromExtension = (string) file_get_contents(
            $this->generateProject('Holder', self::HOLDER, false) . '/ext/probe/holder.zep.h'
        );
        $fromPurePhp   = (string) file_get_contents(
            $this->generateProject('Holder', self::HOLDER) . '/ext/probe/holder.zep.h'
        );

        $this->assertSame($fromPurePhp, $fromExtension);
    }

    /**
     * Runs `zephir generate` + `zephir stubs` and returns the class's stub.
     */
    private function stubFor(string $className, string $source): string
    {
        $projectDir = $this->generateProject($className, $source);

        $result = $this->runZephir('stubs --no-ansi', $projectDir);
        $this->assertSame(0, $result['exitCode'], $result['stderr']);

        $stubFile = sprintf('%s/ide/0.0.1/Probe/%s.php', $projectDir, $className);
        $this->assertFileExists($stubFile);

        return (string) file_get_contents($stubFile);
    }

    /**
     * @param array<string, string> $otherFiles more sources by path relative to the namespace directory
     */
    private function generateProject(
        string $className,
        string $source,
        bool $forcePhpParser = true,
        array $otherFiles = []
    ): string {
        $result = $this->generate($className, $source, $forcePhpParser, $otherFiles);
        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);

        return $this->outputDir() . '/probe';
    }

    /**
     * @return array{exitCode: int, stdout: string, stderr: string}
     */
    private function generateFailing(string $className, string $source): array
    {
        $result = $this->generate($className, $source, true);
        $this->assertNotSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);

        return $result;
    }

    /**
     * @return array{exitCode: int, stdout: string, stderr: string}
     */
    private function generate(string $className, string $source, bool $forcePhpParser, array $otherFiles = []): array
    {
        putenv($forcePhpParser ? 'ZEPHIR_FORCE_PHP_PARSER=1' : 'ZEPHIR_FORCE_PHP_PARSER');

        $projectDir = $this->outputDir() . '/probe';
        $this->removePath($projectDir);
        $this->cleanupPath($projectDir);

        $this->assertSame(0, $this->runZephir('init probe', $this->outputDir())['exitCode']);
        file_put_contents($projectDir . '/probe/' . strtolower($className) . '.zep', $source . "\n");
        foreach ($otherFiles as $path => $otherSource) {
            if (!is_dir(dirname($projectDir . '/probe/' . $path))) {
                mkdir(dirname($projectDir . '/probe/' . $path), 0777, true);
            }

            file_put_contents($projectDir . '/probe/' . $path, $otherSource . "\n");
        }

        return $this->runZephir('generate --no-ansi', $projectDir);
    }

    private function extensionParsesShortcutVisibility(): bool
    {
        if (!function_exists('zephir_parse_file')) {
            return false;
        }

        $ir = zephir_parse_file('class X { protected a { protected get }; }', '(eval code)');

        return is_array($ir) && 'error' !== ($ir['type'] ?? $ir[0]['type'] ?? null);
    }
}
