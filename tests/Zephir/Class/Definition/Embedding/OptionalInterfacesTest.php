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
use Zephir\Class\Definition\Embedding\OptionalInterfaces;
use Zephir\Compiler;
use Zephir\CompilerFileAnonymous;
use Zephir\Compiler\CompilerFileFactory;
use Zephir\Config;
use Zephir\FileSystem\HardDisk;
use Zephir\Parser\Manager;
use Zephir\Parser\Parser;
use Zephir\Test\Fixture\Flatten\Lazy\Root;
use Zephir\Test\Fixture\Flatten\Lazy\Listed;
use Zephir\Test\Fixture\Flatten\Lazy\Unlisted;

use function interface_exists;
use function realpath;

/**
 * Which parent interfaces are left out of a definition, for each value of
 * `extra.interface-parents` and each `extra.optional-interfaces` list.
 */
final class OptionalInterfacesTest extends TestCase
{
    private const ABSENT = 'Zephir\\Test\\Nothing\\Missing';

    private const OWN = 'Zephir\\Test\\Own\\Contract';

    public function testAUserlandParentIsDroppedUnderDropWhetherListedOrNot(): void
    {
        $this->assertTrue($this->isDropped('drop', [], Root::class));
        $this->assertTrue($this->isDropped('drop', [Root::class], Root::class));
    }

    public function testAUserlandParentFollowsTheModeWhenNotDropping(): void
    {
        foreach (['none', 'flatten', 'embed'] as $mode) {
            $this->assertFalse($this->isDropped($mode, [], Root::class), $mode);
            $this->assertFalse($this->isDropped($mode, [Root::class], Root::class), $mode . ' listed');
        }
    }

    public function testAListedAbsentParentIsDroppedInEveryMode(): void
    {
        foreach (['none', 'flatten', 'embed', 'drop'] as $mode) {
            $this->assertTrue($this->isDropped($mode, [self::ABSENT], self::ABSENT), $mode);
        }
    }

    public function testAnUnlistedAbsentParentIsKeptInEveryMode(): void
    {
        foreach (['none', 'flatten', 'embed', 'drop'] as $mode) {
            $this->assertFalse($this->isDropped($mode, [], self::ABSENT), $mode);
        }
    }

    public function testAnInternalParentIsKeptInEveryMode(): void
    {
        foreach (['none', 'flatten', 'embed', 'drop'] as $mode) {
            $this->assertFalse($this->isDropped($mode, [], 'Countable'), $mode);
            $this->assertFalse($this->isDropped($mode, ['Countable'], 'Countable'), $mode . ' listed');
        }
    }

    public function testAParentOfTheExtensionIsKeptInEveryMode(): void
    {
        foreach (['none', 'flatten', 'embed', 'drop'] as $mode) {
            $this->assertFalse($this->isDropped($mode, [self::OWN], self::OWN, true), $mode . ' listed');
            $this->assertFalse($this->isDropped($mode, [], self::OWN, true), $mode);
        }
    }

    public function testNamesMatchWhateverTheirCaseOrLeadingBackslash(): void
    {
        $this->assertTrue($this->isDropped('none', ['\\Zephir\\TEST\\nothing\\missing'], self::ABSENT));
        $this->assertTrue($this->isDropped('none', [self::ABSENT], '\\' . self::ABSENT));
    }

    public function testNothingIsLookedUpWhenNothingCanBeDropped(): void
    {
        $this->assertFalse($this->isDropped('none', [], Unlisted::class));
        $this->assertFalse(interface_exists(Unlisted::class, false));
    }

    public function testAListedNameIsLookedUp(): void
    {
        $this->assertFalse($this->isDropped('none', [Listed::class], Listed::class));
        $this->assertTrue(interface_exists(Listed::class, false));
    }

    public function testTellsWhetherThePhpDeclaresTheName(): void
    {
        $optional = $this->createSubject('drop', []);

        $this->assertTrue($optional->isDeclared(Root::class));
        $this->assertTrue($optional->isDeclared('Countable'));
        $this->assertFalse($optional->isDeclared(self::ABSENT));
    }

    public function testTellsWhetherTheNameIsListed(): void
    {
        $optional = $this->createSubject('none', [self::ABSENT]);

        $this->assertTrue($optional->isListed(self::ABSENT));
        $this->assertFalse($optional->isListed(Root::class));
    }

    public function testListedNamesAreNormalised(): void
    {
        $optional = $this->createSubject('none', ['Psr\\Log\\LoggerInterface', '\\Vendor\\Contract']);

        $this->assertSame(['psr\\log\\loggerinterface', 'vendor\\contract'], $optional->getListedNames());
    }

    public function testNoNameIsListedByDefault(): void
    {
        $this->assertSame([], $this->createSubject('none', [])->getListedNames());
    }

    public function testTellsWhetherAnInterfaceIsInternal(): void
    {
        $optional = $this->createSubject('drop', []);

        $this->assertTrue($optional->isInternal('Countable'));
        $this->assertFalse($optional->isInternal(Root::class));
        $this->assertFalse($optional->isInternal(self::ABSENT));
    }

    /**
     * @param list<string> $listed
     */
    private function isDropped(string $mode, array $listed, string $interface, bool $own = false): bool
    {
        $compiler = $this->createCompiler($mode, $listed);

        if ($own) {
            $definition = new Definition('Zephir\\Test\\Own', 'Contract');
            $definition->setType(Definition::TYPE_INTERFACE);
            $compiler->addClassDefinition(
                new CompilerFileAnonymous($definition, $this->createConfig($mode, $listed)),
                $definition
            );
        }

        return $this->createSubject($mode, $listed)->isDropped($compiler, $interface);
    }

    /**
     * @param list<string> $listed
     */
    private function createSubject(string $mode, array $listed): OptionalInterfaces
    {
        $config = $this->createConfig($mode, $listed);

        return new OptionalInterfaces($config, new EmbedPolicy($config));
    }

    /**
     * @param list<string> $listed
     */
    private function createConfig(string $mode, array $listed): Config
    {
        $config = new Config();
        $config->set('namespace', 'myext');
        $config->set('interface-parents', $mode, 'extra');
        $config->set('optional-interfaces', $listed, 'extra');

        return $config;
    }

    /**
     * @param list<string> $listed
     */
    private function createCompiler(string $mode, array $listed): Compiler
    {
        $config = $this->createConfig($mode, $listed);
        $disk   = new HardDisk(realpath('..') . '/tests/output');

        return new Compiler(
            $config,
            new Backend($config, 'kernel', 'templates'),
            new Manager(new Parser()),
            $disk,
            new CompilerFileFactory($config, $disk, new NullLogger())
        );
    }
}
