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
 * A return annotation that looks like  `(@)return type description`.
 */
class ReturnAnnotation extends Annotation
{
    protected string $description;
    protected string $returnType;

    public function getDescription(): string
    {
        if (!$this->contentParsed) {
            $this->parseContent();
        }

        return $this->description;
    }

    public function getReturnType(): string
    {
        if (!$this->contentParsed) {
            $this->parseContent();
        }

        return $this->returnType;
    }

    protected function parseContent(): void
    {
        [$this->returnType, $this->description] = preg_split('/\s+/', $this->string, 2) + [1 => ''];

        $this->contentParsed = true;
    }
}
