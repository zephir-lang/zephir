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

namespace Zephir\Class\Method;

use Zephir\CompilationContext;
use Zephir\Exception\CompilerException;
use Zephir\Expression\ConstantExpressionEvaluator;
use Zephir\Expression\ConstantExpressionSource;
use Zephir\Expression\Constants;
use Zephir\Expression\StaticConstantAccess;

use function addcslashes;
use function defined;
use function in_array;
use function ltrim;
use function sprintf;

/**
 * Resolves the default of a parameter to what the consumers of one read: a
 * literal in `default`. When it reads a constant, `default-code` holds its PHP
 * source, which Reflection and a call with named arguments evaluate, and
 * `default-source` its tree, which a stub is written from.
 *
 * PHP evaluates a default when the argument is left out. A constant of the
 * extension has one value and is folded; so is a PHP constant a method body
 * folds. The rest (a constant of a class outside the extension, PHP_VERSION, a
 * constant nobody has defined yet) is only known to the PHP that runs the
 * extension, so `default` becomes a node of type RUN_TIME.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
final class ParameterDefaults
{
    /**
     * The type of a default the method evaluates when it is called.
     */
    public const RUN_TIME = 'run-time';

    private const LITERALS = [
        'int',
        'uint',
        'long',
        'ulong',
        'double',
        'float',
        'string',
        'istring',
        'char',
        'bool',
        'null',
        'empty-array',
    ];

    /**
     * The types whose only default is null.
     */
    private const NULL_ONLY = ['object', 'callable', 'resource'];

    private CompilationContext $context;
    private ConstantExpressionEvaluator $evaluator;

    /**
     * @param bool $inClosure the scope of a compiled closure is its own class,
     *                        where Reflection would not find `self::A`
     */
    public function __construct(CompilationContext $compilationContext, private bool $inClosure = false)
    {
        // A default is a declaration: there is no code to print into.
        $this->context                     = clone $compilationContext;
        $this->context->symbolTable        = null;
        $this->context->inParameterDefault = true;
        $this->evaluator                   = new ConstantExpressionEvaluator();
    }

    /**
     * @throws CompilerException when the default is not a constant expression,
     *                           or not one the type of the parameter takes
     */
    public function resolve(array $parameter): array
    {
        $default = $parameter['default'] ?? null;
        if (null === $default) {
            return $parameter;
        }

        $takesOnlyNull = in_array($parameter['data-type'] ?? 'variable', self::NULL_ONLY, true);
        if ($this->isLiteral($default)) {
            // The method checks a literal of the other types where it assigns it.
            if ($takesOnlyNull) {
                $this->assertTypeAccepts($parameter, $default['type'], false);
            }

            return $parameter;
        }

        $source = $this->simplify($default);
        if ($this->isLiteral($source)) {
            $parameter['default'] = $source;
            $this->assertTypeAccepts($parameter, $source['type'], $this->readsConstant($default));

            return $parameter;
        }

        $parameter['default-source'] = $source;
        $parameter['default-code']   = $this->code($source);
        if ($this->anyLeaf($source, fn (array $leaf): bool => $this->namesTheUserOfATrait($leaf))) {
            $parameter['default-names-self'] = true;
        }

        if ($this->isReadAtRunTime($source)) {
            $type = $this->isKnownNow($source)
                ? $this->evaluator->reduce($source, $this->context)['type']
                : null;

            $parameter['default'] = ['type' => self::RUN_TIME, 'value' => $parameter['default-code']];
        } else {
            $parameter['default'] = $this->evaluator->reduce($source, $this->context);
            $type                 = $parameter['default']['type'];
        }

        if (null !== $type || $takesOnlyNull) {
            $this->assertTypeAccepts($parameter, $type ?? 'constant', true);
        }

        return $parameter;
    }

    /**
     * The PHP source, escaped for the contents of a C string literal. Names
     * are fully qualified: the engine reads it outside of any namespace.
     */
    private function code(array $source): string
    {
        $writer = new ConstantExpressionSource(
            fn (string $name): string => in_array($name, ['self', 'parent'], true)
                ? $name
                : '\\' . ltrim($this->context->getFullName($name), '\\')
        );

        return addcslashes($writer->write($source), "\0..\37\\\"\177");
    }

    /**
     * Folds what reads no constant, as PHP does when it compiles the function.
     */
    private function simplify(array $node): array
    {
        while ('list' === $node['type']) {
            $node = $node['left'];
        }

        if (!$this->readsConstant($node)) {
            return $this->evaluator->reduce($node, $this->context);
        }

        // The engine has no class for `__CLASS__` when it reads the source.
        if ('constant' === $node['type'] && $this->namesTheUserOfATrait($node)) {
            return [
                'type'  => 'static-constant-access',
                'left'  => ['type' => 'variable', 'value' => 'self'],
                'right' => ['type' => 'variable', 'value' => 'class'],
            ] + $node;
        }

        if ('array' === $node['type']) {
            foreach ($node['left'] as $index => $item) {
                if (isset($item['key'])) {
                    $node['left'][$index]['key'] = $this->simplify($item['key']);
                }

                $node['left'][$index]['value'] = $this->simplify($item['value']);
            }

            return $node;
        }

        // A dead operand is dropped, whatever it would do if it was evaluated.
        if (in_array($node['type'], ['ternary', 'coalesce'], true) && !$this->readsConstant($node['left'])) {
            $left = $this->evaluator->reduce($node['left'], $this->context);
            if ('coalesce' === $node['type']) {
                return 'null' === $left['type'] ? $this->simplify($node['right']) : $left;
            }

            $condition = $this->evaluator->reduce(['type' => 'not', 'left' => $left], $this->context);

            return $this->simplify('false' === $condition['value'] ? $node['right'] : $node['extra']);
        }

        if ('static-constant-access' !== $node['type']) {
            foreach (['left', 'right', 'extra'] as $operand) {
                if (isset($node[$operand]['type'])) {
                    $node[$operand] = $this->simplify($node[$operand]);
                }
            }
        }

        return $node;
    }

    private function isLiteral(array $node): bool
    {
        if ('array' !== $node['type']) {
            return in_array($node['type'], self::LITERALS, true) && !isset($node['native']);
        }

        foreach ($node['left'] as $item) {
            if (!$this->isLiteral($item['value']) || (isset($item['key']) && !$this->isLiteral($item['key']))) {
                return false;
            }
        }

        return true;
    }

    /**
     * Whether PHP keeps the expression to evaluate it later. `Foo::class`, a
     * magic constant and a constant of the extension's C sources are literals,
     * but for the name of the class that uses a trait.
     */
    private function readsConstant(array $node): bool
    {
        return $this->anyLeaf($node, function (array $leaf): bool {
            if ($this->namesTheUserOfATrait($leaf)) {
                return true;
            }

            if ('constant' === $leaf['type']) {
                return !(new Constants())->isLiteral($leaf, $this->context);
            }

            if ('class' === $leaf['right']['value']) {
                return false;
            }

            if ('static' === $leaf['left']['value']) {
                throw new CompilerException('"static::" is not allowed in compile-time constants', $leaf);
            }

            return !$this->inClosure || $this->isForeign($leaf);
        });
    }

    /**
     * Whether only the PHP that runs the extension knows the value.
     */
    private function isReadAtRunTime(array $source): bool
    {
        $isKnown = fn (array $leaf): bool => match (true) {
            $this->namesTheUserOfATrait($leaf) => false,
            'constant' === $leaf['type']       => !(new Constants())->isReadAtRunTime($leaf['value'], $this->context),
            default                            => !$this->isForeign($leaf) || null !== $this->native($leaf),
        };

        return $this->anyLeaf($source, static fn (array $leaf): bool => !$isKnown($leaf))
            || !$this->evaluator->foldsNativeConstants($source, $this->context);
    }

    /**
     * Whether it is `self::class` or `__CLASS__` in a method of a trait, which
     * a PHP class that uses the trait runs as its own.
     *
     * @throws CompilerException in a closure, whose class is not that one
     */
    private function namesTheUserOfATrait(array $leaf): bool
    {
        $name = 'constant' === $leaf['type']
            ? $leaf['value']
            : $leaf['left']['value'] . '::' . $leaf['right']['value'];

        if (
            !in_array($name, ['__CLASS__', 'self::class'], true)
            || true !== $this->context->lexicalClassDefinition()?->isTrait()
        ) {
            return false;
        }

        if ($this->inClosure) {
            throw new CompilerException(
                "'$name' cannot be the default of a closure's parameter in a trait: "
                . 'the class that uses the trait is only known at run time',
                $leaf
            );
        }

        return true;
    }

    /**
     * Whether the PHP that runs Zephir can evaluate it too, to check its type.
     */
    private function isKnownNow(array $source): bool
    {
        $isKnown = true;
        $this->anyLeaf($source, function (array $leaf) use (&$isKnown): bool {
            if ($this->namesTheUserOfATrait($leaf)) {
                return false;
            }

            if ('constant' === $leaf['type'] && !defined($leaf['value'])) {
                $isKnown = false;
                $this->context->logger->warning(
                    "Constant '" . $leaf['value'] . "' does not exist at compile time",
                    ['nonexistent-constant', $leaf]
                );
            }

            if ('constant' !== $leaf['type'] && null !== $this->native($leaf)) {
                $isKnown = false;
            }

            return false;
        });

        return $isKnown;
    }

    private function isForeign(array $leaf): bool
    {
        return (new StaticConstantAccess())->isForeign($leaf, $this->context);
    }

    private function native(array $leaf): ?array
    {
        return (new StaticConstantAccess())->resolveNative($leaf, $this->context);
    }

    /**
     * Whether $matches holds for a constant or class constant below $node.
     *
     * @param callable(array): bool $matches
     */
    private function anyLeaf(array $node, callable $matches): bool
    {
        if ('constant' === $node['type'] || 'static-constant-access' === $node['type']) {
            return $matches($node);
        }

        if ('array' === $node['type']) {
            foreach ($node['left'] as $item) {
                if (
                    $this->anyLeaf($item['value'], $matches)
                    || (isset($item['key']) && $this->anyLeaf($item['key'], $matches))
                ) {
                    return true;
                }
            }

            return false;
        }

        foreach (['left', 'right', 'extra'] as $operand) {
            if (isset($node[$operand]['type']) && $this->anyLeaf($node[$operand], $matches)) {
                return true;
            }
        }

        return false;
    }

    /**
     * PHP refuses a default of another type: when it compiles the function,
     * or, for one that reads a constant, when a call leaves the argument out.
     * Only a null that reads no constant makes the parameter nullable.
     */
    private function assertTypeAccepts(array $parameter, string $type, bool $readsConstant): void
    {
        if ('null' === $type && !$readsConstant) {
            return;
        }

        $expected = $parameter['data-type'] ?? 'variable';
        $accepts  = match ($expected) {
            'int', 'uint', 'long', 'ulong' => ['int', 'uint', 'long', 'ulong'],
            'double'        => ['double', 'float', 'int', 'uint', 'long', 'ulong'],
            'bool'          => ['bool'],
            'string'        => ['string', 'istring', 'char'],
            'array'         => ['array', 'empty-array'],
            'object', 'callable', 'resource' => [],
            default         => null,
        };

        if (isset($parameter['cast'])) {
            throw new CompilerException(
                'Class-Hinted parameters only can have "null" as default parameter',
                $parameter
            );
        }

        if (null !== $accepts && !in_array($type, $accepts, true)) {
            throw new CompilerException(
                sprintf(
                    'Default parameter value type: %s cannot be assigned to variable(%s)',
                    $type,
                    in_array($expected, ['uint', 'long', 'ulong'], true) ? 'int' : $expected
                ),
                $parameter
            );
        }
    }
}
