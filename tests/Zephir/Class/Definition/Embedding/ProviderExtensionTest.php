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
use Zephir\Class\Definition\Embedding\ProviderExtension;

use function extension_loaded;

final class ProviderExtensionTest extends TestCase
{
    public function testABundledExtensionNeedsNoRequirement(): void
    {
        $provider = new ProviderExtension();

        $this->assertNull($provider->getUnrequiredProvider('Countable', []));
        $this->assertNull($provider->getUnrequiredProvider('\\JsonSerializable', []));
        $this->assertNull($provider->getUnrequiredProvider('Stringable', []));
        $this->assertNull($provider->getUnrequiredProvider('Iterator', []));
    }

    public function testAnInterfaceNoExtensionProvidesNeedsNoRequirement(): void
    {
        $this->assertNull((new ProviderExtension())->getUnrequiredProvider('Zephir\\Test\\Nothing\\Missing', []));
    }

    public function testANonBundledExtensionHasToBeRequired(): void
    {
        if (!extension_loaded('psr')) {
            $this->markTestSkipped('The psr extension is not loaded');
        }

        $provider = new ProviderExtension();

        $this->assertSame('psr', $provider->getUnrequiredProvider('Psr\\Log\\LoggerInterface', []));
        $this->assertSame('psr', $provider->getUnrequiredProvider('Psr\\Log\\LoggerInterface', ['other']));
        $this->assertNull($provider->getUnrequiredProvider('Psr\\Log\\LoggerInterface', ['PSR']));
    }

    public function testBundledExtensionsThatReportAnotherVersionCountAsBundled(): void
    {
        $provider = new ProviderExtension();

        foreach (['dom', 'DOM', 'mysqlnd', 'zip'] as $extension) {
            $this->assertTrue($provider->isBundled($extension));
        }

        $this->assertTrue($provider->isBundled('Core'));
        $this->assertTrue($provider->isBundled('standard'));
        $this->assertFalse($provider->isBundled('not_an_extension'));
    }
}
