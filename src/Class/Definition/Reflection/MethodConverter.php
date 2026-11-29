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

use ReflectionMethod;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Method\Method;
use Zephir\Class\Method\Parameters;
use Zephir\Exception\CompilerException;

use function sprintf;

/**
 * Converts a reflected method into a Zephir method of a class definition.
 *
 * The strict flag decides how a type or default Zephir cannot represent is
 * handled: strict raises a CompilerException naming it, lenient falls back to
 * the untyped representation. The signature-only flag keeps just what a call
 * site reads of a class Zephir does not compile (parameters, defaults,
 * variadics and `static`): no visibility, parameter types, return type or
 * docblock, because call sites act on visibility, parameter types and return types.
 */
class MethodConverter
{
    private ParameterConverter $parameterConverter;

    private ReturnTypeConverter $returnTypeConverter;

    private DocBlockConverter $docBlockConverter;

    public function __construct(bool $strict = true, private bool $signatureOnly = false)
    {
        $this->parameterConverter  = new ParameterConverter($strict, $signatureOnly);
        $this->returnTypeConverter = new ReturnTypeConverter($strict);
        $this->docBlockConverter   = new DocBlockConverter();
    }

    /**
     * Builds the method for the given definition.
     *
     * @throws CompilerException
     */
    public function convert(ReflectionMethod $method, Definition $definition): Method
    {
        $parameters = $this->convertParameters($method);

        try {
            $parameterList = new Parameters($parameters);
        } catch (CompilerException $exception) {
            throw new CompilerException(
                sprintf(
                    'Cannot represent %s::%s() in Zephir: %s',
                    $method->getDeclaringClass()->getName(),
                    $method->getName(),
                    $exception->getMessage()
                ),
                [],
                0,
                $exception
            );
        }

        if ($this->signatureOnly) {
            $signature = new Method($definition, [], $method->getName(), $parameterList);
            $signature->setIsStatic($method->isStatic());

            return $signature;
        }

        return new Method(
            $definition,
            $this->getVisibility($method),
            $method->getName(),
            $parameterList,
            null,
            $this->docBlockConverter->convert($method->getDocComment()),
            $this->returnTypeConverter->convert($method)
        );
    }

    /**
     * Converts the parameters of a method into parameter nodes.
     *
     * @return list<array>
     *
     * @throws CompilerException
     */
    public function convertParameters(ReflectionMethod $method): array
    {
        $parameters = [];

        foreach ($method->getParameters() as $parameter) {
            $parameters[] = $this->parameterConverter->convert($parameter);
        }

        return $parameters;
    }

    /**
     * Returns the visibility keywords; `abstract` is kept only for a class, as an interface method has none.
     *
     * @return list<string>
     */
    private function getVisibility(ReflectionMethod $method): array
    {
        $visibility = [match (true) {
            $method->isPrivate()   => 'private',
            $method->isProtected() => 'protected',
            default                => 'public',
        }];

        if ($method->isStatic()) {
            $visibility[] = 'static';
        }

        if ($method->isAbstract() && !$method->getDeclaringClass()->isInterface()) {
            $visibility[] = 'abstract';
        }

        return $visibility;
    }
}
