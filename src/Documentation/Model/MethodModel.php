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

use function array_filter;
use function array_map;
use function array_values;
use function implode;
use function in_array;
use function strlen;

final class MethodModel
{
    /**
     * @param list<string>                  $modifiers         as written, visibility included
     * @param string                        $visibility        `public`, `protected` or `private`
     * @param array<string, ParameterModel> $parameters        by name
     * @param TypeModel|null                $returnType        the declared type, `void` included
     * @param TypeModel|null                $docReturnType     the type its `@return` gives
     * @param string                        $returnDescription the text of its `@return`
     * @param list<array{type: TypeModel, description: string}> $throws its `@throws` tags
     * @param bool                          $isShortcut        whether a property shortcut declares it
     * @param bool                          $returnsReference  whether it is declared `function &name()`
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
        public array $throws,
        public Docblock $docblock,
        public bool $isShortcut,
        public bool $returnsReference,
        public ?string $trait,
        public array $attributes,
    ) {
    }

    /**
     * The declaration in PHP, without the attributes: the modifiers PHP knows,
     * the parameters, each on its own line when they are long, and the type.
     */
    public function getSignature(): string
    {
        $parameters = array_map(
            static fn (ParameterModel $parameter): string => $parameter->getSignature(),
            array_values($this->parameters)
        );

        $list = implode(', ', $parameters);
        if (strlen($list) > 80) {
            $list = "\n    " . implode(",\n    ", $parameters) . "\n";
        }

        return implode(' ', array_filter([
            in_array('abstract', $this->modifiers, true) ? 'abstract' : null,
            in_array('final', $this->modifiers, true) ? 'final' : null,
            $this->visibility,
            in_array('static', $this->modifiers, true) ? 'static' : null,
            'function',
            ($this->returnsReference ? '&' : '') . $this->name . '(' . $list . ')'
                . (null === $this->returnType ? '' : ': ' . $this->returnType),
        ]));
    }
}
