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

use function preg_match_all;
use function str_contains;

/**
 * An operand borrows the property or the element it reads, unless something
 * after it in the expression may run code, which could free the value. A local
 * always owns what it is assigned.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2921
 */
final class Issue2921Test extends TestCase
{
    use CompilesZephirSource;

    protected function setUp(): void
    {
        $this->setUpCodeGen('zephir_issue2921_', ['stub/issue2921']);
    }

    protected function tearDown(): void
    {
        $this->tearDownCodeGen();
    }

    /**
     * @dataProvider borrowingReads
     */
    public function testShouldBorrowWhenNothingAfterTheReadRunsCode(string $statements, int $borrowed, int $owned = 0): void
    {
        $this->assertSame([$borrowed, $owned], $this->reads($statements), $statements);
    }

    public static function borrowingReads(): array
    {
        return [
            'concatenation'         => ['return this->a . "-" . this->b;', 2],
            'static property'       => ['return self::s . this->b;', 1, 1],
            'comparison, literal'   => ['return this->a == "x";', 1],
            'comparison, property'  => ['return this->a === this->b;', 2],
            'arithmetic'            => ['return this->a + this->b * 2;', 2],
            'bitwise'               => ['return this->a & this->b;', 2],
            'shift'                 => ['return this->a << 2;', 1],
            'offset'                => ['return this->arr[this->a] . "x";', 1, 2],
            'nested offset'         => ['return this->arr["k"][this->a] . "x";', 1, 3],
            'call before the read'  => ['return this->call() . this->a;', 1],
            'type check after it'   => ['return this->a == (typeof p === "array");', 1],
            'condition'             => ['if this->a == this->b { return 1; } return 2;', 2],
            'array literal'         => ['var m; let m = ["k": p, "x": 1]; return m["k"] . m["x"];', 2],
            'switch over constants' => ['switch this->a { case "x": return 1; case 2: return 2; } return 3;', 1],
        ];
    }

    /**
     * @dataProvider owningReads
     */
    public function testShouldOwnWhatLaterCodeMayFree(string $statements, int $borrowed, int $owned): void
    {
        $this->assertSame([$borrowed, $owned], $this->reads($statements), $statements);
    }

    public static function owningReads(): array
    {
        return [
            'concatenation'      => ['return this->a . this->call();', 0, 1],
            'only what precedes' => ['return this->a . this->call() . this->b;', 1, 1],
            'static property'    => ['return self::s . this->call();', 0, 1],
            'comparison'         => ['return this->a == this->call();', 0, 1],
            'arithmetic'         => ['return this->a + this->call();', 0, 1],
            'bitwise'            => ['return this->a & this->call();', 0, 1],
            'shift'              => ['return this->a << this->call();', 0, 1],
            'undeclared'         => ['return this->a . p->name;', 0, 2],
            'array parameter'    => ['return l["k"] . this->call();', 0, 1],
            // `__toString()` of the first may write the second, an element that is a reference
            'its elements'       => ['return l["k"] . l["x"];', 0, 2],
            'switch'             => ['switch this->a { case this->call(): return 1; } return 2;', 0, 1],
        ];
    }

    /**
     * @dataProvider locals
     */
    public function testShouldNeverBorrowIntoALocal(string $statements): void
    {
        $this->assertSame([0, 1], $this->reads($statements), $statements);
    }

    public static function locals(): array
    {
        return [
            'property'             => ['let x = this->a; return x;'],
            'conditional property' => ['if p { let x = this->a; } let this->b = "new"; return x;'],
            'static property'      => ['let x = self::s; return x;'],
            'element'              => ['let x = l["k"]; return x;'],
            'conditional element'  => ['if p { let x = l["k"]; } let l["k"] = "new"; return x;'],
        ];
    }

    public function testShouldRunTheOffsetsBeforeTheContainerIsFetched(): void
    {
        $body = $this->body('return this->arr[this->call()];');

        $this->assertMatchesRegularExpression(
            '/ZEPHIR_CALL_METHOD\w*\([^;]*"call"[^;]*;.*zephir_read_property_cached\(.*zephir_array_fetch\(/s',
            $body
        );
    }

    /**
     * @return array{int, int} the borrowed and the owned reads
     */
    private function reads(string $statements): array
    {
        $body   = $this->body($statements);
        $all    = preg_match_all('/zephir_(read_(static_)?property|array_fetch)\w*\([^;]*;/', $body, $reads);
        $borrow = 0;
        foreach ($reads[0] as $read) {
            $borrow += (int) str_contains($read, 'PH_READONLY');
        }

        return [$borrow, $all - $borrow];
    }

    private function body(string $statements): string
    {
        $this->compileSource('Stub\\Issue2921\\Reads', 'stub/issue2921/reads.zep', <<<ZEP
namespace Stub\\Issue2921;

class Reads
{
    protected a = "";

    protected b = "";

    protected arr = [];

    protected static s = "";

    public function call()
    {
        return "z";
    }

    public function read(array l, var p)
    {
        var x = null;

        $statements
    }
}
ZEP);
        $body = $this->methodBody(
            $this->generatedC('stub/issue2921/reads.zep'),
            'PHP_METHOD(Stub_Issue2921_Reads, read)'
        );
        $this->assertNotSame('', $body);

        return $body;
    }
}
