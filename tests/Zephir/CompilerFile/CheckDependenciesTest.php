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
use Zephir\Compiler;
use Zephir\Compiler\CompilerFileFactory;
use Zephir\CompilerFile;
use Zephir\Config;
use Zephir\Exception\CompilerException;
use Zephir\FileSystem\HardDisk;
use Zephir\Parser\Manager;
use Zephir\Parser\Parser;
use Zephir\Test\Fixture\Autoload\BrokenAutoloaderException;
use Zephir\Test\Fixture\Flatten\Lazy\ByReference;
use Zephir\Test\Fixture\Flatten\Lazy\ByReferenceReturn;
use Zephir\Test\Fixture\Flatten\Lazy\ConflictFirst;
use Zephir\Test\Fixture\Flatten\Lazy\ConflictSecond;
use Zephir\Test\Fixture\Flatten\Lazy\ConstantFirst;
use Zephir\Test\Fixture\Flatten\Lazy\ConstantSecond;
use Zephir\Test\Fixture\Flatten\Lazy\Countdown;
use Zephir\Test\Fixture\Flatten\Lazy\DiamondLeft;
use Zephir\Test\Fixture\Flatten\Lazy\DiamondRight;
use Zephir\Test\Fixture\Flatten\Lazy\Loadable;
use Zephir\Test\Fixture\Flatten\Lazy\Middle;
use Zephir\Test\Fixture\Flatten\Lazy\SameFirst;
use Zephir\Test\Fixture\Flatten\Lazy\SameSecond;
use Zephir\Test\Fixture\Flatten\Lazy\Unloaded;
use Zephir\Test\Fixture\Flatten\Php81\Intersections;

use function array_keys;
use function array_map;
use function interface_exists;
use function realpath;
use function sort;
use function spl_autoload_register;
use function spl_autoload_unregister;
use function sprintf;

use const PHP_VERSION_ID;

final class CheckDependenciesTest extends TestCase
{
    private ?TestLogger $logger = null;

    /**
     * @throws \ReflectionException
     */
    public function testExtendsClassThatDoesNotExist(): void
    {
        $logger = new TestLogger();
        $config = new Config();
        $backend = new Backend($config, 'kernel', 'templates');
        $disk = new HardDisk(realpath('..').'/tests/output');
        $compilerFactory = new CompilerFileFactory($config, $disk, $logger);

        $compiler = new Compiler($config, $backend, new Manager(new Parser()), $disk, $compilerFactory);

        $compilerFile = new CompilerFile($config, new AliasManager(), $disk);
        $compilerFile->setClassName('myClass');
        $compilerFile->setFilePath('myClass.zep');
        $compilerFile->setLogger($logger);

        $compilerFile->preCompileInterface(
            'myNamespace',
            ['name' => 'myClass', 'extends' => [['value' => 'doesNotExist']]],
            null
        );

        $compilerFile->checkDependencies($compiler);

        $this->assertTrue(
            $logger->hasWarning(
                'Cannot locate class "doesNotExist" when extending interface "myNamespace\myClass"'
            )
        );
    }

    /**
     * @throws \ReflectionException
     */
    public function testFlattensAParentOnlyAnAutoloaderKnows(): void
    {
        $this->assertFalse(interface_exists(Loadable::class, false));

        $file       = $this->checkInterface([Loadable::class]);
        $definition = $file->getClassDefinition();

        $this->assertTrue(interface_exists(Loadable::class, false));
        $this->assertSame([Loadable::class], $definition->getFlattenParentInterfaces());
        $this->assertSame([], $definition->getImplementedInterfaceDefinitions());
        $this->assertTrue($definition->getMethod('ping')->isFlattened());
        $this->assertFalse($definition->getMethod('ping')->isBundled());
        $this->assertSame(['public'], $definition->getMethod('ping')->getVisibility());
        $this->assertTrue($definition->getMethod('ping')->isVoid());
        $this->assertSame(['LOADABLE'], array_keys($definition->getConstants()));
        $this->assertFalse($this->logger->hasWarningRecords());
    }

    /**
     * @throws \ReflectionException
     */
    public function testNoneKeepsAFormalReferenceToALoadedUserlandParent(): void
    {
        $this->assertTrue(interface_exists(Countdown::class));

        $definition = $this->checkInterface([Countdown::class], [], [], 'none')->getClassDefinition();

        $this->assertSame([], $definition->getFlattenParentInterfaces());
        $this->assertSame([], array_keys($definition->getMethods()));
        $this->assertSame([Countdown::class], array_keys($definition->getImplementedInterfaceDefinitions()));
    }

