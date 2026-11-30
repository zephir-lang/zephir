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
use Zephir\Test\Fixture\Flatten\Lazy\Contract;
use Zephir\Test\Fixture\Flatten\Lazy\Countdown;

use function array_map;
use function realpath;

use const PHP_EOL;

/**
 * The stub of an interface that extends a userland interface shows the
 * signatures it copied, and keeps only the internal interfaces in `extends`.
 */
final class FlattenedInterfaceStubsTest extends TestCase
{
    public function testExtendsKeepsTheInternalAncestorsOnly(): void
    {
        $stub = $this->buildStub([Contract::class, Countdown::class]);

        $this->assertStringContainsString(PHP_EOL . 'interface Compiled extends \Countable' . PHP_EOL, $stub);
        $this->assertStringNotContainsString('Countdown', $stub);
    }

    public function testConstantsAreRendered(): void
    {
        $stub = $this->buildStub([Contract::class, Countdown::class]);

        $this->assertStringContainsString('const FOO = 1;', $stub);
        $this->assertStringContainsString('const QUOTED = \'it\\\'s "q" \\\\ $x\';', $stub);
        $this->assertStringContainsString('const START = 10;', $stub);
    }

    public function testMethodsRenderTheirFullSignature(): void
    {
        $stub = $this->buildStub([Contract::class]);
        $ns   = '\Zephir\Test\Fixture\Flatten\Lazy\\';

        $this->assertStringContainsString(
            'public function classTypes(' . $ns . 'Target $a, ' . $ns . 'Target|null $b, ' . $ns . 'Contract $c, '
            . $ns . 'Target|string|null $d): void;',
            $stub
        );
        $this->assertStringContainsString(
            'public function objectTypes(object $a, object|null $b, callable $c, callable|null $d, '
            . 'callable|string $e): void;',
            $stub
        );
        $this->assertStringContainsString('@param callable|string $e', $stub);
        $this->assertStringContainsString(
            'public function mixedTypes(mixed $y, mixed $x = null, mixed $z = \'d\'): void;',
            $stub
        );
        $this->assertStringContainsString('public function returnsCallable(): callable;', $stub);
        $this->assertStringContainsString('public function variadicClass(' . $ns . 'Target ...$items): void;', $stub);
        $this->assertStringContainsString('public function variadicUntyped(...$items): void;', $stub);
        $this->assertStringContainsString(
            'public function scalarDefaults(int $a = 1, float $b = 0.1, string $c = \'x\', bool $d = false, '
            . 'string|null $e = null): void;',
            $stub
        );
        $this->assertStringContainsString(
            'public function arrayDefaults(array $a = [], array $b = [1, 2], array $c = [\'a\' => 1]): void;',
            $stub
        );
        $this->assertStringContainsString('public function returnsNullable(): ' . $ns . 'Target|null;', $stub);
        $this->assertStringContainsString('public function returnsSelf(): ' . $ns . 'Contract;', $stub);
        $this->assertStringContainsString('public static function create(): static;', $stub);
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
        $config->set('interface-parents', 'flatten', 'extra');
        $disk   = new HardDisk(realpath('..') . '/tests/output');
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
