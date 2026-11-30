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

use Countable;
use PHPUnit\Framework\TestCase;
use Psr\Log\Test\TestLogger;
use ReflectionMethod;
use Zephir\Backend\Backend;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\Reflection\VarianceChecker;
use Zephir\Class\Method\Method;
use Zephir\Class\Method\Parameters;
use Zephir\Compiler;
use Zephir\CompilerFileAnonymous;
use Zephir\Compiler\CompilerFileFactory;
use Zephir\Config;
use Zephir\FileSystem\HardDisk;
use Zephir\Parser\Manager;
use Zephir\Parser\Parser;
use Zephir\Test\Fixture\Flatten\Php81\Intersections;
use Zephir\Test\Fixture\Flatten\Php82\TrueTypes;
use Zephir\Test\Fixture\Variance\Ancestor;
use Zephir\Test\Fixture\Variance\Contract;
use Zephir\Test\Fixture\Variance\Descendant;
use Zephir\Test\Fixture\Variance\Stranger;

use function array_map;
use function realpath;

use const PHP_VERSION_ID;

/**
 * Each rule PHP applies to an implementation of an interface method, one failing and one passing case.
 */
final class VarianceCheckerTest extends TestCase
{
    private ?TestLogger $logger = null;

    private ?VarianceChecker $testSubject = null;

    private ?Definition $scope = null;

    protected function setUp(): void
    {
        $this->logger = new TestLogger();
        $config       = new Config();
        $disk         = new HardDisk(realpath('..') . '/tests/output');
        $compiler     = new Compiler(
            $config,
            new Backend($config, 'kernel', 'templates'),
            new Manager(new Parser()),
            $disk,
            new CompilerFileFactory($config, $disk, $this->logger)
        );

        $collection = new Definition('Zephir\\Test\\Own', 'Collection');
        $collection->setType(Definition::TYPE_CLASS);
        $collection->setImplementsInterfaces([['value' => 'Countable']]);
        $compiler->addClassDefinition(new CompilerFileAnonymous($collection, $config), $collection);

        $this->scope       = new Definition('Zephir\\Test\\Own', 'Impl');
        $this->testSubject = new VarianceChecker($compiler, $this->logger);
    }

    public function testNarrowingAnUntypedParameterFails(): void
    {
        $this->assertSame(
            'parameter $a narrows mixed to string',
            $this->check('plain', [$this->parameter('a', 'string')])
        );
    }

    public function testWideningAParameterPasses(): void
    {
        $this->assertNull($this->check('typed', [$this->parameter('a', 'var')], $this->returns('string')));
        $this->assertNull(
            $this->check('typed', [$this->unionParameter('a', ['string', 'int'])], $this->returns('string'))
        );
        $this->assertNull($this->check('typed', [$this->parameter('a', 'string')], $this->returns('string')));
    }

    public function testNarrowingATypedParameterFails(): void
    {
        $this->assertSame(
            'parameter $a narrows string to int',
            $this->check('typed', [$this->parameter('a', 'int')], $this->returns('string'))
        );
    }

    public function testMixedAndNoTypeAreTheSame(): void
    {
        $this->assertNull($this->check('mixedParameter', [$this->parameter('a', 'var')], $this->returns('mixed')));
        $this->assertSame(
            'parameter $a narrows mixed to array',
            $this->check('mixedParameter', [$this->parameter('a', 'array')], $this->returns('mixed'))
        );
    }

    public function testAnExtraRequiredParameterFailsAndAnExtraOptionalOnePasses(): void
    {
        $this->assertSame(
            'the method requires 2 parameters but the interface method requires 1',
            $this->check('plain', [$this->parameter('a'), $this->parameter('b')])
        );
        $this->assertNull($this->check('plain', [$this->parameter('a'), $this->parameter('b', 'var', true)]));
    }

    public function testFewerParametersFail(): void
    {
        $this->assertSame('the method declares 0 parameters but the interface method declares 1', $this->check('plain', []));
    }

    public function testAVariadicParameterStandsForTheParametersTheParentDeclares(): void
    {
        $this->assertNull($this->check('pair', [$this->variadic('rest', 'var')]));
        $this->assertSame(
            'the method declares 1 parameters but the interface method declares 2',
            $this->check('pair', [$this->parameter('a')])
        );
    }

    public function testAParameterStaysOptionalWhereTheParentsIs(): void
    {
        $this->assertSame(
            'the method requires 1 parameters but the interface method requires 0',
            $this->check('optional', [$this->parameter('a', 'string')], $this->returnsVoid())
        );
        $this->assertNull(
            $this->check('optional', [$this->parameter('a', 'string', true)], $this->returnsVoid())
        );
    }

