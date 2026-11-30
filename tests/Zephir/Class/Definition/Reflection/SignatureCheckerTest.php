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

namespace Zephir\Test\Class\Definition\Reflection;

use PHPUnit\Framework\TestCase;
use ReflectionMethod;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\Reflection\SignatureChecker;
use Zephir\Class\Method\Method;
use Zephir\Class\Method\Parameters;
use Zephir\Test\Fixture\Variance\Contract;

/**
 * What a method has to declare to override an inherited one, and when two methods share a signature.
 */
final class SignatureCheckerTest extends TestCase
{
    private ?SignatureChecker $testSubject = null;

    protected function setUp(): void
    {
        $this->testSubject = new SignatureChecker();
    }

    public function testAMethodMayRequireNoMoreThanTheInheritedOne(): void
    {
        $this->assertSame(
            'requires more parameters than the interface method',
            $this->getProblem('returnsInt', [$this->parameter('a')])
        );
        $this->assertSame(
            'requires more parameters than the interface method',
            $this->getProblem('plain', [$this->parameter('a'), $this->parameter('b')])
        );
        $this->assertNull($this->getProblem('plain', [$this->parameter('a')]));
        $this->assertNull($this->getProblem('plain', [$this->parameter('a'), $this->parameter('b', true)]));
        $this->assertNull($this->getProblem('optional', [$this->parameter('a', true)]));
    }

    public function testAnOptionalParameterOfTheInheritedMethodMayBeLeftRequired(): void
    {
        $this->assertSame(
            'requires more parameters than the interface method',
            $this->getProblem('optional', [$this->parameter('a')])
        );
    }

    public function testTheVariadicParameterHasToBeKept(): void
    {
        $this->assertSame(
            'does not declare the variadic parameter of the interface method',
            $this->getProblem('variadic', [$this->parameter('rest', true)])
        );
        $this->assertNull($this->getProblem('variadic', [$this->variadic('rest')]));
    }

    public function testFewerParametersAreRefused(): void
    {
        $this->assertSame('declares fewer parameters than the interface method', $this->getProblem('plain', []));
        $this->assertSame(
            'declares fewer parameters than the interface method',
            $this->getProblem('pair', [$this->parameter('a')])
        );
        $this->assertNull($this->getProblem('pair', [$this->parameter('a'), $this->parameter('b')]));
    }

    public function testAVariadicParameterStandsForTheParametersTheInheritedMethodDeclares(): void
    {
        $this->assertNull($this->getProblem('pair', [$this->variadic('rest')]));
    }

    public function testTwoMethodsShareASignatureWhateverTheNamesAndDefaults(): void
    {
        $this->assertTrue($this->testSubject->isSame(
            new ReflectionMethod(Contract::class, 'typed'),
            new ReflectionMethod(Contract::class, 'typed')
        ));
        $this->assertFalse($this->testSubject->isSame(
            new ReflectionMethod(Contract::class, 'typed'),
            new ReflectionMethod(Contract::class, 'optional')
        ));
        $this->assertFalse($this->testSubject->isSame(
            new ReflectionMethod(Contract::class, 'returnsInt'),
            new ReflectionMethod(Contract::class, 'returnsNothing')
        ));
    }

    /**
     * Checks a method of the given parameters against the method of the Contract fixture of the same name.
     *
     * @param list<array> $parameters
     */
    private function getProblem(string $name, array $parameters): ?string
    {
        $scope  = new Definition('Zephir\\Test\\Own', 'Impl');
        $method = new Method($scope, ['public'], $name, new Parameters($parameters));

        return $this->testSubject->getOverrideProblem(new ReflectionMethod(Contract::class, $name), $method);
    }

    /**
     * Builds the node the parser makes for a parameter, with a `null` default when optional.
     */
    private function parameter(string $name, bool $optional = false): array
    {
        $node = [
            'type'      => 'parameter',
            'name'      => $name,
            'const'     => 0,
            'data-type' => 'variable',
            'mandatory' => 0,
        ];

        return $optional ? $node + ['default' => ['type' => 'null']] : $node;
    }

    private function variadic(string $name): array
    {
        return ['variadic' => 1] + $this->parameter($name);
    }
}
