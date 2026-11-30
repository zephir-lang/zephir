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

use ArrayObject;
use Countable;
use PHPUnit\Framework\TestCase;
use ReflectionClass;
use SplObserver;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\Embedding\EmbedPolicy;
use Zephir\Config;
use Zephir\Test\Fixture\Autoload\BrokenAutoloaderException;
use Zephir\Test\Fixture\Flatten\Lazy\Root;

use function spl_autoload_register;
use function spl_autoload_unregister;

final class EmbedPolicyTest extends TestCase
{
    public function testIsEnabledOnlyForEmbed(): void
    {
        $this->assertTrue($this->createPolicy('embed')->isEnabled());
        $this->assertFalse($this->createPolicy('flatten')->isEnabled());
        $this->assertFalse($this->createPolicy('none')->isEnabled());
    }

    public function testExcludesAListedNameWhateverItsCaseOrLeadingBackslash(): void
    {
        $policy = $this->createPolicy('embed', ['\\Vendor\\Contract', 'Other\\Thing']);

        $this->assertTrue($policy->isExcluded('Vendor\\Contract'));
        $this->assertTrue($policy->isExcluded('\\vendor\\CONTRACT'));
        $this->assertTrue($policy->isExcluded('Other\\Thing'));
        $this->assertFalse($policy->isExcluded('Vendor\\Contracts'));
    }

    public function testExcludesNothingByDefault(): void
    {
        $this->assertFalse($this->createPolicy('embed')->isExcluded(Root::class));
    }

    public function testAnInterfaceOnlyAnAutoloaderKnowsIsUserland(): void
    {
        $this->assertTrue($this->createPolicy('embed')->isUserland(Root::class));
        $this->assertTrue($this->createPolicy('embed')->isUserland('\\' . Root::class));
    }

    public function testAnInternalInterfaceIsNotUserland(): void
    {
        $this->assertFalse($this->createPolicy('embed')->isUserland('Countable'));
    }

    public function testAMissingInterfaceIsNotUserland(): void
    {
        $this->assertFalse($this->createPolicy('embed')->isUserland('Zephir\\Test\\Nothing\\Missing'));
    }

    public function testAFailingAutoloaderCountsAsNotFindingIt(): void
    {
        $autoloader = static function (string $class): void {
            throw new BrokenAutoloaderException('broken autoloader for ' . $class);
        };

        spl_autoload_register($autoloader, true, true);

        try {
            $this->assertFalse($this->createPolicy('embed')->isUserland('Zephir\\Test\\Nothing\\Broken'));
        } finally {
            spl_autoload_unregister($autoloader);
        }
    }

    public function testIsDroppingOnlyForDrop(): void
    {
        $this->assertTrue($this->createPolicy('drop')->isDropping());
        $this->assertFalse($this->createPolicy('embed')->isDropping());
        $this->assertFalse($this->createPolicy('flatten')->isDropping());
        $this->assertFalse($this->createPolicy('none')->isDropping());
    }

    public function testDropIsNotEmbedding(): void
    {
        $policy = $this->createPolicy('drop', [Root::class]);

        $this->assertFalse($policy->isEnabled());
        $this->assertSame(
            EmbedPolicy::NONE,
            $policy->getStrategy($this->createDefinition(Definition::TYPE_INTERFACE), Root::class)
        );
        $this->assertSame(
            EmbedPolicy::NONE,
            $policy->getStrategy($this->createDefinition(Definition::TYPE_CLASS), Root::class)
        );
    }

    public function testNothingIsDecidedUnlessEmbedding(): void
    {
        $this->assertSame(
            EmbedPolicy::NONE,
            $this->createPolicy('flatten')->getStrategy($this->createDefinition(Definition::TYPE_INTERFACE), Root::class)
        );
        $this->assertSame(
            EmbedPolicy::NONE,
            $this->createPolicy('none')->getStrategy($this->createDefinition(Definition::TYPE_CLASS), Root::class)
        );
    }

