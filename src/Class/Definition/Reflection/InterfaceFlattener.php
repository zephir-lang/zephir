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

namespace Zephir\Class\Definition\Reflection;

use ReflectionClass;
use ReflectionClassConstant;
use ReflectionException;
use ReflectionMethod;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\Embedding\EmbedPolicy;
use Zephir\Exception\CompilerException;

use function array_filter;
use function array_keys;
use function array_values;
use function ltrim;
use function sprintf;
use function strtolower;

/**
 * Copies a userland parent interface into the interface definition it is
 * extended by: the methods and constants of the parent and of every userland
 * ancestor. Internal ancestors are not copied, they are returned so the
 * definition keeps them as formal parents.
 *
 * One flattener serves one definition, so a method reached through two parents
 * is compared with the copy made first.
 */
class InterfaceFlattener
{
    private MethodConverter $methodConverter;

    private ConstantConverter $constantConverter;

    private SignatureChecker $signatureChecker;

    /** @var array<string, ReflectionMethod> the methods copied so far, by lower-case name */
    private array $methods = [];

    /** @var array<string, ReflectionClassConstant> the constants copied so far, by name */
    private array $constants = [];

    public function __construct(private Definition $definition, private ?EmbedPolicy $policy = null)
    {
        $this->methodConverter     = new MethodConverter();
        $this->constantConverter   = new ConstantConverter();
        $this->signatureChecker    = new SignatureChecker();
    }

    /**
     * Checks whether the interface is userland, so its CE may be missing at
     * runtime and its members have to be copied.
     */
    public function isFlattenable(string $interface): bool
    {
        try {
            return !$this->isInternal(new ReflectionClass(ltrim($interface, '\\')));
        } catch (ReflectionException) {
            return false;
        }
    }

    /**
     * Copies the members of the interface and of its userland ancestors into the
     * definition and returns the names of the internal interfaces it extends,
     * leaving out those another one of them already extends.
     *
     * @param bool $copyConstants whether the constants are copied too, which is not wanted
     *                            when the definition is linked to the interface that declares them
     *
     * @return list<string>
     *
     * @throws CompilerException
     * @throws ReflectionException
     */
    public function flatten(string $interface, bool $copyConstants = true): array
    {
        $class = new ReflectionClass(ltrim($interface, '\\'));

        foreach ($class->getMethods() as $method) {
            if (!$this->isInternal($method->getDeclaringClass())) {
                $this->flattenMethod($method);
            }
        }

        if ($copyConstants) {
            // Only interface constants are read here, and interface constants are always public.
            foreach ($class->getReflectionConstants() as $constant) {
                if (!$this->isInternal($constant->getDeclaringClass())) {
                    $this->flattenConstant($constant);
                }
            }
        }

        return $this->getInternalAncestors($class);
    }

    /**
     * Copies the methods and constants the interface declares itself into the
     * definition, leaving what it inherits to its own parents.
     *
     * @throws CompilerException
     * @throws ReflectionException
     */
    public function copyDeclared(string $interface): void
    {
        $class = new ReflectionClass(ltrim($interface, '\\'));

        foreach ($class->getMethods() as $method) {
            if ($method->getDeclaringClass()->getName() === $class->getName()) {
                $this->flattenMethod($method);
            }
        }

        // Only interface constants are read here, and interface constants are always public.
        foreach ($class->getReflectionConstants() as $constant) {
            if ($constant->getDeclaringClass()->getName() === $class->getName()) {
                $this->flattenConstant($constant);
            }
        }
    }

    /**
     * Copies a method unless the definition declares it itself, which then has
     * to be able to override it, or an earlier copy of it exists.
     *
     * @throws CompilerException
     */
    private function flattenMethod(ReflectionMethod $method): void
    {
        $this->assertRepresentable($method);

        $name = strtolower($method->getName());

        if (isset($this->methods[$name])) {
            $this->assertSameAsCopy($this->methods[$name], $method);

            return;
        }

        $own = $this->definition->getMethod($method->getName(), false);
        if (null !== $own) {
            $problem = $this->signatureChecker->getOverrideProblem($method, $own);
            if (null !== $problem) {
                throw new CompilerException(sprintf(
                    'Method %s::%s() %s %s',
                    $this->definition->getCompleteName(),
                    $method->getName(),
                    $problem,
                    $method->getDeclaringClass()->getName()
                ));
            }

            return;
        }

        $copy = $this->methodConverter->convert($method, $this->definition);
        $copy->setIsFlattened(true);
        $this->definition->addMethod($copy);
        $this->methods[$name] = $method;
    }

