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

use Throwable;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Exception\CompilerException;
use Zephir\Name;
use Zephir\Operators\AbstractOperator;

use function array_key_exists;
use function array_keys;
use function array_unique;
use function array_values;
use function count;
use function get_debug_type;
use function in_array;
use function is_array;
use function is_bool;
use function is_finite;
use function is_float;
use function is_int;
use function is_numeric;
use function is_string;
use function ord;
use function range;
use function sprintf;
use function strlen;
use function var_export;

/**
 * Folds a constant expression in declaration position — a class constant
 * initializer or a class/trait property default — down to a single literal
 * node the backends can emit.
 *
 * Both parsers accept a full expression there (see zephir#2061), so
 * `const INT8_MIN = -0x7f - 1;` arrives as `sub(int -0x7f, int 1)` and has to
 * be reduced to `int -128` before `ZEPHIR_INIT_CLASS` is written.
 *
 * Semantics come from PHP itself: every leaf is decoded to a real PHP value,
 * the native PHP operator is applied, and the result is re-encoded as a node.
 * That is what makes `4 / 2` an `int`, `PHP_INT_MAX + 1` a `double` and
 * `1 == "1"` true without reimplementing any of those rules here.
 *
 * This is not the optional {@see \Zephir\Operators\Arithmetical\ArithmeticalBaseOperator::optimizeConstantFolding()}
 * peephole: a declaration has no runtime fallback, so folding here cannot be
 * gated on the `constant-folding` optimization and must recurse.
 */
final class ConstantExpressionEvaluator
{
    /**
     * Node types a caller can hand to a backend as-is.
     *
     * `constant` and `static-constant-access` are in the list because every
     * caller already resolves those two itself; they are still resolved when
     * they appear as a leaf *inside* an expression.
     */
    private const DECLARATION_TYPES = [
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
        'array',
        'empty-array',
        'constant',
        'static-constant-access',
    ];

    /** Unary operators, reading `left` only. */
    private const UNARY = ['minus', 'plus', 'not', 'bitwise_not'];

    /** Binary operators, reading `left` and `right`. */
    private const BINARY = [
        'add',
        'sub',
        'mul',
        'div',
        'mod',
        'concat',
        'bitwise_and',
        'bitwise_or',
        'bitwise_xor',
        'bitwise_shiftleft',
        'bitwise_shiftright',
        'equals',
        'not-equals',
        'identical',
        'not-identical',
        'less',
        'greater',
        'less-equal',
        'greater-equal',
    ];

    /**
     * Whether $node has to be folded before a backend can emit it.
     */
    public static function needsFolding(array $node): bool
    {
        if (!in_array($node['type'], self::DECLARATION_TYPES, true)) {
            return true;
        }

        // An array is emittable only when every element is.
        if ('array' === $node['type']) {
            foreach ($node['left'] as $item) {
                if (isset($item['key']) && self::needsFolding($item['key'])) {
                    return true;
                }

                if (self::needsFolding($item['value'])) {
                    return true;
                }
            }
        }

        return false;
    }

    /**
     * Folds $node to a literal node. Nodes that need no folding are returned
     * untouched, which also makes repeated folding a no-op.
     *
     * @throws CompilerException when $node is not a compile-time constant
     */
    public function fold(array $node, CompilationContext $compilationContext): array
    {
        // `(expr)` parses to a single-child `list` node. Unwrap before
        // dispatching, so a parenthesised array still takes the array path.
        while ('list' === $node['type']) {
            $node = $node['left'];
        }

        if (isset($node['native'])) {
            return $this->alreadyNative($node, $compilationContext);
        }

        $native = $this->native($node, $compilationContext);
        if (null !== $native) {
            return $native;
        }

        // Always recursed into, so an element can still become native.
        if ('array' === $node['type']) {
            return $this->foldArray($node, $compilationContext);
        }

        if (!self::needsFolding($node)) {
            return $node;
        }

        return $this->toNode($this->evaluate($node, $compilationContext), $node);
    }

