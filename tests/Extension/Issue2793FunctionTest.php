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
use function array_slice;
use function fclose;
use function file_exists;
use function file_get_contents;
use function implode;
use function proc_close;
use function proc_open;
use function stream_get_contents;
use function sys_get_temp_dir;
use function tempnam;
use function trim;
use function unlink;

use const PHP_BINARY;
use const PHP_SHLIB_SUFFIX;

/**
 * A call of a function known when the extension is compiled keeps the function
 * it found, in its own cache variable and in the slot every call of that
 * function shares, and calls it without making its name again. A function
 * that does not exist yet is never kept: with `strrev()` disabled, PHP 8 treats
 * it as undefined, so every call throws until PHP code declares one, and from
 * then on every call site reaches that one.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2793
 */
final class Issue2793FunctionTest extends TestCase
{
    public function testShouldNotKeepAFunctionThatWasNotFound(): void
    {
        $script = <<<'PHP'
$f = new \Stub\Issue2793Functions();
$lines = [];
$run = function (callable $fn) use (&$lines) {
    try {
        $result = $fn();
        $lines[] = is_array($result) ? implode(' | ', $result) : $result;
    } catch (\Throwable $e) {
        $lines[] = get_class($e) . ': ' . $e->getMessage();
    }
};
$run(fn() => $f->inLoop('abc', 2));
$run(fn() => $f->once('abc'));
eval('function strrev($s) { return "php:" . $s; }');
$run(fn() => $f->inLoop('abc', 2));
$run(fn() => $f->once('abc'));
$run(fn() => $f->onceMore('xyz'));
$run(fn() => $f->inLoop('def', 3));
$run(fn() => $f->once('ghi'));
echo implode("\n", $lines);
PHP;

        $result = $this->runPhp(
            array_merge([PHP_BINARY], $this->extensionArguments(), ['-d', 'disable_functions=strrev', '-r', $script])
        );

        $this->assertSame(
            implode("\n", [
                'Error: Call to undefined function strrev() | Error: Call to undefined function strrev()',
                'Error: Call to undefined function strrev()',
                'php:abc | php:abc',
                'php:abc',
                'php:xyz',
                'php:def | php:def | php:def',
                'php:ghi',
            ]),
            $result['stdout'],
            $result['stderr']
        );
    }

    public function testShouldCallTheFunctionFromEverySite(): void
    {
        $script = <<<'PHP'
$f = new \Stub\Issue2793Functions();
echo implode(' | ', $f->inLoop('abc', 3)), "\n", $f->once('def'), "\n", $f->onceMore('ghi'), "\n", implode(' | ', $f->inLoop('jkl', 2));
PHP;

        $result = $this->runPhp(array_merge([PHP_BINARY], $this->extensionArguments(), ['-r', $script]));

        $this->assertSame("cba | cba | cba\nfed\nihg\nlkj | lkj", $result['stdout'], $result['stderr']);
    }

    /**
     * A session save handler registered without a shutdown function writes
     * from the session extension's RSHUTDOWN, which runs after the one of
     * this extension, once its call cache is gone. Its Zephir calls still
     * reach their function and method, whether the request called them
     * before or not.
     *
     * @dataProvider calledDuringRequestProvider
     */
    public function testShouldCallFromASaveHandlerAfterRequestShutdown(bool $calledDuringRequest): void
    {
        $out    = tempnam(sys_get_temp_dir(), 'zephir-2793-');
        $script = <<<'PHP'
class Magic
{
    public function __call($name, $args)
    {
        return $name;
    }
}

class Handler implements \SessionHandlerInterface
{
    public function __construct(private string $out)
    {
    }

    public function open(string $path, string $name): bool
    {
        return true;
    }

    public function close(): bool
    {
        return true;
    }

    public function read(string $id): string|false
    {
        return '';
    }

    public function write(string $id, string $data): bool
    {
        $functions = new \Stub\Issue2793Functions();
        $sites     = new \Stub\Issue2793();
        file_put_contents($this->out, $functions->once('abc') . '|' . $sites->callDoThing(new Magic()));

        return true;
    }

    public function destroy(string $id): bool
    {
        return true;
    }

    public function gc(int $max_lifetime): int|false
    {
        return 0;
    }
}

session_set_save_handler(new Handler($argv[1]), false);
session_start();
$_SESSION['k'] = 1;
if ('1' === $argv[2]) {
    echo (new \Stub\Issue2793Functions())->once('xyz'), (new \Stub\Issue2793())->callDoThing(new Magic());
}
PHP;

        $result = $this->runPhp(array_merge(
            [PHP_BINARY],
            $this->extensionArguments(),
            ['-d', 'session.use_cookies=0', '-d', 'session.cache_limiter=', '-r', $script, $out, $calledDuringRequest ? '1' : '0']
        ));

        $written = (string) file_get_contents($out);
        unlink($out);

        $this->assertSame(0, $result['exit'], $result['stderr']);
        $this->assertSame($calledDuringRequest ? 'zyxdoThing' : '', $result['stdout'], $result['stderr']);
        $this->assertSame('cba|doThing', $written, $result['stderr']);
    }

    /**
     * @return iterable<string, array{0: bool}>
     */
    public static function calledDuringRequestProvider(): iterable
    {
        yield 'called during the request' => [true];
        yield 'first called after it'     => [false];
    }

    private function runPhp(array $command): array
    {
        $command = array_merge([$command[0], '-d', 'display_errors=stderr'], array_slice($command, 1));
        $process = proc_open($command, [1 => ['pipe', 'w'], 2 => ['pipe', 'w']], $pipes);

        $stdout = stream_get_contents($pipes[1]);
        $stderr = stream_get_contents($pipes[2]);
        fclose($pipes[1]);
        fclose($pipes[2]);

        return ['stdout' => trim((string) $stdout), 'stderr' => (string) $stderr, 'exit' => proc_close($process)];
    }

    /**
     * CI enables the stub through an ini file, so a subprocess already has
     * it; locally it is passed on the command line, which a subprocess
     * does not inherit. `-n` is not usable: the stub needs psr and mysqli.
     */
    private function extensionArguments(): array
    {
        if ('1' === $this->runPhp([PHP_BINARY, '-r', 'echo (int) extension_loaded("stub");'])['stdout']) {
            return [];
        }

        $prefix    = 'dll' === PHP_SHLIB_SUFFIX ? 'php_' : '';
        $extension = __DIR__ . '/../../ext/modules/' . $prefix . 'stub.' . PHP_SHLIB_SUFFIX;

        if (!file_exists($extension)) {
            $this->markTestSkipped('The built stub extension is needed to start PHP with it.');
        }

        return ['-d', 'extension=' . $extension];
    }
}
