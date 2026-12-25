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
 * A type, declared or from a docblock tag.
 */
final class TypeModel
{
    /**
     * @param string $name   as PHP writes it, such as `int|Acme\Foo|null`: every
     *                       class is fully qualified, without a leading backslash
     * @param string $source the same, with each class spelled as in the .zep file
     */
    public function __construct(public string $name, public string $source)
    {
    }

    public function __toString(): string
    {
        return $this->name;
    }

    public function isMixed(): bool
    {
        return 'mixed' === $this->name;
    }
}