    /**
     * Reduces $node to a literal node, resolving the two leaf kinds
     * {@see fold()} deliberately passes through — a global or PHP `constant`
     * and a `static-constant-access` — including when either sits *inside* an
     * array literal.
     *
     * `fold()` leaves those alone because a caller resolves a lone one
     * itself. An attribute argument, an array class constant and a property
     * default the engine takes as a literal may be an array whose elements or
     * keys are `self::FOO`, `Foo::class` or `PHP_INT_MAX`, so the resolution
     * has to recurse here (#2825).
     *
     * PHP evaluates an attribute argument lazily, at reflection time, from a
     * stored constant AST. An extension has to hand the engine a zval at MINIT
     * instead, which is why the same expressions are reduced now and anything
     * unresolvable is a compile error rather than a deferred one.
     *
     * @throws CompilerException when $node is not a compile-time constant
     */
    public function reduce(array $node, CompilationContext $compilationContext): array
    {
        // `(expr)` parses to a single-child `list` node.
        while ('list' === $node['type']) {
            $node = $node['left'];
        }

        if (isset($node['native'])) {
            return $this->alreadyNative($node, $compilationContext);
        }

        $native = $this->native($node, $compilationContext);
        if (null !== $native) {
            return $native;
        }

        if ('array' === $node['type']) {
            foreach ($node['left'] as $index => $item) {
                if (isset($item['key'])) {
                    $node['left'][$index]['key'] = $this->reduce($item['key'], $compilationContext);
                }

                $node['left'][$index]['value'] = $this->reduce($item['value'], $compilationContext);
            }

            return $node;
        }

        if ('empty-array' === $node['type']) {
            return $node;
        }

        /**
         * A Zephir array constant (`self::LIST`) is taken in place, its own
         * elements resolved too. See #2825.
         */
        if ('static-constant-access' === $node['type']) {
            $array = (new StaticConstantAccess())->arrayConstantValue($node, $compilationContext);
            if (null !== $array) {
                return $this->reduce($array, $compilationContext);
            }
        }

        if ('constant' === $node['type'] || 'static-constant-access' === $node['type']) {
            return $this->toNode($this->leafValue($node, $compilationContext), $node);
        }

        return $this->fold($node, $compilationContext);
    }

    /**
     * Rebuilds $node as an `int` node whose `value` is a C expression, when it
     * reads a constant whose value depends on the PHP that compiles the C (an
     * engine macro, see {@see EngineConstants}). Returns null for any other
     * node, which then folds as usual.
     *
     * Folding such a node would freeze the value of the PHP running Zephir. The
     * node keeps two PHP spellings next to the C one: `source`, as written, for
     * a stub that carries the same `use` statements, and `qualified`, for an
     * arg_info default the engine evaluates without them. It also keeps the
     * `headers` its C needs, which the file being compiled includes.
     *
     * Only `|`, `&`, `^` and `~` may combine such a constant: PHP and C agree on
     * both their precedence and their result for any int, so the source
     * parentheses alone make every spelling correct.
     *
     * @return array{type: 'int', value: string, native: array{source: string, qualified: string, headers: list<string>}}|null
     *
     * @throws CompilerException
     *
     * @see https://github.com/zephir-lang/zephir/issues/2738
     */
    public function native(array $node, CompilationContext $compilationContext): ?array
    {
        $spelling = $this->nativeSpelling($node, $compilationContext);

        if (null === $spelling) {
            return null;
        }

        EngineConstants::addHeaders($spelling['headers'], $compilationContext);

        return [
            'type'   => 'int',
            'value'  => $spelling['c'],
            'native' => [
                'source'    => $spelling['source'],
                'qualified' => $spelling['qualified'],
                'headers'   => $spelling['headers'],
            ],
        ];
    }

    /**
     * A node {@see native()} already built, cached on its constant. That may
     * have happened while another file was compiled, so the file being
     * compiled asks for the headers again.
     */
    private function alreadyNative(array $node, CompilationContext $compilationContext): array
    {
        EngineConstants::addNodeHeaders($node, $compilationContext);

        return $node;
    }