    public function testByReferenceHasToMatch(): void
    {
        $this->assertSame(
            'parameter $a does not match the by-reference parameter of the interface method',
            $this->check('reference', [$this->parameter('a')], $this->returnsVoid())
        );
    }

    public function testAVariadicParameterHasToStayVariadic(): void
    {
        $this->assertSame(
            'the method does not declare the variadic parameter of the interface method',
            $this->check('variadic', [$this->parameter('rest', 'string', true)], $this->returnsVoid())
        );
        $this->assertNull(
            $this->check('variadic', [$this->variadic('rest', 'string')], $this->returnsVoid())
        );
        $this->assertNull(
            $this->check('variadic', [$this->variadic('rest', 'var')], $this->returnsVoid())
        );
    }

    public function testAReturnTypeHasToBeNarrowerOrTheSame(): void
    {
        $this->assertNull($this->check('returnsInt', [], $this->returns('int')));
        $this->assertSame(
            'return type string widens the return type int of the interface method',
            $this->check('returnsInt', [], $this->returns('string'))
        );
        $this->assertSame(
            'return type int|string widens the return type int of the interface method',
            $this->check('returnsInt', [], $this->returns('int', false, ['string']))
        );
    }

    public function testNarrowingANullableReturnPasses(): void
    {
        $this->assertNull($this->check('returnsNullableInt', [], $this->returns('int')));
        $this->assertNull($this->check('returnsNullableInt', [], $this->returns('int', false, ['null'])));
        $this->assertSame(
            'return type int|null widens the return type int of the interface method',
            $this->check('returnsInt', [], $this->returns('int', false, ['null']))
        );
    }

    public function testAMethodHasToDeclareTheReturnTypeOfTheParent(): void
    {
        $this->assertSame(
            'the method declares no return type but the interface method\'s return type is int',
            $this->check('returnsInt', [])
        );
    }

    public function testAParentWithoutAReturnTypeAcceptsAnyReturn(): void
    {
        $this->assertNull($this->check('returnsNothing', []));
        $this->assertNull($this->check('returnsNothing', [], $this->returns('string')));
        $this->assertNull($this->check('returnsNothing', [], $this->returnsVoid()));
    }

    public function testVoidHasToStayVoid(): void
    {
        $this->assertNull($this->check('returnsVoid', [], $this->returnsVoid()));
        $this->assertSame(
            'return type int does not match the return type void of the interface method',
            $this->check('returnsVoid', [], $this->returns('int'))
        );
        $this->assertSame(
            'return type void does not match the return type int of the interface method',
            $this->check('returnsInt', [], $this->returnsVoid())
        );
        $this->assertSame(
            'the method declares no return type but the interface method\'s return type is void',
            $this->check('returnsVoid', [])
        );
    }

    public function testStaticHasToMatch(): void
    {
        $this->assertSame(
            'the method is not static but the interface method is',
            $this->check('create', [], $this->returnsVoid())
        );
        $this->assertSame(
            'the method is static but the interface method is not',
            $this->check('returnsVoid', [], $this->returnsVoid(), ['public', 'static'])
        );
        $this->assertNull($this->check('create', [], $this->returnsVoid(), ['public', 'static']));
    }

    public function testAnInterfaceMethodHasToStayPublic(): void
    {
        $this->assertSame(
            'the method is protected but the interface method is public',
            $this->check('returnsVoid', [], $this->returnsVoid(), ['protected'])
        );
    }

    public function testAClassOfThePhpIsASubtypeOfItsParents(): void
    {
        $this->assertNull($this->check('returnsCountable', [], $this->returns('\\ArrayObject', true)));
        $this->assertSame(
            'return type stdClass widens the return type Countable of the interface method',
            $this->check('returnsCountable', [], $this->returns('\\stdClass', true))
        );
    }

    public function testAClassOfTheExtensionIsASubtypeThroughItsAncestors(): void
    {
        $this->assertNull($this->check('returnsCountable', [], $this->returns('\\Zephir\\Test\\Own\\Collection', true)));
    }

    public function testAUserlandClassIsASubtypeThroughReflection(): void
    {
        $this->assertNull($this->check('returnsAncestor', [], $this->returns('\\' . Descendant::class, true)));
        $this->assertSame(
            'return type ' . Stranger::class . ' widens the return type ' . Ancestor::class
            . ' of the interface method',
            $this->check('returnsAncestor', [], $this->returns('\\' . Stranger::class, true))
        );
    }

    public function testAParameterOfAClassHasToBeASupertype(): void
    {
        $this->assertNull(
            $this->check('takesDescendant', [$this->classParameter('a', Ancestor::class)], $this->returnsVoid())
        );
        $this->assertSame(
            'parameter $a narrows ' . Descendant::class . ' to ' . Stranger::class,
            $this->check('takesDescendant', [$this->classParameter('a', Stranger::class)], $this->returnsVoid())
        );
    }

