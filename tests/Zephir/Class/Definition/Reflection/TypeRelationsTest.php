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
use Psr\Log\NullLogger;
use Zephir\Backend\Backend;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\Reflection\SignatureTypes;
use Zephir\Class\Definition\Reflection\TypeRelations;
use Zephir\Compiler;
use Zephir\CompilerFileAnonymous;
use Zephir\Compiler\CompilerFileFactory;
use Zephir\Config;
use Zephir\FileSystem\HardDisk;
use Zephir\Parser\Manager;
use Zephir\Parser\Parser;

use function realpath;
use function strtolower;

/**
 * Whether one set of types is a subtype of another, and when that cannot be told.
 */
final class TypeRelationsTest extends TestCase
{
    private const DECLARING = 'Zephir\\Test\\Own\\Child';

    private ?TypeRelations $testSubject = null;

    protected function setUp(): void
    {
        $config   = new Config();
        $disk     = new HardDisk(realpath('..') . '/tests/output');
        $compiler = new Compiler(
            $config,
            new Backend($config, 'kernel', 'templates'),
            new Manager(new Parser()),
            $disk,
            new CompilerFileFactory($config, $disk, new NullLogger())
        );

        $base = new Definition('Zephir\\Test\\Own', 'Base');
        $base->setType(Definition::TYPE_CLASS);
        $compiler->addClassDefinition(new CompilerFileAnonymous($base, $config), $base);

        $child = new Definition('Zephir\\Test\\Own', 'Child');
        $child->setType(Definition::TYPE_CLASS);
        $child->setExtendsClass('Zephir\\Test\\Own\\Base');
        $compiler->addClassDefinition(new CompilerFileAnonymous($child, $config), $child);

        $collection = new Definition('Zephir\\Test\\Own', 'Collection');
        $collection->setType(Definition::TYPE_CLASS);
        $collection->setImplementsInterfaces([['value' => '\\Countable']]);
        $compiler->addClassDefinition(new CompilerFileAnonymous($collection, $config), $collection);

        $this->testSubject = new TypeRelations($compiler);
    }

    public function testAnythingIsASubtypeOfNoTypeAndOfMixed(): void
    {
        $this->assertTrue($this->isSubtype(['int' => 'int'], null));
        $this->assertTrue($this->isSubtype(['int' => 'int'], [SignatureTypes::MIXED => 'mixed']));
        $this->assertTrue($this->isSubtype(null, null));
        $this->assertTrue($this->isSubtype(null, [SignatureTypes::MIXED => 'mixed']));
        $this->assertTrue($this->isSubtype([SignatureTypes::MIXED => 'mixed'], [SignatureTypes::MIXED => 'mixed']));
    }

    public function testNoTypeAndMixedAreSubtypesOfNothingElse(): void
    {
        $this->assertFalse($this->isSubtype(null, ['int' => 'int']));
        $this->assertFalse($this->isSubtype([SignatureTypes::MIXED => 'mixed'], ['int' => 'int']));
    }

    public function testEveryAtomHasToBeAccepted(): void
    {
        $this->assertTrue($this->isSubtype(['int' => 'int'], ['int' => 'int', 'string' => 'string']));
        $this->assertTrue($this->isSubtype(['int' => 'int', 'null' => 'null'], ['int' => 'int', 'null' => 'null']));
        $this->assertFalse($this->isSubtype(['int' => 'int', 'bool' => 'bool'], ['int' => 'int']));
        $this->assertFalse($this->isSubtype(['bool' => 'bool', 'int' => 'int'], ['int' => 'int']));
    }

    public function testFalseIsAcceptedByBoolButNotTheOtherWayRound(): void
    {
        $this->assertTrue($this->isSubtype(['false' => 'false'], ['bool' => 'bool']));
        $this->assertFalse($this->isSubtype(['bool' => 'bool'], ['false' => 'false']));
    }

    public function testAClassIsASubtypeOfItsAncestors(): void
    {
        $this->assertTrue($this->isSubtype($this->classes('Zephir\\Test\\Own\\Child'), $this->classes('Zephir\\Test\\Own\\Base')));
        $this->assertTrue($this->isSubtype($this->classes('Zephir\\Test\\Own\\Collection'), $this->classes('Countable')));
        $this->assertTrue($this->isSubtype($this->classes('SplStack'), $this->classes('SplDoublyLinkedList')));
        $this->assertTrue($this->isSubtype($this->classes('ArrayObject'), $this->classes('Countable')));
    }

    public function testAClassIsNotASubtypeOfAClassItDoesNotInheritFrom(): void
    {
        $this->assertFalse($this->isSubtype($this->classes('Zephir\\Test\\Own\\Base'), $this->classes('Zephir\\Test\\Own\\Child')));
        $this->assertFalse($this->isSubtype($this->classes('Zephir\\Test\\Own\\Base'), $this->classes('Countable')));
        $this->assertFalse($this->isSubtype($this->classes('ArrayObject'), $this->classes('SplStack')));
    }

    public function testStaticStandsForTheDeclaringClass(): void
    {
        $this->assertTrue($this->isSubtype(['static' => 'static'], $this->classes(self::DECLARING)));
        $this->assertTrue($this->isSubtype(['static' => 'static'], $this->classes('Zephir\\Test\\Own\\Base')));
        $this->assertFalse($this->isSubtype(['static' => 'static'], $this->classes('Zephir\\Test\\Own\\Collection')));
    }

    public function testAClassIsASubtypeOfObjectAndOfCallableWhenItIsAClosure(): void
    {
        $this->assertTrue($this->isSubtype($this->classes('ArrayObject'), ['object' => 'object']));
        $this->assertTrue($this->isSubtype($this->classes('Closure'), ['callable' => 'callable']));
        $this->assertFalse($this->isSubtype($this->classes('ArrayObject'), ['callable' => 'callable']));
    }

    public function testAClassThatCannotBeFoundIsUnknown(): void
    {
        $this->assertNull($this->isSubtype($this->classes('Zephir\\Test\\Nothing\\Missing'), $this->classes('Countable')));
        $this->assertFalse($this->isSubtype($this->classes('Countable'), $this->classes('Zephir\\Test\\Nothing\\Missing')));
    }

    public function testARefusalWinsOverAnUnknownClass(): void
    {
        $sub = $this->classes('Zephir\\Test\\Nothing\\Missing') + ['string' => 'string'];
        $sup = $this->classes('Countable');

        $this->assertFalse($this->isSubtype($sub, $sup));
        $this->assertFalse($this->isSubtype(['string' => 'string'] + $this->classes('Zephir\\Test\\Nothing\\Missing'), $sup));
    }

    public function testAnAcceptedAtomDoesNotMakeAnUnknownClassKnown(): void
    {
        $missing = $this->classes('Zephir\\Test\\Nothing\\Missing');

        $this->assertNull($this->isSubtype($missing + $this->classes('Countable'), $this->classes('Countable')));
        $this->assertNull($this->isSubtype($this->classes('Countable') + $missing, $this->classes('Countable')));
    }

    /**
     * @param array<string, string>|null $sub
     * @param array<string, string>|null $sup
     */
    private function isSubtype(?array $sub, ?array $sup): ?bool
    {
        return $this->testSubject->isSubtype($sub, $sup, self::DECLARING);
    }

    /**
     * @return array<string, string>
     */
    private function classes(string ...$names): array
    {
        $atoms = [];

        foreach ($names as $name) {
            $atoms['class:' . strtolower($name)] = $name;
        }

        return $atoms;
    }
}
