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
class Link extends Annotation
{
    /** @var string|null */
    protected $linkText;
    /** @var string|null */
    protected $uri;

    public function getLinkText()
    {
        if (!$this->contentParsed) {
            $this->parseContent();
        }

        return $this->linkText;
    }

    public function getUri()
    {
        if (!$this->contentParsed) {
            $this->parseContent();
        }

        return $this->uri;
    }

    protected function parseContent(): void
    {
        [$this->uri, $this->linkText] = preg_split('/\s+/', $this->string, 2) + [1 => null];

        $this->contentParsed = true;
    }
}
