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

use function array_merge;
use function bin2hex;
use function fclose;
use function file_exists;
use function file_get_contents;
use function file_put_contents;
use function fsockopen;
use function is_resource;
use function mkdir;
use function mt_rand;
use function proc_close;
use function proc_get_status;
use function proc_open;
use function proc_terminate;
use function random_bytes;
use function rmdir;
use function stream_context_create;
use function stream_get_contents;
use function sys_get_temp_dir;
use function trim;
use function unlink;
use function usleep;

use const PHP_BINARY;
use const PHP_SHLIB_SUFFIX;

/**
 * A call site makes its method name once and keeps it for the life of the
 * process, so the name has to outlive the request that made it: `__call()`
 * gets it, PHP code keeps it, and every later request uses it again. Each
 * request first allocates many strings of the same size, which would take
 * the memory of a name freed with an earlier request.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2793
 */
final class Issue2793Test extends TestCase
{
    private string $dir;

    /** @var resource|null */
    private $server = null;

    protected function setUp(): void
    {
        $this->dir = sys_get_temp_dir() . '/zephir-2793-' . bin2hex(random_bytes(6));
        mkdir($this->dir);

        file_put_contents(
            $this->dir . '/router.php',
            <<<'PHP'
<?php
class Magic
{
    public static $names = [];

    public function __call($name, $args)
    {
        self::$names[] = $name;

        return $name;
    }
}

class A
{
    public function getValue()
    {
        return 'A';
    }
}

class B
{
    public function GETVALUE()
    {
        return 'B';
    }
}

function churn(): array
{
    $junk = [];
    for ($i = 0; $i < 5000; $i++) {
        $junk[] = str_repeat(chr(65 + $i % 26), 7 + $i % 2);
    }

    return $junk;
}

$before = churn();
$s = new \Stub\Issue2793();
$magic = new Magic();
for ($i = 0; $i < 3; $i++) {
    $s->callDoThing($magic);
}
$values = $s->callGetValue([new A(), new B(), $magic, new A()]);
$after = churn();
echo implode(',', Magic::$names), ';', implode(',', $values);
PHP
        );
    }

    protected function tearDown(): void
    {
        // Waits for the server to exit: Windows cannot delete its log while
        // the process still holds it open.
        if (is_resource($this->server)) {
            proc_terminate($this->server);
            proc_close($this->server);
        }

        foreach (['router.php', 'server.log'] as $file) {
            if (file_exists($this->dir . '/' . $file)) {
                unlink($this->dir . '/' . $file);
            }
        }

        rmdir($this->dir);
    }

    public function testShouldKeepTheNamesOfACallSiteAcrossRequests(): void
    {
        $port = $this->startServer();

        $responses = [];
        foreach (['first', 'second', 'third'] as $request) {
            $responses[] = $this->fetch($port, $request);
        }

        $expected = 'doThing,doThing,doThing,getValue;A,B,getValue,A';
        $this->assertSame([$expected, $expected, $expected], $responses);
    }

    private function startServer(): int
    {
        for ($attempt = 0; $attempt < 5; $attempt++) {
            $port    = mt_rand(20000, 60000);
            $command = array_merge(
                [PHP_BINARY],
                $this->extensionArguments(),
                ['-d', 'opcache.enable=0', '-d', 'opcache.enable_cli=0', '-S', '127.0.0.1:' . $port, $this->dir . '/router.php'],
            );

            $this->server = proc_open(
                $command,
                [0 => ['pipe', 'r'], 1 => ['file', $this->dir . '/server.log', 'a'], 2 => ['file', $this->dir . '/server.log', 'a']],
                $pipes,
                $this->dir,
            );

            for ($wait = 0; $wait < 100; $wait++) {
                $socket = @fsockopen('127.0.0.1', $port, $errno, $errstr, 0.1);
                if (false !== $socket) {
                    fclose($socket);

                    return $port;
                }

                if (!proc_get_status($this->server)['running']) {
                    break;
                }

                usleep(50000);
            }

            proc_terminate($this->server);
        }

        $this->fail('The built-in web server did not start: ' . file_get_contents($this->dir . '/server.log'));
    }

    private function fetch(int $port, string $path): string
    {
        $context = stream_context_create(['http' => ['timeout' => 10, 'ignore_errors' => true]]);
        $body    = @file_get_contents('http://127.0.0.1:' . $port . '/' . $path, false, $context);

        return false === $body ? 'no response: ' . file_get_contents($this->dir . '/server.log') : trim($body);
    }

    /**
     * CI enables the stub through an ini file, so the server already has
     * it; locally it is passed on the command line, which a subprocess
     * does not inherit. `-n` is not usable: the stub needs psr and mysqli.
     */
    private function extensionArguments(): array
    {
        if ($this->stubLoaded()) {
            return [];
        }

        $prefix    = 'dll' === PHP_SHLIB_SUFFIX ? 'php_' : '';
        $extension = __DIR__ . '/../../ext/modules/' . $prefix . 'stub.' . PHP_SHLIB_SUFFIX;

        if (!file_exists($extension)) {
            $this->markTestSkipped('The built stub extension is needed to start a server with it.');
        }

        return ['-d', 'extension=' . $extension];
    }

    /**
     * Asks a PHP started without a shell: cmd.exe cannot redirect to
     * `/dev/null`, so a shell probe never ran on Windows.
     */
    private function stubLoaded(): bool
    {
        $process = proc_open(
            [PHP_BINARY, '-r', 'echo (int) extension_loaded("stub");'],
            [1 => ['pipe', 'w'], 2 => ['pipe', 'w']],
            $pipes,
        );

        $stdout = stream_get_contents($pipes[1]);
        fclose($pipes[1]);
        fclose($pipes[2]);
        proc_close($process);

        return '1' === trim((string) $stdout);
    }
}
