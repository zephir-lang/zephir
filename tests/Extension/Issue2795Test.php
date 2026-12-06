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

use ArrayIterator;
use PHPUnit\Framework\TestCase;
use Stub\Issue2795;

use function memory_get_usage;
use function range;

/**
 * An array assigned to a property is shared, as PHP shares it, and the
 * first write through any holder separates it. Every expectation below is
 * what the same code gives in PHP.
 *
 * The arrays the tests pass are built at run time (range(), appends), so they
 * have one holder: a literal of the test file would have a second one, and a
 * write that wrongly skips the separation would go unnoticed.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2795
 */
final class Issue2795Test extends TestCase
{
    private array $get = [];

    protected function setUp(): void
    {
        $this->get = $_GET;
    }

    protected function tearDown(): void
    {
        $_GET = $this->get;
    }

    public function testAssigningAnArrayToAPropertyDoesNotCopyIt(): void
    {
        $subject = new Issue2795();
        $value   = range(1, 10000);

        $subject->set([]);
        $before = memory_get_usage();
        $subject->set($value);

        $this->assertLessThan(4096, memory_get_usage() - $before);
    }

    public function testAssigningAnArrayToATypedPropertyDoesNotCopyIt(): void
    {
        $subject = new Issue2795();
        $value   = range(1, 10000);

        $subject->setTyped([]);
        $before = memory_get_usage();
        $subject->setTyped($value);

        $this->assertLessThan(4096, memory_get_usage() - $before);
    }

    public function testAssigningAnArrayToADynamicPropertyNameDoesNotCopyIt(): void
    {
        $subject = new Issue2795();
        $value   = range(1, 10000);

        $subject->setNamed('items', []);
        $before = memory_get_usage();
        $subject->setNamed('items', $value);

        $this->assertLessThan(4096, memory_get_usage() - $before);
    }

    public function testWritingTheLocalAfterTheAssignmentLeavesTheProperty(): void
    {
        $subject = new Issue2795();
        $value   = range(1, 2);

        $this->assertSame([0 => 10, 2 => 3], $subject->writeLocalAfterShare($value));
        $this->assertSame([1, 2], $subject->items);
        $this->assertSame([1, 2], $value);
    }

    public function testWritingThePropertyAfterTheAssignmentLeavesTheLocal(): void
    {
        $subject = new Issue2795();
        $value   = range(1, 2);

        $this->assertSame([1, 2], $subject->writePropertyAfterShare($value));
        $this->assertSame([0 => 10, 2 => 3], $subject->items);
        $this->assertSame([1, 2], $value);
    }

    public function testANestedWriteToThePropertyLeavesTheCallersArray(): void
    {
        $subject           = new Issue2795();
        $value             = [];
        $value['row']['col'] = 1;

        $subject->writeNestedAfterShare($value);

        $this->assertSame(['row' => ['col' => 2]], $subject->items);
        $this->assertSame(['row' => ['col' => 1]], $value);
    }

    public function testACompoundWriteToTheLocalLeavesTheProperty(): void
    {
        $subject = new Issue2795();

        $this->assertSame([6, 2], $subject->compoundAfterShare(range(1, 2)));
        $this->assertSame([1, 2], $subject->items);
    }

    public function testAssigningAReferencedElementStoresItsValue(): void
    {
        $subject = new Issue2795();
        $target  = 1;
        $values  = [&$target];

        $subject->setEach($values);
        $target = 2;

        $this->assertSame(1, $subject->items);
    }

    public function testMergeAppendLeavesTheCallersArray(): void
    {
        $subject = new Issue2795();
        $value   = range(1, 2);

        $this->assertSame([1, 2, 3], $subject->mergeAppendParameter($value));
        $this->assertSame([1, 2], $value);
    }

    public function testMergeAppendToALocalLeavesThePropertySharingIt(): void
    {
        $subject = new Issue2795();
        $value   = range(1, 2);

        $this->assertSame([1, 2, 3], $subject->mergeAppendLocal($value));
        $this->assertSame([1, 2], $subject->items);
        $this->assertSame([1, 2], $value);
    }

    public function testMergeAppendToAPropertyLeavesTheArrayItShares(): void
    {
        $subject = new Issue2795();
        $value   = range(1, 2);

        $this->assertSame([1, 2], $subject->mergeAppendProperty($value));
        $this->assertSame([1, 2, 3], $subject->items);
        $this->assertSame([1, 2], $value);
    }

    public function testMergeAppendToAnElementLeavesTheCallersArray(): void
    {
        $subject = new Issue2795();
        $value   = ['row' => range(1, 2)];

        $this->assertSame(['row' => [1, 2, 3]], $subject->mergeAppendElement($value));
        $this->assertSame(['row' => [1, 2]], $value);
    }

    public function testMergeAppendToAStaticPropertyLeavesTheArrayItShares(): void
    {
        $subject = new Issue2795();
        $value   = range(1, 2);

        $this->assertSame([1, 2], $subject->mergeAppendStatic($value));
        $this->assertSame([1, 2, 3], Issue2795::getList());
        $this->assertSame([1, 2], $value);
    }

    public function testMergeAppendOfAnArrayToItselfAppendsItOnce(): void
    {
        $subject = new Issue2795();

        $this->assertSame(
            [1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8],
            $subject->mergeAppendSelf(range(1, 8))
        );
    }

