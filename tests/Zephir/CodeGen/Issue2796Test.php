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

namespace Zephir\Test\CodeGen;

use PHPUnit\Framework\TestCase;

use function preg_match;
use function preg_quote;

/**
 * An offset write, an append, an offset unset or a write-context fetch of
 * `this->p`, and `isset`, `empty` or `unset` of it, hand the engine the
 * property's inline cache slot, the one its reads and writes already use, as
 * PHP hands its opcode's slot to get_property_ptr_ptr(), has_property() and
 * unset_property(). Another object's property stays uncached, and so does a
 * trait's own method: PHP copies it into every class using the trait, each
 * copy with a scope of its own.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */
final class Issue2796Test extends TestCase
{
    use CompilesZephirSource;

    private const SOURCE = <<<'ZEP'
namespace Stub\Issue2796;

class Sites
{
    public items = [];

    public function read()
    {
        var items;

        let items = this->items;

        return items;
    }

    public function write(var k, var v)
    {
        let this->items[k] = v;
    }

    public function append(var v)
    {
        let this->items[] = v;
    }

    public function multi(var k, var v)
    {
        let this->items[k]["inner"] = v;
    }

    public function multiAppend(var k, var v)
    {
        let this->items[k][] = v;
    }

    public function unsetOffset(var k)
    {
        unset this->items[k];
    }

    public function unsetNested(var k)
    {
        unset this->items[k]["inner"];
    }

    public function concatOffset(var k, string v)
    {
        let this->items[k] .= v;
    }

    public function byReference()
    {
        return array_shift(this->items);
    }

    public function unsetWhole()
    {
        unset this->items;
    }

    public function unsetBrace()
    {
        unset this->{"items"};
    }

    public function issetWhole() -> bool
    {
        return isset this->items;
    }

    public function emptyWhole() -> bool
    {
        return empty this->items;
    }

    public function other(var o, var k, var v)
    {
        let o->items[k] = v;
        unset o->items[k];
    }
}
ZEP;

    private const TRAIT = <<<'ZEP'
namespace Stub\Issue2796;

trait Bag
{
    private items = [];

    public function put(var k, var v)
    {
        let this->items[k] = v;
    }

    public function all()
    {
        var items;

        let items = this->items;

        return items;
    }
}
ZEP;

    private string $generated = '';

    protected function setUp(): void
    {
        $this->setUpCodeGen('zephir_issue2796_', ['stub/issue2796']);
        $this->compileSource('Stub\\Issue2796\\Sites', 'stub/issue2796/sites.zep', self::SOURCE);
        $this->generated = $this->generatedC('stub/issue2796/sites.zep');
    }

    protected function tearDown(): void
    {
        $this->tearDownCodeGen();
    }

    /**
     * @return array<string, array{string, string}>
     */
    public static function cachedSites(): array
    {
        return [
            'offset write'      => ['write', 'zephir_update_property_array_cached'],
            'append'            => ['append', 'zephir_update_property_array_append_cached'],
            'nested write'      => ['multi', 'zephir_update_property_array_multi_cached'],
            'nested append'     => ['multiAppend', 'zephir_update_property_array_multi_cached'],
            'offset unset'      => ['unsetOffset', 'zephir_unset_property_array_cached'],
            'nested unset'      => ['unsetNested', 'zephir_fetch_property_write_cached'],
            'compound offset'   => ['concatOffset', 'zephir_fetch_property_rw_cached'],
            'by-reference'      => ['byReference', 'zephir_property_reference_cached'],
            'unset'             => ['unsetWhole', 'zephir_unset_property_cached'],
            'unset brace'       => ['unsetBrace', 'zephir_unset_property_cached'],
            'isset'             => ['issetWhole', 'zephir_isset_property_cached'],
            'empty'             => ['emptyWhole', 'zephir_isempty_property_cached'],
        ];
    }

    /**
     * @dataProvider cachedSites
     */
    public function testShouldPassThePropertyCacheSlotOfThisToTheEngine(string $method, string $function): void
    {
        $slot = $this->readSlot();

        $this->assertNotSame('0', $slot, 'A read of this->items should be cached');
        $this->assertMatchesRegularExpression(
            '/' . preg_quote($function, '/') . '\((?:&\w+, )?this_ptr, ' . $this->interned('items') . ', ' . $slot . '[,)]/',
            $this->method($method),
            "$function should get the slot the read of this->items uses"
        );
    }

    public function testShouldNotCacheThePropertyOfAnotherObject(): void
    {
        $body = $this->method('other');

        $this->assertMatchesRegularExpression(
            '/zephir_update_property_array_cached\(&?o, ' . $this->interned('items') . ', 0, /',
            $body
        );
        $this->assertMatchesRegularExpression(
            '/zephir_unset_property_array_cached\(&?o, ' . $this->interned('items') . ', 0, /',
            $body
        );
    }

    public function testShouldNotCacheThePropertiesOfATraitMethod(): void
    {
        $this->compileSource('Stub\\Issue2796\\Bag', 'stub/issue2796/bag.zep', self::TRAIT);
        $generated = $this->generatedC('stub/issue2796/bag.zep');

        $this->assertMatchesRegularExpression(
            '/zephir_update_property_array_cached\(this_ptr, ' . $this->interned('items') . ', 0, /',
            $this->methodBody($generated, 'PHP_METHOD(Stub_Issue2796_Bag, put)')
        );
        $this->assertMatchesRegularExpression(
            '/zephir_read_property_cached\(&\w+, this_ptr, ' . $this->interned('items') . ', 0, /',
            $this->methodBody($generated, 'PHP_METHOD(Stub_Issue2796_Bag, all)')
        );
    }

    private function readSlot(): string
    {
        $matched = preg_match(
            '/zephir_read_property_cached\(&\w+, this_ptr, ' . $this->interned('items') . ', (\d+), /',
            $this->method('read'),
            $slot
        );
        $this->assertSame(1, $matched, 'The read of this->items should go through its cache slot');

        return $slot[1];
    }

    private function method(string $name): string
    {
        $body = $this->methodBody($this->generated, 'PHP_METHOD(Stub_Issue2796_Sites, ' . $name . ')');
        $this->assertNotSame('', $body, "PHP_METHOD for $name should have been emitted");

        return $body;
    }

    private function interned(string $text): string
    {
        return 'ZEPHIR_INTERNED\(_zephir_interned\[\d+\], "' . preg_quote($text, '/') . '"\)';
    }
}
