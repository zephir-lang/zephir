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

use PHPUnit\Framework\TestCase;
use Psr\Log\Test\TestLogger;
use Zephir\AliasManager;
use Zephir\Backend\Backend;
use Zephir\CompilationContext;
use Zephir\Compiler;
use Zephir\Compiler\CompilerFileFactory;
use Zephir\CompilerFile;
use Zephir\Config;
use Zephir\Exception\CompilerException;
use Zephir\FileSystem\HardDisk;
use Zephir\Parser\Manager;
use Zephir\Parser\Parser;
use Zephir\Test\Fixture\Flatten\Lazy\Countdown;
use Zephir\Test\Fixture\Flatten\Lazy\Middle;
use Zephir\Test\Fixture\Flatten\Lazy\Root;
use Zephir\Test\Fixture\Flatten\Lazy\Watcher;

use function array_keys;
use function array_map;
use function extension_loaded;
use function realpath;
use function sort;

/**
 * What `extra.interface-parents` = `embed` does to the parents of an interface or a class.
 */
final class EmbeddedParentsTest extends TestCase
{
    private ?TestLogger $logger = null;

    private ?Compiler $compiler = null;

    /**
     * @throws \ReflectionException
     */
    public function testAnInterfaceLinksToTheCopyOfAUserlandParent(): void
    {
        $definition = $this->checkInterface([Root::class])->getClassDefinition();
        $copy       = $this->compiler->getEmbeddedInterface(Root::class);

        $this->assertNotNull($copy);
        $this->assertSame([Root::class => $copy], $definition->getImplementedInterfaceDefinitions());
        $this->assertSame([Root::class], $definition->getImplementedInterfaces());
        $this->assertSame([], $definition->getFlattenParentInterfaces());
        $this->assertFalse($this->logger->hasWarningRecords());
    }

    /**
     * @throws \ReflectionException
     */
    public function testTheInterfaceKeepsItsOwnCopyOfTheMethodsButNotTheConstants(): void
    {
        $definition = $this->checkInterface([Root::class])->getClassDefinition();

        $this->assertSame(['root'], array_keys($definition->getMethods()));
        $this->assertTrue($definition->getMethod('root')->isFlattened());
        $this->assertSame([], $definition->getConstants());
        $this->assertSame(['ROOT'], array_keys($this->compiler->getEmbeddedInterface(Root::class)->getConstants()));
    }

    /**
     * @throws \ReflectionException
     */
    public function testTheInterfaceCopiesTheMethodsOfEveryUserlandAncestor(): void
    {
        $definition = $this->checkInterface([Middle::class])->getClassDefinition();

        $this->assertSame(['middle', 'root'], $this->sorted(array_keys($definition->getMethods())));
        $this->assertSame([], $definition->getConstants());
        $this->assertSame([Middle::class], array_keys($definition->getImplementedInterfaceDefinitions()));
        $this->assertNotNull($this->compiler->getEmbeddedInterface(Root::class));
        $this->assertNotNull($this->compiler->getEmbeddedInterface(Middle::class));
    }

    /**
     * @throws \ReflectionException
     */
    public function testTheCopyCarriesTheInternalGrandparent(): void
    {
        $definition = $this->checkInterface([Countdown::class])->getClassDefinition();
        $copy       = $this->compiler->getEmbeddedInterface(Countdown::class);

        $this->assertSame([Countdown::class], $definition->getImplementedInterfaces());
        $this->assertSame(['Countable'], $copy->getImplementedInterfaces());
    }

    /**
     * @throws \ReflectionException
     */
    public function testAnInternalParentIsLinkedByNameAndNothingIsEmbedded(): void
    {
        $definition = $this->checkInterface(['Countable'])->getClassDefinition();

        $this->assertSame(['Countable'], array_keys($definition->getImplementedInterfaceDefinitions()));
        $this->assertTrue($definition->getImplementedInterfaceDefinitions()['Countable']->isBundled());
        $this->assertNull($this->compiler->getEmbeddedInterface('Countable'));
        $this->assertSame([], $definition->getMethods());
        $this->assertFalse($this->logger->hasWarningRecords());
    }

