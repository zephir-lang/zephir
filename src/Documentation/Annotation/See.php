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

namespace Zephir\Documentation\Annotation;

use Zephir\Documentation\Annotation;

use function preg_split;

/**
 * A link annotation that looks like  `(@)link uri text`.
 */
class See extends Annotation
{
    protected $resource;
    protected $text;

    public function getResource(): string
    {
        if (!$this->contentParsed) {
            $this->parseContent();
        }

        return $this->resource;
    }

    public function getText(): string
    {
        if (!$this->contentParsed) {
            $this->parseContent();
        }

        return $this->text;
    }

    protected function parseContent(): void
    {
        [$this->resource, $this->text] = preg_split('/\s+/', $this->string, 2) + [1 => null];

        $this->contentParsed = true;
    }
}
