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

use ArrayAccess;
use PHPUnit\Framework\TestCase;
use ReturnTypeWillChange;
use stdClass;
use Stub\Issue2794;

use function array_combine;
use function array_fill;
use function array_key_exists;
use function array_map;
use function array_merge;
use function bin2hex;
use function call_user_func;
use function fclose;
use function file_exists;
use function file_get_contents;
use function file_put_contents;
use function fsockopen;
use function get_debug_type;
use function is_resource;
use function memory_get_usage;
use function mkdir;
use function mt_rand;
use function preg_match;
use function proc_close;
use function proc_get_status;
use function proc_open;
use function proc_terminate;
use function random_bytes;
use function rmdir;
use function str_pad;
use function stream_context_create;
use function stream_get_contents;
use function sys_get_temp_dir;
use function trim;
use function unlink;
use function usleep;
use function var_export;

use const PHP_BINARY;
use const PHP_SHLIB_SUFFIX;
use const STR_PAD_LEFT;

/**
 * A literal key is made once for the process and handed to the kernel as a
 * zend_string, so it has to behave exactly as PHP's literal key does on
 * every container: `"3"` is the integer key 3 (php-src folds it while it
 * compiles), an ArrayAccess object still gets the string `"3"` (php #63217),
 * and strings, null, scalars and other objects keep PHP's diagnostics.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
final class Issue2794Test extends TestCase
{
    use AssertsPhpParity;

    private Issue2794 $subject;

    private string $dir = '';

    /** @var resource|null */
    private $server = null;

    protected function setUp(): void
    {
        $this->subject = new Issue2794();
    }

    protected function tearDown(): void
    {
        if (is_resource($this->server)) {
            proc_terminate($this->server);
            proc_close($this->server);
        }

        if ('' !== $this->dir) {
            foreach (['router.php', 'server.log'] as $file) {
                if (file_exists($this->dir . '/' . $file)) {
                    unlink($this->dir . '/' . $file);
                }
            }

            rmdir($this->dir);
        }
    }

    public function testShouldFoldNumericLiteralKeysLikePhp(): void
    {
        $this->assertMatchesPhp(
            fn () => $this->subject->literalKeys(1),
            static fn () => ['3' => 1, '-5' => 1, '03' => 1, '-0' => 1, ' 3' => 1, '9223372036854775808' => 1, '' => 1, 'k' => 1],
        );

        $this->assertMatchesPhp(
            fn () => $this->subject->literalScalars(),
            static fn () => ['3' => 1, '-5' => 2.5, '03' => 's', 'k' => 4, '' => 5],
        );
    }

    /**
     * @dataProvider containerOperations
     */
    public function testShouldUseLiteralKeysOnEveryContainerLikePhp(string $method, callable $container, callable $php): void
    {
        $this->assertMatchesPhp(
            function () use ($method, $container) {
                $subject = $container();

                return [$this->subject->{$method}($subject), self::observed($subject)];
            },
            static function () use ($container, $php) {
                $subject = $container();

                return [$php($subject), self::observed($subject)];
            },
            $method,
        );
    }

    public static function containerOperations(): array
    {
        $containers = [
            'array'       => static fn () => [3 => 'three', 'k' => 'key', '03' => 'zero three', 'x' => [3 => 1, 'k' => 2]],
            'empty array' => static fn () => [],
            'string'      => static fn () => 'abcd',
            'null'        => static fn () => null,
            'int'         => static fn () => 42,
            'false'       => static fn () => false,
            'ArrayAccess' => static fn () => new Issue2794Offsets(),
            'object'      => static fn () => new stdClass(),
        ];

        $operations = [
            'readThree'    => static fn ($a) => $a['3'],
            'readKey'      => static fn ($a) => $a['k'],
            'issetKeys'    => static fn ($a) => [isset($a['3']), isset($a['03']), isset($a['k']), isset($a['missing'])],
            'fetchKeys'    => static function ($a) {
                $three   = null;
                $key     = null;
                $missing = null;
                $f1      = isset($a['3']);
                if ($f1) {
                    $three = $a['3'];
                }
                $f2 = isset($a['k']);
                if ($f2) {
                    $key = $a['k'];
                }
                $f3 = isset($a['missing']);
                if ($f3) {
                    $missing = $a['missing'];
                }

                return [$f1, $f2, $f3, $three, $key, $missing];
            },
            'emptyKeys'    => static fn ($a) => [empty($a['3']), empty($a['k']), empty($a['missing'])],
            'unsetKeys'    => static function ($a) {
                unset($a['3'], $a['k']);

                return $a;
            },
            'unsetPath'    => static function ($a) {
                unset($a['x']['k'], $a['x']['3']);

                return $a;
            },
            'assignOpKeys' => static function ($a) {
                $a['3'] += 1;
                $a['k'] .= 'z';

                return $a;
            },
            'byRefCreate'  => static function ($a) {
                parse_str('x=1', $a['m']);
                parse_str('y=2', $a['3']);

                return $a;
            },
        ];

        $cases = [];
        foreach ($operations as $method => $php) {
            foreach ($containers as $name => $container) {
                $cases[$method . ' on ' . $name] = [$method, $container, $php];
            }
        }

        return $cases;
    }

    /**
     * The two write methods take a value as well, so they are compared here
     * rather than through the single-argument provider above.
     *
     * @dataProvider writeContainers
     */
    public function testShouldWriteLiteralKeysOnEveryContainerLikePhp(string $container): void
    {
        $factory = self::containerOperations()['readKey on ' . $container][1];

        $this->assertMatchesPhp(
            function () use ($factory) {
                $subject = $factory();

                return [$this->subject->updateKeys($subject, 'v'), self::observed($subject)];
            },
            static function () use ($factory) {
                $a = $subject = $factory();

                $a['3']  = 'v';
                $a['03'] = 'v';
                $a['k']  = 'v';
                $a['']   = 'v';

                return [$a, self::observed($subject)];
            },
            'updateKeys on ' . $container,
        );

        $this->assertMatchesPhp(
            function () use ($factory) {
                $subject = $factory();

                return [$this->subject->multiKeys($subject, 'v'), self::observed($subject)];
            },
            static function () use ($factory) {
                $a = $subject = $factory();

                $a['x']['3'] = 'v';
                $a['k'][]    = 'v';
                $a['3']['k'] = 'v';

                return [$a, self::observed($subject)];
            },
            'multiKeys on ' . $container,
        );
    }

    public static function writeContainers(): array
    {
        $names = ['array', 'empty array', 'string', 'null', 'int', 'false', 'ArrayAccess', 'object'];

        return array_combine($names, array_map(static fn ($name) => [$name], $names));
    }

    public function testShouldSeparateASharedArrayBeforeWritingALiteralKey(): void
    {
        $array = ['k' => 1, 'x' => ['3' => 1]];

        $this->assertMatchesPhp(
            fn () => [$this->subject->copyThenWrite($array), $array],
            static function () use ($array) {
                $b      = $array;
                $b['k'] = 'v';
                $c      = $b;

                $c['x']['3'] = 'w';

                return [[$array, $b, $c], $array];
            },
        );
    }

    public function testShouldCheckLiteralKeysWithArrayKeyExistsLikePhp(): void
    {
        foreach ([[3 => 1, 'k' => 2], [], ['3' => null, 'missing' => 0]] as $array) {
            $this->assertMatchesPhp(
                fn () => $this->subject->keyExists($array),
                static fn () => [array_key_exists('3', $array), array_key_exists('k', $array), array_key_exists('missing', $array)],
            );
        }
    }

    public function testShouldWritePropertyArraysWithLiteralKeysLikePhp(): void
    {
        $php = new class () {
            public $items = [];

            public static $sitems = [];
        };

        $this->assertMatchesPhp(
            fn () => $this->subject->propertyKeys('v'),
            static function () use ($php) {
                $php->items             = [];
                $php->items['k']        = 'v';
                $php->items['3']        = 'v';
                $php->items[]           = 'v';
                $php->items['x']['y']   = 'v';
                $php->items['x']['3']   = 'v';
                $php->items['k']       .= 'z';
                unset($php->items['3']);

                return $php->items;
            },
        );

        $this->assertMatchesPhp(
            static fn () => Issue2794::staticPropertyKeys('v'),
            static function () use ($php) {
                $php::$sitems            = [];
                $php::$sitems['k']       = 'v';
                $php::$sitems['3']       = 'v';
                $php::$sitems['x']['3']  = 'v';
                $php::$sitems['x'][]     = 'v';

                return $php::$sitems;
            },
        );
    }

    public function testShouldUseLiteralKeysOnSuperglobalsLikePhp(): void
    {
        $saved = $_GET;

        try {
            $this->assertMatchesPhp(
                fn () => [$this->subject->superglobals('v'), $_GET['issue2794']],
                static function () {
                    $_GET['issue2794'] = 'v';
                    $result            = [$_GET['issue2794'], isset($_GET['issue2794']), $_SERVER['REQUEST_METHOD']];

                    return [$result, $_GET['issue2794']];
                },
            );
        } finally {
            $_GET = $saved;
        }
    }

    public function testShouldPassNamedArgumentsLikePhp(): void
    {
        $this->assertMatchesPhp(
            fn () => $this->subject->namedArguments(),
            static function () {
                $matches = null;
                preg_match(pattern: '/b(c)/', subject: 'abcd', matches: $matches);

                return [
                    str_pad(string: 'a', length: 3, pad_string: '-'),
                    $matches,
                    call_user_func('str_pad', 'b', length: 3, pad_type: STR_PAD_LEFT),
                ];
            },
        );
    }

    /**
     * PHP's own literal key is an interned string, so building an array with
     * it allocates no key. A Zephir literal key is made once for the process
     * too, so the same array costs no more.
     */
    public function testShouldNotAllocateALiteralKeyForEachArray(): void
    {
        $php = static fn (int $i) => ['alpha' => $i, 'beta' => $i, 'gamma' => $i];

        $phpBytes = $this->bytesPerArray($php);

        $this->assertLessThanOrEqual(
            $phpBytes,
            $this->bytesPerArray(fn (int $i) => $this->subject->buildLiteral($i)),
            'An array literal must not allocate its literal keys for each array'
        );

        $this->assertLessThanOrEqual(
            $phpBytes,
            $this->bytesPerArray(fn (int $i) => $this->subject->buildUpdate($i)),
            'Writing a literal key must not allocate the key for each array'
        );
    }

    /**
     * The keys and names are kept for the life of the process: arrays built in
     * one request still read the same keys in the next, after each request
     * allocates many strings of the same size.
     */
    public function testShouldKeepLiteralKeysAcrossRequests(): void
    {
        $this->dir = sys_get_temp_dir() . '/zephir-2794-' . bin2hex(random_bytes(6));
        mkdir($this->dir);

        file_put_contents(
            $this->dir . '/router.php',
            <<<'PHP'
<?php
function churn(): array
{
    $junk = [];
    for ($i = 0; $i < 5000; $i++) {
        $junk[] = str_repeat(chr(65 + $i % 26), 5 + $i % 8);
    }

    return $junk;
}

$before = churn();
$s      = new \Stub\Issue2794();
$out    = [];
for ($i = 0; $i < 3; $i++) {
    $out[] = $s->literalKeys($i);
    $out[] = $s->updateKeys([], $i);
    $out[] = $s->propertyKeys($i);
    $out[] = \Stub\Issue2794::staticPropertyKeys($i);
}
$out[] = $s->superglobals('v');
$after = churn();
echo json_encode($out);
PHP
        );

        $port = $this->startServer();

        $responses = [];
        foreach (['first', 'second', 'third'] as $request) {
            $responses[] = $this->fetch($port, $request);
        }

        $this->assertStringContainsString('"9223372036854775808":2', $responses[0]);
        $this->assertStringContainsString('["v",true,"GET"]', $responses[0]);
        $this->assertSame([$responses[0], $responses[0], $responses[0]], $responses);
    }

    /**
     * What the caller's container looks like afterwards: the offsets an
     * ArrayAccess object was given, or the value itself, which a write to a
     * copy must leave as it was.
     */
    public static function observed($subject)
    {
        return $subject instanceof Issue2794Offsets ? $subject->log : $subject;
    }

    private function bytesPerArray(callable $build): float
    {
        $count  = 2000;
        $holder = array_fill(0, $count, null);
        $build(0);

        $before = memory_get_usage();
        for ($i = 0; $i < $count; $i++) {
            $holder[$i] = $build($i);
        }
        $bytes = memory_get_usage() - $before;

        unset($holder);

        return $bytes / $count;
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
     * does not inherit.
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
