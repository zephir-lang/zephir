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

/**
 * A call to a method known at compile time with the wrong number of
 * arguments is a compile error naming the bound it breaks: the number of
 * parameters for too many arguments, the number of required ones for too few.
 */
final class ArgumentCountMessageTest extends TestCase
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
     * @dataProvider wrongCountProvider
     */
    public function testWrongArgumentCountNamesTheBound(string $call, string $message): void
    {
        $result = $this->generate([
            'target.zep' => $this->target(),
            'caller.zep' => $this->caller($call),
        ]);

        $this->assertNotSame(0, $result['exitCode']);
        $this->assertStringContainsString($message, $result['stdout'] . $result['stderr']);
    }

    public static function wrongCountProvider(): array
    {
        $prefix = 'called with a wrong number of parameters, the method has: ';

        return [
            'too many, this'           => [
                'this->one(1, 2)',
                "Method 'Stub\\Caller::one' " . $prefix . '1, passed: 2',
            ],
            'too many, typed variable' => [
                'o->one(1, 2, 3)',
                "Method 'Stub\\Target::one' " . $prefix . '1, passed: 3',
            ],
            'too many, static'         => [
                'Target::staticOne(1, 2)',
                "Method 'Stub\\Target::staticOne' " . $prefix . '1, passed: 2',
            ],
            'too few, this'            => [
                'this->required()',
                "Method 'Stub\\Caller::required' " . $prefix . '1, passed: 0',
            ],
            'too few, typed variable'  => [
                'o->required()',
                "Method 'Stub\\Target::required' " . $prefix . '1, passed: 0',
            ],
            'too few, static'          => [
                'Target::staticRequired()',
                "Method 'Stub\\Target::staticRequired' " . $prefix . '1, passed: 0',
            ],
        ];
    }

    private function target(): string
    {
        return <<<ZEP
            namespace Stub;

            class Target
            {
                public function one(var a = null)
                {
                    return a;
                }

                public static function staticOne(var a = null)
                {
                    return a;
                }

                public function required(var a, var b = null)
                {
                    return a;
                }

                public static function staticRequired(var a, var b = null)
                {
                    return a;
                }
            }
            ZEP;
    }

    private function caller(string $call): string
    {
        return <<<ZEP
            namespace Stub;

            class Caller extends Target
            {
                public function run(<Target> o)
                {
                    return {$call};
                }
            }
            ZEP;
    }
}
