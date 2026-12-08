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

use function preg_match_all;
use function preg_quote;

/**
 * A literal array key, property name or superglobal name is made once for
 * the process and kept in a slot of the C function that uses it, so no call
 * copies or hashes it again: each use is `ZEPHIR_INTERNED(slot, "text")`,
 * never `SL("text")` or a `ZVAL_STRING()` box. Only the declarations a module
 * makes at startup keep `add_assoc_*_ex()`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
final class Issue2794Test extends TestCase
{
    use CompilesZephirSource;

    private const SOURCE = <<<'ZEP'
namespace Stub\Issue2794;

class Keys
{
    const MAP = ["constant": 1];

    public items = [];

    public text = "";

    public static sitems = [];

    public function literal(var v)
    {
        return ["long": 1, "double": 1.5, "string": "str", "var": v];
    }

    public function readDim(var a)
    {
        return a["key"];
    }

    public function issetValue(var a)
    {
        return isset a["key"];
    }

    public function issetFetch(var a)
    {
        var v;

        if fetch v, a["key"] {
            return v;
        }

        return null;
    }

    public function emptyDim(var a)
    {
        return empty a["key"];
    }

    public function unsetDim(var a)
    {
        unset a["key"];

        return a;
    }

    public function update(var a, var v)
    {
        let a["key"] = v;

        return a;
    }

    public function multi(var a, var v)
    {
        let a["outer"]["key"] = v;

        return a;
    }

    public function assignOp(var a)
    {
        let a["key"] += 1;

        return a;
    }

    public function unsetPath(var a)
    {
        unset a["outer"]["key"];

        return a;
    }

    public function propertyArray(var v)
    {
        let this->items["key"] = v;
        let this->items[] = v;
        let this->items["outer"]["key"] = v;
        unset this->items["key"];
    }

    public static function staticArray(var v)
    {
        let self::sitems["key"] = v;
    }

    public function superglobal()
    {
        return _GET["key"];
    }

    public function setSuperglobal(var v)
    {
        let _POST = v;
    }

    public function named()
    {
        var m;

        preg_match(pattern: "/a/", subject: "a", matches: m);

        return str_pad(string: "a", length: 2);
    }

    public function callUserFunc()
    {
        return call_user_func("str_pad", "a", length: 2);
    }

    public function repeated(var a)
    {
        return [a["key"], a["key"], isset a["key"], a["other"]];
    }

    public function propertyRead()
    {
        var items;

        let items = this->items;

        return items;
    }

    public function escapes(var a)
    {
        return [a["\z"], a["\u{41}"]];
    }

    public function valueEscapes(var a)
    {
        let a["key"] = "\z";
        let this->text = "\z";

        return a;
    }

    public function symbol(var v)
    {
        let {"name"} = v;
    }
}
ZEP;

    private string $generated = '';

    protected function setUp(): void
    {
        $this->setUpCodeGen('zephir_issue2794_', ['stub/issue2794']);
        $this->compileSource('Stub\\Issue2794\\Keys', 'stub/issue2794/keys.zep', self::SOURCE);
        $this->generated = $this->generatedC('stub/issue2794/keys.zep');
    }

    protected function tearDown(): void
    {
        $this->tearDownCodeGen();
    }

    public function testShouldBuildAnArrayLiteralWithMadeKeys(): void
    {
        $body = $this->method('literal');

        $this->assertPassesInterned($body, 'zephir_array_add_key_long', 'long');
        $this->assertPassesInterned($body, 'zephir_array_add_key_double', 'double');
        $this->assertPassesInterned($body, 'zephir_array_add_key_stringl', 'string');
        $this->assertPassesInterned($body, 'zephir_array_update_key', 'var');
        $this->assertStringNotContainsString('add_assoc_', $body);
    }

    public function testShouldReadAndWriteWithAMadeKey(): void
    {
        $this->assertPassesInterned($this->method('readDim'), 'zephir_array_fetch_key', 'key');
        $this->assertPassesInterned($this->method('issetValue'), 'zephir_array_isset_value_key', 'key');
        $this->assertPassesInterned($this->method('issetFetch'), 'zephir_array_isset_key_fetch', 'key');
        $this->assertPassesInterned($this->method('emptyDim'), 'zephir_isempty_dim_key', 'key');
        $this->assertPassesInterned($this->method('unsetDim'), 'zephir_array_unset_key', 'key');
        $this->assertPassesInterned($this->method('update'), 'zephir_array_update_key', 'key');
    }

    public function testShouldPassMadeKeysToTheMultiKeyHelpers(): void
    {
        $this->assertMatchesRegularExpression(
            '/zephir_array_update_multi\([^;]*SL\("kk"\), 2, '
            . $this->interned('outer') . ', ' . $this->interned('key') . '\);/',
            $this->method('multi')
        );

        $this->assertMatchesRegularExpression(
            '/zephir_array_assign_op\([^;]*SL\("k"\), 1, ' . $this->interned('key') . '\);/',
            $this->method('assignOp')
        );
    }

    /**
     * `array_key_exists("key", a)` boxes its key the same way, through an
     * optimizer this harness does not load; the stub extension covers it.
     */
    public function testShouldBoxAMadeKeyInsteadOfCopyingIt(): void
    {
        $body = $this->method('unsetPath');

        $this->assertMatchesRegularExpression('/ZVAL_INTERNED_STR\([^;]*' . $this->interned('key') . '\);/', $body);
        $this->assertStringNotContainsString('ZVAL_STRING(', $body);
    }

    public function testShouldWritePropertyArraysWithMadeNames(): void
    {
        $body = $this->method('propertyArray');

        $this->assertPassesInterned($body, 'zephir_update_property_array_cached', 'items');
        $this->assertPassesInterned($body, 'zephir_update_property_array_append_cached', 'items');
        $this->assertPassesInterned($body, 'zephir_update_property_array_multi_cached', 'items');
        $this->assertPassesInterned($body, 'zephir_unset_property_array_cached', 'items');
        $this->assertStringNotContainsString('ZVAL_STRING(', $body);

        $this->assertMatchesRegularExpression(
            '/zephir_update_static_property_array_multi_cached\([^;]*SL\("k"\), 1, ' . $this->interned('key') . '\);/',
            $this->method('staticArray')
        );
    }

    public function testShouldNameSuperglobalsWithMadeNames(): void
    {
        $this->assertPassesInterned($this->method('superglobal'), 'zephir_get_global_fast', '_GET');
        $this->assertPassesInterned($this->method('setSuperglobal'), 'zephir_set_global_fast', '_POST');
        $this->assertPassesInterned($this->method('symbol'), 'zephir_set_symbol_key', 'name');
    }

    public function testShouldNameNamedArgumentsWithMadeKeys(): void
    {
        $body = $this->method('named');

        $this->assertPassesInterned($body, 'zend_hash_update', 'matches');
        $this->assertPassesInterned($body, 'zephir_array_update_key', 'string');
        $this->assertPassesInterned($this->method('callUserFunc'), 'zephir_array_update_key', 'length');
    }

    public function testShouldDeclareOneSlotForEachDistinctText(): void
    {
        $body = $this->method('repeated');

        $this->assertSame(1, preg_match_all('/ZEND_TLS zend_string \*_zephir_interned\[2\];/', $body));
        $this->assertSame(4, preg_match_all('/ZEPHIR_INTERNED\(_zephir_interned\[(\d)\], "(key|other)"\)/', $body, $uses));
        $this->assertSame(['0', '0', '0', '1'], $uses[1]);
    }

    public function testShouldReadPropertiesThroughTheSameSlots(): void
    {
        $this->assertPassesInterned($this->method('propertyRead'), 'zephir_read_property_cached', 'items');
        $this->assertStringNotContainsString('_zephir_prop_', $this->generated);
    }

    public function testShouldSpellPhpEscapesForC(): void
    {
        $body = $this->method('escapes');

        $this->assertStringContainsString('ZEPHIR_INTERNED(_zephir_interned[0], "\\\\z")', $body);
        $this->assertStringContainsString('ZEPHIR_INTERNED(_zephir_interned[1], "\\101")', $body);

        $values = $this->method('valueEscapes');
        $this->assertSame(2, preg_match_all('/"\\\\\\\\z"/', $values), $values);
    }

    public function testShouldKeepStartupDeclarationsAsTheyWere(): void
    {
        $this->assertStringContainsString('add_assoc_long_ex(&_zc0, SL("constant"), 1);', $this->generated);
    }

    private function method(string $name): string
    {
        $body = $this->methodBody($this->generated, 'PHP_METHOD(Stub_Issue2794_Keys, ' . $name . ')');
        $this->assertNotSame('', $body, "PHP_METHOD for $name should have been emitted");

        return $body;
    }

    private function interned(string $text): string
    {
        return 'ZEPHIR_INTERNED\(_zephir_interned\[\d+\], "' . preg_quote($text, '/') . '"\)';
    }

    private function assertPassesInterned(string $body, string $function, string $text): void
    {
        $this->assertMatchesRegularExpression(
            '/' . preg_quote($function, '/') . '\([^;]*' . $this->interned($text) . '/',
            $body,
            "$function should get the made \"$text\""
        );
        $this->assertStringNotContainsString('SL("' . $text . '")', $body);
    }
}
