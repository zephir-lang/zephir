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

namespace Zephir\Test\Detectors;

use PHPUnit\Framework\TestCase;
use Zephir\Detectors\ReferenceDetector;
use Zephir\Parser\Php\PhpParser;

/**
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
final class ReferenceDetectorTest extends TestCase
{
    /**
     * @dataProvider bodies
     */
    public function testFindsTheLocalsThatAreReferences(string $body, array $expected): void
    {
        $this->assertSame($expected, $this->detector()->detect($this->parse($body)));
    }

    public static function bodies(): array
    {
        return [
            'none'                          => ['let a = b; this->go(a);', []],
            'both sides of a binding'       => ['let a = &b;', ['a', 'b']],
            'an element'                    => ['let a = &b["k"];', ['a']],
            'a property bound to a local'   => ['let this->p = &b;', ['b']],
            'an array item'                 => ['let a = [&b];', ['b']],
            'an argument with an operator'  => ['this->go(&b);', ['b']],
            'an argument of a known callee' => ['this->takes(a, b);', ['b']],
            'an element for a known callee' => ['this->takes(a, b["k"]);', []],
            'a loop over a local'           => ['for &v in a { }', ['v', 'a']],
            'a loop over a property'        => ['for &v in this->p { }', ['v']],
            'a loop over a value'           => ['for &v in [a] { }', ['v']],
            'a loop without a reference'    => ['for v in a { }', []],
            'a capture, not a closure'      => ['let a = function (x) use (&b) { let x = &c; };', ['b']],
            'a result'                      => ['let a = &this->go(b);', ['a']],
            'a nested block'                => ['if a { while b { let c = &d; } }', ['c', 'd']],
        ];
    }

    public function testTellsCapturesFromOtherReferences(): void
    {
        $body = $this->parse('let a = &b; let f = function () use (&c, d) { };');

        $this->assertSame(['c'], (new ReferenceDetector())->detectCaptures($body));
    }

    public function testAReferenceToAnElementMayWriteTheArray(): void
    {
        $body = $this->parse('let a = &b["k"]["n"]; this->takes(1, (c["k"])); this->go(d["k"]); for &v in e["k"] { }');

        $this->assertSame(['a', 'b', 'c', 'v', 'e'], $this->detector()->detectWritten($body));
    }

    /**
     * @dataProvider takers
     */
    public function testTellsWhetherAReferenceIsTaken(bool $expected, string $body): void
    {
        $this->assertSame($expected, $this->detector()->takesReferences($this->parse($body)));
    }

    public static function takers(): array
    {
        return [
            'none'                         => [false, 'let a = b; this->go(a);'],
            'the operator'                 => [true, 'if a { return [&b["k"]]; }'],
            'an argument'                  => [true, 'return this->takes(a, b["k"]);'],
            'a loop'                       => [true, 'for &v in this->p { }'],
            'a capture'                    => [true, 'return function () use (&a) { };'],
            'a capture by value'           => [false, 'return function () use (a) { };'],
            'only the closure takes one'   => [false, 'return function (a) { let b = &a; };'],
        ];
    }

    private function detector(): ReferenceDetector
    {
        return new ReferenceDetector(static fn (array $call) => 'takes' === $call['name'] ? [1 => true] : []);
    }

    private function parse(string $body): array
    {
        $ir = (new PhpParser())->parse("function f()\n{\n    " . $body . "\n}\n", 'f.zep');

        return $ir[0]['statements'];
    }
}
