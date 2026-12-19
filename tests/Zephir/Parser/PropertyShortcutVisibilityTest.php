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

namespace Zephir\Test\Parser;

use PHPUnit\Framework\TestCase;
use Zephir\Parser\Php\PhpParser;

/**
 * A property shortcut takes one optional visibility keyword, such as
 * `protected get`. It is carried on the shortcut node as a `visibility` list,
 * like a method's, and is absent when none is written.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2872
 */
final class PropertyShortcutVisibilityTest extends TestCase
{
    public function testShortcutWithoutVisibilityHasNoVisibilityKey(): void
    {
        $shortcuts = $this->shortcuts('    protected name { get, protected set };');

        $this->assertArrayNotHasKey('visibility', $shortcuts[0]);
    }

    public function testShortcutCarriesItsVisibility(): void
    {
        $shortcuts = $this->shortcuts('    protected name { get, protected set };');

        $this->assertSame(['protected'], $shortcuts[1]['visibility'] ?? null);
    }

    public function testShortcutNameFollowsTheVisibility(): void
    {
        $shortcuts = $this->shortcuts('    protected name { get, protected set };');

        $this->assertSame('set', $shortcuts[1]['name'] ?? null);
    }

    public function testExplicitPublicIsKept(): void
    {
        $shortcuts = $this->shortcuts('    protected name { public get };');

        $this->assertSame(['public'], $shortcuts[0]['visibility'] ?? null);
    }

    public function testVisibilityComesBeforeTheName(): void
    {
        $shortcuts = $this->shortcuts('    protected name { private get };');

        $this->assertSame(['type', 'visibility', 'name', 'file', 'line', 'char'], array_keys($shortcuts[0]));
    }

    public function testDocblockBeforeTheVisibilityIsDropped(): void
    {
        // A docblock nested in two braces never reaches the parser (base.c's
        // `number_brackets <= 1` rule), with or without a visibility.
        $shortcuts = $this->shortcuts('    protected name { /** The name */ private get };');

        $this->assertSame(['type', 'visibility', 'name', 'file', 'line', 'char'], array_keys($shortcuts[0]));
    }

    public function testTwoVisibilitiesAreASyntaxError(): void
    {
        $this->assertSame('error', $this->parse('    protected name { protected private get };')['type'] ?? null);
    }

    public function testOtherModifiersAreASyntaxError(): void
    {
        $this->assertSame('error', $this->parse('    protected name { static get };')['type'] ?? null);
    }

    /**
     * @return list<array<string, mixed>> the shortcut nodes of the only property
     */
    private function shortcuts(string $body): array
    {
        $ir = $this->parse($body);
        $this->assertNotSame('error', $ir['type'] ?? null, 'source must parse without error');

        foreach ($ir as $node) {
            if (($node['type'] ?? '') === 'class') {
                return $node['definition']['properties'][0]['shortcuts'];
            }
        }

        $this->fail('no class node');
    }

    private function parse(string $body): array
    {
        return (new PhpParser())->parse("namespace T;\nclass C {\n{$body}\n}\n", 'test.zep');
    }
}
