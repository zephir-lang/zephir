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
use Stub\Issue941;

use function array_keys;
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
use function var_export;

use const PHP_BINARY;
use const PHP_SHLIB_SUFFIX;
use const PHP_VERSION_ID;

/**
 * A static variable lives as long as the request, however the request ends.
 * One server process answers all requests of a test.
 *
 * @see https://github.com/zephir-lang/zephir/issues/941
 */
final class Issue941RequestTest extends TestCase
{
    /**
     * Fills static variables with a scalar, a string, an array and objects,
     * one of which refers to itself, and has its destructor use one again.
     */
    private const USE_STATIC_VARIABLES = <<<'PHP'
        <?php

        $class = $_SERVER['QUERY_STRING'];

        eval('class Keeper extends ' . $class . ' {
            public $self;

            public function __destruct()
            {
                echo " destructor:", $this->counter();
            }
        }');

        $object = new $class();
        $keeper = new Keeper();
        $keeper->self = $keeper;

        $object->withoutValue($keeper);
        $object->appendTo('k', str_repeat('v', 100));
        $object->sameObject();
        $closure = $object->closureWithCapture(1);
        $closure();

        echo $object->counter(), $object->counter(), $object->concat('x');
        unset($keeper);
        PHP;

    /**
     * The fatal error is not the memory limit: the PHP 8.0 and 8.1 builds of
     * setup-php end the whole server process on that one.
     */
    private const SCRIPTS = [
        'end'       => '',
        'exit'      => 'exit(" exit");',
        'exception' => 'throw new Exception("uncaught");',
        'fatal'     => 'eval("class Twice {} class Twice {}");',
    ];

    private string $dir;

    /** @var resource|null */
    private $server = null;

    protected function setUp(): void
    {
        $this->dir = sys_get_temp_dir() . '/zephir-941-' . bin2hex(random_bytes(6));
        mkdir($this->dir);

        file_put_contents(
            $this->dir . '/router.php',
            '<?php ini_set("display_errors", "0"); require ' . var_export(__DIR__ . '/Issue941Mirror.php', true) . ';'
            . ' require __DIR__ . $_SERVER["SCRIPT_NAME"] . ".php";'
        );
        foreach (self::SCRIPTS as $name => $end) {
            file_put_contents($this->dir . '/' . $name . '.php', self::USE_STATIC_VARIABLES . "\n" . $end);
        }
    }

    protected function tearDown(): void
    {
        // Waits for the server to exit: Windows cannot delete its log while
        // the process still holds it open.
        if (is_resource($this->server)) {
            proc_terminate($this->server);
            proc_close($this->server);
        }

        foreach (['router', ...array_keys(self::SCRIPTS)] as $name) {
            unlink($this->dir . '/' . $name . '.php');
        }
        if (file_exists($this->dir . '/server.log')) {
            unlink($this->dir . '/server.log');
        }

        rmdir($this->dir);
    }

    public function testEveryRequestStartsFromTheInitialValue(): void
    {
        $port      = $this->startServer();
        $responses = [];

        foreach ([Issue941Mirror::class, Issue941::class] as $class) {
            foreach (['end', 'exit', 'end', 'exception', 'end', 'fatal', 'end', 'end'] as $script) {
                $responses[$class][] = $script . ': ' . $this->fetch($port, $script . '?' . $class);
            }
        }

        // Before PHP 8.1 the inheriting Keeper has static variables of its own.
        $this->assertSame(
            'end: 12x| destructor:' . (PHP_VERSION_ID >= 80100 ? 3 : 1),
            $responses[Issue941Mirror::class][0]
        );
        $this->assertSame($responses[Issue941Mirror::class], $responses[Issue941::class]);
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

    private function fetch(int $port, string $script): string
    {
        $context = stream_context_create(['http' => ['timeout' => 10, 'ignore_errors' => true]]);
        $body    = @file_get_contents('http://127.0.0.1:' . $port . '/' . $script, false, $context);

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
