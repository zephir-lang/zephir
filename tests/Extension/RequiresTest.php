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

namespace Extension;

use PHPUnit\Framework\TestCase;
use Stub\Requires;

final class RequiresTest extends TestCase
{
    private Requires $test;

    protected function setUp(): void
    {
        $this->test = new Requires();
    }

    public function testRequireExternal1(): void
    {
        $this->assertSame(
            [1, 2, 3],
            $this->test->requireExternal1(__DIR__.'/../fixtures/require-me-1.php')
        );

        $this->assertFalse(\defined('REQUIRE_ME'));
        $this->test->requireExternal1(__DIR__.'/../fixtures/require-me-2.php');
        $this->assertTrue(\defined('REQUIRE_ME'));
    }

    /**
     * @issue https://github.com/zephir-lang/zephir/pull/1428
     */
    public function testShouldRequireUsingNewSymbolTable(): void
    {
        ob_start();
        $actual = $this->test->requireExternal3(__DIR__.'/../fixtures/require-me-3.php');
        ob_end_clean();

        $this->assertSame('test', $actual);
    }

    /**
     * @issue https://github.com/zephir-lang/zephir/issues/1621
     */
    public function testShouldRenderTemplate(): void
    {
        $param = 1;

        $this->assertEquals(
            2,
            $this->test->renderTemplate(__DIR__.'/../fixtures/template.php', ['a' => 2])
        );

        $this->assertEquals(1, $param);
    }

    /**
     * The template binds its variables to those of this method, and what they
     * held after that was never released.
     *
     * @issue https://github.com/zephir-lang/zephir/issues/2936
     */
    public function testShouldReleaseVariablesNamedLikeThoseOfTheCaller(): void
    {
        $a        = new \ArrayObject();
        $released = \WeakReference::create($a);

        $this->assertSame($a, $this->test->renderTemplate(__DIR__.'/../fixtures/template.php', ['a' => $a]));
        $this->assertInstanceOf(\ArrayObject::class, $a);

        unset($a);
        $this->assertNull($released->get());
    }

    /**
     * @issue https://github.com/zephir-lang/zephir/issues/1713
     */
    public function testShouldRequirePhar(): void
    {
        $this->assertEquals(
            "I'm in",
            $this->test->requireExternal1('phar://'.__DIR__.'/../fixtures/requires/myapp.phar/index.php')
        );
    }

    public function testRequireOnce(): void
    {
        $this->assertSame(
            [1, 2, 3],
            $this->test->requireOnce(__DIR__.'/../fixtures/require-me-before-once.php')
        );

        $this->assertTrue(
            $this->test->requireOnce(__DIR__.'/../fixtures/require-me-before-once.php')
        );

        $this->assertFalse(\defined('REQUIRE_ONCE_ME'));
        $this->test->requireOnce(__DIR__.'/../fixtures/require-me-once.php');
        $this->assertTrue(\defined('REQUIRE_ONCE_ME'));
        $this->test->requireOnce(__DIR__.'/../fixtures/require-me-once.php');
        $this->assertTrue(\defined('REQUIRE_ONCE_ME'));
    }

    /**
     * The static variables of the file itself were never released since PHP 8.1.
     *
     * @issue https://github.com/zephir-lang/zephir/issues/2934
     */
    public function testStaticVariablesOfTheFileAreReleased(): void
    {
        $calls = function (int $times): int {
            for ($i = 0; $i < $times; ++$i) {
                $this->assertSame(1, $this->test->requireExternal1(__DIR__.'/../fixtures/require-static.php'));
            }

            return memory_get_usage();
        };

        $before = $calls(10);
        $this->assertLessThan(10000, $calls(1000) - $before);
    }

    /**
     * A require from inside a tracing-JIT trace must leave EG(jit_trace_num) as
     * it found it, or the trace's next side exit crashes (SIGSEGV in
     * zend_jit_trace_exit) or resumes the wrong code.
     *
     * @issue https://github.com/phalcon/cphalcon/issues/17767
     */
    public function testShouldRequireInsideTracingJitTrace(): void
    {
        $php = \constant('PHP_BINARY');
        $jit = '-d opcache.enable_cli=1 -d opcache.jit=tracing -d opcache.jit_buffer_size=64M';
        // No double quotes: escapeshellarg() blanks them out on Windows.
        $probe = escapeshellarg(<<<'PHP'
            echo class_exists('Stub\Requires') && (opcache_get_status(false)['jit']['on'] ?? false) ? 'yes' : 'no';
            PHP);

        // OPcache may be loaded by php.ini or not at all: try both ways.
        $opcache = null;
        foreach (['', '-d zend_extension=opcache'] as $load) {
            if ('yes' === trim((string) shell_exec("$php $load $jit -r $probe 2>&1"))) {
                $opcache = $load;
                break;
            }
        }
        if (null === $opcache) {
            $this->markTestSkipped('A child PHP with the stub extension and the tracing JIT is not available');
        }

        $command = "$php $opcache $jit ".escapeshellarg(__DIR__.'/../fixtures/require-jit-loop.php').' 2000 2>&1';
        exec($command, $output, $status);

        $this->assertSame(0, $status, "Exit status of: $command\n".implode("\n", $output));
        $this->assertSame(['ok'], $output, $command);
    }
}
