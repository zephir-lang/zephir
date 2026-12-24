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

use function implode;

/**
 * What the documentation knows about a class, interface or trait: the data
 * every output format is made from.
 *
 * Class names are fully qualified and have no leading backslash. Members of
 * the traits it uses are listed too, each naming its trait. Methods the
 * extension does not show to PHP, `internal` ones and those Zephir generates,
 * are not.
 */
final class ClassModel
{
    /**
     * @param string                       $kind       `class`, `interface` or `trait`
     * @param string                       $file       path of the .zep file, with `/` on every system
     * @param list<string>                 $extends    an interface may extend several
     * @param list<string>                 $implements
     * @param list<string>                 $traits
     * @param array<string, string>        $imports    `use` statements, by alias
     * @param array<string, ConstantModel> $constants  by name, in source order
     * @param array<string, PropertyModel> $properties by name, in source order
     * @param array<string, MethodModel>   $methods    by lower-case name, in source order
     * @param list<string>                 $attributes PHP source of each `#[...]`
     */
    public function __construct(
        public string $name,
        public string $shortName,
        public string $namespace,
        public string $kind,
        public string $file,
        public bool $isAbstract,
        public bool $isFinal,
        public bool $isDeprecated,
        public array $extends,
        public array $implements,
        public array $traits,
        public array $imports,
        public Docblock $docblock,
        public array $constants,
        public array $properties,
        public array $methods,
        public array $attributes,
    ) {
    }

    /**
     * The first line of the declaration in PHP, without the attributes.
     */
    public function getSignature(): string
    {
        return ($this->isAbstract && 'class' === $this->kind ? 'abstract ' : '')
            . ($this->isFinal ? 'final ' : '')
            . $this->kind . ' ' . $this->shortName
            . ([] === $this->extends ? '' : ' extends ' . implode(', ', $this->extends))
            . ([] === $this->implements ? '' : ' implements ' . implode(', ', $this->implements));
    }
}
