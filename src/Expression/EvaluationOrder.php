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

namespace Zephir\Expression;

use ReflectionException;
use Zephir\Class\Visibility;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Exception;
use Zephir\Expression;

use function array_intersect_key;
use function array_keys;
use function array_slice;
use function in_array;
use function is_array;
use function preg_match;

/**
 * Runs the operands of a target, such as `f()` and `g()` in `a[f()]->p[g()]`,
 * before anything of it is fetched. PHP delays the fetches for the same reason
 * (`zend_delayed_compile_var()`, Zend/zend_compile.c): an operand may free or
 * move what a fetch before it pointed to.
 *
 * A node whose code has run is replaced by one that names its value.
 *
 * For the operands of an operator it decides which may be borrowed: PHP keeps
 * the value it has read, whatever the operands after it do.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2921
 */
final class EvaluationOrder
{
    /**
     * Expressions that emit no code of their own: a literal, a constant or a
     * plain variable, read where it is used.
     */
    private const IN_PLACE_EXPRESSIONS = [
        'null',
        'int',
        'integer',
        'long',
        'double',
        'bool',
        'string',
        'istring',
        'char',
        'variable',
        'constant',
        'static-constant-access',
        'empty-array',
    ];

    private const NATIVE_TYPES = ['int', 'uint', 'long', 'ulong', 'bool', 'double', 'char', 'uchar'];

    /** Reads that can hand over a value something else owns. */
    private const BORROWING_READS = ['array-access', 'property-access', 'static-property-access'];

    /**
     * Operators that run no code, whatever their operands hold, except for an
     * error handler when arithmetic on a string such as "5 apples" warns.
     */
    private const PURE_OPERATORS = [
        'list',
        'not',
        'and',
        'or',
        'identical',
        'not-identical',
        'typeof',
        'instanceof',
        'ternary',
        'short-ternary',
        'coalesce',
        'array',
        'add',
        ...self::NUMERIC_OPERATORS,
    ];

    /** Operators whose result is a number. */
    private const NUMERIC_OPERATORS = [
        'sub',
        'mul',
        'div',
        'mod',
        'minus',
        'bitwise_and',
        'bitwise_or',
        'bitwise_xor',
        'bitwise_not',
        'bitwise_shiftleft',
        'bitwise_shiftright',
    ];

    /** Operators that call `__toString()` if an operand is an object. */
    private const STRINGIFYING_OPERATORS = [
        'concat',
        'equals',
        'not-equals',
        'less',
        'less-equal',
        'greater',
        'greater-equal',
    ];

    /** What leads from a container to something in it. */
    private const LINKS = [
        'list',
        'array-access',
        'property-access',
        'property-string-access',
        'property-dynamic-access',
    ];

    public static function isInPlace(array $expression): bool
    {
        return in_array($expression['type'], self::IN_PLACE_EXPRESSIONS, true);
    }

    /**
     * Compiles an operand and returns a node for its value.
     *
     * The value is owned, never borrowed: what runs before the operand is used
     * may release whatever a borrowed read pointed into. A native result is
     * stored in a temp of its own type, because its C expression would
     * otherwise be evaluated only where it is used.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public static function run(array $operand, CompilationContext $context): array
    {
        $expression = new Expression($operand);
        $expression->setReadOnly(false);
        $compiled = $expression->compile($context);
        $type     = $compiled->getType();
        $value    = $compiled->getCode();

        if (in_array($type, self::NATIVE_TYPES, true)) {
            $type  = 'variable';
            $value = self::storeNative($compiled, $context);
        } elseif ('array' === $type) {
            $type = 'variable';
        }

        return ['type' => $type, 'value' => $value]
            + array_intersect_key($operand, ['file' => true, 'line' => true, 'char' => true]);
    }

    /**
     * Whether any of the operands runs code.
     *
     * @param array<int, array> $operands
     */
    public static function runsCode(array $operands): bool
    {
        foreach ($operands as $operand) {
            if (!self::isInPlace($operand)) {
                return true;
            }
        }

        return false;
    }

