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
use Stub\Issue2921;
use Stub\Issue2921Locals;

use function ob_get_clean;
use function ob_start;
use function str_repeat;

/**
 * A value an expression or a local has read stays what it was, whatever runs
 * after the read, and the offsets of a read run before its container is
 * fetched. Every method runs on the Zephir class and on the same class in
 * plain PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2921
 */
final class Issue2921Test extends TestCase
{
    use AssertsPhpParity;

    /**
     * @dataProvider expressions
     */
    public function testAnExpressionKeepsWhatItHasRead(string $method): void
    {
        $call = static function (string $class) use ($method): array {
            $subject = new $class();
            ob_start();

            try {
                $value = $subject->$method(new Issue2921Magic($subject));
            } finally {
                $output = ob_get_clean();
            }

            return [$value, $output];
        };

        $this->assertMatchesPhp(
            static fn () => $call(Issue2921::class),
            static fn () => $call(Issue2921Mirror::class),
            "in $method()"
        );
    }

    public static function expressions(): array
    {
        return [
            'concatenation'            => ['concat'],
            'comparison'               => ['comparison'],
            'arithmetic'               => ['arithmetic'],
            'native operands'          => ['nativeOperands'],
            'conditions'               => ['conditions'],
            'switch'                   => ['switches'],
            'echo'                     => ['output'],
            'offsets'                  => ['offsets'],
            'isset, empty, fetch, ??'  => ['silentOffsets'],
            'for'                      => ['loops'],
            'element of a local'       => ['localElement'],
            'type hint'                => ['hinted'],
            'throw'                    => ['thrown'],
            'return'                   => ['returned'],
            'native key'               => ['nativeKeys'],
            'offset that throws'       => ['thrownOffsets'],
            'throw out of a method'    => ['thrownOut'],
            'local read into itself'   => ['readsOfItself'],
        ];
    }

    public function testAnExpressionKeepsWhatItHasReadFromAnotherObject(): void
    {
        $this->assertMatchesPhp(
            static fn () => (new Issue2921())->otherObject(new Issue2921()),
            static fn () => (new Issue2921Mirror())->otherObject(new Issue2921Mirror())
        );
    }

    /**
     * The caller may keep a reference to an element of the array it passes.
     *
     * @dataProvider referencedElements
     */
    public function testAnElementThatIsAReferenceKeepsItsValue(string $method): void
    {
        $call = static function (string $class) use ($method): array {
            $value  = str_repeat('v', 40);
            $list   = [str_repeat('l', 40), str_repeat('m', 40)];
            $result = (new $class())->$method(
                ['k' => &$value, 'l' => &$list],
                static function () use (&$value, &$list): string {
                    $value = str_repeat('n', 40);
                    $list  = [str_repeat('o', 40)];

                    return 'z';
                }
            );

            return [$result, $value];
        };

        $this->assertMatchesPhp(
            static fn () => $call(Issue2921::class),
            static fn () => $call(Issue2921Mirror::class),
            "in $method()"
        );
    }

    public static function referencedElements(): array
    {
        return [
            'concatenation' => ['referenceInConcat'],
            'comparison'    => ['referenceInComparison'],
            'switch'        => ['referenceInSwitch'],
            'local'         => ['referenceInLocal'],
            'array cast'    => ['referenceInCast'],
            'offset'        => ['referenceInOffset'],
            'for'           => ['referenceInLoop'],
        ];
    }

    /**
     * @dataProvider locals
     */
    public function testALocalKeepsWhatItWasAssigned(string $method, bool ...$arguments): void
    {
        $this->assertMatchesPhp(
            static fn () => (new Issue2921Locals())->$method(...$arguments),
            static fn () => (new Issue2921LocalsMirror())->$method(...$arguments),
            "in $method()"
        );
    }

    public static function locals(): iterable
    {
        yield 'write in a loop, above the read' => ['earlierLine'];

        $methods = [
            'property write'                 => 'propertyWrite',
            'property unset'                 => 'propertyUnset',
            'property append'                => 'propertyAppend',
            'property written by its name'   => 'namedPropertyWrite',
            'property write through a local' => 'writeThroughAlias',
            'new'                            => 'created',
            'array property write'           => 'arrayProperty',
            'property element write'         => 'propertyElement',
            'write in a for loop'            => 'propertyLoop',
            'element write'                  => 'elementWrite',
            'element unset'                  => 'elementUnset',
            'nested element write'           => 'nestedElement',
            'container written'              => 'containerReplaced',
        ];
        foreach ($methods as $name => $method) {
            yield $name                 => [$method, true];
            yield "$name, not assigned" => [$method, false];
        }
    }
}