    /**
     * @throws \ReflectionException
     */
    public function testAnExcludedParentIsFlattenedWithItsConstants(): void
    {
        $definition = $this->checkInterface([Middle::class], [Middle::class])->getClassDefinition();

        $this->assertSame([Middle::class], $definition->getFlattenParentInterfaces());
        $this->assertSame(['middle', 'root'], $this->sorted(array_keys($definition->getMethods())));
        $this->assertSame(['MIDDLE', 'ROOT'], $this->sorted(array_keys($definition->getConstants())));
        $this->assertNull($this->compiler->getEmbeddedInterface(Middle::class));
        $this->assertNull($this->compiler->getEmbeddedInterface(Root::class));
    }

    /**
     * @throws \ReflectionException
     */
    public function testTheInterfaceCopiesTheMethodsOfAParentTheExtensionItselfProvides(): void
    {
        $definition = $this->checkInterface([Watcher::class], [], [], 'embed', [], 'spl')->getClassDefinition();

        $this->assertSame(['update', 'watch'], $this->sorted(array_keys($definition->getMethods())));
        $this->assertSame([Watcher::class], array_keys($definition->getImplementedInterfaceDefinitions()));
        $this->assertNotNull($this->compiler->getEmbeddedInterface('SplObserver'));
        $this->assertFalse($this->logger->hasWarningRecords());
    }

    /**
     * @throws \ReflectionException
     */
    public function testAnExcludedParentKeepsNoInternalAncestorTheExtensionItselfProvides(): void
    {
        $definition = $this->checkInterface([Watcher::class], [Watcher::class], [], 'embed', [], 'spl')
            ->getClassDefinition();

        $this->assertSame(['update', 'watch'], $this->sorted(array_keys($definition->getMethods())));
        $this->assertSame([Watcher::class], $definition->getImplementedInterfaces());
    }

    /**
     * @throws \ReflectionException
     */
    public function testFlatteningCopiesAParentTheExtensionItselfProvides(): void
    {
        $definition = $this->checkInterface(['SplObserver'], [], [], 'flatten', [], 'spl')->getClassDefinition();

        $this->assertSame(['SplObserver'], $definition->getFlattenParentInterfaces());
        $this->assertSame(['update'], array_keys($definition->getMethods()));
    }

    /**
     * @throws \ReflectionException
     */
    public function testAnInternalParentFromAnExtensionHasToBeRequired(): void
    {
        if (!extension_loaded('psr')) {
            $this->markTestSkipped('The psr extension is not loaded');
        }

        $this->checkInterface(['Psr\\Log\\LoggerInterface']);

        $this->assertTrue($this->logger->hasWarningThatContains(
            'is provided by the extension "psr", which is not listed in requires.extensions'
        ));
    }

    /**
     * @throws \ReflectionException
     */
    public function testNoWarningWhenTheExtensionIsRequired(): void
    {
        if (!extension_loaded('psr')) {
            $this->markTestSkipped('The psr extension is not loaded');
        }

        $this->checkInterface(['Psr\\Log\\LoggerInterface'], [], ['Psr']);

        $this->assertFalse($this->logger->hasWarningRecords());
    }

    /**
     * @throws \ReflectionException
     */
    public function testListingTheExtensionAsOptionalDoesNotSilenceTheWarning(): void
    {
        if (!extension_loaded('psr')) {
            $this->markTestSkipped('The psr extension is not loaded');
        }

        $this->checkInterface(['Psr\\Log\\LoggerInterface'], [], [], 'embed', ['psr']);

        $this->assertTrue($this->logger->hasWarningThatContains(
            'is provided by the extension "psr", which is not listed in requires.extensions'
        ));
    }

    /**
     * @throws \ReflectionException
     */
    public function testNoWarningForAParentABundledExtensionProvides(): void
    {
        $this->checkInterface(['Countable', 'JsonSerializable', 'Stringable']);

        $this->assertFalse($this->logger->hasWarningRecords());
    }