    /**
     * Runs the offsets something else runs after: the next offset, or what
     * `$isFollowed` stands for. The last one is left where it is otherwise.
     *
     * @param array<int, array> $offsets
     *
     * @return array<int, array>
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public static function runOffsets(array $offsets, bool $isFollowed, CompilationContext $context): array
    {
        foreach ($offsets as $position => $offset) {
            if (
                !self::isInPlace($offset)
                && ($isFollowed || self::runsCode(array_slice($offsets, $position + 1)))
            ) {
                $offsets[$position] = self::run($offset, $context);
            }
        }

        return $offsets;
    }

    /**
     * Runs the offsets in the container of a target, and the call it starts
     * from if anything runs after that.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public static function runContainer(array $container, bool $isFollowed, CompilationContext $context): array
    {
        $link = $container;
        while (!$isFollowed && in_array($link['type'], self::LINKS, true)) {
            $isFollowed = 'array-access' === $link['type'] && !self::isInPlace($link['right']);
            $link       = $link['left'];
        }

        return $isFollowed ? self::runLink($container, $context) : $container;
    }

    /**
     * @throws Exception
     * @throws ReflectionException
     */
    private static function runLink(array $link, CompilationContext $context): array
    {
        if (self::isInPlace($link) || 'static-property-access' === $link['type']) {
            return $link;
        }

        if ('type-hint' === $link['type']) {
            $link['right'] = self::runLink($link['right'], $context);

            return $link;
        }

        if (!in_array($link['type'], self::LINKS, true)) {
            return self::run($link, $context);
        }

        $link['left'] = self::runLink($link['left'], $context);
        if ('array-access' === $link['type']) {
            $link['right'] = self::runOffsets([$link['right']], true, $context)[0];
        }

        return $link;
    }

    /**
     * An element read, `c[d][e]`, once its offsets have run, if one of them
     * may run code. Otherwise the order cannot be told, and it stays as it is.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public static function runElementRead(array $access, CompilationContext $context): array
    {
        $runsCode = false;
        for ($link = $access; !$runsCode && in_array($link['type'], self::LINKS, true); $link = $link['left']) {
            $runsCode = 'array-access' === $link['type'] && self::mayRunCode($link['right'], $context);
        }

        if ($runsCode) {
            $access['left']  = self::runContainer($access['left'], self::runsCode([$access['right']]), $context);
            $access['right'] = self::runOffsets(
                [$access['right']],
                'variable' !== $access['left']['type'],
                $context
            )[0];
        }

        return $access;
    }

    /**
     * Compiles the operands of a binary operator, both borrowed if they can
     * be.
     *
     * @return array{0: CompiledExpression, 1: CompiledExpression}
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public static function compileOperands(array $left, array $right, CompilationContext $context): array
    {
        $compiledLeft = self::settle(
            self::compileOperand($left, [$right], true, $context),
            $left,
            [$right],
            $context
        );

        return [$compiledLeft, self::compileOperand($right, [], true, $context)];
    }

    /**
     * Compiles an operand, borrowed where `$readOnly` asks for it, unless one
     * of the `$later` operands may run code: that code could replace what the
     * operand has read, and free it.
     *
     * @param array<int, array> $later
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public static function compileOperand(
        array $operand,
        array $later,
        bool $readOnly,
        CompilationContext $context
    ): CompiledExpression {
        $mustOwn    = self::anyMayRunCode($later, $context);
        $expression = new Expression($operand);
        $expression->setReadOnly(
            $readOnly && !($mustOwn && in_array($operand['type'], self::BORROWING_READS, true))
        );
        $compiled = $expression->compile($context);

        return $mustOwn ? self::own($compiled, $context) : $compiled;
    }

    /**
     * A native result is C code, such as `zephir_fast_count_int(&_0)`, that
     * runs where it is used. It is stored if it calls something, and that runs
     * code before the `$later` operands or reads what they may change.
     *
     * @param array $operand         what was compiled
     * @param array<int, array> $later
     *
     * @throws Exception
     */
    public static function settle(
        CompiledExpression $compiled,
        array $operand,
        array $later,
        CompilationContext $context
    ): CompiledExpression {
        if (
            !in_array($compiled->getType(), self::NATIVE_TYPES, true)
            || 1 !== preg_match('/\w\(/', (string) $compiled->getCode())
        ) {
            return $compiled;
        }

        if (
            !self::anyMayRunCode($later, $context)
            && !(self::runsCode($later) && self::mayRunCode($operand, $context))
        ) {
            return $compiled;
        }

        return new CompiledExpression(
            'variable',
            self::storeNative($compiled, $context),
            $compiled->getOriginal()
        );
    }

