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

namespace Zephir\Class\Definition\Embedding;

use Zephir\Class\Definition\Definition;
use Zephir\Class\Entry;
use Zephir\Code\Printer;
use Zephir\CompilationContext;
use Zephir\Exception;

use function count;
use function implode;
use function sprintf;

/**
 * Emits the registration of an embedded interface: the kernel helper that
 * finds, checks and registers it, and the class entries it extends.
 */
class RegistrationEmitter
{
    /**
     * Writes the call of the kernel helper that provides the interface, which
     * fails the initializer when it fails.
     *
     * @param string      $methodEntry       the name of the method table, or NULL
     * @param string|null $constantsFunction the function declaring the constants, if there are any
     *
     * @throws Exception
     */
    public function emit(
        Definition $definition,
        Printer $printer,
        CompilationContext $context,
        string $methodEntry,
        ?string $constantsFunction
    ): void {
        $parents = $this->getParentEntries($definition, $context);

        if ([] !== $parents) {
            $printer->output('zend_class_entry *zephir_embed_parents[] = {' . implode(', ', $parents) . '};');
        }

        $printer->output(
            sprintf(
                'int zephir_embed_status = zephir_embed_interface(&%s, SL("%s"), %s, %s, %s, %d);',
                $definition->getClassEntry(),
                Entry::escape((string) $definition->getEmbeddedName()),
                $methodEntry,
                $constantsFunction ?? 'NULL',
                [] === $parents ? 'NULL' : 'zephir_embed_parents',
                count($parents)
            )
        );
        $printer->output('if (ZEPHIR_EMBED_FAILED == zephir_embed_status) {');
        $printer->increaseLevel();
        $printer->output('return FAILURE;');
        $printer->decreaseLevel();
        $printer->output('}');

        $context->headersManager->add('kernel/embed');
    }

    /**
     * Returns the expressions of the class entries the interface extends: those
     * of embedded interfaces, which registered before it, and of internal ones.
     *
     * @return list<string>
     *
     * @throws Exception
     */
    private function getParentEntries(Definition $definition, CompilationContext $context): array
    {
        $entries     = [];
        $definitions = $definition->getImplementedInterfaceDefinitions();

        foreach ($definition->getImplementedInterfaces() as $interface) {
            $parent = $definitions[$interface];

            $entries[] = $parent->isEmbedded()
                ? $parent->getClassEntry()
                : (new Entry('\\' . $parent->getName(), $context))->get();
        }

        return $entries;
    }
}
