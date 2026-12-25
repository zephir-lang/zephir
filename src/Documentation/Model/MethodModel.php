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

final class MethodModel
{
    /**
     * @param list<string>                  $modifiers         as written, visibility included
     * @param string                        $visibility        `public`, `protected` or `private`
     * @param array<string, ParameterModel> $parameters        by name
     * @param TypeModel|null                $returnType        the declared type, `void` included
     * @param TypeModel|null                $docReturnType     the type its `@return` gives
     * @param string                        $returnDescription the text of its `@return`
     * @param bool                          $isShortcut        whether a property shortcut declares it
     * @param string|null                   $trait             the trait it comes from
     * @param list<string>                  $attributes        PHP source of each `#[...]`
     */
    public function __construct(
        public string $name,
        public array $modifiers,
        public string $visibility,
        public bool $isDeprecated,
        public array $parameters,
        public ?TypeModel $returnType,
        public ?TypeModel $docReturnType,
        public string $returnDescription,
        public Docblock $docblock,
        public bool $isShortcut,
        public ?string $trait,
        public array $attributes,
    ) {
    }
}