    public function testNothingIsDecidedForAnInternalParent(): void
    {
        $this->assertSame(
            EmbedPolicy::NONE,
            $this->createPolicy('embed')->getStrategy($this->createDefinition(Definition::TYPE_CLASS), 'Countable')
        );
    }

    public function testAUserlandParentIsEmbeddedForAnInterfaceAndAClass(): void
    {
        $policy = $this->createPolicy('embed');

        $this->assertSame(
            EmbedPolicy::EMBED,
            $policy->getStrategy($this->createDefinition(Definition::TYPE_INTERFACE), Root::class)
        );
        $this->assertSame(
            EmbedPolicy::EMBED,
            $policy->getStrategy($this->createDefinition(Definition::TYPE_CLASS), Root::class)
        );
    }

    public function testAnExcludedParentIsFlattenedIntoAnInterface(): void
    {
        $this->assertSame(
            EmbedPolicy::FLATTEN,
            $this->createPolicy('embed', [Root::class])
                ->getStrategy($this->createDefinition(Definition::TYPE_INTERFACE), Root::class)
        );
    }

    public function testAClassCannotImplementAnExcludedParent(): void
    {
        $this->assertSame(
            EmbedPolicy::REJECT,
            $this->createPolicy('embed', [Root::class])
                ->getStrategy($this->createDefinition(Definition::TYPE_CLASS), Root::class)
        );
    }

    public function testAClassOfAnotherExtensionIsInternal(): void
    {
        $this->assertTrue($this->createPolicy('embed')->isInternal(new ReflectionClass(Countable::class)));
    }

    public function testAClassOfTheExtensionBeingCompiledIsNotInternal(): void
    {
        $config = new Config();
        $config->set('namespace', 'SPL');

        $policy = new EmbedPolicy($config);

        $this->assertFalse($policy->isInternal(new ReflectionClass(ArrayObject::class)));
        $this->assertTrue($policy->isInternal(new ReflectionClass(Countable::class)));
    }

    public function testAnInterfaceOfTheExtensionBeingCompiledIsUserland(): void
    {
        $config = new Config();
        $config->set('namespace', 'SPL');
        $config->set('interface-parents', 'embed', 'extra');

        $policy = new EmbedPolicy($config);

        $this->assertTrue($policy->isUserland(SplObserver::class));
        $this->assertSame(
            EmbedPolicy::EMBED,
            $policy->getStrategy($this->createDefinition(Definition::TYPE_CLASS), SplObserver::class)
        );
    }

    public function testTheModuleNameIsTheConfiguredExtensionName(): void
    {
        $config = new Config();
        $config->set('namespace', 'MyExt');
        $config->set('extension-name', 'SPL');

        $policy = new EmbedPolicy($config);

        $this->assertFalse($policy->isInternal(new ReflectionClass(ArrayObject::class)));
        $this->assertTrue($policy->isInternal(new ReflectionClass(Countable::class)));
        $this->assertSame('myext', $policy->getExtensionName());
    }

    public function testTheNamespaceIsNotTheModuleNameWhenAnExtensionNameIsSet(): void
    {
        $config = new Config();
        $config->set('namespace', 'SPL');
        $config->set('extension-name', 'other');

        $this->assertTrue((new EmbedPolicy($config))->isInternal(new ReflectionClass(ArrayObject::class)));
    }

    public function testTheExtensionNameIsTheLowerCaseNamespace(): void
    {
        $config = new Config();
        $config->set('namespace', 'MyExt');

        $this->assertSame('myext', (new EmbedPolicy($config))->getExtensionName());
    }

    /**
     * @param list<string> $exclude
     */
    private function createPolicy(string $mode, array $exclude = []): EmbedPolicy
    {
        $config = new Config();
        $config->set('interface-parents', $mode, 'extra');
        $config->set('interface-parents-exclude', $exclude, 'extra');

        return new EmbedPolicy($config);
    }

    private function createDefinition(string $type): Definition
    {
        $definition = new Definition('myNamespace', 'MyType');
        $definition->setType($type);

        return $definition;
    }
}
