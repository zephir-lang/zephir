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

namespace Zephir\Test\Class\Definition\Embedding;

use PHPUnit\Framework\TestCase;
use Psr\Log\NullLogger;
use Zephir\Backend\Backend;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\Embedding\EmbedPolicy;
use Zephir\Class\Definition\Embedding\InterfaceEmbedder;
use Zephir\Compiler;
use Zephir\Compiler\CompilerFileFactory;
use Zephir\Config;
use Zephir\Exception\CompilerException;
use Zephir\FileSystem\HardDisk;
use Zephir\Parser\Manager;
use Zephir\Parser\Parser;
use Zephir\Test\Fixture\Flatten\Lazy\ByReference;
use Zephir\Test\Fixture\Flatten\Lazy\ByReferenceReturn;
use Zephir\Test\Fixture\Flatten\Lazy\Countdown;
use Zephir\Test\Fixture\Flatten\Lazy\Middle;
use Zephir\Test\Fixture\Flatten\Lazy\Root;
use Zephir\Test\Fixture\Flatten\Lazy\Watcher;

use function array_keys;
use function realpath;
use function sort;

final class InterfaceEmbedderTest extends TestCase
{
    private Compiler $compiler;

    private InterfaceEmbedder $embedder;

    /**
     * @throws \ReflectionException
     */
    public function testBuildsTheCopyInANamespaceOfTheExtension(): void
    {
        $definition = $this->embed(Root::class);

        $this->assertTrue($definition->isInterface());
        $this->assertTrue($definition->isEmbedded());
        $this->assertSame(Root::class, $definition->getEmbeddedName());
        $this->assertSame('myext\\Embedded\\Zephir\\Test\\Fixture\\Flatten\\Lazy', $definition->getNamespace());
        $this->assertSame('Root', $definition->getName());
        $this->assertSame(
            'myext_embedded_zephir_test_fixture_flatten_lazy_root_ce',
            $definition->getClassEntry()
        );
    }

    /**
     * @throws \ReflectionException
     */
    public function testCopiesTheMethodsAndConstantsWithTheirRealSignatures(): void
    {
        $definition = $this->embed(Root::class);

        $this->assertSame(['root'], array_keys($definition->getMethods()));
        $this->assertTrue($definition->getMethod('root')->isFlattened());
        $this->assertFalse($definition->getMethod('root')->isVoid());
        $this->assertSame(1, $definition->getMethod('root')->getNumberOfRequiredParameters());
        $this->assertSame(['ROOT'], array_keys($definition->getConstants()));
    }

    /**
     * @throws \ReflectionException
     */
    public function testRegistersTheCopyWithTheCompiler(): void
    {
        $definition = $this->embed(Root::class);

        $this->assertSame($definition, $this->compiler->getEmbeddedInterface(Root::class));
        $this->assertSame($definition, $this->compiler->getEmbeddedInterface('\\' . Root::class));
        $this->assertNull($this->compiler->getEmbeddedInterface(Middle::class));
    }

    /**
     * @throws \ReflectionException
     */
    public function testEmbedsACopyOnce(): void
    {
        $first = $this->embed(Root::class);

        $this->assertSame($first, $this->embedder->embed('\\' . Root::class));
    }

    /**
     * @throws \ReflectionException
     */
    public function testNamesTheCopyAsTheSourceWritesIt(): void
    {
        $name       = '\\zephir\\test\\fixture\\flatten\\lazy\\ROOT';
        $definition = $this->embed($name);

        $this->assertSame('zephir\\test\\fixture\\flatten\\lazy\\ROOT', $definition->getEmbeddedName());
        $this->assertSame('ROOT', $definition->getName());
    }

    /**
     * @throws \ReflectionException
     */
    public function testEmbedsTheUserlandParentsFirstAndKeepsEachOneToItsOwnMembers(): void
    {
        $middle = $this->embed(Middle::class);
        $root   = $this->compiler->getEmbeddedInterface(Root::class);

        $this->assertNotNull($root);
        $this->assertSame(['middle'], array_keys($middle->getMethods()));
        $this->assertSame(['MIDDLE'], array_keys($middle->getConstants()));
        $this->assertSame(['root'], array_keys($root->getMethods()));
        $this->assertSame(['ROOT'], array_keys($root->getConstants()));
        $this->assertSame([Root::class], $middle->getImplementedInterfaces());
        $this->assertSame([Root::class => $root], $middle->getImplementedInterfaceDefinitions());
        $this->assertSame([], $root->getImplementedInterfaces());
    }

