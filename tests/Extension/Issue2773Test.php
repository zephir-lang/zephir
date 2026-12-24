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
use Stub\Issue2773;

/**
 * Each expectation is the PHP expression the Zephir method mirrors: a char
 * compared with a string is that 1-character string, compared with any
 * other value it is its byte, as `ord()` gives it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2773
 */
final class Issue2773Test extends TestCase
{
    private Issue2773 $test;

    protected function setUp(): void
    {
        $this->test = new Issue2773();
    }

    public function testStringOffsetEqualsCharLiteral(): void
    {
        $this->assertSame('/var/www'[0] == '/', $this->test->isAbsolutePath('/var/www'));
        $this->assertSame('var/www'[0] == '/', $this->test->isAbsolutePath('var/www'));
        $this->assertFalse($this->test->isAbsolutePath(''));
        $this->assertSame('var/www'[0] != '/', $this->test->isRelativePath('var/www'));
        $this->assertSame('/var'[0] != '/', $this->test->isRelativePath('/var'));
        $this->assertSame('/' == '/var'[0], $this->test->startsWithSlash('/var'));
        $this->assertSame('/' == 'var'[0], $this->test->startsWithSlash('var'));
    }

    public function testStringOffsetOrderedAgainstCharLiterals(): void
    {
        $this->assertSame('q'[0] >= 'a' && 'q'[0] <= 'z', $this->test->startsWithLowercase('q'));
        $this->assertSame('Q'[0] >= 'a' && 'Q'[0] <= 'z', $this->test->startsWithLowercase('Q'));
        $this->assertSame('5'[0] >= 'a' && '5'[0] <= 'z', $this->test->startsWithLowercase('5'));
    }

    public function testStringOffsetIdenticalToCharLiteral(): void
    {
        $this->assertSame('/x'[0] === '/', $this->test->startsWithSlashIdentical('/x'));
        $this->assertSame('x'[0] === '/', $this->test->startsWithSlashIdentical('x'));
    }

    public function testSwitchOnStringOffsetMatchesCharCases(): void
    {
        $this->assertSame('slash', $this->test->firstKind('/etc'));
        $this->assertSame('dot', $this->test->firstKind('.env'));
        $this->assertSame('other', $this->test->firstKind('etc'));
    }

    public function testTraversedCharactersEqualCharLiteral(): void
    {
        $this->assertSame(substr_count('banana', 'a'), $this->test->countA('banana'));
        $this->assertSame(substr_count('banana', 'a'), $this->test->countAInString('banana'));
    }

    public function testTypedStringTraversesOneCharacterStrings(): void
    {
        $this->assertSame(['a', 'b', 'c'], $this->test->charactersOfString('abc'));
        $this->assertSame([], $this->test->charactersOfString(''));
    }

    public function testReverseTraversalStartsAtTheLastCharacter(): void
    {
        $this->assertSame([ord('B'), ord('A')], $this->test->reversedBytes('AB'));
        $this->assertSame([1, 0], $this->test->reversedKeys('AB'));
        $this->assertSame([], $this->test->reversedBytes(''));
        $this->assertSame([], $this->test->reversedKeys(''));
    }

    public function testStringOffsetEqualsCharVariables(): void
    {
        $this->assertSame([true, true, true, true], $this->test->firstEqualsCharVariables('/x'));
        $this->assertSame([false, false, false, false], $this->test->firstEqualsCharVariables('x/'));
    }

    public function testTypedStringComparedWithCharLiteral(): void
    {
        $this->assertSame(['a' == 'a', 'a' == 'a', 'a' < 'b', 'b' > 'a'], $this->test->stringComparedWithChar('a'));
        $this->assertSame(['c' == 'a', 'a' == 'c', 'c' < 'b', 'b' > 'c'], $this->test->stringComparedWithChar('c'));
        $this->assertSame(['ab' == 'a', 'a' == 'ab', 'ab' < 'b', 'b' > 'ab'], $this->test->stringComparedWithChar('ab'));
    }

    public function testCharVariableComparedWithNumbers(): void
    {
        $this->assertSame([true, true, true, true], $this->test->charComparedWithNumbers('a'));
        $this->assertSame([false, false, false, false], $this->test->charComparedWithNumbers('b'));
    }

    public function testCharLiteralKeepsComparingIntegersAsItsByte(): void
    {
        $this->assertSame(43 == ord('+'), $this->test->isPlus(43));
        $this->assertSame(44 == ord('+'), $this->test->isPlus(44));
        $this->assertSame('+' == '+', $this->test->isPlus('+'));
        $this->assertSame('43' == '+', $this->test->isPlus('43'));
    }

    public function testStringLiteralEqualsAsPhp(): void
    {
        foreach ([10, 10.0, '10', '1e1', ' 10', '10 ', 'ten', true, false, null, [], 11] as $value) {
            $this->assertSame($value == '10', $this->test->equalsTen($value), var_export($value, true));
            $this->assertSame($value != '10', $this->test->notEqualsTen($value), var_export($value, true));
        }
    }

    public function testStringLiteralEqualsStringableObjectAsPhp(): void
    {
        $ten = new class () {
            public function __toString(): string
            {
                return '10';
            }
        };

        $this->assertSame($ten == '10', $this->test->equalsTen($ten));
        $this->assertSame(new \stdClass() == '10', $this->test->equalsTen(new \stdClass()));
    }

    public function testStringLiteralComparisonStopsAtThrowingToString(): void
    {
        $throwing = new class () {
            public function __toString(): string
            {
                throw new \RuntimeException('no string');
            }
        };

        try {
            $this->test->equalsTenThenContinue($throwing);
            $this->fail('The comparison did not throw');
        } catch (\RuntimeException $e) {
            $this->assertSame('no string', $e->getMessage());
        }

        $this->assertFalse($this->test->reached);
    }

    public function testStringLiteralOrderedAsPhp(): void
    {
        foreach (['a', 'b', 'c', 'B', '', 'ba', 1, 0, null, true, false] as $value) {
            $this->assertSame($value < 'b', $this->test->lessThanB($value), var_export($value, true));
        }

        $this->assertSame('a' < 'b', $this->test->stringLessThanB('a'));
        $this->assertSame('c' < 'b', $this->test->stringLessThanB('c'));
    }
}
