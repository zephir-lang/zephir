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

namespace Extension\Embed;

use PHPUnit\Framework\TestCase;
use ReflectionClass;
use ReflectionNamedType;
use Stub\Embed\Dial;
use Stub\Embed\GaugeInterface;
use Stub\Embed\Needle;
use Zephir\Test\Fixture\Embed\Gauge;

final class EmbeddedInterfaceTest extends TestCase
{
    public function testFixtureParentIsInternalAndProvidedByStub(): void
    {
        $reflection = new ReflectionClass(Gauge::class);

        $this->assertTrue($reflection->isInterface());
        $this->assertTrue($reflection->isInternal());
        $this->assertSame('stub', $reflection->getExtensionName());
    }

    public function testComposerFixtureFileIsNeverIncluded(): void
    {
        $this->assertTrue(interface_exists(Gauge::class));

        $path = realpath(__DIR__ . '/../../Zephir/Fixture/Embed/Gauge.php');

        $this->assertIsString($path);
        $this->assertNotContains($path, array_map('realpath', get_included_files()));
    }

    public function testInternalGrandparentIsFormal(): void
    {
        $this->assertContains('Countable', (new ReflectionClass(Gauge::class))->getInterfaceNames());
        $this->assertContains('Countable', (new ReflectionClass(GaugeInterface::class))->getInterfaceNames());
    }

    public function testZephirInterfaceExtendsFixtureParent(): void
    {
        $reflection = new ReflectionClass(GaugeInterface::class);

        $this->assertTrue($reflection->isInterface());
        $this->assertContains(Gauge::class, $reflection->getInterfaceNames());
    }

    public function testReflectionMatchesFixtureContract(): void
    {
        $reflection = new ReflectionClass(GaugeInterface::class);
        $expected = [
            'measure' => ['int', ['label' => 'string', 'step' => 'int']],
            'describe' => ['string', []],
            'copy' => [Gauge::class, []],
            'reset' => ['void', []],
        ];

        foreach ($expected as $name => [$return, $parameters]) {
            $method = $reflection->getMethod($name);
            $type = $method->getReturnType();

            $this->assertInstanceOf(ReflectionNamedType::class, $type, $name);
            $this->assertSame($return, $type->getName(), $name);
            $this->assertTrue($method->isAbstract(), $name);

            $actual = [];
            foreach ($method->getParameters() as $parameter) {
                $actual[$parameter->getName()] = (string) $parameter->getType();
            }

            $this->assertSame($parameters, $actual, $name);
        }

        $step = $reflection->getMethod('measure')->getParameters()[1];

        $this->assertTrue($step->isDefaultValueAvailable());
        $this->assertSame(1, $step->getDefaultValue());
    }

    public function testConstantsCanBeRead(): void
    {
        $this->assertSame('item', Gauge::UNIT);
        $this->assertSame(10, Gauge::LIMIT);
        $this->assertSame(10, GaugeInterface::LIMIT);
        $this->assertSame(['UNIT' => 'item', 'LIMIT' => 10], (new ReflectionClass(Gauge::class))->getConstants());
    }

    public function testCompiledImplementersAreInstancesOfTheFixtureParent(): void
    {
        $this->assertInstanceOf(Gauge::class, new Dial());
        $this->assertInstanceOf(GaugeInterface::class, new Dial());
        $this->assertInstanceOf(Gauge::class, new Needle());
        $this->assertInstanceOf(\Countable::class, new Needle());
    }

    public function testPhpImplementerIsAnInstanceOfTheFixtureParent(): void
    {
        $this->assertInstanceOf(Gauge::class, new PhpGauge());
        $this->assertContains(Gauge::class, (new ReflectionClass(PhpGauge::class))->getInterfaceNames());
    }

    public function testPhpImplementerOfTheZephirInterfaceIsAnInstanceOfTheFixtureParent(): void
    {
        $gauge = new PhpGaugeInterface();

        $this->assertInstanceOf(GaugeInterface::class, $gauge);
        $this->assertInstanceOf(Gauge::class, $gauge);
        $this->assertSame(1, (new GaugeReader())->read($gauge));
    }

    public function testAPhpReturnCanNarrowTheFixtureParentToTheZephirInterface(): void
    {
        $this->assertInstanceOf(GaugeInterface::class, (new PhpGaugeInterface())->copy());
        $this->assertInstanceOf(Gauge::class, (new Dial())->copy());
        $this->assertInstanceOf(Gauge::class, (new Needle())->copy());
    }

    public function testEveryImplementerPassesAParameterTypedWithTheFixtureParent(): void
    {
        $reader = new GaugeReader();

        $this->assertSame(1, $reader->read(new Dial()));
        $this->assertSame(1, $reader->read(new Needle()));
        $this->assertSame(1, $reader->read(new PhpGauge()));
    }

    public function testCompiledImplementerBehaves(): void
    {
        $dial = new Dial();
        $dial->measure('a', 3);

        $this->assertCount(3, $dial);
        $this->assertSame('dial', $dial->describe());

        $dial->reset();

        $this->assertCount(0, $dial);
    }
}
