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
use Zephir\AliasManager;
use Zephir\Test\Fixture\Stubs\TypeRendererProbe;

/**
 * The PHP type each Zephir type node renders as.
 */
final class TypeRendererTest extends TestCase
{
    private ?TypeRendererProbe $testSubject = null;

    private ?AliasManager $aliasManager = null;

    protected function setUp(): void
    {
        $this->testSubject  = new TypeRendererProbe();
        $this->aliasManager = new AliasManager();
    }

    public function typeProvider(): array
    {
        return [
            'array'    => ['array', 'array'],
            'object'   => ['object', 'object'],
            'bool'     => ['bool', 'bool'],
            'boolean'  => ['boolean', 'bool'],
            'double'   => ['double', 'float'],
            'int'      => ['int', 'int'],
            'uint'     => ['uint', 'int'],
            'long'     => ['long', 'int'],
            'ulong'    => ['ulong', 'int'],
            'uchar'    => ['uchar', 'int'],
            'char'     => ['char', 'string'],
            'string'   => ['string', 'string'],
            'null'     => ['null', 'null'],
            'false'    => ['false', 'false'],
            'true'     => ['true', 'true'],
        ];
    }

    /**
     * @dataProvider typeProvider
     */
    public function testMapsAZephirTypeToItsPhpType(string $zephir, string $php): void
    {
        $this->assertSame($php, $this->testSubject->mapNode(['data-type' => $zephir], $this->aliasManager));
    }

    public function testATypeWithoutAPhpHintHasNone(): void
    {
        $this->assertNull($this->testSubject->mapNode(['data-type' => 'variable'], $this->aliasManager));
        $this->assertNull($this->testSubject->mapNode(['data-type' => 'resource'], $this->aliasManager));
        $this->assertNull($this->testSubject->mapNode([], $this->aliasManager));
    }

    public function testCallableIsAHintOnlyWhenExact(): void
    {
        $this->assertNull($this->testSubject->mapNode(['data-type' => 'callable'], $this->aliasManager));
        $this->assertSame(
            'callable',
            $this->testSubject->mapNode(['data-type' => 'callable'], $this->aliasManager, true)
        );
    }

    public function testAClassIsRenderedAsWritten(): void
    {
        $this->assertSame(
            'Vendor\\Thing',
            $this->testSubject->mapNode(['cast' => ['value' => 'Vendor\\Thing']], $this->aliasManager)
        );
    }

    public function testAnAliasedClassIsRenderedAbsolute(): void
    {
        $this->aliasManager->add(['aliases' => [['name' => 'Vendor\\Thing', 'alias' => 'Other']]]);

        $this->assertSame(
            '\\Vendor\\Thing',
            $this->testSubject->mapNode(['cast' => ['value' => 'Other']], $this->aliasManager)
        );
    }

    public function testAUnionSkipsTheMembersWithoutAHint(): void
    {
        $members = [['data-type' => 'int'], ['data-type' => 'variable'], ['data-type' => 'null']];

        $this->assertSame('int|null', $this->testSubject->buildUnion($members, $this->aliasManager));
        $this->assertSame('', $this->testSubject->buildUnion([['data-type' => 'variable']], $this->aliasManager));
    }

    public function testAnExactUnionKeepsCallable(): void
    {
        $members = [['data-type' => 'callable'], ['data-type' => 'string']];

        $this->assertSame('string', $this->testSubject->buildUnion($members, $this->aliasManager));
        $this->assertSame('callable|string', $this->testSubject->buildUnion($members, $this->aliasManager, true));
    }
}
