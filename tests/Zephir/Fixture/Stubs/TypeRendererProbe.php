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

namespace Zephir\Test\Fixture\Stubs;

use Zephir\AliasManager;
use Zephir\Stubs\TypeRenderer;

/**
 * Makes the private renderers of the TypeRenderer trait callable.
 */
final class TypeRendererProbe
{
    use TypeRenderer;

    public function mapNode(array $node, AliasManager $aliasManager, bool $exact = false): ?string
    {
        return $this->mapTypeNode($node, $aliasManager, $exact);
    }

    public function buildUnion(array $dataTypes, AliasManager $aliasManager, bool $exact = false): string
    {
        return $this->buildUnionType($dataTypes, $aliasManager, $exact);
    }
}