    /**
     * @return array{c: string, source: string, qualified: string, headers: list<string>}|null
     *
     * @throws CompilerException
     */
    private function nativeSpelling(array $node, CompilationContext $compilationContext): ?array
    {
        switch ($node['type']) {
            case 'static-constant-access':
                $leaf = (new StaticConstantAccess())->resolveNative($node, $compilationContext);

                if (null === $leaf) {
                    return null;
                }

                return [
                    'c'         => $leaf['c'],
                    'source'    => $node['left']['value'] . '::' . $node['right']['value'],
                    'qualified' => $leaf['qualified'],
                    'headers'   => $leaf['headers'],
                ];

            case 'list':
                $inner = $this->nativeSpelling($node['left'], $compilationContext);

                return null === $inner ? null : [
                    'c'         => '(' . $inner['c'] . ')',
                    'source'    => '(' . $inner['source'] . ')',
                    'qualified' => '(' . $inner['qualified'] . ')',
                    'headers'   => $inner['headers'],
                ];

            case 'bitwise_not':
                $inner = $this->nativeSpelling($node['left'], $compilationContext);

                return null === $inner ? null : [
                    'c'         => '~' . $inner['c'],
                    'source'    => '~' . $inner['source'],
                    'qualified' => '~' . $inner['qualified'],
                    'headers'   => $inner['headers'],
                ];

            case 'bitwise_or':
            case 'bitwise_and':
            case 'bitwise_xor':
                $left  = $this->nativeSpelling($node['left'], $compilationContext);
                $right = $this->nativeSpelling($node['right'], $compilationContext);

                if (null === $left && null === $right) {
                    return null;
                }

                $left     ??= $this->literalSpelling($node['left'], $compilationContext);
                $right    ??= $this->literalSpelling($node['right'], $compilationContext);
                $operator = ['bitwise_or' => ' | ', 'bitwise_and' => ' & ', 'bitwise_xor' => ' ^ '][$node['type']];

                return [
                    'c'         => $left['c'] . $operator . $right['c'],
                    'source'    => $left['source'] . $operator . $right['source'],
                    'qualified' => $left['qualified'] . $operator . $right['qualified'],
                    'headers'   => array_values(array_unique([...$left['headers'], ...$right['headers']])),
                ];
        }

        if ('array' === $node['type'] || !$this->hasNativeLeaf($node, $compilationContext)) {
            return null;
        }

        // These only pick one of their operands, which may be such a constant.
        if ('coalesce' === $node['type']) {
            $left = $this->nativeSpelling($node['left'], $compilationContext);

            return $left ?? (
                null === $this->evaluateSilently($node['left'], $compilationContext)
                    ? $this->nativeSpelling($node['right'], $compilationContext)
                    : null
            );
        }

        if ('ternary' === $node['type'] && !$this->hasNativeLeaf($node['left'], $compilationContext)) {
            return $this->nativeSpelling(
                $this->evaluate($node['left'], $compilationContext) ? $node['right'] : $node['extra'],
                $compilationContext
            );
        }

        throw $this->versionDependent($node);
    }

    /**
     * Whether fold() has a C spelling for every version-dependent constant
     * below $node: each is used as it is, or only combined with bitwise
     * operators.
     *
     * @throws CompilerException
     */
    public function foldsNativeConstants(array $node, CompilationContext $compilationContext): bool
    {
        if (!$this->hasNativeLeaf($node, $compilationContext)) {
            return true;
        }

        if ('array' === $node['type']) {
            foreach ($node['left'] as $item) {
                if (
                    !$this->foldsNativeConstants($item['value'], $compilationContext)
                    || (isset($item['key']) && !$this->foldsNativeConstants($item['key'], $compilationContext))
                ) {
                    return false;
                }
            }

            return true;
        }

        return match ($node['type']) {
            'static-constant-access' => true,
            'list', 'bitwise_not'    => $this->foldsNativeConstants($node['left'], $compilationContext),
            'bitwise_or',
            'bitwise_and',
            'bitwise_xor'            => $this->foldsNativeConstants($node['left'], $compilationContext)
                && $this->foldsNativeConstants($node['right'], $compilationContext),
            default                  => false,
        };
    }

    private function versionDependent(array $node): CompilerException
    {
        return new CompilerException(
            'A PHP-version-dependent constant such as Attribute::TARGET_ALL can only be combined '
            . 'with |, &, ^ and ~ in a constant expression',
            $node
        );
    }

    /**
     * The same spelling in C and in PHP for an operand without a
     * version-dependent constant. A written integer is kept verbatim (a hex
     * literal reads the same in both), anything else is folded to an int.
     *
     * @return array{c: string, source: string, qualified: string, headers: list<string>}
     *
     * @throws CompilerException
     */
    private function literalSpelling(array $node, CompilationContext $compilationContext): array
    {
        if (in_array($node['type'], ['int', 'uint', 'long', 'ulong'], true)) {
            $value = (string) $node['value'];

            return ['c' => $value, 'source' => $value, 'qualified' => $value, 'headers' => []];
        }

        $value = $this->evaluate($node, $compilationContext);

        if (!is_int($value)) {
            throw new CompilerException(
                'A PHP-version-dependent constant such as Attribute::TARGET_ALL can only be combined with an int',
                $node
            );
        }

        return ['c' => (string) $value, 'source' => (string) $value, 'qualified' => (string) $value, 'headers' => []];
    }

