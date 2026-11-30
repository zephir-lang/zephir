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
use Zephir\AliasManager;
use Zephir\Backend\Backend;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\Embedding\EmbedPolicy;
use Zephir\Class\Definition\Embedding\InterfaceEmbedder;
use Zephir\Class\Definition\Embedding\RegistrationEmitter;
use Zephir\Code\Printer;
use Zephir\CompilationContext;
use Zephir\Compiler;
use Zephir\Compiler\CompilerFileFactory;
use Zephir\Config;
use Zephir\FileSystem\HardDisk;
use Zephir\HeadersManager;
use Zephir\Parser\Manager;
use Zephir\Parser\Parser;
use Zephir\Test\Fixture\Flatten\Lazy\Countdown;
use Zephir\Test\Fixture\Flatten\Lazy\Middle;
use Zephir\Test\Fixture\Flatten\Lazy\Root;

use function array_keys;
use function explode;
use function realpath;
use function str_contains;

final class RegistrationEmitterTest extends TestCase
{
    private Compiler $compiler;

    private CompilationContext $context;

    /**
     * @throws \ReflectionException
     */
    public function testCallsTheKernelHelperWithTheMethodTableOfTheCopy(): void
    {
        $code = $this->emit($this->embed(Root::class), 'the_method_entry', 'the_constants');

        $this->assertSame(
            "int zephir_embed_status = zephir_embed_interface("
            . "&myext_embedded_zephir_test_fixture_flatten_lazy_root_ce, "
            . 'SL("Zephir\\\\Test\\\\Fixture\\\\Flatten\\\\Lazy\\\\Root"), '
            . 'the_method_entry, the_constants, NULL, 0);',
            $this->getLine($code, 'int zephir_embed_status')
        );
    }

    /**
     * @throws \ReflectionException
     */
    public function testFailsTheInitializerWhenTheHelperFails(): void
    {
        $code = $this->emit($this->embed(Root::class));

        $this->assertStringContainsString(
            "if (ZEPHIR_EMBED_FAILED == zephir_embed_status) {\n\treturn FAILURE;\n}",
            $code
        );
    }

    /**
     * @throws \ReflectionException
     */
    public function testRequiresTheKernelHeader(): void
    {
        $this->emit($this->embed(Root::class));

        $this->assertSame(['kernel/embed' => 'kernel/embed'], $this->context->headersManager->get());
    }

    /**
     * @throws \ReflectionException
     */
    public function testPassesTheEmbeddedParentsToTheHelper(): void
    {
        $code = $this->emit($this->embed(Middle::class));

        $this->assertStringContainsString(
            'zend_class_entry *zephir_embed_parents[] = '
            . '{myext_embedded_zephir_test_fixture_flatten_lazy_root_ce};',
            $code
        );
        $this->assertStringContainsString('NULL, NULL, zephir_embed_parents, 1);', $code);
    }

    /**
     * @throws \ReflectionException
     */
    public function testPassesAnInternalParentToTheHelper(): void
    {
        $code = $this->emit($this->embed(Countdown::class));

        $this->assertStringContainsString('zend_class_entry *zephir_embed_parents[] = {zend_ce_countable};', $code);
        $this->assertStringContainsString('NULL, NULL, zephir_embed_parents, 1);', $code);
    }

    /**
     * @throws \ReflectionException
     */
    public function testNamesNoMethodTableForAnInterfaceWithoutMethods(): void
    {
        $definition = $this->embed(Root::class);
        $empty      = new Definition('myext\\Embedded', 'Empty');
        $empty->setType(Definition::TYPE_INTERFACE);
        $empty->setEmbeddedName('Vendor\\Empty');
        $empty->setImplementedInterfaceDefinitions([]);

        $code = $this->emit($empty);

        $this->assertSame(['root'], array_keys($definition->getMethods()));
        $this->assertStringContainsString('SL("Vendor\\\\Empty"), NULL, NULL, NULL, 0);', $code);
    }

    /**
     * @throws \ReflectionException
     */
    private function embed(string $name): Definition
    {
        $config = new Config();
        $config->set('namespace', 'myext');
        $config->set('interface-parents', 'embed', 'extra');
        $disk = new HardDisk(realpath('..') . '/tests/output');

        $this->compiler = new Compiler(
            $config,
            new Backend($config, 'kernel', 'templates'),
            new Manager(new Parser()),
            $disk,
            new CompilerFileFactory($config, $disk, new NullLogger())
        );

        $this->context                 = new CompilationContext();
        $this->context->compiler       = $this->compiler;
        $this->context->config         = $config;
        $this->context->aliasManager   = new AliasManager();
        $this->context->headersManager = new HeadersManager();

        return (new InterfaceEmbedder($this->compiler, new EmbedPolicy($config)))->embed($name);
    }

    private function emit(Definition $definition, string $methodEntry = 'NULL', ?string $constants = null): string
    {
        $this->context->classDefinition = $definition;

        $printer = new Printer();
        (new RegistrationEmitter())->emit($definition, $printer, $this->context, $methodEntry, $constants);

        return $printer->getOutput();
    }

    private function getLine(string $code, string $needle): string
    {
        foreach (explode("\n", $code) as $line) {
            if (str_contains($line, $needle)) {
                return trim($line);
            }
        }

        $this->fail('No line with ' . $needle);
    }
}
