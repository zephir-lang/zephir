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

namespace Zephir\Statements\Let;

use ReflectionException;
use Zephir\CompilationContext;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression\Reference;
use Zephir\Traits\VariablesTrait;
use Zephir\Variable\Variable as ZephirVariable;

use function sprintf;

/**
 * Compiles `let x = &e`, PHP's ZEND_ASSIGN_REF, ZEND_ASSIGN_OBJ_REF and
 * ZEND_ASSIGN_STATIC_PROP_REF: the target and `e` share one value from there on.
 *
 * As in PHP the reference is taken first, and the target is fetched after it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
final class ReferenceBinding
{
    use VariablesTrait;

    /**
     * @throws Exception
     * @throws ReflectionException
     */
    public function assign(array $statement, ?ZephirVariable $target, CompilationContext $context): void
    {
        $operator = $statement['operator'] ?? 'assign';
        if ('assign' !== $operator) {
            throw new CompilerException("Operator '" . $operator . "' cannot assign a reference", $statement);
        }

        $reference = new Reference();

        switch ($statement['assign-type']) {
            case 'variable':
                $this->checkTarget($statement, $target);
                $context->backend->bindVariable(
                    $target,
                    $reference->take($statement['expr']['left'], $context),
                    $context,
                    Reference::isCall($statement['expr']['left'])
                );
                $target->setIsInitialized(true, $context);
                $target->setDynamicTypes('undefined');
                break;

            case 'object-property':
                (new ObjectProperty())->bind($target, $reference, $context, $statement);
                break;

            case 'variable-dynamic-object-property':
                (new ObjectDynamicProperty())->bind($target, $reference, $context, $statement);
                break;

            case 'string-dynamic-object-property':
                $this->checkVariableInitialized($statement['variable'], $target, $statement);
                $context->backend->bindProperty(
                    $target,
                    $statement['property'],
                    $reference->take($statement['expr']['left'], $context),
                    $context
                );
                break;

            case 'static-property':
                (new StaticProperty())->bind($reference, $context, $statement);
                break;

            case 'array-index':
            case 'array-index-append':
            case 'variable-append':
            case 'object-property-append':
            case 'object-property-array-index':
            case 'object-property-array-index-append':
            case 'static-property-append':
            case 'static-property-array-index':
            case 'static-property-array-index-append':
                $element = new ArrayIndexOperator();
                $offsets = $element->offsets($target, $context, $statement);
                $element->bindReference(
                    $target,
                    $reference->take($statement['expr']['left'], $context),
                    $offsets,
                    $context,
                    $statement
                );
                break;

            default:
                throw new CompilerException(
                    'A reference cannot be assigned to a variable named at run time (#609)',
                    $statement
                );
        }

        $reference->release($context);
        $context->emitExceptionCheck();
    }

    /**
     * A local is a reference from its prologue on, as ReferenceDetector found
     * this assignment.
     *
     * @throws CompilerException
     */
    private function checkTarget(array $statement, ZephirVariable $target): void
    {
        if ('this' === $statement['variable']) {
            throw new CompilerException("Cannot re-assign 'this'", $statement);
        }

        $this->checkVariableReadOnly($statement['variable'], $target, $statement);

        if ($target->isSuperGlobal()) {
            throw new CompilerException(
                sprintf("A reference to the superglobal '%s' is not supported (#609)", $statement['variable']),
                $statement
            );
        }
    }
}