    /**
     * @throws \ReflectionException
     */
    public function testKeepsAnInternalParentAsItIs(): void
    {
        $definition = $this->embed(Countdown::class);

        $this->assertSame(['Countable'], $definition->getImplementedInterfaces());
        $this->assertTrue($definition->getImplementedInterfaceDefinitions()['Countable']->isBundled());
        $this->assertSame(['label'], array_keys($definition->getMethods()));
    }

    /**
     * @throws \ReflectionException
     */
    public function testEmbedsAParentTheExtensionItselfProvides(): void
    {
        $definition = $this->embed(Watcher::class, [], 'spl');
        $copy       = $definition->getImplementedInterfaceDefinitions()['SplObserver'];

        $this->assertTrue($copy->isEmbedded());
        $this->assertFalse($copy->isBundled());
        $this->assertNotNull($this->compiler->getEmbeddedInterface('SplObserver'));
    }

    /**
     * @throws \ReflectionException
     */
    public function testFlattensAnExcludedParentTheExtensionItselfProvides(): void
    {
        $definition = $this->embed(Watcher::class, ['SplObserver'], 'spl');

        $this->assertSame(['update', 'watch'], $this->sorted(array_keys($definition->getMethods())));
        $this->assertSame([], $definition->getImplementedInterfaces());
        $this->assertNull($this->compiler->getEmbeddedInterface('SplObserver'));
    }

    /**
     * @throws \ReflectionException
     */
    public function testLinksAParentAnotherExtensionProvides(): void
    {
        $definition = $this->embed(Watcher::class);

        $this->assertTrue($definition->getImplementedInterfaceDefinitions()['SplObserver']->isBundled());
        $this->assertNull($this->compiler->getEmbeddedInterface('SplObserver'));
    }

    /**
     * @throws \ReflectionException
     */
    public function testFlattensAParentOnTheExclusionList(): void
    {
        $definition = $this->embed(Middle::class, [Root::class]);

        $this->assertNull($this->compiler->getEmbeddedInterface(Root::class));
        $this->assertSame([], $definition->getImplementedInterfaces());
        $this->assertSame(['middle', 'root'], $this->sorted(array_keys($definition->getMethods())));
        $this->assertSame(['MIDDLE', 'ROOT'], $this->sorted(array_keys($definition->getConstants())));
        $this->assertTrue($definition->getMethod('root')->isFlattened());
    }

    /**
     * @throws \ReflectionException
     */
    public function testRejectsAByReferenceParameterNamingTheMethod(): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage(
            'Cannot embed interface ' . ByReference::class . ': ' . ByReference::class
            . '::change() takes $items by reference, which Zephir cannot declare'
        );

        $this->embed(ByReference::class);
    }

    /**
     * @throws \ReflectionException
     */
    public function testRejectsAByReferenceReturnNamingTheMethod(): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage(ByReferenceReturn::class . '::items() returns by reference');

        $this->embed(ByReferenceReturn::class);
    }

    /**
     * @param list<string> $exclude
     *
     * @throws \ReflectionException
     */
    private function embed(string $name, array $exclude = [], string $namespace = 'myext'): \Zephir\Class\Definition\Definition
    {
        $config = new Config();
        $config->set('namespace', $namespace);
        $config->set('interface-parents', 'embed', 'extra');
        $config->set('interface-parents-exclude', $exclude, 'extra');
        $disk = new HardDisk(realpath('..') . '/tests/output');

        $this->compiler = new Compiler(
            $config,
            new Backend($config, 'kernel', 'templates'),
            new Manager(new Parser()),
            $disk,
            new CompilerFileFactory($config, $disk, new NullLogger())
        );

        $this->embedder = new InterfaceEmbedder($this->compiler, new EmbedPolicy($config));

        return $this->embedder->embed($name);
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
