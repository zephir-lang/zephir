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

namespace Zephir\Test\BlackBox;

use PHPUnit\Framework\TestCase;

use function substr_count;

/**
 * A `for` loop over a value whose type is only known at run time emits its
 * body once: the kernel fetches each key and value from an array or from the
 * object's engine iterator, so the loop has no second, object-only copy.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2803
 */
final class Issue2803Test extends TestCase
{
    use GeneratesStubProject;

    protected function setUp(): void
    {
        $this->setUpStubProject();
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    public function testBodyIsEmittedOnce(): void
    {
        $generated = $this->generateOk(
            'once.zep',
            <<<'ZEP'
                namespace Stub;

                class Once
                {
                    public function walk(var source) -> string
                    {
                        var k, v;
                        string out = "";

                        for k, v in source {
                            let out .= "issue2803-outer";
                        }

                        return out;
                    }

                    public function nested(var source) -> string
                    {
                        var inner, v;
                        string out = "";

                        for inner in source {
                            for v in inner {
                                let out .= "issue2803-inner";
                            }
                        }

                        return out;
                    }
                }
                ZEP,
        );

        $this->assertSame(1, substr_count($generated, '(&out, "issue2803-outer"'));
        $this->assertSame(1, substr_count($generated, '(&out, "issue2803-inner"'));
        $this->assertStringNotContainsString('"rewind"', $generated);
        $this->assertStringNotContainsString('"current"', $generated);
    }

    /**
     * The loop calls into the kernel's iterator helpers, so the file includes
     * their header even when nothing else in it needs the header.
     */
    public function testLoopIncludesTheIteratorHeader(): void
    {
        $generated = $this->generateOk(
            'header.zep',
            <<<'ZEP'
                namespace Stub;

                class Header
                {
                    public function count(var source) -> int
                    {
                        var v;
                        int n = 0;

                        for v in source {
                            let n++;
                        }

                        return n;
                    }
                }
                ZEP,
        );

        $this->assertStringContainsString('zephir_foreach_next(', $generated);
        $this->assertStringContainsString('#include "kernel/iterator.h"', $generated);
    }

    /**
     * `for v in iterator(x)` keeps its place in a generator like any other loop.
     */
    public function testIteratorBuiltinLoopCanYield(): void
    {
        $generated = $this->generateOk(
            'yields.zep',
            <<<'ZEP'
                namespace Stub;

                class Yields
                {
                    public function each(var source)
                    {
                        var v;

                        for v in iterator(source) {
                            yield v;
                        }
                    }
                }
                ZEP,
        );

        $this->assertStringContainsString('zephir_foreach_next(', $generated);
    }
}