    public function testStaticIsASubtypeOfTheDeclaringClass(): void
    {
        $this->assertNull($this->check('returnsStatic', [], $this->returns('static', true)));
        $this->assertSame(
            'return type Zephir\\Test\\Own\\Impl widens the return type static of the interface method',
            $this->check('returnsStatic', [], $this->returns('self', true))
        );
    }

    public function testFalseIsASubtypeOfBool(): void
    {
        $this->assertNull($this->check('returnsBool', [], $this->returns('false')));
        $this->assertNull($this->check('returnsBool', [], $this->returns('bool')));
        $this->assertSame(
            'return type string widens the return type bool of the interface method',
            $this->check('returnsBool', [], $this->returns('string'))
        );
    }

    public function testANullableClassParameterNeedsANullDefault(): void
    {
        $this->assertNull($this->check(
            'takesNullableAncestor',
            [$this->classParameter('a', Ancestor::class, true)],
            $this->returnsVoid()
        ));
        $this->assertSame(
            'parameter $a narrows ' . Ancestor::class . '|null to ' . Ancestor::class,
            $this->check('takesNullableAncestor', [$this->classParameter('a', Ancestor::class)], $this->returnsVoid())
        );
    }

    public function testAClassIsASubtypeOfObjectButObjectIsNotASubtypeOfAClass(): void
    {
        $this->assertNull($this->check('returnsObject', [], $this->returns('\\Zephir\\Test\\Own\\Collection', true)));
        $this->assertNull($this->check('returnsObject', [], $this->returns('object')));
        $this->assertSame(
            'return type object widens the return type Countable of the interface method',
            $this->check('returnsCountable', [], $this->returns('object'))
        );
    }

    public function testAClassThatCannotBeFoundIsNotChecked(): void
    {
        $this->assertNull($this->check('returnsAncestor', [], $this->returns('\\Zephir\\Test\\Nowhere\\Missing', true)));

        $this->assertWarned('a class of the return type is not found');
    }

    public function testATentativeReturnTypeIsCheckedLikeARealOne(): void
    {
        if (PHP_VERSION_ID < 80100) {
            $this->markTestSkipped('Tentative return types need PHP 8.1');
        }

        $problem = $this->testSubject->getProblem(
            $this->createMethod('count', []),
            new ReflectionMethod(Countable::class, 'count')
        );

        $this->assertSame('the method declares no return type but the interface method\'s tentative return type is int', $problem);
        $this->assertNull($this->testSubject->getProblem(
            $this->createMethod('count', [], $this->returns('int')),
            new ReflectionMethod(Countable::class, 'count')
        ));
        $this->assertSame(
            'return type string widens the tentative return type int of the interface method',
            $this->testSubject->getProblem(
                $this->createMethod('count', [], $this->returns('string')),
                new ReflectionMethod(Countable::class, 'count')
            )
        );
    }

    public function testReturnTypeWillChangeAcceptsATentativeMismatch(): void
    {
        if (PHP_VERSION_ID < 80100) {
            $this->markTestSkipped('Tentative return types need PHP 8.1');
        }

        $method = $this->createMethod('count', [], null, ['public'], ['attributes' => [['name' => '\\ReturnTypeWillChange']]]);

        $this->assertNull($this->testSubject->getProblem($method, new ReflectionMethod(Countable::class, 'count')));
    }

    public function testReturnTypeWillChangeDoesNotAcceptARealMismatch(): void
    {
        $method = $this->createMethod(
            'returnsInt',
            [],
            null,
            ['public'],
            ['attributes' => [['name' => 'ReturnTypeWillChange']]]
        );

        $this->assertNotNull($this->testSubject->getProblem($method, new ReflectionMethod(Contract::class, 'returnsInt')));
    }

    public function testAnIntersectionParameterIsNotChecked(): void
    {
        if (PHP_VERSION_ID < 80100) {
            $this->markTestSkipped('Intersection types need PHP 8.1');
        }

        $problem = $this->testSubject->getProblem(
            $this->createMethod('accepts', [$this->parameter('a', 'string')], $this->returnsVoid()),
            new ReflectionMethod(Intersections::class, 'accepts')
        );

        $this->assertNull($problem);
        $this->assertWarned('Cannot represent the intersection type');
    }

    public function testNeverIsNotChecked(): void
    {
        if (PHP_VERSION_ID < 80100) {
            $this->markTestSkipped('The never type needs PHP 8.1');
        }

        $problem = $this->testSubject->getProblem(
            $this->createMethod('terminates', [], $this->returns('int')),
            new ReflectionMethod(Intersections::class, 'terminates')
        );

        $this->assertNull($problem);
        $this->assertWarned('Cannot represent the type never');
    }

