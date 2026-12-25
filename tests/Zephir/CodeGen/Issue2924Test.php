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
use Zephir\Exception\CompilerException;

use function strstr;

/**
 * A `catch` assigns its variable: the memory frame gets it once, and it has to
 * be one that can hold the exception.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2924
 */
final class Issue2924Test extends TestCase
{
    use CompilesZephirSource;

    protected function setUp(): void
    {
        $this->setUpCodeGen('zephir_issue2924_', ['stub/issue2924']);
    }

    protected function tearDown(): void
    {
        $this->tearDownCodeGen();
    }

    /**
     * The catch has put the variable into the memory frame, which frees it
     * once for every time it was put there.
     *
     * @dataProvider catchAssignments
     */
    public function testShouldPutACatchVariableIntoTheFrameOnce(string $statements): void
    {
        $body  = $this->body('var e; try { this->call(); } catch \\Exception, e ' . $statements);
        $after = strstr($body, 'ZEPHIR_CPY_WRT(&e, ');

        $this->assertIsString($after, $statements);
        $this->assertStringNotContainsString('ZEPHIR_INIT_VAR(&e)', $after, $statements);
        $this->assertStringNotContainsString('zephir_memory_observe(&e)', $after, $statements);
    }

    public static function catchAssignments(): array
    {
        return [
            'null'             => ['{} let e = null; return e;'],
            'array'            => ['{} let e = [1]; return e;'],
            'string'           => ['{} let e = "a"; return e;'],
            'concatenation'    => ['{} let e = this->a . "a"; return e;'],
            'element'          => ['{} let e = l["k"]; return e;'],
            'inside the catch' => ['{ let e = [1]; return e; }'],
            'in another catch' => ['{} try { this->call(); } catch \Exception, e { let e = null; }'],
        ];
    }

    /**
     * @dataProvider uncatchableVariables
     */
    public function testShouldRejectACatchVariableThatCannotHoldTheException(string $variable, string $message): void
    {
        $this->expectException(CompilerException::class);
        $this->expectExceptionMessage($message);

        $this->body('int i; string s; try { this->call(); } catch \\Exception, ' . $variable . ' {} return 1;');
    }

    public static function uncatchableVariables(): array
    {
        return [
            'array parameter' => ['l', 'Only dynamic variables can be used to catch exceptions'],
            'int local'       => ['i', 'Only dynamic variables can be used to catch exceptions'],
            'string local'    => ['s', 'Only dynamic variables can be used to catch exceptions'],
            'this'            => ['this', "Cannot mutate variable 'this' because it is read only"],
        ];
    }

    private function body(string $statements): string
    {
        $this->compileSource('Stub\\Issue2924\\Catches', 'stub/issue2924/catches.zep', <<<ZEP
namespace Stub\\Issue2924;

class Catches
{
    protected a = "";

    public function call()
    {
        return "z";
    }

    public function run(array l)
    {
        $statements
    }
}
ZEP);
        $body = $this->methodBody(
            $this->generatedC('stub/issue2924/catches.zep'),
            'PHP_METHOD(Stub_Issue2924_Catches, run)'
        );
        $this->assertNotSame('', $body);

        return $body;
    }
}
