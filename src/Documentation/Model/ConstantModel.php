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

use Zephir\Documentation\Docblock;

final class ConstantModel
{
    /**
     * @param TypeModel|null $docType    the type its `@var` gives
     * @param string|null    $trait      the trait it comes from
     * @param list<string>   $attributes PHP source of each `#[...]`
     */
    public function __construct(
        public string $name,
        public ValueModel $value,
        public ?TypeModel $docType,
        public string $description,
        public Docblock $docblock,
        public ?string $trait,
        public array $attributes,
    ) {
    }
}
