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
use Zephir\FileSystem\HardDisk;
use Zephir\Parser\Manager;
use Zephir\Parser\Parser;
use Zephir\Test\Fixture\Flatten\Lazy\Root;

use function array_map;
use function extension_loaded;
use function realpath;

/**
 * What `extra.interface-parents` = `drop` and `extra.optional-interfaces` do to the
 * parents of an interface or a class.
 */
final class DroppedParentsTest extends TestCase
{
    private const ABSENT = 'Zephir\\Test\\Nothing\\Missing';

    private ?TestLogger $logger = null;

    private ?Compiler $compiler = null;

    public function testAnInterfaceDropsAUserlandParentUnderDrop(): void
    {
        $definition = $this->checkInterface('drop', [Root::class, 'Countable'])->getClassDefinition();

        $this->assertSame(['Countable'], $definition->getImplementedInterfaces());
        $this->assertSame(['Countable'], array_keys($definition->getImplementedInterfaceDefinitions()));
    }

    public function testAClassDropsAUserlandParentUnderDrop(): void
    {
        $definition = $this->checkClass('drop', [Root::class, 'Countable'])->getClassDefinition();

        $this->assertSame(['Countable'], $definition->getImplementedInterfaces());
    }

    public function testAListedAbsentParentIsDroppedFromAnInterfaceAndAClassInEveryMode(): void
    {
        foreach (['none', 'flatten', 'embed', 'drop'] as $mode) {
            $this->assertSame(
                [],
                $this->checkInterface($mode, [self::ABSENT], [self::ABSENT])->getClassDefinition()
                    ->getImplementedInterfaces(),
                $mode
            );
            $this->assertSame(
                [],
                $this->checkClass($mode, [self::ABSENT], [self::ABSENT])->getClassDefinition()
                    ->getImplementedInterfaces(),
                $mode
            );
        }
    }

    public function testAnUnlistedAbsentParentIsKept(): void
    {
        $definition = $this->checkInterface('drop', [self::ABSENT])->getClassDefinition();

        $this->assertSame([self::ABSENT], $definition->getImplementedInterfaces());
        $this->assertTrue($this->logger->hasWarningThatContains('Cannot locate class'));
    }

    public function testAUserlandParentIsKeptWhenNotDropping(): void
    {
        $definition = $this->checkInterface('none', [Root::class])->getClassDefinition();

        $this->assertSame([Root::class], $definition->getImplementedInterfaces());
        $this->assertFalse($this->logger->hasWarningRecords());
    }

    public function testEveryDropIsWarnedAboutOnceUnderItsKey(): void
    {
        $this->checkInterface('drop', [Root::class, self::ABSENT, 'Countable'], [self::ABSENT]);

        $dropped = $this->droppedRecords();

        $this->assertCount(2, $dropped);
        $this->assertStringContainsString(
            'Interface "' . Root::class . '" is left out of "myNamespace\\MyType": only userland PHP provides it',
            $dropped[0]['message']
        );
        $this->assertStringContainsString(
            'Interface "' . self::ABSENT . '" is left out of "myNamespace\\MyType": it is not available',
            $dropped[1]['message']
        );
    }

    public function testNothingIsWarnedAboutWithoutADrop(): void
    {
        $this->checkInterface('drop', ['Countable']);

        $this->assertSame([], $this->droppedRecords());
    }

    public function testTheWarningKeyCanBeSwitchedOff(): void
    {
        $config = new Config();
        $config->set('optional-interface-dropped', false, 'warnings');

        $this->assertFalse($config->get('optional-interface-dropped', 'warnings'));
        $this->assertTrue((new Config())->get('optional-interface-dropped', 'warnings'));
        $this->assertTrue((new Config())->get('unchecked-parent-signature', 'warnings'));
        $this->assertTrue((new Config())->isKnownWarning('optional-interface-dropped'));
        $this->assertTrue((new Config())->isKnownWarning('unchecked-parent-signature'));
    }

    public function testTheProviderIsCheckedUnderDrop(): void
    {
        if (!extension_loaded('psr')) {
            $this->markTestSkipped('The psr extension is not loaded');
        }

        $this->checkInterface('drop', ['Psr\\Log\\LoggerInterface']);

        $this->assertTrue($this->logger->hasWarningThatContains(
            'is provided by the extension "psr", which is not listed in requires.extensions'
        ));
    }

    /**
     * @return list<array>
     */
    private function droppedRecords(): array
    {
        $records = [];

        foreach ($this->logger->records as $record) {
            if ('optional-interface-dropped' === ($record['context'][0] ?? null)) {
                $records[] = $record;
            }
        }

        return $records;
    }

    /**
     * @param list<string> $parents
     * @param list<string> $optional
     */
    private function checkInterface(string $mode, array $parents, array $optional = []): CompilerFile
    {
        $file = $this->createFile($mode, $optional);

        $file->preCompileInterface(
            'myNamespace',
            [
                'name'       => 'MyType',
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
     * @param list<string> $optional
     */
    private function checkClass(string $mode, array $implements, array $optional = []): CompilerFile
    {
        $file    = $this->createFile($mode, $optional);
        $context = new CompilationContext();

        $context->compiler = $this->compiler;

        $file->preCompileClass(
            $context,
            'myNamespace',
            [
                'type'       => 'class',
                'name'       => 'MyType',
                'implements' => array_map(static fn (string $name): array => ['value' => '\\' . $name], $implements),
                'definition' => ['constants' => [], 'methods' => []],
            ]
        );
        $file->checkDependencies($this->compiler);

        return $file;
    }

    /**
     * @param list<string> $optional
     */
    private function createFile(string $mode, array $optional): CompilerFile
    {
        $this->logger = new TestLogger();
        $config       = new Config();
        $config->set('namespace', 'myext');
        $config->set('interface-parents', $mode, 'extra');
        $config->set('optional-interfaces', $optional, 'extra');
        $disk           = new HardDisk(realpath('..') . '/tests/output');
        $this->compiler = new Compiler(
            $config,
            new Backend($config, 'kernel', 'templates'),
            new Manager(new Parser()),
            $disk,
            new CompilerFileFactory($config, $disk, $this->logger)
        );

        $file = new CompilerFile($config, new AliasManager(), $disk);
        $file->setClassName('MyType');
        $file->setFilePath('MyType.zep');
        $file->setLogger($this->logger);

        return $file;
    }
}
