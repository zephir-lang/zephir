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

namespace Zephir\Documentation\File;

use Zephir\Documentation\FileInterface;
use Zephir\Documentation\Model\ClassModel;
use Zephir\Documentation\NamespaceAccessor;

class IndexFile implements FileInterface
{
    /**
     * @param array<string, ClassModel> $models every documented class, by name
     */
    public function __construct(protected NamespaceAccessor $namespaceAccessor, protected array $models)
    {
    }

    public function getData(): array
    {
        return [
            'models'            => $this->models,
            'namespaceAccessor' => $this->namespaceAccessor,
            'namespacesTree'    => $this->namespaceAccessor->getNamespaceTree(),
            'namespaces'        => $this->namespaceAccessor->getByNamespace(),
        ];
    }

    public function getOutputFile(): string
    {
        return 'index.html';
    }

    public function getTemplateName(): string
    {
        return 'index.phtml';
    }
}