    /**
     * @throws \ReflectionException
     */
    public function testTheProviderIsNotCheckedWithoutEmbedding(): void
    {
        if (!extension_loaded('psr')) {
            $this->markTestSkipped('The psr extension is not loaded');
        }

        $this->checkInterface(['Psr\\Log\\LoggerInterface'], [], [], 'none');

        $this->assertFalse($this->logger->hasWarningRecords());
    }

    /**
     * @throws \ReflectionException
     */
    public function testAClassCannotImplementAnExcludedParent(): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage(
            'Class "myNamespace\MyClass" cannot implement "' . Root::class
            . '": the interface is on the extra.interface-parents-exclude list'
        );

        $this->checkClass([Root::class], [Root::class]);
    }

    /**
     * @throws \ReflectionException
     */
    public function testAClassLinksToTheCopyOfAUserlandInterface(): void
    {
        $definition = $this->checkClass([Middle::class])->getClassDefinition();

        $this->assertSame([Middle::class], array_keys($definition->getImplementedInterfaceDefinitions()));
        $this->assertSame(
            $this->compiler->getEmbeddedInterface(Middle::class),
            $definition->getImplementedInterfaceDefinitions()[Middle::class]
        );
        $this->assertSame([], $definition->getMethods());
    }

    /**
     * @param list<string> $parents
     * @param list<string> $exclude
     * @param list<string> $requires
     * @param list<string> $optional
     *
     * @throws \ReflectionException
     */
    private function checkInterface(
        array $parents,
        array $exclude = [],
        array $requires = [],
        string $mode = 'embed',
        array $optional = [],
        string $namespace = 'myext'
    ): CompilerFile {
        $file = $this->createFile($exclude, $requires, $mode, $optional, $namespace);

        $file->preCompileInterface(
            'myNamespace',
            [
                'name'       => 'MyInterface',
                'extends'    => array_map(static fn (string $parent): array => ['value' => '\\' . $parent], $parents),
                'definition' => ['constants' => [], 'methods' => []],
            ],
            null
        );
        $file->checkDependencies($this->compiler);

        return $file;
    }

    /**
     * @param list<string> $implements
     * @param list<string> $exclude
     *
     * @throws \ReflectionException
     */
    private function checkClass(array $implements, array $exclude = []): CompilerFile
    {
        $file    = $this->createFile($exclude, [], 'embed');
        $context = new CompilationContext();

        $context->compiler = $this->compiler;

        $file->preCompileClass(
            $context,
            'myNamespace',
            [
                'type'       => 'class',
                'name'       => 'MyClass',
                'implements' => array_map(static fn (string $name): array => ['value' => '\\' . $name], $implements),
                'definition' => ['constants' => [], 'methods' => []],
            ]
        );
        $file->checkDependencies($this->compiler);

        return $file;
    }

    /**
     * @param list<string> $exclude
     * @param list<string> $requires
     */
    private function createFile(
        array $exclude,
        array $requires,
        string $mode,
        array $optional = [],
        string $namespace = 'myext'
    ): CompilerFile {
        $this->logger = new TestLogger();
        $config       = new Config();
        $config->set('namespace', $namespace);
        $config->set('interface-parents', $mode, 'extra');
        $config->set('interface-parents-exclude', $exclude, 'extra');
        $config->set('extensions', $requires, 'requires');
        $config->set('optional-extensions', $optional, 'requires');
        $disk           = new HardDisk(realpath('..') . '/tests/output');
        $this->compiler = new Compiler(
            $config,
            new Backend($config, 'kernel', 'templates'),
            new Manager(new Parser()),
            $disk,
            new CompilerFileFactory($config, $disk, $this->logger)
        );

        $file = new CompilerFile($config, new AliasManager(), $disk);
        $file->setClassName('MyInterface');
        $file->setFilePath('MyInterface.zep');
        $file->setLogger($this->logger);

        return $file;
    }

    /**
     * @param list<string> $values
     *
     * @return list<string>
     */
    private function sorted(array $values): array
    {
        sort($values);

        return $values;
    }
}
