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
use Zephir\Test\Fixture\Flatten\Lazy\Countdown;
use Zephir\Test\Fixture\Flatten\Lazy\Middle;

use function array_map;
use function realpath;

use const PHP_EOL;

/**
 * The stub of an interface that links to the copy of a userland interface it
 * embeds extends that interface again, next to the signatures it copied.
 */
final class EmbeddedInterfaceStubsTest extends TestCase
{
    public function testExtendsNamesTheUserlandParentAgain(): void
    {
        $stub = $this->buildStub([Middle::class]);

        $this->assertStringContainsString(
            PHP_EOL . 'interface Compiled extends \\' . Middle::class . PHP_EOL,
            $stub
        );
    }

    public function testExtendsNamesTheUserlandParentWhoseParentIsInternal(): void
    {
        $stub = $this->buildStub([Countdown::class]);

        $this->assertStringContainsString(
            PHP_EOL . 'interface Compiled extends \\' . Countdown::class . PHP_EOL,
            $stub
        );
        $this->assertStringNotContainsString('\Countable', $stub);
    }

    public function testMethodsRenderTheirFullSignature(): void
    {
        $stub = $this->buildStub([Middle::class]);

        $this->assertStringContainsString('public function root(int $a): string;', $stub);
        $this->assertStringContainsString('public function middle(): void;', $stub);
    }

    public function testConstantsAreLeftToTheParent(): void
    {
        $stub = $this->buildStub([Middle::class]);

        $this->assertStringNotContainsString('const ROOT', $stub);
        $this->assertStringNotContainsString('const MIDDLE', $stub);
    }

    /**
     * Builds the stub of `myNamespace\Compiled` extending the interfaces.
     *
     * @param list<string> $parents
     */
    private function buildStub(array $parents): string
    {
        $logger = new TestLogger();
        $config = new Config();
        $config->set('interface-parents', 'embed', 'extra');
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
