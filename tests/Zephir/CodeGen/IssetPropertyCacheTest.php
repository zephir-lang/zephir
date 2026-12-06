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

/**
 * Verifies that isset(obj->staticProp) passes a property name made once for
 * the process, kept in a slot of the method, rather than a fresh
 * zend_string_init per call.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2385
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
final class IssetPropertyCacheTest extends TestCase
{
    use CompilesZephirSource;

    protected function setUp(): void
    {
        $this->setUpCodeGen('zephir_isset_cache_test_', ['stub/issue2385']);
    }

    protected function tearDown(): void
    {
        $this->tearDownCodeGen();
    }

    public function testStaticPropertyIssetEmitsCachedZendString(): void
    {
        $zep = <<<'ZEP'
namespace Stub\Issue2385;

class Cache
{
    public foo;

    public function check() -> bool
    {
        return isset(this->foo);
    }
}
ZEP;
        $c = $this->compileZep('Stub\\Issue2385\\Cache', 'stub/issue2385/cache.zep', $zep);

        $body = $this->methodBody($c, 'PHP_METHOD(Stub_Issue2385_Cache, check)');
        $this->assertNotSame('', $body, 'Could not locate check() body.');

        $this->assertMatchesRegularExpression(
            '/ZEND_TLS zend_string \*_zephir_interned\[1\];/',
            $body,
            "Expected a method slot for the made property name.\n$body"
        );

        $this->assertStringContainsString(
            'zephir_isset_property_value_fast(',
            $body,
            "Expected the cache-aware fast helper to be called.\n$body"
        );

        // The old per-call zend_string_init path must NOT appear for the
        // static-name isset — the cached fast helper supersedes it.
        $this->assertStringNotContainsString(
            'zephir_isset_property_value(&this_ptr',
            $body,
            "Expected the cache helper to replace the alloc-per-call helper.\n$body"
        );
    }

    public function testRepeatedAccessReusesSameSlot(): void
    {
        $zep = <<<'ZEP'
namespace Stub\Issue2385;

class CacheReuse
{
    public foo;

    public function checkTwice() -> bool
    {
        if isset(this->foo) {
            if isset(this->foo) {
                return true;
            }
        }
        return false;
    }
}
ZEP;
        $c = $this->compileZep('Stub\\Issue2385\\CacheReuse', 'stub/issue2385/cachereuse.zep', $zep);

        $body = $this->methodBody($c, 'PHP_METHOD(Stub_Issue2385_CacheReuse, checkTwice)');
        $this->assertNotSame('', $body, 'Could not locate checkTwice() body.');

        // Exactly one cache slot should be emitted for the same property
        // checked twice within a single method body.
        $count = preg_match_all('/ZEPHIR_INTERNED\(_zephir_interned\[0\], "foo"\)/', $body);
        $this->assertSame(
            2,
            $count,
            "Expected both isset of the same property to share one slot; got $count.\n$body"
        );
        $this->assertStringContainsString('ZEND_TLS zend_string *_zephir_interned[1];', $body);
    }

    /**
     * The slot is declared at function scope, so `isset` in one block and
     * `empty` after it share it without the second use falling out of scope.
     */
    public function testSlotIsDeclaredOutsideTheBlockThatFirstUsesIt(): void
    {
        $zep = <<<'ZEP'
namespace Stub\Issue2385;

class CacheBlocks
{
    public foo;

    public function either(bool first) -> bool
    {
        if first {
            return isset this->foo;
        }

        return empty this->foo;
    }
}
ZEP;
        $c = $this->compileZep('Stub\\Issue2385\\CacheBlocks', 'stub/issue2385/cacheblocks.zep', $zep);

        $body = $this->methodBody($c, 'PHP_METHOD(Stub_Issue2385_CacheBlocks, either)');
        $this->assertNotSame('', $body, 'Could not locate either() body.');

        $this->assertSame(1, preg_match_all('/ZEND_TLS zend_string \*_zephir_interned\[1\];/', $body), $body);
        $this->assertLessThan(strpos($body, 'if (first)'), strpos($body, 'ZEND_TLS zend_string *'), $body);
    }

    private function compileZep(string $className, string $relPath, string $zep): string
    {
        $this->compileSource($className, $relPath, $zep);

        return $this->generatedC($relPath);
    }
}
