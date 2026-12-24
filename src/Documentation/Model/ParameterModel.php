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

final class ParameterModel
{
    /**
     * @param TypeModel       $type        the declared type, `mixed` when there is none
     * @param TypeModel|null  $docType     the type its `@param` gives
     * @param ValueModel|null $default     null when the parameter is required
     * @param string          $description the text of its `@param`
     */
    public function __construct(
        public string $name,
        public TypeModel $type,
        public ?TypeModel $docType,
        public ?ValueModel $default,
        public bool $isReference,
        public bool $isVariadic,
        public string $description,
    ) {
    }

    /**
     * The variable as PHP declares it, such as `$size`, `&$size` or `...$size`.
     */
    public function getVariable(): string
    {
        return ($this->isReference ? '&' : '') . ($this->isVariadic ? '...' : '') . '$' . $this->name;
    }

    /**
     * The parameter in PHP, such as `int $size = 10`.
     */
    public function getSignature(): string
    {
        return $this->type . ' ' . $this->getVariable() . (null === $this->default ? '' : ' = ' . $this->default);
    }
}