    public function testTheTrueTypeIsNotChecked(): void
    {
        if (PHP_VERSION_ID < 80200) {
            $this->markTestSkipped('The true type needs PHP 8.2');
        }

        $problem = $this->testSubject->getProblem(
            $this->createMethod('returnsTrue', [], $this->returns('bool')),
            new ReflectionMethod(TrueTypes::class, 'returnsTrue')
        );

        $this->assertNull($problem);
        $this->assertWarned('Cannot represent the type true');
    }

    public function testAStringConversionReturnsAStringWhateverItDeclares(): void
    {
        $this->assertNull($this->testSubject->getProblem(
            $this->createMethod('__toString', []),
            new ReflectionMethod(\Stringable::class, '__toString')
        ));
        $this->assertNull($this->testSubject->getProblem(
            $this->createMethod('__toString', [], $this->returns('string')),
            new ReflectionMethod(\Stringable::class, '__toString')
        ));
        $this->assertFalse($this->logger->hasWarningRecords());
    }

    public function testAMethodWithoutAClassIsNotChecked(): void
    {
        $method = new Method(null, ['public'], 'plain', new Parameters([$this->parameter('a', 'string')]));

        $this->assertNull($this->testSubject->getProblem($method, new ReflectionMethod(Contract::class, 'plain')));
    }

    /**
     * Checks the method of the Contract fixture against a method of the same name.
     *
     * @param list<array> $parameters
     * @param list<string> $visibility
     */
    private function check(
        string $name,
        array $parameters,
        ?array $returnType = null,
        array $visibility = ['public']
    ): ?string {
        return $this->testSubject->getProblem(
            $this->createMethod($name, $parameters, $returnType, $visibility),
            new ReflectionMethod(Contract::class, $name)
        );
    }

    /**
     * @param list<array>  $parameters
     * @param list<string> $visibility
     */
    private function createMethod(
        string $name,
        array $parameters,
        ?array $returnType = null,
        array $visibility = ['public'],
        array $expression = []
    ): Method {
        return new Method(
            $this->scope,
            $visibility,
            $name,
            new Parameters($parameters),
            null,
            null,
            $returnType,
            $expression
        );
    }

    /**
     * Builds the node the parser makes for a parameter, with a `null` default when optional.
     */
    private function parameter(string $name, string $type = 'var', bool $optional = false): array
    {
        $node = [
            'type'      => 'parameter',
            'name'      => $name,
            'const'     => 0,
            'data-type' => 'var' === $type ? 'variable' : $type,
            'mandatory' => 0,
        ];

        return $optional ? $node + ['default' => ['type' => 'null']] : $node;
    }

    /**
     * Builds the node the parser makes for a parameter of a class.
     */
    private function classParameter(string $name, string $class, bool $optional = false): array
    {
        $node = [
            'type'      => 'parameter',
            'name'      => $name,
            'const'     => 0,
            'data-type' => 'variable',
            'mandatory' => 0,
            'cast'      => ['type' => 'variable', 'value' => '\\' . $class],
        ];

        return $optional ? $node + ['default' => ['type' => 'null']] : $node;
    }

    /**
     * Builds the node the parser makes for a parameter of a union type.
     *
     * @param list<string> $types
     */
    private function unionParameter(string $name, array $types): array
    {
        return [
            'type'       => 'parameter',
            'name'       => $name,
            'const'      => 0,
            'data-type'  => 'variable',
            'mandatory'  => 0,
            'data-types' => array_map(static fn (string $type): array => ['data-type' => $type], $types),
        ];
    }

    /**
     * Builds the node the parser makes for a variadic parameter.
     */
    private function variadic(string $name, string $type): array
    {
        return ['variadic' => 1] + $this->parameter($name, $type);
    }

    /**
     * Builds the node the parser makes for a return type: a type or a class, and more types.
     *
     * @param list<string> $more
     */
    private function returns(string $type, bool $class = false, array $more = []): array
    {
        $list = [];

        foreach ([$type, ...$more] as $member) {
            $list[] = $class
                ? ['type' => 'return-type-parameter', 'cast' => ['type' => 'variable', 'value' => $member], 'collection' => 0]
                : ['type' => 'return-type-parameter', 'data-type' => $member, 'mandatory' => 0];
        }

        return ['type' => 'return-type', 'list' => $list, 'void' => 0];
    }

    private function returnsVoid(): array
    {
        return ['type' => 'return-type', 'void' => 1];
    }

    private function assertWarned(string $reason): void
    {
        $this->assertTrue($this->logger->hasWarningThatContains($reason));
        $this->assertSame('unchecked-parent-signature', $this->logger->records[0]['context'][0]);
    }
}
