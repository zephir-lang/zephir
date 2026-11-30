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

namespace Zephir\Test\CompilerFile;

use FilesystemIterator;
use PHPUnit\Framework\TestCase;
use Psr\Log\Test\TestLogger;
use RecursiveDirectoryIterator;
use RecursiveIteratorIterator;
use Zephir\Backend\Backend;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\DefinitionRuntime;
use Zephir\Compiler;
use Zephir\CompilerFile;
use Zephir\CompilerFileAnonymous;
use Zephir\Compiler\CompilerFileFactory;
use Zephir\Config;
use Zephir\Exception\CompilerException;
use Zephir\FileSystem\HardDisk;
use Zephir\Os;
use Zephir\Parser\Manager;
use Zephir\Parser\Parser;
use Zephir\Test\Fixture\Flatten\Lazy\Countdown;
use Zephir\Test\Fixture\Flatten\Other;
use Zephir\Test\Fixture\Flatten\Traits\Marker;

use function array_keys;
use function chdir;
use function class_exists;
use function file_put_contents;
use function getcwd;
use function interface_exists;
use function is_dir;
use function mkdir;
use function realpath;
use function rmdir;
use function strrpos;
use function strtolower;
use function substr;
use function sys_get_temp_dir;
use function trait_exists;
use function uniqid;
use function unlink;

/**
 * What the dependency check of a compiled class resolves: its `use` statements,
 * the class it extends, the interfaces it implements and the traits it uses.
 */
final class CheckClassDependenciesTest extends TestCase
{
    private ?TestLogger $logger = null;

    private ?Compiler $compiler = null;

    private ?CompilerFileFactory $factory = null;

    private ?Config $config = null;

    private string $originalCwd = '';

    private string $directory = '';

    protected function setUp(): void
    {
        if (Os::isWindows()) {
            $this->markTestSkipped('The check reads sources from a temporary project.');
        }

        $this->originalCwd = getcwd();
        $this->directory   = sys_get_temp_dir() . '/zephir_check_class_dependencies_' . uniqid('', true);

        mkdir($this->directory . '/stub', 0755, true);
        file_put_contents($this->directory . '/config.json', '{"namespace": "stub"}');
        chdir($this->directory);

        $this->logger  = new TestLogger();
        $this->config  = new Config();
        $disk          = new HardDisk($this->directory . '/.zephir');
        $this->factory = new CompilerFileFactory($this->config, $disk, $this->logger);
        $disk->initialize();
        $disk->makeDirectory('.');

        $this->compiler = new Compiler(
            $this->config,
            new Backend($this->config, realpath($this->originalCwd) . '/kernel', realpath($this->originalCwd) . '/templates'),
            new Manager(new Parser()),
            $disk,
            $this->factory
        );
    }

    protected function tearDown(): void
    {
        chdir($this->originalCwd);

        if (!is_dir($this->directory)) {
            return;
        }

        $iterator = new RecursiveIteratorIterator(
            new RecursiveDirectoryIterator($this->directory, FilesystemIterator::SKIP_DOTS),
            RecursiveIteratorIterator::CHILD_FIRST
        );

        foreach ($iterator as $file) {
            $file->isDir() ? rmdir($file->getRealPath()) : unlink($file->getRealPath());
        }

        rmdir($this->directory);
    }

    public function testAnExistingUseStatementIsNotWarnedAbout(): void
    {
        $this->precompile('Stub\\Base', 'class Base {}');
        $file = $this->precompile('Stub\\Child', "use Countable;\nuse Stub\\Base;\n\nclass Child {}");

        $file->checkDependencies($this->compiler);

        $this->assertFalse($this->logger->hasWarningRecords());
    }

    public function testAUseStatementNamingALoadedPhpClassInterfaceOrTraitIsNotWarnedAbout(): void
    {
        $this->assertTrue(class_exists(Other::class));
        $this->assertTrue(interface_exists(Countdown::class));
        $this->assertTrue(trait_exists(Marker::class));

        $file = $this->precompile(
            'Stub\\Child',
            "use " . Other::class . ";\nuse " . Countdown::class . ";\nuse " . Marker::class . ";\n\nclass Child {}"
        );

        $file->checkDependencies($this->compiler);

        $this->assertFalse($this->logger->hasWarningRecords());
    }

    public function testAUseStatementNamingAnOptionalInterfaceIsNotWarnedAbout(): void
    {
        $this->config->set('optional-interfaces', ['Missing\\Thing'], 'extra');

        $file = $this->precompile('Stub\\Child', "use Missing\\Thing;\n\nclass Child {}");

        $file->checkDependencies($this->compiler);

        $this->assertFalse($this->logger->hasWarningRecords());
    }

    public function testAMissingUseStatementIsWarnedAbout(): void
    {
        $file = $this->precompile('Stub\\Child', "use Missing\\Thing;\n\nclass Child {}");

        $file->checkDependencies($this->compiler);

        $this->assertTrue($this->logger->hasWarning(
            'Class or interface "Missing\\Thing" used in `use` statement does not exist at compile time'
        ));
    }

    public function testAClassOfTheExtensionIsExtended(): void
    {
        $base  = $this->precompile('Stub\\Base', 'class Base {}');
        $child = $this->precompile('Stub\\Child', 'class Child extends Base {}');

        $child->checkDependencies($this->compiler);

        $this->assertSame($base->getClassDefinition(), $child->getClassDefinition()->getExtendsClassDefinition());
        $this->assertFalse($this->logger->hasWarningRecords());
    }