    /**
     * @throws \ReflectionException
     */
    public function testNoneDoesNotAutoloadTheParent(): void
    {
        $definition = $this->checkInterface([Unloaded::class], [], [], 'none')->getClassDefinition();

        $this->assertFalse(interface_exists(Unloaded::class, false));
        $this->assertSame([], $definition->getMethods());
        $this->assertTrue($this->logger->hasWarning(
            sprintf('Cannot locate class "%s" when extending interface "myNamespace\MyInterface"', Unloaded::class)
        ));
    }

    /**
     * @throws \ReflectionException
     */
    public function testKeepsAnInternalParent(): void
    {
        $definition = $this->checkInterface(['Countable'])->getClassDefinition();

        $this->assertSame([], $definition->getFlattenParentInterfaces());
        $this->assertSame(['Countable'], array_keys($definition->getImplementedInterfaceDefinitions()));
        $this->assertSame([], array_keys($definition->getMethods()));
    }

    /**
     * @throws \ReflectionException
     */
    public function testKeepsTheInternalGrandparentOfAUserlandParent(): void
    {
        $definition = $this->checkInterface([Countdown::class])->getClassDefinition();

        $this->assertSame([Countdown::class], $definition->getFlattenParentInterfaces());
        $this->assertSame([Countdown::class, 'Countable'], $definition->getImplementedInterfaces());
        $this->assertSame(['Countable'], array_keys($definition->getImplementedInterfaceDefinitions()));
        $this->assertSame(['label'], array_keys($definition->getMethods()));
        $this->assertSame(['START'], array_keys($definition->getConstants()));
    }

    /**
     * @throws \ReflectionException
     */
    public function testFlattensUserlandGrandparentsTransitively(): void
    {
        $definition = $this->checkInterface([Middle::class])->getClassDefinition();

        $this->assertSame(['middle', 'root'], $this->sorted(array_keys($definition->getMethods())));
        $this->assertSame(['MIDDLE', 'ROOT'], $this->sorted(array_keys($definition->getConstants())));
        $this->assertSame([Middle::class], $definition->getFlattenParentInterfaces());
    }

    /**
     * @throws \ReflectionException
     */
    public function testRejectsIncompatibleDuplicatesNamingBothInterfaces(): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage(ConflictFirst::class . '::shared() and ' . ConflictSecond::class . '::shared()');

