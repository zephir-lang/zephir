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

use function array_filter;
use function array_map;
use function array_unique;
use function array_values;
use function bin2hex;
use function count;
use function explode;
use function file_get_contents;
use function file_put_contents;
use function json_encode;
use function mkdir;
use function preg_match;
use function preg_match_all;
use function random_bytes;
use function range;
use function sort;
use function str_contains;
use function str_replace;
use function sys_get_temp_dir;

/**
 * A call with named arguments by a method name known at compile time gets
 * the call site's inline cache record like any other call: its resolve step,
 * the binding check of each named argument and the call itself share one
 * record, which keeps the method's name made once. No record is declared and
 * left unused.
 *
 * Generate-only: the behavior is pinned by tests/zept/issue2793_named.zept.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2793
 */
final class Issue2793Test extends TestCase
{
    use RunsZephirCommands;

    private string $projectDir;

    /**
     * @return iterable<string, array{0: string}>
     */
    public static function callProvider(): iterable
    {
        yield 'method'       => ['ZEPHIR_RETURN_CALL_CLASS_METHOD_NAMED_CACHED(zephir_fcall_method, NULL, o, "m", &_zephir_call_cache[0], '];
        yield 'self'         => ['ZEPHIR_RETURN_CALL_CLASS_METHOD_NAMED_CACHED(zephir_fcall_self, zephir_get_calling_scope(), getThis(), "sm", &_zephir_call_cache[0], '];
        yield 'class'        => ['ZEPHIR_RETURN_CALL_CLASS_METHOD_NAMED_CACHED(zephir_fcall_ce, stub_target_ce, NULL, "sm", &_zephir_call_cache[0], '];
        yield 'parent'       => ['ZEPHIR_RETURN_CALL_CLASS_METHOD_NAMED_CACHED(zephir_fcall_parent, stub_probe_ce, getThis(), "m", &_zephir_call_cache[0], '];
        yield 'constructor'  => ['ZEPHIR_CALL_CLASS_METHOD_NAMED_CACHED(NULL, zephir_fcall_parent, stub_probe_ce, getThis(), "__construct", &_zephir_call_cache[0], '];
        yield 'resolve'      => ['ZEPHIR_RESOLVE_CLASS_METHOD_CACHED(zephir_fcall_method, NULL, o, "m", &_zephir_call_cache[0]);'];
        yield 'bind'         => ['ZEPHIR_BIND_NAMED_CLASS_METHOD_CACHED(zephir_fcall_method, NULL, o, "m", &_zephir_call_cache[0], 0, "b");'];
        yield 'class bind'   => ['ZEPHIR_BIND_NAMED_CLASS_METHOD_CACHED(zephir_fcall_ce, stub_target_ce, NULL, "sm", &_zephir_call_cache[0], 0, "b");'];
    }

    /**
     * @dataProvider callProvider
     */
    public function testShouldPassTheSiteCacheToNamedCalls(string $expected): void
    {
        $this->assertStringContainsString($expected, $this->generateProbe());
    }

    public function testShouldNotEmitANamedCallWithoutItsSiteCache(): void
    {
        $generated = $this->generateProbe();

        $this->assertDoesNotMatchRegularExpression('/ZEPHIR_(RETURN_)?CALL_CLASS_METHOD_NAMED\(/', $generated);
        $this->assertDoesNotMatchRegularExpression('/ZEPHIR_RESOLVE_CLASS_METHOD\(/', $generated);
        $this->assertDoesNotMatchRegularExpression('/ZEPHIR_BIND_NAMED_CLASS_METHOD\(/', $generated);
    }

    /**
     * Each C function declares as many records as its call sites use, and
     * the steps of one call share its record.
     */
    public function testShouldUseEveryDeclaredRecord(): void
    {
        $functions = array_filter(
            explode("\n}\n", $this->generateProbe()),
            static fn (string $function): bool => str_contains($function, '_zephir_call_cache'),
        );

        $this->assertGreaterThanOrEqual(9, count($functions));

        foreach ($functions as $function) {
            $this->assertSame(
                1,
                preg_match('/ZEND_TLS zephir_method_cache _zephir_call_cache\[(\d+)\];/', $function, $declaration),
                $function,
            );

            preg_match_all('/&_zephir_call_cache\[(\d+)\]/', $function, $uses);
            $indexes = array_values(array_unique(array_map('intval', $uses[1])));
            sort($indexes);

            $this->assertSame(range(0, (int) $declaration[1] - 1), $indexes, $function);
        }
    }

    protected function setUp(): void
    {
        $this->setUpZephirRunner();

        $this->projectDir = sys_get_temp_dir() . '/zephir-issue2793-' . bin2hex(random_bytes(6));
        $this->cleanupPath($this->projectDir);
        mkdir($this->projectDir . '/stub', 0777, true);
        file_put_contents(
            $this->projectDir . '/config.json',
            json_encode(['namespace' => 'stub', 'name' => 'stub'])
        );
        file_put_contents($this->projectDir . '/stub/target.zep', <<<'ZEP'
namespace Stub;

class Target
{
    public function __construct(var a = null, var b = null)
    {
    }

    public function m(var a = null, var b = null)
    {
        return "m";
    }

    public static function sm(var a = null, var b = null)
    {
        return "sm";
    }
}
ZEP);
        file_put_contents($this->projectDir . '/stub/probe.zep', <<<'ZEP'
namespace Stub;

class Probe extends Target
{
    public function __construct()
    {
        parent::__construct(b: 1);
    }

    public function method(var o)
    {
        return o->m(b: 1);
    }

    public function methodEffects(var o)
    {
        return o->m(b: \side(), a: \side());
    }

    public function selfCall()
    {
        return self::sm(b: 1);
    }

    public function staticCall()
    {
        return static::sm(b: 1);
    }

    public function parentCall()
    {
        return parent::m(b: 1);
    }

    public function classCall()
    {
        return Target::sm(b: 1);
    }

    public function classEffects()
    {
        return Target::sm(b: \side(), a: \side());
    }

    public function dynamicClass(string cls)
    {
        return {cls}::sm(b: 1);
    }
}
ZEP);
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    private function generateProbe(): string
    {
        $result = $this->runZephir('generate --no-ansi', $this->projectDir);

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);

        return str_replace("\r\n", "\n", (string) file_get_contents($this->projectDir . '/ext/stub/probe.zep.c'));
    }
}