    public function testABundledClassIsExtended(): void
    {
        $child = $this->precompile('Stub\\Child', 'class Child extends \\Exception {}');

        $child->checkDependencies($this->compiler);

        $definition = $child->getClassDefinition()->getExtendsClassDefinition();

        $this->assertInstanceOf(Definition::class, $definition);
        $this->assertSame('\\Exception', $definition->getCompleteName());
        $this->assertFalse($this->logger->hasWarningRecords());
    }

    public function testAClassThatCannotBeFoundIsWarnedAboutWhenExtended(): void
    {
        $child = $this->precompile('Stub\\Child', 'class Child extends \\Missing\\Base {}');

        $child->checkDependencies($this->compiler);

        $this->assertInstanceOf(DefinitionRuntime::class, $child->getClassDefinition()->getExtendsClassDefinition());
        $this->assertTrue($this->logger->hasWarning(
            'Cannot locate class "Missing\\Base" when extending class "Stub\\Child"'
        ));
    }

    public function testAnInterfaceOfTheExtensionIsImplemented(): void
    {
        $contract = $this->precompile('Stub\\Contract', 'interface Contract {}');
        $child    = $this->precompile('Stub\\Child', 'class Child implements Contract {}');

        $child->checkDependencies($this->compiler);

        $this->assertSame(
            ['Stub\\Contract' => $contract->getClassDefinition()],
            $child->getClassDefinition()->getImplementedInterfaceDefinitions()
        );
    }

    public function testABundledInterfaceIsImplemented(): void
    {
        $child = $this->precompile('Stub\\Child', 'class Child implements \\Countable {}');

        $child->checkDependencies($this->compiler);

        $this->assertSame(
            ['Countable'],
            array_keys($child->getClassDefinition()->getImplementedInterfaceDefinitions())
        );
        $this->assertFalse($this->logger->hasWarningRecords());
    }

    public function testNoInterfaceDefinitionIsSetWithoutInterfaces(): void
    {
        $child = $this->precompile('Stub\\Child', 'class Child {}');

        $child->checkDependencies($this->compiler);

        $this->assertSame([], $child->getClassDefinition()->getImplementedInterfaceDefinitions());
    }

    public function testAnInterfaceThatCannotBeFoundIsWarnedAboutAndTheExtendedClassBecomesRuntime(): void
    {
        $this->precompile('Stub\\Base', 'class Base {}');
        $child = $this->precompile('Stub\\Child', 'class Child extends Base implements \\Missing\\Contract {}');

        $child->checkDependencies($this->compiler);

        $this->assertInstanceOf(DefinitionRuntime::class, $child->getClassDefinition()->getExtendsClassDefinition());
        $this->assertTrue($this->logger->hasWarning(
            'Cannot locate class "Missing\\Contract" when extending interface "Stub\\Child"'
        ));
    }

    public function testATraitOfTheExtensionIsUsed(): void
    {
        $trait = $this->precompile('Stub\\Helper', 'trait Helper {}');
        $child = $this->precompile('Stub\\Child', "class Child\n{\n    use Helper;\n}");

        $child->checkDependencies($this->compiler);

        $this->assertSame(['stub\\helper' => $trait->getClassDefinition()], $child->getClassDefinition()->getUsedTraitDefinitions());
    }

    public function testNoTraitDefinitionIsSetWithoutTraits(): void
    {
        $child = $this->precompile('Stub\\Child', 'class Child {}');

        $child->checkDependencies($this->compiler);

        $this->assertSame([], $child->getClassDefinition()->getUsedTraitDefinitions());
    }

    public function testAClassCannotBeUsedAsATrait(): void
    {
        $this->precompile('Stub\\Base', 'class Base {}');
        $child = $this->precompile('Stub\\Child', "class Child\n{\n    use Base;\n}");

        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('"Stub\\Base" cannot be used as a trait on "Stub\\Child": it is a class');

        $child->checkDependencies($this->compiler);
    }

    public function testAnInterfaceCannotBeUsedAsATrait(): void
    {
        $this->precompile('Stub\\Contract', 'interface Contract {}');
        $child = $this->precompile('Stub\\Child', "class Child\n{\n    use Contract;\n}");

        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('"Stub\\Contract" cannot be used as a trait on "Stub\\Child": it is an interface');

        $child->checkDependencies($this->compiler);
    }

    public function testATraitThatCannotBeFoundIsAnError(): void
    {
        $child = $this->precompile('Stub\\Child', "class Child\n{\n    use Missing;\n}");

        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('Cannot locate trait "Stub\\Missing" when processing `use` on "Stub\\Child"');

        $child->checkDependencies($this->compiler);
    }

    /**
     * Writes the source into the project, pre-compiles it and registers its definition.
     */
    private function precompile(string $fqcn, string $body): CompilerFile
    {
        $relative = 'stub/' . strtolower(substr($fqcn, strrpos($fqcn, '\\') + 1)) . '.zep';

        file_put_contents($this->directory . '/' . $relative, $this->withNamespace($body));

        /** @var CompilerFile $file */
        $file = $this->factory->create($fqcn, $relative);
        $file->preCompile($this->compiler);

        $definition = $file->getClassDefinition();
        $this->compiler->addClassDefinition(new CompilerFileAnonymous($definition, $this->config), $definition);

        return $file;
    }

    /**
     * Puts the namespace in front of the `use` statements and the declaration of the source.
     */
    private function withNamespace(string $body): string
    {
        return "namespace Stub;\n\n" . $body . "\n";
    }
}