        $this->checkInterface([ConflictFirst::class, ConflictSecond::class]);
    }

    /**
     * @throws \ReflectionException
     */
    public function testKeepsOneCopyOfCompatibleDuplicates(): void
    {
        $definition = $this->checkInterface([SameFirst::class, SameSecond::class])->getClassDefinition();

        $this->assertSame(['same'], array_keys($definition->getMethods()));
    }

    /**
     * @throws \ReflectionException
     */
    public function testAllowsADiamond(): void
    {
        $definition = $this->checkInterface([DiamondLeft::class, DiamondRight::class])->getClassDefinition();

        $this->assertSame(['base', 'left', 'right'], $this->sorted(array_keys($definition->getMethods())));
        $this->assertSame(['BASE'], array_keys($definition->getConstants()));
    }

    /**
     * @throws \ReflectionException
     */
    public function testAMethodTheInterfaceDeclaresItselfIsNotCopied(): void
    {
        $definition = $this->checkInterface([Middle::class], [], [$this->method('middle')])->getClassDefinition();

        $this->assertFalse($definition->getMethod('middle')->isFlattened());
        $this->assertTrue($definition->getMethod('root')->isFlattened());
        $this->assertCount(2, $definition->getMethods());
    }

    /**
     * @dataProvider incompatibleOverrides
     *
     * @throws \ReflectionException
     */
    public function testRejectsAnOverrideThatDropsOrAddsParameters(array $parameters, string $message): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage($message);

        $this->checkInterface([Middle::class], [], [$this->method('root', $parameters)]);
    }

    public static function incompatibleOverrides(): array
    {
        $parameter = static fn (string $name): array => [
            'type'      => 'parameter',
            'name'      => $name,
            'const'     => 0,
            'data-type' => 'variable',
            'mandatory' => 0,
        ];

        return [
            'fewer parameters'  => [[], 'declares fewer parameters'],
            'one more required' => [[$parameter('a'), $parameter('b')], 'requires more parameters'],
        ];
    }

    /**
     * @throws \ReflectionException
     */
    public function testConstantTheInterfaceDeclaresItselfWins(): void
    {
        $own        = ['name' => 'SHARED', 'default' => ['type' => 'int', 'value' => '9']];
        $definition = $this->checkInterface([ConstantFirst::class, Loadable::class], [$own])->getClassDefinition();

        $this->assertSame([ConstantFirst::class, Loadable::class], $definition->getFlattenParentInterfaces());
        $this->assertSame(['SHARED', 'LOADABLE'], array_keys($definition->getConstants()));
        $this->assertSame('9', $definition->getConstant('SHARED')->getValue()['value']);
    }

    /**
     * @throws \ReflectionException
     */
    public function testRejectsConstantsWithDifferentValues(): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage(ConstantFirst::class . '::SHARED and ' . ConstantSecond::class . '::SHARED');

        $this->checkInterface([ConstantFirst::class, ConstantSecond::class]);
    }

    /**
     * @dataProvider unsupportedMethods
     *
     * @throws \ReflectionException
     */
    public function testRejectsWhatZephirCannotDeclare(string $interface, string $method, string $reason): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage($interface . '::' . $method . '() ' . $reason);

        $this->checkInterface([$interface]);
    }

    public static function unsupportedMethods(): array
    {
        return [
            'by-reference parameter' => [ByReference::class, 'change', 'takes $items by reference'],
            'by-reference return'    => [ByReferenceReturn::class, 'items', 'returns by reference'],
        ];
    }

    /**
     * @throws \ReflectionException
     */
    public function testRejectsATypeZephirCannotRepresent(): void
    {
        if (PHP_VERSION_ID < 80100) {
            $this->markTestSkipped('Intersection types need PHP 8.1.');
        }

        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage('intersection type');

        $this->checkInterface([Intersections::class]);
    }

    /**
     * @throws \ReflectionException
     */
    public function testABrokenAutoloaderDegradesToTheWarning(): void
    {
        $name       = 'Zephir\Test\Fixture\Flatten\Lazy\Broken';
        $attempts   = 0;
        $autoloader = static function (string $class) use ($name, &$attempts): void {
            if ($class === $name) {
                ++$attempts;

                throw new BrokenAutoloaderException('autoloader failure');
            }
        };

        spl_autoload_register($autoloader);

        try {
            $definition = $this->checkInterface([$name])->getClassDefinition();
        } finally {
            spl_autoload_unregister($autoloader);
        }

        $this->assertGreaterThan(0, $attempts);
        $this->assertTrue($this->logger->hasWarning(
            sprintf('Cannot locate class "%s" when extending interface "myNamespace\MyInterface"', $name)
        ));
        $this->assertSame([], $definition->getFlattenParentInterfaces());
    }

    /**
     * Builds the interface `myNamespace\MyInterface` extending the interfaces and runs its dependency check.
     *
     * @param list<string> $parents   the names of the interfaces it extends
     * @param list<array>  $constants the constants it declares
     * @param list<array>  $methods   the methods it declares
     * @param string       $mode      the value of `extra.interface-parents`
     *
     * @throws \ReflectionException
     */
    private function checkInterface(
        array $parents,
        array $constants = [],
        array $methods = [],
        string $mode = 'flatten'
    ): CompilerFile {
        $this->logger = new TestLogger();
        $config       = new Config();
        $config->set('interface-parents', $mode, 'extra');
        $disk         = new HardDisk(realpath('..') . '/tests/output');
        $compiler     = new Compiler(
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

        $file->preCompileInterface(
            'myNamespace',
            [
                'name'       => 'MyInterface',
                'extends'    => array_map(static fn (string $parent): array => ['value' => '\\' . $parent], $parents),
                'definition' => ['constants' => $constants, 'methods' => $methods],
            ],
            null
        );

        $file->checkDependencies($compiler);

        return $file;
    }

    /**
     * Builds the node of a method the interface declares itself.
     */
    private function method(string $name, array $parameters = []): array
    {
        return ['visibility' => ['public'], 'name' => $name, 'parameters' => $parameters];
    }

    /**
     * Returns the values sorted, for a comparison that ignores their order.
     */
    private function sorted(array $values): array
    {
        sort($values);

        return $values;
    }
}
