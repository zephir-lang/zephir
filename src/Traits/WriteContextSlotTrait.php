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

namespace Zephir\Traits;

use ReflectionException;
use Zephir\CompilationContext;
use Zephir\Exception;
use Zephir\Expression\EvaluationOrder;
use Zephir\Variable\Variable;

/**
 * How a property is fetched when it is written to.
 *
 * PHP's `ZEND_FETCH_OBJ_W` hands the VM an IS_INDIRECT to the property itself:
 * a container that may be separated in place, an element that may be created,
 * storage that may be assigned to. The three property expressions all fetch it
 * the same way and differ only in which backend emitter carries it out.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2691
 */
trait WriteContextSlotTrait
{
    /**
     * Whether the slot of the property is fetched instead of its value.
     */
    protected bool $writeThrough = false;

    /**
     * Whether the slot is read before it is written, as a compound assignment
     * does, which PHP fetches read-write.
     */
    protected bool $readWrite = false;

    /**
     * Whether an offset of the property is written, which a typed property
     * that cannot become an array refuses.
     */
    protected bool $offsetWrite = false;

    /**
     * Whether a reference to the property is taken, `&this->p`.
     */
    protected bool $byReference = false;

    /**
     * @see https://github.com/zephir-lang/zephir/issues/2691
     * @see https://github.com/zephir-lang/zephir/issues/2747
     */
    public function setWriteThrough(bool $writeThrough, bool $readWrite = false): void
    {
        $this->writeThrough = $writeThrough;
        $this->readWrite    = $readWrite;
    }

    public function setOffsetWrite(bool $offsetWrite): void
    {
        $this->offsetWrite = $offsetWrite;
    }

    /**
     * @see https://github.com/zephir-lang/zephir/issues/609
     */
    public function setByReference(bool $byReference): void
    {
        $this->byReference = $byReference;
    }

    /**
     * The object a property is fetched from. A write runs the offsets that
     * lead to it before it fetches anything, see EvaluationOrder.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    protected function objectOf(array $propertyAccess, CompilationContext $compilationContext): array
    {
        return $this->writeThrough || $this->byReference
            ? EvaluationOrder::runContainer($propertyAccess['left'], false, $compilationContext)
            : $propertyAccess['left'];
    }

    /**
     * The temp a reference goes to, owned by the memory frame until
     * Reference::release() lets go of it.
     */
    protected function referenceTemp(CompilationContext $compilationContext): Variable
    {
        $temp = $compilationContext->symbolTable->getTempVariableForObserve('variable', $compilationContext);
        $temp->setDynamicTypes('undefined');
        $temp->setIsWriteContextReference(true);

        $compilationContext->headersManager->add('kernel/object');

        return $temp;
    }

    /**
     * @return array{0: Variable, 1: Variable} the slot, then its fallback
     */
    protected function writeContextSlot(CompilationContext $compilationContext): array
    {
        /**
         * The fallback holds an owned value on the paths where the object has
         * no slot to give -- a magic __get, a readonly property -- so the
         * memory frame has to own it.
         */
        $fallback = $compilationContext->symbolTable->getTempVariableForObserve(
            'variable',
            $compilationContext
        );
        $fallback->setDynamicTypes('undefined');

        /**
         * The slot is a live pointer into the object, so it is a double pointer
         * (emitted without an ampersand) and is never observed: releasing the
         * frame would destroy the property it points at.
         */
        $slot = $compilationContext->symbolTable->addTemp('variable', $compilationContext);
        $slot->setIsDoublePointer(true);
        $slot->setDynamicTypes('undefined');
        $slot->setIsWriteContextReference(true);

        $compilationContext->headersManager->add('kernel/object');

        return [$slot, $fallback];
    }
}
