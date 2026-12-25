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

namespace Zephir;

use ReflectionFunctionAbstract;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Method\Method;

use function array_diff_key;
use function array_filter;
use function array_intersect_key;
use function array_key_exists;
use function array_map;
use function array_values;
use function in_array;
use function is_array;
use function is_string;
use function strtolower;

use const ARRAY_FILTER_USE_KEY;

/**
 * The methods and functions a call may reach, where the source tells it: a
 * function, a named class, `new`, and an object whose class is known, be it
 * `this`, one a parameter declares or one the method assigns.
 *
 * It is asked before the method is compiled, so it knows every class a local
 * is given anywhere in the method, and not which it has where the call is.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
final class KnownCallee
{
    /**
     * @var array<string, array<string, Definition>>|null the classes of each local, by their names
     */
    private ?array $localClasses = null;

    /**
     * @param array $parameters of the method the calls are in
     * @param array $statements of that method
     */
    public function __construct(
        private CompilationContext $context,
        private array $parameters = [],
        private array $statements = []
    ) {
    }

    /**
     * @param array $call an `mcall`, `scall`, `fcall` or `new` node
     *
     * @return list<Method|ReflectionFunctionAbstract> none when only the run time knows
     */
    public function candidates(array $call): array
    {
        $callees = [];
        switch ($call['type']) {
            case 'fcall':
                if (FunctionCall::CALL_NORMAL === $call['call-type']) {
                    $callees[] = (new FunctionCall())->knownFunction($call['name'], $this->context);
                }
                break;

            case 'mcall':
                if (MethodCall::CALL_DYNAMIC !== $call['call-type']) {
                    $callees = array_map(
                        fn (Definition $class) => $this->method($class, $call['name']),
                        $this->classesOf($call['variable'])
                    );
                }
                break;

            case 'scall':
                if ($this->isNamedStaticCall($call)) {
                    $callees[] = $this->method($this->definition($call['class']), $call['name']);
                }
                break;

            case 'new':
                if (empty($call['dynamic']) && is_string($call['class'])) {
                    $callees[] = $this->method($this->definition($call['class']), '__construct');
                }
                break;
        }

        return array_values(array_filter($callees));
    }

    /**
     * The positions of the variables, elements and properties that every
     * callee takes by reference.
     *
     * @return array<int, bool>
     */
    public function writtenArguments(array $call): array
    {
        $arguments = array_values($call['parameters'] ?? []);
        $positions = null;
        foreach ($this->candidates($call) as $callee) {
            $written   = self::byReferencePositions($callee, $arguments);
            $positions = null === $positions ? $written : array_intersect_key($positions, $written);
        }

        return array_filter(
            $positions ?? [],
            static fn (int $position) => is_array($arguments[$position]['parameter'])
                && Call::isReferenceable(Call::withoutParentheses($arguments[$position]['parameter'])),
            ARRAY_FILTER_USE_KEY
        );
    }

    /**
     * Whether a call may assign the local `$name`, or an element of it, for it
     * to pass that by reference.
     */
    public function mayAssignArgument(array $call, string $name): bool
    {
        $arguments = array_values($call['parameters'] ?? []);
        $positions = [];
        foreach ($arguments as $position => $argument) {
            $argument = is_array($argument['parameter'] ?? null) ? $argument['parameter'] : [];
            $root     = Call::withoutParentheses($argument);
            $written  = 'reference' === ($root['type'] ?? null);
            while (in_array($root['type'] ?? null, ['array-access', 'reference'], true)) {
                $root = Call::withoutParentheses($root['left']);
            }

            if ('variable' === ($root['type'] ?? null) && $name === $root['value']) {
                if ($written) {
                    return true;
                }

                $positions[$position] = true;
            }
        }

        if ([] === $positions) {
            return false;
        }

        foreach ($this->candidates($call) as $callee) {
            if ([] !== array_intersect_key(self::byReferencePositions($callee, $arguments), $positions)) {
                return true;
            }
        }

        return false;
    }

    /**
     * The positions, as written, of the arguments the callee takes by
     * reference, each with whether it takes no value: array_multisort() takes
     * either.
     *
     * @param array<int, array{name?: string}> $arguments
     *
     * @return array<int, bool>
     */
    public static function byReferencePositions(
        Method | ReflectionFunctionAbstract | null $callee,
        array $arguments
    ): array {
        $byPosition = [];
        $byName     = [];
        $rest       = null;
        foreach (self::parameters($callee) as $position => [$name, $reference, $variadic]) {
            if ($variadic) {
                $rest = $reference;
                break;
            }

            $byPosition[$position] = $reference;
            $byName[$name]         = $reference;
        }

        $positions = [];
        foreach (array_values($arguments) as $written => $argument) {
            $positions[$written] = isset($argument['name'])
                ? (array_key_exists($argument['name'], $byName) ? $byName[$argument['name']] : $rest)
                : (array_key_exists($written, $byPosition) ? $byPosition[$written] : $rest);
        }

        return array_filter($positions, 'is_bool');
    }

    /**
     * @return list<array{0: string, 1: bool|null, 2: bool}> the name, whether it takes a reference only, null for one
     *                                                      that takes a value only, and whether it is variadic
     */
    private static function parameters(Method | ReflectionFunctionAbstract | null $callee): array
    {
        $parameters = [];
        if ($callee instanceof Method) {
            foreach ($callee->getParameters()?->getParameters() ?? [] as $parameter) {
                $parameters[] = [$parameter['name'], empty($parameter['reference']) ? null : true, !empty($parameter['variadic'])];
            }

            return $parameters;
        }

        foreach ($callee?->getParameters() ?? [] as $parameter) {
            $parameters[] = [
                $parameter->getName(),
                $parameter->isPassedByReference() ? !$parameter->canBePassedByValue() : null,
                $parameter->isVariadic(),
            ];
        }

        return $parameters;
    }

    private function isNamedStaticCall(array $call): bool
    {
        return empty($call['dynamic-class'])
            && StaticCall::METHOD_NAME_VARIABLE !== (int) ($call['dynamic'] ?? 0)
            && is_string($call['class']);
    }

    /**
     * The classes an expression may give an object of, as the compiler finds
     * them for the variable that holds it, see Variable::setClassTypes().
     *
     * @return array<string, Definition>
     */
    private function classesOf(array $expression): array
    {
        $expression = Call::withoutParentheses($expression);
        switch ($expression['type'] ?? null) {
            case 'variable':
                return 'this' === $expression['value']
                    ? $this->named([$this->context->lexicalClassDefinition()])
                    : $this->localClasses()[$expression['value']] ?? [];

            case 'type-hint':
                return $this->named([$this->definition($expression['left']['value'])]);

            case 'new':
                return empty($expression['dynamic']) && is_string($expression['class'])
                    ? $this->named([$this->definition($expression['class'])])
                    : [];

            case 'clone':
            case 'reference':
                return $this->classesOf($expression['left']);

            case 'mcall':
                return MethodCall::CALL_DYNAMIC !== $expression['call-type']
                    ? $this->returnedClasses($this->classesOf($expression['variable']), $expression['name'])
                    : [];

            case 'scall':
                return $this->isNamedStaticCall($expression)
                    ? $this->returnedClasses(
                        $this->named([$this->definition($expression['class'])]),
                        $expression['name']
                    )
                    : [];
        }

        return [];
    }

    /**
     * @param array<string, Definition> $receivers
     *
     * @return array<string, Definition>
     */
    private function returnedClasses(array $receivers, string $name): array
    {
        $classes = [];
        foreach ($receivers as $receiver) {
            $method = $this->method($receiver, $name);
            foreach ($method?->resolveReturnClassTypes($receiver, $this->context) ?? [] as $class) {
                $classes[] = $this->definitionNamed($class);
            }
        }

        return $this->named($classes);
    }

    /**
     * What the parameters declare and what the statements assign, or test with
     * `instanceof`. A local may be given another one, so the assignments are
     * gone through until they add no class.
     *
     * @return array<string, array<string, Definition>>
     */
    private function localClasses(): array
    {
        if (null !== $this->localClasses) {
            return $this->localClasses;
        }

        $sources = [];
        foreach ($this->parameters as $parameter) {
            if (isset($parameter['cast'])) {
                $sources[] = [$parameter['name'], ['type' => 'type-hint', 'left' => $parameter['cast']]];
            }
        }
        self::collectSources($this->statements, $sources);

        $this->localClasses = [];
        do {
            $isComplete = true;
            foreach ($sources as [$local, $expression]) {
                $known = $this->localClasses[$local] ?? [];
                $added = array_diff_key($this->classesOf($expression), $known);
                if ([] !== $added) {
                    $this->localClasses[$local] = $known + $added;
                    $isComplete                 = false;
                }
            }
        } while (!$isComplete);

        return $this->localClasses;
    }

    /**
     * @param list<array{0: string, 1: array}> $sources a local and an expression with a class it may have, for each
     */
    private static function collectSources(array $node, array &$sources): void
    {
        $type = $node['type'] ?? null;
        if ('closure' === $type || 'closure-arrow' === $type) {
            return;
        }

        if (
            'instanceof' === $type
            && 'variable' === $node['left']['type']
            && in_array($node['right']['type'], ['variable', 'constant'], true)
        ) {
            $sources[] = [$node['left']['value'], ['type' => 'type-hint', 'left' => $node['right']]];
        }

        /** An item of a `let` or of a declaration. */
        if (is_string($node['variable'] ?? null) && is_array($node['expr'] ?? null)) {
            $sources[] = [$node['variable'], $node['expr']];
        }

        foreach ($node as $child) {
            if (is_array($child)) {
                self::collectSources($child, $sources);
            }
        }
    }

    /**
     * @param array<Definition|null> $definitions
     *
     * @return array<string, Definition>
     */
    private function named(array $definitions): array
    {
        $named = [];
        foreach (array_filter($definitions) as $definition) {
            $named[$definition->getCompleteName()] = $definition;
        }

        return $named;
    }

    private function definition(string $class): ?Definition
    {
        $keyword = strtolower($class);
        if ('self' === $keyword || 'static' === $keyword) {
            return $this->context->lexicalClassDefinition();
        }

        if ('parent' === $keyword) {
            $parent = $this->context->lexicalClassDefinition()?->getExtendsClassDefinition();

            return $parent instanceof Definition ? $parent : null;
        }

        return $this->definitionNamed($this->context->getFullName($class));
    }

    private function definitionNamed(string $name): ?Definition
    {
        $compiler = $this->context->compiler;
        if ($compiler->isClass($name) || $compiler->isInterface($name)) {
            return $compiler->getClassDefinition($name) ?: null;
        }

        return $compiler->isBundledClass($name) || $compiler->isBundledInterface($name)
            ? $compiler->getInternalClassDefinition($name)
            : null;
    }

    private function method(?Definition $definition, string $name): ?Method
    {
        return true === $definition?->hasMethod($name) ? $definition->getMethod($name) : null;
    }
}