    /**
     * Whether a version-dependent constant sits anywhere below $node.
     *
     * @throws CompilerException
     */
    private function hasNativeLeaf(array $node, CompilationContext $compilationContext): bool
    {
        if ('static-constant-access' === $node['type']) {
            return null !== (new StaticConstantAccess())->resolveNative($node, $compilationContext);
        }

        if ('array' === $node['type']) {
            foreach ($node['left'] as $item) {
                if (
                    $this->hasNativeLeaf($item['value'], $compilationContext)
                    || (isset($item['key']) && $this->hasNativeLeaf($item['key'], $compilationContext))
                ) {
                    return true;
                }
            }

            return false;
        }

        foreach (['left', 'right', 'extra'] as $operand) {
            if (
                isset($node[$operand]['type'])
                && $this->hasNativeLeaf($node[$operand], $compilationContext)
            ) {
                return true;
            }
        }

        return false;
    }

    /**
     * Rebuilds an array node with every key and value folded, preserving the
     * shape {@see \Zephir\Backend\Backend::declareArrayConstant()} expects.
     */
    private function foldArray(array $node, CompilationContext $compilationContext): array
    {
        foreach ($node['left'] as $index => $item) {
            if (isset($item['key'])) {
                $node['left'][$index]['key'] = $this->fold($item['key'], $compilationContext);
            }

            $node['left'][$index]['value'] = $this->fold($item['value'], $compilationContext);
        }

        return $node;
    }

    /**
     * Evaluates $node to a PHP value.
     *
     * @throws CompilerException
     */
    private function evaluate(array $node, CompilationContext $compilationContext): mixed
    {
        $type = $node['type'];

        // `(expr)` parses to a single-child `list` node.
        if ('list' === $type) {
            return $this->evaluate($node['left'], $compilationContext);
        }

        if (in_array($type, self::DECLARATION_TYPES, true)) {
            return $this->leafValue($node, $compilationContext);
        }

        // Short-circuiting operators must not evaluate the dead branch, so that
        // `true ? 1 : 1 / 0` folds instead of reporting a division by zero.
        switch ($type) {
            case 'and':
                return $this->evaluate($node['left'], $compilationContext)
                    && $this->evaluate($node['right'], $compilationContext);

            case 'or':
                return $this->evaluate($node['left'], $compilationContext)
                    || $this->evaluate($node['right'], $compilationContext);

            case 'ternary':
                return $this->evaluate($node['left'], $compilationContext)
                    ? $this->evaluate($node['right'], $compilationContext)
                    : $this->evaluate($node['extra'], $compilationContext);

            case 'short-ternary':
                $condition = $this->evaluate($node['left'], $compilationContext);

                return $condition ?: $this->evaluate($node['extra'], $compilationContext);

            case 'coalesce':
                return $this->evaluateSilently($node['left'], $compilationContext)
                    ?? $this->evaluate($node['right'], $compilationContext);

            case 'array-access':
                return $this->offsetValue($node, false, $compilationContext);

            case 'concat':
                // A char is a byte value everywhere else in Zephir, so
                // concatenating one would silently produce "9798".
                $this->rejectChar($node['left']);
                $this->rejectChar($node['right']);
                break;
        }

        if (!in_array($type, self::UNARY, true) && !in_array($type, self::BINARY, true)) {
            throw new CompilerException(
                sprintf('Expression of type "%s" is not a compile-time constant expression', $type),
                $node
            );
        }

        $left  = $this->evaluate($node['left'], $compilationContext);
        $right = in_array($type, self::BINARY, true)
            ? $this->evaluate($node['right'], $compilationContext)
            : null;

        if ((is_array($left) || is_array($right)) && !$this->takesArrays($type, $left, $right)) {
            throw new CompilerException(
                'An array cannot be used as an operand in a constant expression',
                $node
            );
        }

        try {
            return $this->apply($type, $left, $right);
        } catch (Throwable $e) {
            // PHP's own diagnostics for division by zero, a negative shift or
            // unsupported operand types are better than anything reworded here.
            throw new CompilerException(
                'Cannot evaluate constant expression: ' . $e->getMessage(),
                $node,
                0,
                $e
            );
        }
    }

