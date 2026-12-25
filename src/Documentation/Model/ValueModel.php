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

namespace Zephir\Documentation\Model;

/**
 * A constant's value or a default.
 */
final class ValueModel
{
    /**
     * @param string     $code   PHP source of the value, as it is written in the .zep file
     * @param array      $node   the AST node of that source
     * @param array|null $folded the AST node of what it evaluates to, when that is known
     */
    public function __construct(public string $code, public array $node, public ?array $folded = null)
    {
    }

    public function __toString(): string
    {
        return $this->code;
    }

    /**
     * The type of the AST node, or for an expression that of its result.
     */
    public function getType(): string
    {
        return ($this->isExpression() ? $this->folded ?? $this->node : $this->node)['type'];
    }

    /**
     * Whether it has operators, unlike a literal or the name of a constant.
     */
    public function isExpression(): bool
    {
        return isset($this->node['left']['type']) && 'static-constant-access' !== $this->node['type'];
    }
}
