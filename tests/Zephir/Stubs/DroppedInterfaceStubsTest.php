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

namespace Zephir\Test\Stubs;

use PHPUnit\Framework\TestCase;
use Psr\Log\Test\TestLogger;
use ReflectionMethod;
use Zephir\AliasManager;
use Zephir\Backend\Backend;
use Zephir\Compiler;
use Zephir\Compiler\CompilerFileFactory;
use Zephir\CompilerFile;
use Zephir\Config;
use Zephir\FileSystem\HardDisk;
use Zephir\Parser\Manager;
use Zephir\Parser\Parser;
use Zephir\Stubs\Generator;
use Zephir\Test\Fixture\Flatten\Lazy\Root;

use function array_map;
use function realpath;

use const PHP_EOL;

/**
 * The stub of an interface that dropped a parent does not name that parent.
 */
final class DroppedInterfaceStubsTest extends TestCase
{
    public function testADroppedUserlandParentIsNotRendered(): void
    {
        $stub = $this->buildStub('drop', [Root::class, 'Countable']);

        $this->assertStringContainsString(PHP_EOL . 'interface Compiled extends \\Countable' . PHP_EOL, $stub);
        $this->assertStringNotContainsString(Root::class, $stub);
    }

    public function testAListedAbsentParentIsNotRendered(): void
    {
        $stub = $this->buildStub('none', ['Vendor\\Absent\\Contract'], ['Vendor\\Absent\\Contract']);

        $this->assertStringContainsString(PHP_EOL . 'interface Compiled' . PHP_EOL, $stub);
        $this->assertStringNotContainsString('Absent', $stub);
    }

    /**
     * @param list<string> $parents
     * @param list<string> $optional
     */
    private function buildStub(string $mode, array $parents, array $optional = []): string
    {
        $logger = new TestLogger();
        $config = new Config();
        $config->set('interface-parents', $mode, 'extra');
        $config->set('optional-interfaces', $optional, 'extra');
        $disk     = new HardDisk(realpath('..') . '/tests/output');
        $compiler = new Compiler(
            $config,
            new Backend($config, 'kernel', 'templates'),
            new Manager(new Parser()),
            $disk,
            new CompilerFileFactory($config, $disk, $logger)
        );

        $file = new CompilerFile($config, new AliasManager(), $disk);
        $file->setClassName('Compiled');
        $file->setFilePath('Compiled.zep');
        $file->setLogger($logger);
        $file->preCompileInterface(
            'myNamespace',
            [
                'name'    => 'Compiled',
                'extends' => array_map(static fn (string $parent): array => ['value' => '\\' . $parent], $parents),
            ],
            null
        );
        $file->checkDependencies($compiler);
        $file->getClassDefinition()->setAliasManager(new AliasManager());

        $buildClass = new ReflectionMethod(Generator::class, 'buildClass');
        $buildClass->setAccessible(true);

        return $buildClass->invoke(new Generator([$file]), $file->getClassDefinition(), '    ', '');
    }
}
