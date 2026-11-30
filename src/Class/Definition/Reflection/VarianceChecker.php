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

use Psr\Log\LoggerInterface;
use ReflectionMethod;
use ReflectionParameter;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Method\Method;
use Zephir\Compiler;
use Zephir\Exception\CompilerException;

use function array_values;
use function count;
use function end;
use function implode;
use function ltrim;
use function sprintf;
use function strtolower;

/**
 * Checks a method of a Zephir class or interface against the method of an internal parent interface
 * it implements, by the rules PHP applies to an implementation or an override.
 *
 * A signature the checker cannot judge, because Zephir cannot write one of the parent's types or a
 * class is not found, is left unchecked and the `unchecked-parent-signature` warning says so.
 */
class VarianceChecker
{
    private SignatureTypes $types;

    private TypeRelations $relations;

    public function __construct(Compiler $compiler, private LoggerInterface $logger)
    {
        $this->types     = new SignatureTypes();
        $this->relations = new TypeRelations($compiler);
    }

    /**
     * Returns the first rule the method breaks, or null when it is compatible or cannot be checked.
     */
    public function getProblem(Method $own, ReflectionMethod $parent): ?string
    {
        $scope = $own->getClassDefinition();

        if (null === $scope || $parent->isPrivate()) {
            return null;
        }

        $problem = $this->getModifierProblem($own, $parent) ?? $this->getArityProblem($own, $parent);
        $unknown = [];

        try {
            $problem ??= $this->getParametersProblem($own, $parent, $scope, $unknown);
            $problem ??= $this->getReturnProblem($own, $parent, $scope, $unknown);
        } catch (CompilerException $exception) {
            $this->warn($own, $parent, $exception->getMessage());

            return null;
        }

        if (null === $problem && [] !== $unknown) {
            $this->warn($own, $parent, implode('; ', $unknown));
        }

        return $problem;
    }

    /**
     * Returns the problem with `static` or with the visibility, or null.
     */
    private function getModifierProblem(Method $own, ReflectionMethod $parent): ?string
    {
        if ($own->isStatic() !== $parent->isStatic()) {
            return $own->isStatic()
                ? 'the method is static but the interface method is not'
                : 'the method is not static but the interface method is';
        }

        if ($own->isPublic() || ($own->isProtected() && !$parent->isPublic())) {
            return null;
        }

        return sprintf(
            'the method is %s but the interface method is %s',
            $own->isPrivate() ? 'private' : 'protected',
            $parent->isPublic() ? 'public' : 'protected'
        );
    }

    /**
     * Returns the problem with how many parameters the method requires and declares, or null.
     */
    private function getArityProblem(Method $own, ReflectionMethod $parent): ?string
    {
        $declared = $parent->getNumberOfParameters() - (int) $parent->isVariadic();
        $problem  = null;

        if ($own->getNumberOfRequiredParameters() > $parent->getNumberOfRequiredParameters()) {
            $problem = sprintf(
                'the method requires %d parameters but the interface method requires %d',
                $own->getNumberOfRequiredParameters(),
                $parent->getNumberOfRequiredParameters()
            );
        } elseif ($parent->isVariadic() && !$own->isVariadic()) {
            $problem = 'the method does not declare the variadic parameter of the interface method';
        } elseif (!$own->isVariadic() && $own->getNumberOfParameters() < $declared) {
            $problem = sprintf(
                'the method declares %d parameters but the interface method declares %d',
                $own->getNumberOfParameters(),
                $declared
            );
        }

        return $problem;
    }

    /**
     * Returns the first problem with the parameters, or null. A class relation that cannot be
     * established is added to $unknown.
     *
     * @param list<string> $unknown
     *
     * @throws CompilerException
     */
    private function getParametersProblem(
        Method $own,
        ReflectionMethod $parent,
        Definition $scope,
        array &$unknown
    ): ?string {
        $parameters = array_values($own->getParameters()?->getParameters() ?? []);

        foreach ($parent->getParameters() as $position => $parentParameter) {
            $ownParameter = $parameters[$position] ?? ($own->isVariadic() ? end($parameters) : null);

            if (null === $ownParameter) {
                continue;
            }

            $problem = $this->getParameterProblem($ownParameter, $parentParameter, $scope, $unknown);

            if (null !== $problem) {
                return $problem;
            }
        }

        return null;
    }