    /**
     * Whether PHP's operator takes an array where one of the operands is one.
     */
    private function takesArrays(string $operator, mixed $left, mixed $right): bool
    {
        return match ($operator) {
            'not',
            'equals',
            'not-equals',
            'identical',
            'not-identical',
            'less',
            'greater',
            'less-equal',
            'greater-equal' => true,
            'add'           => is_array($left) && is_array($right),
            default         => false,
        };
    }

    /**
     * The left side of `??`: an offset that is missing, at any depth, is null.
     *
     * @throws CompilerException
     */
    private function evaluateSilently(array $node, CompilationContext $compilationContext): mixed
    {
        while ('list' === $node['type']) {
            $node = $node['left'];
        }

        return 'array-access' === $node['type']
            ? $this->offsetValue($node, true, $compilationContext)
            : $this->evaluate($node, $compilationContext);
    }

    /**
     * `array[offset]` or `string[offset]`. PHP warns about a missing offset
     * and yields null; a declaration reports it as a compile error unless the
     * read is silent.
     *
     * @throws CompilerException
     *
     * @see https://github.com/zephir-lang/zephir/issues/1824
     */
    private function offsetValue(array $node, bool $silent, CompilationContext $compilationContext): mixed
    {
        $container = $silent
            ? $this->evaluateSilently($node['left'], $compilationContext)
            : $this->evaluate($node['left'], $compilationContext);
        $offset    = $this->evaluate($node['right'], $compilationContext);

        if (is_array($offset)) {
            throw new CompilerException('An array cannot be used as an offset in a constant expression', $node);
        }

        if (is_array($container)) {
            $offset = match (true) {
                null === $offset                    => '',
                is_float($offset), is_bool($offset) => (int) $offset,
                default                             => $offset,
            };

            if (array_key_exists($offset, $container)) {
                return $container[$offset];
            }

            $missing = is_int($offset)
                ? 'Undefined array key ' . $offset
                : 'Undefined array key "' . $offset . '"';
        } elseif (is_string($container)) {
            if (!is_numeric($offset) || (int) $offset != $offset) {
                throw new CompilerException('Cannot read this string offset in a constant expression', $node);
            }

            $offset = (int) $offset;
            if ($offset >= -strlen($container) && $offset < strlen($container)) {
                return $container[$offset];
            }

            $missing = 'Uninitialized string offset ' . $offset;
        } else {
            $missing = 'Trying to access array offset on ' . get_debug_type($container);
        }

        if ($silent) {
            return null;
        }

        throw new CompilerException('Cannot evaluate constant expression: ' . $missing, $node);
    }

    private function apply(string $operator, mixed $left, mixed $right): mixed
    {
        return match ($operator) {
            'minus'              => -$left,
            'plus'               => +$left,
            'not'                => !$left,
            'bitwise_not'        => ~$left,
            'add'                => $left + $right,
            'sub'                => $left - $right,
            'mul'                => $left * $right,
            'div'                => $left / $right,
            'mod'                => $left % $right,
            'concat'             => $left . $right,
            'bitwise_and'        => $left & $right,
            'bitwise_or'         => $left | $right,
            'bitwise_xor'        => $left ^ $right,
            'bitwise_shiftleft'  => $left << $right,
            'bitwise_shiftright' => $left >> $right,
            'equals'             => $left == $right,
            'not-equals'         => $left != $right,
            'identical'          => $left === $right,
            'not-identical'      => $left !== $right,
            'less'               => $left < $right,
            'greater'            => $left > $right,
            'less-equal'         => $left <= $right,
            'greater-equal'      => $left >= $right,
        };
    }

    /**
     * Decodes a leaf node to a PHP value.
     *
     * @throws CompilerException
     */
    private function leafValue(array $node, CompilationContext $compilationContext): mixed
    {
        if (isset($node['native'])) {
            throw $this->versionDependent($node);
        }

        switch ($node['type']) {
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
                // Hexadecimal literals are kept verbatim by the parser. See #2014.
                return AbstractOperator::literalToNumber((string) $node['value']);

            case 'double':
            case 'float':
                return (float) $node['value'];

            case 'string':
            case 'istring':
                return Name::decodeSource((string) $node['value']);

            case 'char':
                return $this->charValue($node);

            case 'bool':
                return 'true' === $node['value'];

            case 'null':
                return null;

            case 'empty-array':
                return [];

            case 'array':
                return $this->arrayValue($node, $compilationContext);

            case 'constant':
                return $this->compiledValue(
                    (new Constants())->compile($node, $compilationContext),
                    $node
                );

            case 'static-constant-access':
                $access = new StaticConstantAccess();
                if (null !== $access->resolveNative($node, $compilationContext)) {
                    throw $this->versionDependent($node);
                }

                $array = $access->arrayConstantValue($node, $compilationContext);
                if (null !== $array) {
                    return $this->evaluate($array, $compilationContext);
                }

                /**
                 * A constant expression needs the literal even with
                 * `static-constant-class-folding` off. See #2711.
                 */
                $access->setAlwaysFold(true);

                return $this->compiledValue($access->compile($node, $compilationContext), $node);
        }

        throw new CompilerException(
            sprintf('Expression of type "%s" is not a compile-time constant expression', $node['type']),
            $node
        );
    }

