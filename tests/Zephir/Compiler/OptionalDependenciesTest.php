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

namespace Zephir\Test\Compiler;

use PHPUnit\Framework\TestCase;
use Psr\Log\NullLogger;
use ReflectionMethod;
use Zephir\Backend\Backend;
use Zephir\Class\Definition\Definition;
use Zephir\Compiler;
use Zephir\Compiler\CompilerFileFactory;
use Zephir\Config;
use Zephir\FileSystem\HardDisk;
use Zephir\Parser\Manager;
use Zephir\Parser\Parser;

use function realpath;

/**
 * The extensions `requires.optional-extensions` lists start before the extension, when they are loaded.
 */
final class OptionalDependenciesTest extends TestCase
{
    public function testEveryListedExtensionIsAnOptionalModuleDependency(): void
    {
        $this->assertSame(
            ['ZEND_MOD_OPTIONAL("psr")', 'ZEND_MOD_OPTIONAL("phalcon")'],
            $this->getDependencies(['psr', 'Phalcon'])
        );
    }

    public function testItIsListedOnce(): void
    {
        $this->assertSame(['ZEND_MOD_OPTIONAL("phalcon")'], $this->getDependencies(['phalcon', 'PHALCON']));
    }

    public function testNothingIsListedByDefault(): void
    {
        $this->assertSame([], $this->getDependencies([]));
    }

    public function testEmbeddingAPsrInterfaceListsNothingOnItsOwn(): void
    {
        $this->assertSame([], $this->getDependencies([], ['Psr\\Log\\LoggerInterface']));
    }

    /**
     * @param list<string> $optional
     * @param list<string> $embedded
     *
     * @return list<string>
     */
    private function getDependencies(array $optional, array $embedded = []): array
    {
        $config = new Config();
        $config->set('optional-extensions', $optional, 'requires');
        $disk     = new HardDisk(realpath('..') . '/tests/output');
        $compiler = new Compiler(
            $config,
            new Backend($config, 'kernel', 'templates'),
            new Manager(new Parser()),
            $disk,
            new CompilerFileFactory($config, $disk, new NullLogger())
        );

        foreach ($embedded as $name) {
            $definition = new Definition('myext\\Embedded', 'Copy');
            $definition->setEmbeddedName($name);
            $compiler->addEmbeddedInterface($name, $definition);
        }

        $method = new ReflectionMethod(Compiler::class, 'getOptionalDependencies');
        $method->setAccessible(true);

        return $method->invoke($compiler);
    }
}
