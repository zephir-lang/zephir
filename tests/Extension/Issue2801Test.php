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
use Stub\Globals;

use function array_merge;
use function bin2hex;
use function fclose;
use function file_exists;
use function file_get_contents;
use function file_put_contents;
use function fsockopen;
use function ini_get;
use function ini_get_all;
use function ini_restore;
use function ini_set;
use function is_resource;
use function json_decode;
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
 * globals_set() writes the member of an INI-backed global directly, so it
 * registers the directive with the engine the way PHP's error_reporting()
 * does: the engine puts the directive's value back when the request ends, and
 * ini_restore() does it at once. A request that never calls globals_set() no
 * longer pays for re-applying every directive at its start.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2801
 */
final class Issue2801Test extends TestCase
{
    /**
     * Directives the requests are started with, so what comes back is the
     * php.ini value and not the compiled-in default.
     */
    private const SERVER_INI = [
        'stub.my_setting_2'     => '42',
        'stub.orm.cache_prefix' => 'PFX',
    ];

    /**
     * What a request reads before any globals_set(), given SERVER_INI.
     */
    private const INI_VALUES = [
        'bool'          => true,
        'int'           => 42,
        'double'        => 15.2,
        'char'          => 65,
        'string'        => 'custom_value',
        'uint'          => 64,
        'struct bool'   => false,
        'struct int'    => 100,
        'struct int 2'  => 3,
        'struct string' => 'PFX',
    ];

    /**
     * What router.php writes through globals_set().
     */
    private const SET_VALUES = [
        'bool'          => false,
        'int'           => 1234,
        'double'        => 0.5,
        'char'          => 90,
        'string'        => 'changed',
        'uint'          => 7,
        'struct bool'   => true,
        'struct int'    => 11,
        'struct int 2'  => 99,
        'struct string' => 'changed-prefix',
    ];

    private const DIRECTIVES = [
        'ini-entry.my_setting_1',
        'stub.my_setting_2',
        'stub.my_setting_3',
        'stub.my_setting_4',
        'stub.my_setting_5',
        'stub.my_setting_6',
        'stub.db.my_setting_1',
        'stub.db.my_setting_2',
        'stub.orm.cache_level',
        'stub.orm.cache_prefix',
    ];

    private string $dir = '';

    /** @var resource|null */
    private $server = null;

    /**
     * Other tests in this process call globals_set() too; restoring first
     * starts every global from its directive.
     */
    protected function setUp(): void
    {
        $this->restoreDirectives();
    }