    /**
     * @throws CompilerException
     */
    private function arrayValue(array $node, CompilationContext $compilationContext): array
    {
        $array = [];
        foreach ($node['left'] as $item) {
            $value = $this->evaluate($item['value'], $compilationContext);
            if (!isset($item['key'])) {
                $array[] = $value;
                continue;
            }

            $key = $this->evaluate($item['key'], $compilationContext);
            if (is_array($key)) {
                throw new CompilerException('An array cannot be used as an array key', $item['key']);
            }

            $array[is_float($key) ? (int) $key : $key ?? ''] = $value;
        }

        return $array;
    }

    /**
     * A char literal is its byte value, matching how a declared `char` behaves
     * everywhere else in Zephir (see #1629).
     *
     * @throws CompilerException
     */
    private function charValue(array $node): int
    {
        $value = (string) $node['value'];

        if (1 !== strlen($value)) {
            throw new CompilerException(
                sprintf('An escaped char literal (\'%s\') cannot be used in a constant expression', $value),
                $node
            );
        }

        return ord($value);
    }

    /**
     * @throws CompilerException
     */
    private function compiledValue(CompiledExpression $expression, array $node): mixed
    {
        $code = $expression->getCode();

        return match ($expression->getType()) {
            'int', 'uint', 'long', 'ulong' => AbstractOperator::literalToNumber((string) $code),
            'double', 'float'              => (float) $code,
            'string', 'istring'            => Name::decodeSource((string) $code),
            'char'                         => (string) $code,
            'bool', 'boolean'              => 'false' !== $code && false !== $code && '0' !== $code,
            'null'                         => null,
            default                        => throw new CompilerException(
                sprintf(
                    'Constant of type "%s" is not usable in a compile-time constant expression',
                    $expression->getType()
                ),
                $node
            ),
        };
    }

    /**
     * @throws CompilerException
     */
    private function rejectChar(array $node): void
    {
        if ('char' === $node['type']) {
            throw new CompilerException(
                'A char literal cannot be concatenated in a constant expression, '
                . 'because a char is a byte value; use a double-quoted string instead',
                $node
            );
        }
    }

    /**
     * Encodes a PHP value back as a literal node.
     *
     * @throws CompilerException
     */
    private function toNode(mixed $value, array $node): array
    {
        if (is_bool($value)) {
            return ['type' => 'bool', 'value' => $value ? 'true' : 'false'];
        }

        if (is_int($value)) {
            return ['type' => 'int', 'value' => (string) $value];
        }

        if (is_float($value)) {
            if (!is_finite($value)) {
                throw new CompilerException(
                    'Constant expression does not evaluate to a finite number',
                    $node
                );
            }

            // var_export() emits the shortest representation that round-trips,
            // and always keeps a decimal point so C reads it as a double.
            return ['type' => 'double', 'value' => var_export($value, true)];
        }

        if (is_string($value)) {
            return ['type' => 'string', 'value' => Name::encodeSource($value)];
        }

        if (null === $value) {
            return ['type' => 'null'];
        }

        if (is_array($value)) {
            return $this->arrayNode($value, $node);
        }

        throw new CompilerException(
            'Constant expression does not evaluate to a scalar value',
            $node
        );
    }

    /**
     * @throws CompilerException
     */
    private function arrayNode(array $array, array $node): array
    {
        if ([] === $array) {
            return ['type' => 'empty-array'];
        }

        $items  = [];
        $isList = array_keys($array) === range(0, count($array) - 1);
        foreach ($array as $key => $value) {
            $item = ['value' => $this->toNode($value, $node)];
            if (!$isList) {
                $item = ['key' => $this->toNode($key, $node)] + $item;
            }

            $items[] = $item;
        }

        return ['type' => 'array', 'left' => $items];
    }
}