    /**
     * Copies a constant unless the definition declares it itself.
     *
     * @throws CompilerException
     */
    private function flattenConstant(ReflectionClassConstant $constant): void
    {
        $name = $constant->getName();

        if (isset($this->constants[$name])) {
            $this->assertSameConstant($this->constants[$name], $constant);

            return;
        }

        if (isset($this->definition->getConstants()[$name])) {
            return;
        }

        $this->definition->addConstant($this->constantConverter->convert($constant));
        $this->constants[$name] = $constant;
    }

    /**
     * Checks that a method reached through two parents is declared the same way,
     * which it is when both reach the same declaration.
     *
     * @throws CompilerException
     */
    private function assertSameAsCopy(ReflectionMethod $copied, ReflectionMethod $method): void
    {
        if (
            $copied->getDeclaringClass()->getName() === $method->getDeclaringClass()->getName()
            || $this->signatureChecker->isSame($copied, $method)
        ) {
            return;
        }

        throw new CompilerException(sprintf(
            'Cannot flatten %s: %s::%s() and %s::%s() have incompatible signatures',
            $this->definition->getCompleteName(),
            $copied->getDeclaringClass()->getName(),
            $copied->getName(),
            $method->getDeclaringClass()->getName(),
            $method->getName()
        ));
    }

    /**
     * Checks that a constant reached through two parents holds one value.
     *
     * @throws CompilerException
     */
    private function assertSameConstant(ReflectionClassConstant $copied, ReflectionClassConstant $constant): void
    {
        if (
            $copied->getDeclaringClass()->getName() === $constant->getDeclaringClass()->getName()
            || $this->constantConverter->convert($copied)->getValue()
                === $this->constantConverter->convert($constant)->getValue()
        ) {
            return;
        }

        throw new CompilerException(sprintf(
            'Cannot flatten %s: %s::%s and %s::%s have different values',
            $this->definition->getCompleteName(),
            $copied->getDeclaringClass()->getName(),
            $copied->getName(),
            $constant->getDeclaringClass()->getName(),
            $constant->getName()
        ));
    }

    /**
     * Rejects what Zephir cannot declare: by-reference parameters and return values.
     *
     * @throws CompilerException
     */
    private function assertRepresentable(ReflectionMethod $method): void
    {
        if ($method->returnsReference()) {
            throw $this->getUnsupported($method, 'returns by reference');
        }

        foreach ($method->getParameters() as $parameter) {
            if ($parameter->isPassedByReference()) {
                throw $this->getUnsupported($method, sprintf('takes $%s by reference', $parameter->getName()));
            }
        }
    }

    /**
     * Builds the exception for a method that cannot be flattened.
     */
    private function getUnsupported(ReflectionMethod $method, string $reason): CompilerException
    {
        if ($this->definition->isEmbedded()) {
            return new CompilerException(sprintf(
                'Cannot embed interface %s: %s::%s() %s, which Zephir cannot declare',
                $method->getDeclaringClass()->getName(),
                $method->getDeclaringClass()->getName(),
                $method->getName(),
                $reason
            ));
        }

        return new CompilerException(sprintf(
            'Cannot flatten interface %s into %s: %s::%s() %s, which Zephir cannot declare',
            $method->getDeclaringClass()->getName(),
            $this->definition->getCompleteName(),
            $method->getDeclaringClass()->getName(),
            $method->getName(),
            $reason
        ));
    }

    /**
     * Whether the class is internal for this flattening, as the embedding policy
     * decides when there is one.
     */
    private function isInternal(ReflectionClass $class): bool
    {
        return $this->policy?->isInternal($class) ?? $class->isInternal();
    }

    /**
     * Returns the internal interfaces of the class that none of its other internal interfaces extends.
     *
     * @return list<string>
     */
    private function getInternalAncestors(ReflectionClass $class): array
    {
        $internal = [];
        foreach ($class->getInterfaces() as $name => $ancestor) {
            if ($this->isInternal($ancestor)) {
                $internal[$name] = $ancestor;
            }
        }

        return array_values(array_filter(
            array_keys($internal),
            static function (string $name) use ($internal): bool {
                foreach ($internal as $other) {
                    if ($other->getName() !== $name && $other->implementsInterface($name)) {
                        return false;
                    }
                }

                return true;
            }
        ));
    }
}
