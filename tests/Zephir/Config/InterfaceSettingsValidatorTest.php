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

namespace Zephir\Test\Config;

use PHPUnit\Framework\TestCase;
use Zephir\Config;
use Zephir\Config\InterfaceSettingsValidator;
use Zephir\Exception;

use function json_encode;
use function sprintf;

/**
 * Which values of the parent interface settings are rejected, and with what message.
 */
final class InterfaceSettingsValidatorTest extends TestCase
{
    private ?Config $config = null;

    private ?InterfaceSettingsValidator $testSubject = null;

    protected function setUp(): void
    {
        $this->config      = new Config();
        $this->testSubject = new InterfaceSettingsValidator($this->config);
    }

    public function testTheDefaultListsAreValid(): void
    {
        $this->expectNotToPerformAssertions();

        $this->testSubject->validate();
    }

    public function testEveryModeIsValid(): void
    {
        foreach (['none', 'flatten', 'embed', 'drop'] as $mode) {
            $this->config->set('interface-parents', $mode, 'extra');

            $this->testSubject->validate();
        }

        $this->assertSame('drop', $this->config->get('interface-parents', 'extra'));
    }

    public function testAnUnknownModeIsRejected(): void
    {
        $this->config->set('interface-parents', 'bogus', 'extra');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            'Invalid value "bogus" for the extra.interface-parents setting (--interface-parents=<value>): '
            . 'expected one of none, flatten, embed, drop'
        );

        $this->testSubject->validate();
    }

    public function testTheTrueOfAFlagWithoutAValueIsRejectedAsAMode(): void
    {
        $this->config->set('interface-parents', true, 'extra');

        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Invalid value true for the extra.interface-parents setting');

        $this->testSubject->validate();
    }

    public function invalidListProvider(): array
    {
        $exclude    = 'interface-parents-exclude';
        $optional   = 'optional-interfaces';
        $extensions = 'optional-extensions';

        return [
            'exclude, a string'          => [$exclude, 'extra', 'Vendor\\Thing'],
            'exclude, keyed'             => [$exclude, 'extra', ['a' => 'Vendor\\Thing']],
            'exclude, gap in the keys'   => [$exclude, 'extra', [1 => 'Vendor\\Thing']],
            'exclude, a number'          => [$exclude, 'extra', [5]],
            'exclude, an empty name'     => [$exclude, 'extra', ['']],
            'optional, a string'         => [$optional, 'extra', 'Vendor\\Thing'],
            'optional, keyed'            => [$optional, 'extra', ['a' => 'Vendor\\Thing']],
            'optional, a number'         => [$optional, 'extra', [5]],
            'optional, an empty name'    => [$optional, 'extra', ['']],
            'extensions, a string'       => [$extensions, 'requires', 'psr'],
            'extensions, keyed'          => [$extensions, 'requires', ['a' => 'psr']],
            'extensions, a number'       => [$extensions, 'requires', [5]],
            'extensions, an empty name'  => [$extensions, 'requires', ['']],
            'extensions, a quote'        => [$extensions, 'requires', ['ps"r']],
            'extensions, a dash'         => [$extensions, 'requires', ['my-ext']],
            'extensions, a leading dash' => [$extensions, 'requires', ['-ext']],
        ];
    }

    /**
     * @dataProvider invalidListProvider
     */
    public function testAValueThatIsNotAListOfValidNamesIsRejected(string $key, string $section, mixed $value): void
    {
        $this->config->set($key, $value, $section);

        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            sprintf(
                'Invalid value %s for the %s.%s setting: expected a list of %s names',
                json_encode($value),
                $section,
                $key,
                'optional-extensions' === $key ? 'extension' : 'interface'
            )
        );

        $this->testSubject->validate();
    }

    public function testAListOfValidNamesIsAccepted(): void
    {
        $this->config->set('interface-parents-exclude', ['\\Vendor\\Thing', 'Other'], 'extra');
        $this->config->set('optional-interfaces', ['\\Vendor\\Thing', 'Other'], 'extra');
        $this->config->set('optional-extensions', ['psr', 'my_ext2', 'Phalcon'], 'requires');

        $this->testSubject->validate();

        $this->assertSame(['psr', 'my_ext2', 'Phalcon'], $this->config->get('optional-extensions', 'requires'));
    }

    public function testTheListsAreCheckedInTheirOwnOrder(): void
    {
        $this->config->set('interface-parents-exclude', [''], 'extra');
        $this->config->set('optional-interfaces', [''], 'extra');
        $this->config->set('optional-extensions', [''], 'requires');

        $this->expectExceptionMessage('extra.interface-parents-exclude');

        $this->testSubject->validate();
    }
}