    /**
     * Returns the problem with one parameter: by-reference or its type.
     *
     * @param list<string> $unknown
     *
     * @throws CompilerException
     */
    private function getParameterProblem(
        array $own,
        ReflectionParameter $parent,
        Definition $scope,
        array &$unknown
    ): ?string {
        $name = '$' . $own['name'];

        if (!empty($own['reference']) !== $parent->isPassedByReference()) {
            return sprintf('parameter %s does not match the by-reference parameter of the interface method', $name);
        }

        $parentType = $this->types->getParentParameterType($parent);
        $ownType    = $this->types->getOwnParameterType($own, $scope);
        $related    = $this->relations->isSubtype($parentType, $ownType, $scope->getCompleteName());

        if (null === $related) {
            $unknown[] = sprintf('a class of parameter %s is not found', $name);

            return null;
        }

        return $related ? null : sprintf(
            'parameter %s narrows %s to %s',
            $name,
            $this->describe($parentType),
            $this->describe($ownType)
        );
    }

    /**
     * Returns the problem with the return type, or null. The tentative return type of the parent is
     * checked like a real one unless the method carries `#[ReturnTypeWillChange]`.
     *
     * @param list<string> $unknown
     *
     * @throws CompilerException
     */
    private function getReturnProblem(
        Method $own,
        ReflectionMethod $parent,
        Definition $scope,
        array &$unknown
    ): ?string {
        $tentative  = false;
        $parentType = $this->types->getParentReturnType($parent, $tentative);

        if (null === $parentType || ($tentative && $this->hasReturnTypeWillChange($own))) {
            return null;
        }

        $label   = $tentative ? 'tentative return type' : 'return type';
        $ownType = $this->types->getOwnReturnType($own, $scope);
        $problem = null;

        if (null === $ownType) {
            $problem = sprintf(
                'the method declares no return type but the interface method\'s %s is %s',
                $label,
                $this->describe($parentType)
            );
        } elseif (isset($parentType['void']) !== isset($ownType['void'])) {
            $problem = sprintf(
                'return type %s does not match the %s %s of the interface method',
                $this->describe($ownType),
                $label,
                $this->describe($parentType)
            );
        } else {
            $related = isset($ownType['void'])
                ? true
                : $this->relations->isSubtype($ownType, $parentType, $scope->getCompleteName());

            if (null === $related) {
                $unknown[] = 'a class of the return type is not found';
            } elseif (!$related) {
                $problem = sprintf(
                    'return type %s widens the %s %s of the interface method',
                    $this->describe($ownType),
                    $label,
                    $this->describe($parentType)
                );
            }
        }

        return $problem;
    }

    /**
     * Whether the method carries `#[ReturnTypeWillChange]`, which PHP accepts in place of the
     * tentative return type of an internal method.
     */
    private function hasReturnTypeWillChange(Method $method): bool
    {
        foreach ($method->getAttributes() as $attribute) {
            if ('returntypewillchange' === strtolower(ltrim($attribute->getName(), '\\'))) {
                return true;
            }
        }

        return false;
    }

    /**
     * Returns the types as written in a message.
     *
     * @param array<string, string>|null $type
     */
    private function describe(?array $type): string
    {
        return null === $type ? SignatureTypes::MIXED : implode('|', array_values($type));
    }

    /**
     * Warns that the method is not checked against the parent's.
     */
    private function warn(Method $own, ReflectionMethod $parent, string $reason): void
    {
        $this->logger->warning(
            sprintf(
                'Cannot check %s::%s() against %s::%s(): %s',
                $own->getClassDefinition()->getCompleteName(),
                $own->getName(),
                $parent->getDeclaringClass()->getName(),
                $parent->getName(),
                $reason
            ),
            ['unchecked-parent-signature', $own->getExpression()]
        );
    }
}