    /**
     * A copy of a value that is still borrowed, as a type hint leaves it.
     */
    public static function own(CompiledExpression $compiled, CompilationContext $context): CompiledExpression
    {
        if ('variable' !== $compiled->getType() || !$context->symbolTable->hasVariable($compiled->getCode())) {
            return $compiled;
        }

        $variable = $context->symbolTable->getVariable($compiled->getCode());
        if (!$variable->isTemporal() || $variable->isMemoryTracked() || !$variable->isVariable()) {
            return $compiled;
        }

        $copy = $context->symbolTable->getTempVariableForWrite('variable', $context);
        $copy->setDynamicTypes(array_keys($variable->getDynamicTypes()));
        $copy->setClassTypes($variable->getClassTypes());
        $context->backend->copyOnWrite($copy, $variable, $context);

        return new CompiledExpression('variable', $copy->getName(), $compiled->getOriginal());
    }

    /**
     * Whether evaluating an expression may run code of the user: a call, a
     * magic method, a destructor, or an error handler that gets a warning.
     * Anything not recognised may.
     *
     * A declared property of `this` and an element of a local known to hold an
     * array count as harmless, because `this->a` next to `this->b` is what most
     * code reads. One that is missing does run code, `__get()` or an error
     * handler, and so does a property a PHP subclass gave a hook.
     */
    public static function mayRunCode(array $expression, CompilationContext $context): bool
    {
        $type = $expression['type'];
        if (
            self::isInPlace($expression)
            || in_array($type, ['closure', 'closure-arrow', 'static-property-access'], true)
            || self::readsDeclaredProperty($expression, $context)
        ) {
            return false;
        }

        if (
            'array-access' === $type
            && 'variable' === $expression['left']['type']
            && $context->symbolTable->isProvenNativeArray($expression['left']['value'])
        ) {
            return self::mayRunCode($expression['right'], $context);
        }

        $stringifies = in_array($type, self::STRINGIFYING_OPERATORS, true);
        if (!$stringifies && !in_array($type, self::PURE_OPERATORS, true)) {
            return true;
        }

        foreach (self::operandsOf($expression) as $operand) {
            if (self::mayRunCode($operand, $context) || ($stringifies && !self::isScalar($operand, $context))) {
                return true;
            }
        }

        return false;
    }

    /**
     * @param array<int, array> $expressions
     */
    public static function anyMayRunCode(array $expressions, CompilationContext $context): bool
    {
        foreach ($expressions as $expression) {
            if (self::mayRunCode($expression, $context)) {
                return true;
            }
        }

        return false;
    }

    /**
     * Whether an expression reads a property `this` declares and the calling
     * code can reach.
     */
    public static function readsDeclaredProperty(array $expression, CompilationContext $context): bool
    {
        if (
            'property-access' !== $expression['type']
            || 'variable' !== $expression['left']['type']
            || 'this' !== $expression['left']['value']
            || 'variable' !== ($expression['right']['type'] ?? null)
            || null === $context->classDefinition
        ) {
            return false;
        }

        $classDefinition = $context->classDefinition->getEnclosingClassDefinition() ?? $context->classDefinition;
        $property        = $classDefinition->getProperty($expression['right']['value']);

        return null !== $property
            && !$property->isStatic()
            && Visibility::canAccessProperty($property, $context);
    }

    /**
     * Whether a value is known to be null, a bool, a number or a string.
     */
    private static function isScalar(array $expression, CompilationContext $context): bool
    {
        $type = $expression['type'];

        return match (true) {
            'variable' === $type    => $context->symbolTable->hasVariable($expression['value'])
                && in_array(
                    $context->symbolTable->getVariable($expression['value'])->getType(),
                    ['string', ...self::NATIVE_TYPES],
                    true
                ),
            'empty-array' === $type => false,
            'list' === $type        => self::isScalar($expression['left'], $context),
            default                 => self::isInPlace($expression)
                || in_array($type, ['not', 'and', 'or', 'identical', 'not-identical', 'typeof', 'instanceof'], true)
                || in_array($type, self::NUMERIC_OPERATORS, true)
                || in_array($type, self::STRINGIFYING_OPERATORS, true),
        };
    }

    /**
     * @return array<int, array>
     */
    private static function operandsOf(array $expression): array
    {
        $operands = [];
        foreach ($expression as $child) {
            if (is_array($child)) {
                $operands = [...$operands, ...isset($child['type']) ? [$child] : self::operandsOf($child)];
            }
        }

        return $operands;
    }

    /**
     * Stores a native result in a temp of its own type and returns its name.
     */
    private static function storeNative(CompiledExpression $compiled, CompilationContext $context): string
    {
        $type = $compiled->getType();
        $temp = $context->symbolTable->getTempVariableForWrite($type, $context);
        $context->codePrinter->output(
            $temp->getName() . ' = '
            . ('bool' === $type ? $compiled->getBooleanCode() : $compiled->getCode()) . ';'
        );

        return $temp->getName();
    }
}
