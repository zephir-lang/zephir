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
use function substr_count;

/**
 * A memory frame lives on the C stack of its function, with one slot for
 * each variable the function declares, so opening it allocates nothing. A
 * `string` parameter defaulting to a literal or to null opens no frame: the
 * literal is made once for the process, like other literals, and null needs
 * no release. A native string return restores the frame whenever the
 * function has one, whatever comes after it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2798
 */
final class Issue2798Test extends TestCase
{
    use CompilesZephirSource;

    private const SOURCE = <<<'ZEP'
namespace Stub\Issue2798;

class Frames
{
    public function literalDefault(string text = "literal default") -> string
    {
        return text;
    }

    public function nullDefault(string text = null)
    {
        return text;
    }

    public function framed()
    {
        var a, b;

        let a = this->noop();
        let b = this->noop();

        return [a, b];
    }

    public function earlyReturn(string text) -> string
    {
        if text != "x" {
            return text;
        }

        this->noop();

        return text;
    }

    public function noop()
    {
    }
}
ZEP;

    private string $generated = '';

    protected function setUp(): void
    {
        $this->setUpCodeGen('zephir_issue2798_', ['stub/issue2798']);
        $this->compileSource('Stub\\Issue2798\\Frames', 'stub/issue2798/frames.zep', self::SOURCE);
        $this->generated = $this->generatedC('stub/issue2798/frames.zep');
    }

    protected function tearDown(): void
    {
        $this->tearDownCodeGen();
    }

    public function testShouldOpenNoFrameForALiteralDefault(): void
    {
        $body = $this->method('literalDefault');

        $this->assertStringNotContainsString('zephir_memory_grow_stack(', $body);
        $this->assertStringNotContainsString('zend_string_init(', $body);
        $this->assertStringContainsString('text = ZEPHIR_INTERNED(', $body);
        $this->assertStringContainsString('RETURN_STR(zend_string_copy(text));', $body);
    }

    public function testShouldOpenNoFrameForANullDefault(): void
    {
        $body = $this->method('nullDefault');

        $this->assertStringNotContainsString('zephir_memory_grow_stack(', $body);
        $this->assertStringNotContainsString('ZEPHIR_INIT_VAR(', $body);
        $this->assertStringContainsString('ZVAL_NULL(&text_zv);', $body);
    }

    public function testShouldOpenAFrameWithoutAllocating(): void
    {
        $body = $this->method('framed');

        $this->assertStringNotContainsString('pecalloc(', $body);
        $this->assertStringContainsString('ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;', $body);
        $this->assertSame(
            1,
            preg_match('/zval \*ZEPHIR_METHOD_SLOTS\[(\d+)\];/', $body, $slots),
            'The frame must declare its slots on the C stack'
        );
        $this->assertSame(
            substr_count($body, 'ZVAL_UNDEF(&'),
            (int) $slots[1],
            'The frame must have one slot for each variable it may register'
        );
        $this->assertStringContainsString(
            'zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, ' . $slots[1] . ', __func__);',
            $body
        );
    }

    public function testShouldRestoreTheFrameOnAReturnBeforeTheCallOpeningIt(): void
    {
        $body = $this->method('earlyReturn');

        $this->assertStringContainsString('zephir_memory_grow_stack(', $body);
        $this->assertSame(2, substr_count($body, 'RETURN_MM_STR(zend_string_copy(text));'));
        $this->assertStringNotContainsString('RETURN_STR(', $body);
    }

    private function method(string $name): string
    {
        $body = $this->methodBody($this->generated, 'PHP_METHOD(Stub_Issue2798_Frames, ' . $name . ')');
        $this->assertNotSame('', $body, 'Generated method ' . $name . ' not found');

        return $body;
    }
}