    public function testAWriteInAnElseifBranchLeavesTheProperty(): void
    {
        $subject = new Issue2795();
        $subject->set(range(1, 2));

        $this->assertSame([1, 2, 'elseif'], $subject->elseifWrite(1));
        $this->assertSame([1, 2], $subject->items);
    }

    public function testAWriteInAnElseifBranchLeavesTheArrayThePropertyShares(): void
    {
        $subject = new Issue2795();
        $value   = range(1, 2);
        $subject->set($value);

        $this->assertSame([1, 2, 'elseif'], $subject->elseifWrite(1));
        $this->assertSame([1, 2], $subject->items);
        $this->assertSame([1, 2], $value);
    }

    public function testANestedUnsetLeavesTheProperty(): void
    {
        $subject                        = new Issue2795();
        $subject->matrix['row']['col']  = 1;
        $subject->matrix['row']['keep'] = 2;

        $this->assertSame(['row' => ['keep' => 2]], $subject->nestedUnset(0));
        $this->assertSame(['row' => ['col' => 1, 'keep' => 2]], $subject->matrix);
    }

    public function testAWriteInAnElseifBranchLeavesTheElementItWasReadFrom(): void
    {
        $subject = new Issue2795();
        $source  = ['row' => range(1, 2)];

        $this->assertSame([1, 2, 'elseif'], $subject->elseifWriteElement($source, 1));
        $this->assertSame(['row' => [1, 2]], $source);
    }

    public function testWritingASuperglobalAfterCopyingIt(): void
    {
        $_GET      = ['a' => 1];
        $_GET['b'] = 2;

        $this->assertSame(['a' => 1, 'b' => 2], (new Issue2795())->superGlobalCopyThenWrite());
        $this->assertSame(['a' => 1, 'b' => 2, 'issue2795' => 'write'], $_GET);
    }

    public function testAppendingToASuperglobalAfterCopyingIt(): void
    {
        $_GET      = ['a' => 1];
        $_GET['b'] = 2;

        $this->assertSame(['a' => 1, 'b' => 2], (new Issue2795())->superGlobalCopyThenAppend());
        $this->assertSame(['a' => 1, 'b' => 2, 0 => 'append'], $_GET);
    }

    public function testUnsettingASuperglobalOffsetAfterCopyingIt(): void
    {
        $_GET      = ['a' => 1];
        $_GET['b'] = 2;

        $this->assertSame(['a' => 1, 'b' => 2], (new Issue2795())->superGlobalCopyThenUnset('a'));
        $this->assertSame(['b' => 2], $_GET);
    }

    public function testACompoundWriteToASuperglobalAfterCopyingIt(): void
    {
        $_GET      = ['count' => 1];
        $_GET['b'] = 2;

        $this->assertSame(['count' => 1, 'b' => 2], (new Issue2795())->superGlobalCopyThenCompound());
        $this->assertSame(['count' => 2, 'b' => 2], $_GET);
    }

    public function testANestedWriteToASuperglobalAfterCopyingIt(): void
    {
        $_GET      = ['a' => 1];
        $_GET['b'] = 2;

        $this->assertSame(['a' => 1, 'b' => 2], (new Issue2795())->superGlobalCopyThenNested());
        $this->assertSame(['a' => 1, 'b' => 2, 'row' => ['col' => 'nested']], $_GET);
    }

    public function testWritingASuperglobalAfterAssigningItToAProperty(): void
    {
        $_GET      = ['a' => 1];
        $_GET['b'] = 2;
        $subject   = new Issue2795();

        $subject->superGlobalPropertyThenWrite();

        $this->assertSame(['a' => 1, 'b' => 2], $subject->items);
        $this->assertSame(['a' => 1, 'b' => 2, 'issue2795' => 'write'], $_GET);
    }

    public function testALoopKeepsWalkingALocalItsBodyWrites(): void
    {
        $filler = ['x', 'x', 'x', 'x', 'x', 'x', 'x', 'x'];

        $this->assertSame(
            [range(1, 8), range(1, 9), $filler],
            (new Issue2795())->forInWriteLocal()
        );
    }

    public function testALoopKeepsWalkingAParameterItsBodyWrites(): void
    {
        $filler = ['x', 'x', 'x', 'x', 'x', 'x', 'x', 'x'];

        $this->assertSame(
            [range(1, 8), range(1, 9), $filler],
            (new Issue2795())->forInWriteParameter(range(1, 8))
        );
    }

    public function testALoopKeepsWalkingAPropertyItsBodyWrites(): void
    {
        $subject = new Issue2795();
        $subject->set(range(1, 8));

        $this->assertSame(
            [range(1, 8), ['x', 'x', 'x', 'x', 'x', 'x', 'x', 'x']],
            $subject->forInWriteProperty()
        );
        $this->assertSame(range(1, 9), $subject->items);
    }

    public function testALoopKeepsWalkingAPropertyItsBodyReplaces(): void
    {
        $subject = new Issue2795();
        $subject->set(range(1, 8));

        $this->assertSame(
            [range(1, 8), ['x', 'x', 'x', 'x', 'x', 'x', 'x', 'x']],
            $subject->forInDropProperty()
        );
        $this->assertNull($subject->items);
    }

    public function testALoopKeepsWalkingAnIteratorItsBodyReplaces(): void
    {
        $iterator = new ArrayIterator(range(1, 3));

        $this->assertSame([1, 2, 3], (new Issue2795())->forInDropIterator($iterator));
    }
}
