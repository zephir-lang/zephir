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

namespace Zephir\Test\BlackBox;

use PHPUnit\Framework\TestCase;

use function preg_match_all;
use function sprintf;

/**
 * What the compiler makes of a `&` it cannot take, and of an argument that
 * needs one.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
final class Issue609Test extends TestCase
{
    use GeneratesStubProject;

    protected function setUp(): void
    {
        $this->setUpStubProject();
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    /**
     * @dataProvider refused
     */
    public function testRefuses(string $message, string $body, string $signature = 'public function f(var b)'): void
    {
        $result = $this->generate(['probe.zep' => $this->source($body, $signature)]);

        $this->assertNotSame(0, $result['exitCode']);
        $this->assertStringContainsString($message, $result['stdout'] . $result['stderr']);
    }

    public static function refused(): array
    {
        $operand   = 'Only a variable, an array element or a property can be referenced with &';
        $place     = "A reference can only be assigned with 'let', put into an array or passed to a call";
        $global    = "A reference to the superglobal '_GET' is not supported (#609)";
        $offset    = 'Cannot create references to/from string offsets';
        $generator = "Cannot take a reference to parameter 'b' in the generator f(); copy it into a local variable first";
        $yields    = 'The generator f() cannot yield by reference: generators do not support references yet (#609)';

        return [
            'a literal'                     => [$operand, 'var a; let a = &5;'],
            'a constant'                    => [$operand, 'var a; let a = &self::A;'],
            'a new object'                  => [$operand, 'var a; let a = &new \stdClass();'],
            'this'                          => ["Cannot take a reference to 'this'", 'var a; let a = &this;'],
            'inside an expression'          => [$place, 'var a; let a = 1 + &b;'],
            'returned'                      => [$place, 'return &b;'],
            'returned by reference'         => [
                "'return' takes no '&', a function named with one returns a reference already",
                'return &b;',
                'public function &f(var b)',
            ],
            'a compound assignment'         => ["Operator 'add-assign' cannot assign a reference", 'var a = 1; let a += &b;'],
            'a superglobal'                 => [$global, 'var a; let a = &_GET;'],
            'to a superglobal'              => [$global, 'var a; let _GET = &a;'],
            'a superglobal returned'        => [$global, 'return _GET;', 'public function &f()'],
            'values into a superglobal'     => [$global, 'for &_GET in b { }'],
            'a loop over a superglobal'     => [$global, 'var a; for &a in _GET { }'],
            'a variable named at run time'  => [
                'A reference cannot be assigned to a variable named at run time (#609)',
                'var a; let {b} = &a;',
            ],
            'destructuring'                 => ['destructuring by reference is not supported (#609)', 'var a; let [&a] = b;'],
            'a character'                   => [$offset, 'var a; string s = "xy"; let a = &s[0];'],
            'to a character'                => [$offset, 'var a = 1; string s = "xy"; let s[0] = &a;'],
            'a character returned'          => [$offset, 'string s = "xy"; return s[0];', 'public function &f()'],
            'a loop over a character'       => [$offset, 'var a; string s = "xy"; for &a in s[0] { }'],
            'a loop over a literal'         => ['Cannot loop by reference over type: int', 'var a; for &a in 5 { }'],
            'a reversed loop'               => [
                'A reversed loop cannot take its values by reference (#609)',
                'var a; for &a in reverse b { }',
            ],
            'an iterator loop'              => [
                'iterator() gives no values by reference (#609)',
                'var a; for &a in iterator(b) { }',
            ],
            'a loop without a variable'     => ['A loop by reference needs a variable for its value', 'for &_ in b { }'],
            'a key'                         => ['the key of a loop cannot be a reference', 'var k, v; for &k, v in b { }'],
            'a value the callee takes'      => ['Stub\Probe::g(): Argument #1 is not taken by reference', 'this->g(&b);'],
            'a value a function takes'      => ['strlen(): Argument #1 is not taken by reference', 'return strlen(&b);'],
            'a literal argument'            => ['Stub\Probe::r(): Argument #1 could not be passed by reference', 'this->r(5);'],
            'a call written as a reference' => [
                'Stub\Probe::r(): Argument #1 could not be passed by reference',
                'this->r(&this->g(b));',
            ],
            'an unknown callee'             => [
                'Only variables, properties and array elements can be passed by reference',
                'b->g(&5);',
            ],
            'a built-in function'           => [
                'Cannot use result of built-in function in write context',
                'var a; let a = &strlen(b);',
            ],
            'a call in an array'            => [
                'Cannot put the result of a call into an array by reference',
                'return [&this->g(b)];',
            ],
            'a read-only parameter'         => [
                "Cannot take a reference to read-only parameter 'b' in f(); a reference is a write channel",
                'return b;',
                'public function &f(const var b)',
            ],
            'a wrong return type'           => [
                'Returning type: string but this type is not compatible with return-type hints declared in the method',
                'return "a";',
                'public function &f() -> int',
            ],
            'an internal method'            => [
                "The internal method 'f' cannot return by reference (#609)",
                'return b;',
                'internal function &f(var b)',
            ],
            'a generator'                   => [$yields, 'yield b;', 'public function &f(var b)'],
            'a parameter of a generator'    => [
                "Parameter 'b' of the generator f() cannot be a reference: generators do not support them yet (#609)",
                'yield b;',
                'public function f(var &b)',
            ],
            'a reference in a generator'    => [$generator, 'var a; let a = &b; yield a;'],
            'a loop in a generator'         => [$generator, 'var a; for &a in b { yield a; }'],
        ];
    }

    /**
     * Only `&b` says that a callee known at run time writes it.
     */
    public function testTheOperatorPassesAVariableToAnUnknownCallee(): void
    {
        $code = $this->generateOk('probe.zep', $this->source('b->g(&b);', helpers: ''));

        $this->assertStringContainsString('zephir_make_local_reference(&b)', $code);
    }

    public function testAnUnknownCalleeTakesAPlainVariableByValue(): void
    {
        $code = $this->generateOk('probe.zep', $this->source('b->g(b);', helpers: ''));

        $this->assertStringNotContainsString('zephir_make_local_reference', $code);
    }

    /**
     * A project without a `&` gets the code it always got.
     */
    public function testAPlainMethodHasNoReference(): void
    {
        $body = 'var a; let a = b; if this->g([a]) { this->g([b]); } return [a, b];';
        $code = $this->generateOk('probe.zep', $this->source($body, helpers: 'public function g(var x) { }'));

        $this->assertStringNotContainsString('zephir_reference_', $code);
        $this->assertStringNotContainsString('zephir_release_temporaries', $code);
        $this->assertStringNotContainsString('Z_REFVAL_P', $code);
    }

    /**
     * What a temporary holds would tie `b` to a copy of it until the method ends.
     */
    public function testAMethodThatTakesAReferenceReleasesItsTemporaries(): void
    {
        $code = $this->generateOk('probe.zep', $this->source('this->g([&b["k"]]); return b;'));

        $this->assertStringContainsString('zephir_release_temporaries', $code);
    }

    /**
     * An offset stays where it is, and what it reads borrowed, unless another
     * one that runs code follows it.
     *
     * @dataProvider offsets
     */
    public function testAnOffsetIsOwnedOnlyIfAnotherOneRunsAfterIt(string $body, string $flags): void
    {
        $helpers = 'public p; public k; public function g(var x) { return x; }';
        $code    = $this->generateOk('probe.zep', $this->source($body, helpers: $helpers));

        $this->assertSame(1, preg_match_all('/"k"\), \d+, ([A-Z_| ]+)\);/', $code, $reads));
        $this->assertSame($flags, $reads[1][0]);
    }

    public static function offsets(): array
    {
        $borrowed = 'PH_NOISY_CC | PH_READONLY';
        $owned    = 'PH_NOISY_CC';

        return [
            'before a variable'           => ['var a = []; let a[this->k][b] = 1;', $borrowed],
            'before a call'               => ['var a = []; let a[this->k][this->g(b)] = 1;', $owned],
            'before a call, unset'        => ['unset this->p[this->k][this->g(b)];', $owned],
            'before a constant, unset'    => ['unset this->p[this->k]["l"];', $borrowed],
            'on its own, unset'           => ['unset this->p[this->k];', $borrowed],
            'before a call, two deep'     => ['unset this->p[b][this->k][1][this->g(b)];', $owned],
        ];
    }

    private function source(
        string $body,
        string $signature = 'public function f(var b)',
        string $helpers = 'public function g(var x) { } public function r(var &x) { }'
    ): string {
        return sprintf(
            "namespace Stub;\n\nclass Probe\n{\n    const A = 1;\n\n    %s\n\n    %s\n    {\n        %s\n    }\n}\n",
            $helpers,
            $signature,
            $body
        );
    }
}
