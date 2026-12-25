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
use RuntimeException;
use Stub\Exception;
use Stub\Exceptions;
use Throwable;
use TypeError;
use ValueError;

final class ExceptionsTest extends TestCase
{
    private Exceptions $test;

    protected function setUp(): void
    {
        $this->test = new Exceptions();
    }

    public function testException1(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('hello1');

        $this->test->testException1();
    }

    public function testException2(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('hello2');

        $this->test->testException2();
    }

    public function testException3(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('hello3');

        $this->test->testException3();
    }

    public function testException4(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('hello4');

        $this->test->testException4();
    }

    public function testException5(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('hello5');

        $this->test->testException5();
    }

    public function testExceptionString(): void
    {
        $this->expectException(\Exception::class);
        $this->expectExceptionMessage('Test');

        $this->test->testExceptionLiteral('string');
    }

    public function testExceptionChar(): void
    {
        $this->expectException(\Exception::class);
        $this->expectExceptionMessage('t');

        $this->test->testExceptionLiteral('char');
    }

    public function testExceptionInt(): void
    {
        $this->expectException(\Exception::class);
        $this->expectExceptionMessage('123');

        $this->test->testExceptionLiteral('int');
    }

    public function testExceptionDouble(): void
    {
        $this->expectException(\Exception::class);
        $this->expectExceptionMessage('123.123');

        $this->test->testExceptionLiteral('double');
    }

    public function testExceptionSprintf(): void
    {
        $this->expectException(\Exception::class);
        $this->expectExceptionMessage('Hello, Zephir');

        $this->test->testExceptionSprintf('Zephir');
    }

    public function testExceptionConcat(): void
    {
        $this->expectException(\Exception::class);
        $this->expectExceptionMessage('Framework Phalcon written using Zephir');

        $this->test->testExceptionConcat('Phalcon', 'Zephir');
    }

    public function testExceptionRethrow(): void
    {
        try {
            $this->test->testExceptionRethrow();
            $this->assertFalse();
        } catch (\Exception $e) {
            $this->assertSame(11, $e->getLine());
        }
    }

    public function testMultiException(): void
    {
        try {
            $this->test->testMultiException('test', new Exception('Some Exception'));
        } catch (\Exception $e) {
            $this->assertSame($e->getMessage(), 'Some Exception');
        }

        $this->test->internalExceptionCallable = fn () => false;

        try {
            $value = $this->test->testMultiException('test', new Exception('Some Exception'));
            $this->assertSame($value, 'test');
        } catch (\Exception $e) {
            $this->assertTrue(false);
        }

        try {
            $this->test->testMultiException('test', new \Exception('Some Exception'));
        } catch (\Exception $e) {
            $this->assertSame($e->getMessage(), 'Some Exception');
        }

        $this->test->exceptionCallable = fn () => false;

        try {
            $this->test->testMultiException('test', new \Exception('Some Exception'));
            $this->assertSame($value, 'test');
        } catch (\Exception $e) {
            $this->assertTrue(false);
        }
    }

    public function testIssue1325(): void
    {
        $res = $this->test->issue1325();
        $this->assertSame(1, $res);
    }

    /**
     * The file and the line of an Error were written as those of an Exception,
     * which PHP refuses: the error came with a second one as its previous.
     *
     * @issue https://github.com/zephir-lang/zephir/issues/2933
     *
     * @dataProvider thrown
     */
    public function testNothingIsAddedToWhatIsThrown(string $class, string $message, int $code, string $method, mixed ...$arguments): void
    {
        try {
            $this->test->$method(...$arguments);
            $this->fail('Nothing was thrown');
        } catch (Throwable $thrown) {
            $this->assertSame($class, $thrown::class);
            $this->assertSame($message, $thrown->getMessage());
            $this->assertSame($code, $thrown->getCode());
            $this->assertNull($thrown->getPrevious());
        }
    }

    public static function thrown(): array
    {
        return [
            'TypeError'               => [TypeError::class, 'a type error', 0, 'throwTypeError'],
            'TypeError of a variable' => [TypeError::class, 'given', 0, 'throwTypeErrorOfVariable', 'given'],
            'ValueError with a code'  => [ValueError::class, 'a value error', 5, 'throwValueErrorWithCode'],
            'RuntimeException'        => [RuntimeException::class, 'a runtime exception', 0, 'throwRuntimeException'],
        ];
    }

    /**
     * @issue https://github.com/zephir-lang/zephir/issues/2933
     */
    public function testErrorHasThePositionInZephirCodeLikeAnException(): void
    {
        foreach (['throwTypeError' => 145, 'throwRuntimeException' => 160] as $method => $line) {
            try {
                $this->test->$method();
                $this->fail('Nothing was thrown');
            } catch (Throwable $thrown) {
                $this->assertStringEndsWith('exceptions.zep', $thrown->getFile());
                $this->assertSame($line, $thrown->getLine());
            }
        }
    }
}