    protected function tearDown(): void
    {
        $this->restoreDirectives();

        if ('' === $this->dir) {
            return;
        }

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

    public function testShouldGiveTheNextRequestThePhpIniValues(): void
    {
        $port = $this->startServer();

        $initial = $this->fetch($port, 'get');
        $this->assertSame(self::INI_VALUES, $initial['ini']);
        $this->assertTrue($initial['module']);

        $set = $this->fetch($port, 'set');
        $this->assertSame(self::SET_VALUES, $set['ini']);
        $this->assertFalse($set['module']);

        $next = $this->fetch($port, 'get');
        $this->assertSame(self::INI_VALUES, $next['ini'], 'A request global leaked into the next request');
        $this->assertFalse($next['module'], 'A module global is set up once per process and must keep its value');

        // The same globals once more, in a later request: each is registered
        // again even though the engine already handed its entry over once.
        $this->assertSame(self::SET_VALUES, $this->fetch($port, 'set')['ini']);
        $this->assertSame(self::INI_VALUES, $this->fetch($port, 'get')['ini']);
    }

    /**
     * A request that ends on an uncaught exception still has its globals put
     * back. cphalcon turns `warning.enable` off around a block, and an
     * exception in between must not leave it off for every later request.
     */
    public function testShouldGiveTheNextRequestThePhpIniValuesAfterAnUncaughtException(): void
    {
        $port = $this->startServer();

        $this->fetchRaw($port, 'throw');

        $this->assertSame(self::INI_VALUES, $this->fetch($port, 'get')['ini']);
    }

    /**
     * @return array<string, array{string, string, mixed, string}>
     */
    public function setterProvider(): array
    {
        return [
            // directive, setter, value, getter
            'bool'          => ['ini-entry.my_setting_1', 'setBoolValue', false, 'getDefaultGlobals4'],
            'int'           => ['stub.my_setting_2', 'setIntValue', 1234, 'getDefaultGlobals5'],
            'double'        => ['stub.my_setting_3', 'setDoubleValue', 0.5, 'getDefaultGlobals6'],
            'char'          => ['stub.my_setting_4', 'setCharValue', 'Z', 'getDefaultGlobals7'],
            'string'        => ['stub.my_setting_5', 'setStringValue', 'changed', 'getDefaultGlobals8'],
            'uint'          => ['stub.my_setting_6', 'setUIntValue', 7, 'getUIntValue'],
            'struct bool'   => ['stub.db.my_setting_1', 'setBoolValueUsingDotNotation', true, 'getDefaultGlobals1'],
            'struct int'    => ['stub.db.my_setting_2', 'setIntValueUsingDotNotation', 11, 'getDefaultGlobals2'],
            'struct int 2'  => ['stub.orm.cache_level', 'setDefaultGlobalsOrmCacheLevel', 99, 'getDefaultGlobalsOrmCacheLevel'],
            'struct string' => [
                'stub.orm.cache_prefix',
                'setDefaultGlobalsOrmCachePrefix',
                'changed-prefix',
                'getDefaultGlobalsOrmCachePrefix',
            ],
        ];
    }

    /**
     * @dataProvider setterProvider
     */
    public function testIniRestoreShouldUndoGlobalsSet(string $directive, string $setter, $value, string $getter): void
    {
        $globals = new Globals();
        $before  = $globals->$getter();

        $globals->$setter($value);
        $this->assertNotSame($before, $globals->$getter());

        ini_restore($directive);

        $this->assertSame($before, $globals->$getter());
    }

    /**
     * ini_restore() hands the entry back to the engine, so the next
     * globals_set() in the same request has to register it again.
     *
     * @dataProvider setterProvider
     */
    public function testIniRestoreShouldUndoEachGlobalsSet(string $directive, string $setter, $value, string $getter): void
    {
        $globals = new Globals();
        $before  = $globals->$getter();

        for ($round = 0; $round < 3; $round++) {
            $globals->$setter($value);
            $globals->$setter($value);
            $this->assertNotSame($before, $globals->$getter(), 'round ' . $round);

            ini_restore($directive);
            $this->assertSame($before, $globals->$getter(), 'round ' . $round);
        }
    }

    public function testIniRestoreShouldUndoGlobalsSetAndIniSetTogether(): void
    {
        $globals = new Globals();

        $globals->setIntValue(1234);
        ini_set('stub.my_setting_2', '77');
        $this->assertSame(77, $globals->getDefaultGlobals5());

        $globals->setIntValue(5678);
        $this->assertSame(5678, $globals->getDefaultGlobals5());
        $this->assertSame('77', ini_get('stub.my_setting_2'));

        ini_restore('stub.my_setting_2');

        $this->assertSame('10', ini_get('stub.my_setting_2'));
        $this->assertSame(10, $globals->getDefaultGlobals5());
    }

    /**
     * globals_set() writes the global, not the directive, so what the engine
     * reports about the directive stays as it was.
     */
    public function testGlobalsSetShouldNotChangeWhatIniGetAllReports(): void
    {
        $globals = new Globals();
        $before  = ini_get_all('stub');

        $globals->setIntValue(1234);
        $globals->setStringValue('changed');
        $globals->setDefaultGlobalsOrmCacheLevel(99);

        $this->assertSame($before, ini_get_all('stub'));
    }

    /**
     * A module global is set up once per process: globals_set() does not hand
     * it to the engine, so ini_restore() has nothing to undo.
     */
    public function testIniRestoreShouldLeaveAModuleGlobalAlone(): void
    {
        $globals = new Globals();
        $before  = $globals->getModuleSetting();

        try {
            $globals->setModuleSetting(!$before);
            ini_restore('stub.module_setting');

            $this->assertSame(!$before, $globals->getModuleSetting());
        } finally {
            $globals->setModuleSetting($before);
        }
    }

    private function restoreDirectives(): void
    {
        foreach (self::DIRECTIVES as $directive) {
            ini_restore($directive);
        }
    }

    private function startServer(): int
    {
        $this->dir = sys_get_temp_dir() . '/zephir-2801-' . bin2hex(random_bytes(6));
        mkdir($this->dir);

        file_put_contents($this->dir . '/router.php', <<<'PHP'
            <?php
            $g    = new \Stub\Globals();
            $read = static fn(): array => [
                'ini'    => [
                    'bool'          => $g->getDefaultGlobals4(),
                    'int'           => $g->getDefaultGlobals5(),
                    'double'        => $g->getDefaultGlobals6(),
                    'char'          => $g->getDefaultGlobals7(),
                    'string'        => $g->getDefaultGlobals8(),
                    'uint'          => $g->getUIntValue(),
                    'struct bool'   => $g->getDefaultGlobals1(),
                    'struct int'    => $g->getDefaultGlobals2(),
                    'struct int 2'  => $g->getDefaultGlobalsOrmCacheLevel(),
                    'struct string' => $g->getDefaultGlobalsOrmCachePrefix(),
                ],
                'module' => $g->getModuleSetting(),
            ];
            $set = static function () use ($g): void {
                $g->setBoolValue(false);
                $g->setIntValue(1234);
                $g->setDoubleValue(0.5);
                $g->setCharValue('Z');
                $g->setStringValue('changed');
                $g->setUIntValue(7);
                $g->setBoolValueUsingDotNotation(true);
                $g->setIntValueUsingDotNotation(11);
                $g->setDefaultGlobalsOrmCacheLevel(99);
                $g->setDefaultGlobalsOrmCachePrefix('changed-prefix');
                $g->setModuleSetting(false);
            };

            switch (trim($_SERVER['REQUEST_URI'], '/')) {
                case 'set':
                    $set();
                    break;
                case 'throw':
                    $set();
                    throw new RuntimeException('leaves the request with every global set');
            }

            echo json_encode($read());
            PHP);

        $ini = [];
        foreach (self::SERVER_INI as $directive => $value) {
            $ini[] = '-d';
            $ini[] = $directive . '=' . $value;
        }

        for ($attempt = 0; $attempt < 5; $attempt++) {
            $port    = mt_rand(20000, 60000);
            $command = array_merge(
                [PHP_BINARY],
                $this->extensionArguments(),
                $ini,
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

    private function fetch(int $port, string $step): array
    {
        $body    = $this->fetchRaw($port, $step);
        $decoded = json_decode($body, true);

        $this->assertIsArray($decoded, 'Request "' . $step . '" answered: ' . $body);

        return $decoded;
    }

    private function fetchRaw(int $port, string $step): string
    {
        $context = stream_context_create(['http' => ['timeout' => 10, 'ignore_errors' => true]]);
        $body    = @file_get_contents('http://127.0.0.1:' . $port . '/' . $step, false, $context);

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
