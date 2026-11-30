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
use Zephir\Class\Method\Method;
use Zephir\Exception\CompilerException;

use function array_filter;
use function count;
use function sort;
use function strtolower;

/**
 * Compares method signatures as the arg-info of a flattened method sees them.
 *
 * Parameter names and default values are not part of a signature: the engine
 * does not compare them when it checks an implementation against an interface.
 */
class SignatureChecker
{
    private MethodConverter $methodConverter;

    private ReturnTypeConverter $returnTypeConverter;

    public function __construct()
    {
        $this->methodConverter     = new MethodConverter();
        $this->returnTypeConverter = new ReturnTypeConverter();
    }

    /**
     * Checks whether two reflected methods declare the same signature: `static`,
     * parameter types, by-reference, variadic and optional flags, and return type.
     *
     * @throws CompilerException
     */
    public function isSame(ReflectionMethod $first, ReflectionMethod $second): bool
    {
        return $this->getSignature($first) === $this->getSignature($second);
    }

    /**
     * Returns why the method of the definition cannot override the inherited
     * one, or null when it can: it must not require more parameters, declare
     * fewer, or drop a variadic parameter.
     *
     * @throws CompilerException
     */
    public function getOverrideProblem(ReflectionMethod $inherited, Method $own): ?string
    {
        $parameters = $this->methodConverter->convertParameters($inherited);
        $variadic   = [] !== $parameters && !empty($parameters[count($parameters) - 1]['variadic']);
        $required   = count(array_filter(
            $parameters,
            static fn (array $parameter): bool => !isset($parameter['default']) && empty($parameter['variadic'])
        ));

        $problem = null;

        if ($own->getNumberOfRequiredParameters() > $required) {
            $problem = 'requires more parameters than the interface method';
        } elseif ($variadic && !$own->isVariadic()) {
            $problem = 'does not declare the variadic parameter of the interface method';
        } elseif (!$own->isVariadic() && $own->getNumberOfParameters() < count($parameters) - (int) $variadic) {
            $problem = 'declares fewer parameters than the interface method';
        }

        return $problem;
    }

    /**
     * Returns what two methods have to share to count as the same signature.
     *
     * @throws CompilerException
     */
    private function getSignature(ReflectionMethod $method): array
    {
        $parameters = [];

        foreach ($this->methodConverter->convertParameters($method) as $node) {
            $parameters[] = [
                'types'     => $this->getTypeKeys($node['data-types'] ?? [$node]),
                'reference' => (int) ($node['reference'] ?? 0),
                'variadic'  => (int) ($node['variadic'] ?? 0),
                'optional'  => isset($node['default']),
            ];
        }

        return [
            'static'     => $method->isStatic(),
            'parameters' => $parameters,
            'return'     => $this->getReturnKeys($method),
        ];
    }

    /**
     * Returns `none` for no return type, `void`, or the sorted keys of the return type members.
     *
     * @return list<string>
     *
     * @throws CompilerException
     */
    private function getReturnKeys(ReflectionMethod $method): array
    {
        $return = $this->returnTypeConverter->convert($method);

        if (null === $return) {
            return ['none'];
        }

        return empty($return['void']) ? $this->getTypeKeys($return['list']) : ['void'];
    }

    /**
     * Returns the sorted keys of the type members, a class by its lower-case name.
     *
     * @param list<array> $members
     *
     * @return list<string>
     */
    private function getTypeKeys(array $members): array
    {
        $keys = [];

        foreach ($members as $member) {
            $keys[] = isset($member['cast'])
                ? strtolower($member['cast']['value'])
                : ($member['data-type'] ?? 'variable');
        }

        sort($keys);

        return $keys;
    }
}
