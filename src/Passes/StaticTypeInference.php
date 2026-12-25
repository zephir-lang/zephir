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

namespace Zephir\Passes;

use Zephir\Detectors\ReferenceDetector;
use Zephir\StatementsBlock;

use function in_array;
use function is_string;

/**
 * This pass try to infer typing on dynamic variables so the compiler
 * can replace them by low level types automatically
 */
class StaticTypeInference
{
    private const BITWISE_ASSIGN_OPERATORS = [
        'bitwise-and-assign',
        'bitwise-or-assign',
        'bitwise-xor-assign',
        'bitwise-shiftleft-assign',
        'bitwise-shiftright-assign',
    ];

    protected array $infered   = [];
    protected array $variables = [];

    public function declareVariables(array $statement): void
    {
        foreach ($statement['variables'] as $variable) {
            if (isset($this->variables[$variable['variable']]) || !isset($variable['expr']['type'])) {
                continue;
            }

            $exprType = $variable['expr']['type'];
            if ('empty-array' === $exprType || 'array' === $exprType) {
                // Keep arrays explicitly typed as before.
                $this->markVariable($variable['variable'], 'array');
                continue;
            }

            /**
             * A declaration default value is an assignment, so infer its type with
             * the same routine `let` uses (see passLetStatement()). Peeking at the
             * raw AST node type instead marked the variable with a non-type (e.g.
             * `add`, `concat`, `mcall`, `closure`), which then crashed
             * Let\Variable::assign() with "Unknown type: ...".
             *
             * @see https://github.com/zephir-lang/zephir/issues/2394
             * @see https://github.com/zephir-lang/zephir/issues/2522
             */
            $type = $this->passExpression($variable['expr']);
            if (is_string($type)) {
                $this->markVariable($variable['variable'], $type);
            }
        }
    }

    /**
     * Asks the local context information whether a variable can be stored in the stack instead of the heap.
     *
     * @param string $variable
     *
     * @return bool
     */
    public function getInferedType($variable)
    {
        if (isset($this->variables[$variable])) {
            $type = $this->variables[$variable];
            if ('variable' != $type && 'undefined' != $type && 'string' != $type && 'istring' != $type && 'array' != $type && 'null' != $type && 'numeric' != $type) {
                // echo $variable, ' ', $type, PHP_EOL;
                return $type;
            }
        }

        return false;
    }

    /**
     * Marks a variable to mandatory be stored in the heap.
     *
     * @param string $variable
     * @param string $type
     */
    public function markVariable($variable, $type): void
    {
        if (isset($this->variables[$variable])) {
            $currentType = $this->variables[$variable];
            if ('undefined' == $currentType) {
                return;
            }
        } else {
            $this->variables[$variable] = $type;

            return;
        }

        switch ($currentType) {
            case 'numeric':
                switch ($type) {
                    case 'int':
                    case 'uint':
                    case 'long':
                    case 'ulong':
                    case 'double':
                        break;
                    default:
                        $this->variables[$variable] = 'undefined';
                        break;
                }
                break;

            case 'bool':
                switch ($type) {
                    case 'bool':
                    case 'numeric':
                        break;
                    default:
                        $this->variables[$variable] = 'undefined';
                        break;
                }
                break;

            case 'double':
                switch ($type) {
                    case 'double':
                    case 'numeric':
                        break;
                    default:
                        $this->variables[$variable] = 'undefined';
                        break;
                }
                break;

            case 'string':
                switch ($type) {
                    case 'string':
                        break;
                    default:
                        $this->variables[$variable] = 'undefined';
                        break;
                }
                break;

            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
            case 'char':
            case 'uchar':
                switch ($type) {
                    case 'int':
                    case 'uint':
                    case 'long':
                    case 'ulong':
                    case 'char':
                    case 'uchar':
                    case 'numeric':
                        break;
                    default:
                        $this->variables[$variable] = 'undefined';
                        break;
                }
                break;

            case 'null':
                if ('null' != $type) {
                    $this->variables[$variable] = 'undefined';
                }
                break;

            case 'variable':
            case 'array':
            case 'mixed':
                $this->variables[$variable] = 'undefined';
                break;

            default:
                // The current type is not one we can merge with; degrade the
                // variable to a dynamic one so it is not optimized away.
                $this->variables[$variable] = 'undefined';
                break;
        }
    }

    /**
     * Marks a variable to mandatory be stored in the heap if a type has not been defined for it.
     *
     * @param string $variable
     * @param string $type
     */
    public function markVariableIfUnknown($variable, $type): void
    {
        $this->variables[$variable] = $type;
        $this->infered[$variable]   = $type;
    }

    /**
     * Do the compilation pass.
     *
     * @param StatementsBlock $block
     */
    public function pass(StatementsBlock $block): void
    {
        $this->passStatementBlock($block->getStatements());
    }

    public function passArray(array $expression): void
    {
        foreach ($expression['left'] as $item) {
            $this->passExpression($item['value']);
        }
    }

    public function passCall(array $expression): void
    {
        if (isset($expression['parameters'])) {
            foreach ($expression['parameters'] as $parameter) {
                $this->passExpression($parameter['parameter']);
            }
        }
    }

    public function passExpression(array $expression)
    {
        switch ($expression['type']) {
            case 'bool':
            case 'double':
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
            case 'null':
            case 'char':
            case 'uchar':
            case 'string':
            case 'istring':
                return $expression['type'];

            case 'closure':
            case 'closure-arrow':
            case 'static-constant-access':
            case 'irange':
            case 'erange':
            case 'empty-array':
            case 'clone':
            case 'require':
            case 'require_once':
                return 'variable';

            case 'reference':
                if ('variable' == $expression['left']['type']) {
                    $this->markVariable($expression['left']['value'], 'variable');
                } else {
                    $this->passExpression($expression['left']);
                }

                return 'variable';

            /**
             * PHP's `/` is a float when an operand is one, and an int or a
             * float otherwise, depending on whether the quotient is exact.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2675
             */
            case 'div':
                $left    = $this->passExpression($expression['left']);
                $right   = $this->passExpression($expression['right']);
                $numeric = ['int', 'uint', 'long', 'ulong', 'bool', 'double'];
                if (
                    in_array($left, $numeric, true) &&
                    in_array($right, $numeric, true) &&
                    ('double' === $left || 'double' === $right)
                ) {
                    return 'double';
                }

                return 'variable';

            case 'sub':
            case 'add':
            case 'mul':
                $left  = $this->passExpression($expression['left']);
                $right = $this->passExpression($expression['right']);
                // PHP's `+ - *` read a bool as the integer 0 or 1 (#2677)
                $left  = 'bool' === $left ? 'int' : $left;
                $right = 'bool' === $right ? 'int' : $right;
                if ('int' == $left && 'int' == $right) {
                    return 'int';
                }
                if ('uint' == $left && 'uint' == $right) {
                    return 'uint';
                }
                if ('long' == $left && 'long' == $right) {
                    return 'long';
                }
                if ('double' == $left && 'double' == $right) {
                    return 'double';
                }
                if ('double' == $left && 'int' == $right) {
                    return 'double';
                }
                if ('double' == $left && 'long' == $right) {
                    return 'double';
                }
                if ('int' == $left && 'double' == $right) {
                    return 'double';
                }
                if ($left == $right) {
                    return $left;
                }

                return 'numeric';

            /**
             * PHP's `%` and bitwise operators are an int for numeric or bool
             * operands; any other operand reaches PHP's own operator, which
             * can throw or return a string or an object.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2676
             * @see https://github.com/zephir-lang/zephir/issues/2753
             */
            case 'mod':
            case 'bitwise_and':
            case 'bitwise_or':
            case 'bitwise_xor':
            case 'bitwise_shiftleft':
            case 'bitwise_shiftright':
                $left    = $this->passExpression($expression['left']);
                $right   = $this->passExpression($expression['right']);
                $numeric = ['int', 'uint', 'long', 'ulong', 'bool', 'double'];
                if (!in_array($left, $numeric, true) || !in_array($right, $numeric, true)) {
                    return 'variable';
                }
                if ('long' == $left && 'long' == $right) {
                    return 'long';
                }
                if ('ulong' == $left && 'ulong' == $right) {
                    return 'ulong';
                }

                return 'int';


            case 'concat':
                return 'string';

            case 'and':
            case 'or':
            case 'equals':
            case 'identical':
            case 'not-identical':
            case 'not-equals':
            case 'less':
            case 'greater':
            case 'greater-equal':
            case 'less-equal':
                return 'bool';

            case 'typeof':
                $this->passExpression($expression['left']);

                return 'string';

            case 'minus':
                $this->passExpression($expression['left']);

                return 'variable';

            /**
             * `~` is an int for a number; anything else reaches
             * bitwise_not_function(), which can throw or return a string or
             * an object.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2753
             */
            case 'bitwise_not':
                $left = $this->passExpression($expression['left']);

                return in_array($left, ['int', 'uint', 'long', 'ulong', 'double'], true) ? 'int' : 'variable';

            case 'not':
            case 'isset':
            case 'empty':
            case 'instanceof':
            case 'likely':
            case 'unlikely':
                $this->passExpression($expression['left']);

                return 'bool';

            case 'mcall':
            case 'fcall':
            case 'scall':
                $this->passCall($expression);

                return 'undefined';

            case 'array':
                $this->passArray($expression);

                return 'variable';

            case 'new':
            case 'new-type':
                $this->passNew($expression);

                return 'undefined';

            case 'property-access':
            case 'property-dynamic-access':
            case 'property-string-access':
            case 'array-access':
            case 'static-property-access':
                $this->passExpression($expression['left']);

                return 'undefined';

            case 'fetch':
                $this->markVariable($expression['left']['value'], 'variable');
                $this->passExpression($expression['right']);

                return 'bool';

            case 'list':
                return $this->passExpression($expression['left']);

            case 'cast':
                return $expression['left'];

            case 'type-hint':
                return $this->passExpression($expression['right']);

            case 'variable':
                if (isset($this->infered[$expression['value']])) {
                    return $this->infered[$expression['value']];
                }

                return null;

            case 'constant':
                return null;

            case 'coalesce':
                $this->passExpression($expression['left']);
                $this->passExpression($expression['right']);

                return 'undefined';

            case 'ternary':
                $this->passExpression($expression['left']);
                $this->passExpression($expression['right']);
                $this->passExpression($expression['extra']);

                return 'undefined';

            case 'short-ternary':
                $this->passExpression($expression['left']);
                $this->passExpression($expression['extra']);

                return 'undefined';

            default:
                // Unknown expression node: do not infer a type for it.
                return null;
        }
    }

    public function passLetStatement(array $statement): void
    {
        foreach ($statement['assignments'] as $assignment) {
            switch ($assignment['assign-type']) {
                case 'variable':
                    $type = $this->passExpression($assignment['expr']);
                    /**
                     * `x /= n` can turn an int into a float and `x %= n` keeps
                     * what `x` held, not the type of `n`, so `x` must stay a zval.
                     *
                     * So does `x ??= n`, which keeps any `x` but null.
                     *
                     * @see https://github.com/zephir-lang/zephir/issues/2675
                     * @see https://github.com/zephir-lang/zephir/issues/2676
                     */
                    if (in_array($assignment['operator'] ?? null, ['div-assign', 'mod-assign', 'coalesce-assign'], true)) {
                        $type = 'variable';
                    }
                    /**
                     * `x |= n` and the other bitwise assignments leave an int
                     * in `x` for a number or a bool `n`, and whatever PHP's
                     * operator returns for anything else.
                     *
                     * @see https://github.com/zephir-lang/zephir/issues/2753
                     */
                    if (in_array($assignment['operator'] ?? null, self::BITWISE_ASSIGN_OPERATORS, true)) {
                        $type = in_array($type, ['int', 'uint', 'long', 'ulong', 'bool', 'double'], true)
                            ? 'int'
                            : 'variable';
                    }
                    if (is_string($type)) {
                        $this->markVariable($assignment['variable'], $type);
                    }
                    break;

                case 'object-property':
                case 'array-index':
                case 'object-property-array-index':
                case 'object-property-append':
                case 'static-property-access':
                case 'variable-append':
                    $this->markVariable($assignment['variable'], 'variable');
                    break;

                /**
                 * Every slot of a destructuring assignment receives a zval
                 * fetched from the source array.
                 *
                 * @see https://github.com/zephir-lang/zephir/issues/2496
                 */
                case 'destructure':
                    foreach ($assignment['variables'] as $slot) {
                        if (null !== $slot) {
                            $this->markVariable($slot['value'], 'variable');
                        }
                    }
                    break;

                default:
                    // echo $assignment['assign-type'];
            }
        }
    }

    public function passNew(array $expression): void
    {
        if (isset($expression['parameters'])) {
            foreach ($expression['parameters'] as $parameter) {
                $this->passExpression($parameter['parameter']);
            }
        }
    }

    public function passStatementBlock(array $statements): void
    {
        foreach ($statements as $statement) {
            switch ($statement['type']) {
                case 'let':
                    $this->passLetStatement($statement);
                    break;

                case 'echo':
                    if (isset($statement['expressions'])) {
                        foreach ($statement['expressions'] as $expr) {
                            $this->passExpression($expr);
                        }
                    }
                    break;

                case 'declare':
                    $this->declareVariables($statement);
                    break;

                case 'static':
                    foreach ($statement['variables'] as $variable) {
                        /** It holds what an earlier call left in it, of any type. */
                        $this->markVariable($variable['variable'], 'undefined');
                        if (isset($variable['expr'])) {
                            $this->passExpression($variable['expr']);
                        }
                    }
                    break;

                case 'if':
                    if (isset($statement['expr'])) {
                        $this->passExpression($statement['expr']);
                    }
                    if (isset($statement['statements'])) {
                        $this->passStatementBlock($statement['statements']);
                    }
                    if (isset($statement['else_statements'])) {
                        $this->passStatementBlock($statement['else_statements']);
                    }
                    break;

                case 'switch':
                    if (isset($statement['expr'])) {
                        $this->passExpression($statement['expr']);
                    }
                    if (isset($statement['clauses'])) {
                        foreach ($statement['clauses'] as $clause) {
                            if (isset($clause['expr'])) {
                                $this->passExpression($clause['expr']);
                            }
                            if (isset($clause['statements'])) {
                                $this->passStatementBlock($clause['statements']);
                            }
                        }
                    }
                    break;

                case 'while':
                case 'do-while':
                    if (isset($statement['expr'])) {
                        $this->passExpression($statement['expr']);
                    }
                    if (isset($statement['statements'])) {
                        $this->passStatementBlock($statement['statements']);
                    }
                    break;

                case 'for':
                    if (isset($statement['expr'])) {
                        $this->passExpression(ReferenceDetector::loopSource($statement));
                    }
                    if (isset($statement['value'])) {
                        $this->markVariableIfUnknown($statement['value'], 'undefined');
                    }
                    if (isset($statement['key'])) {
                        $this->markVariableIfUnknown($statement['key'], 'undefined');
                    }
                    if (isset($statement['statements'])) {
                        $this->passStatementBlock($statement['statements']);
                    }
                    break;

                case 'throw':
                case 'return':
                    if (isset($statement['expr'])) {
                        $this->passExpression($statement['expr']);
                    }
                    break;

                case 'yield':
                    if (isset($statement['expr'])) {
                        $this->passExpression($statement['expr']);
                    }
                    if (isset($statement['key'])) {
                        $this->passExpression($statement['key']);
                    }
                    if (isset($statement['value'])) {
                        $this->passExpression($statement['value']);
                    }
                    break;

                case 'loop':
                    if (isset($statement['statements'])) {
                        $this->passStatementBlock($statement['statements']);
                    }
                    break;

                case 'try-catch':
                    if (isset($statement['statements'])) {
                        $this->passStatementBlock($statement['statements']);
                    }
                    foreach ($statement['catches'] ?? [] as $catch) {
                        if (isset($catch['variable'])) {
                            $this->markVariable($catch['variable']['value'], 'undefined');
                        }
                        if (isset($catch['statements'])) {
                            $this->passStatementBlock($catch['statements']);
                        }
                    }
                    break;

                case 'fetch':
                    $this->passExpression($statement['expr']);
                    break;

                case 'mcall':
                case 'scall':
                case 'fcall':
                case 'require':
                case 'require_once':
                    $this->passCall($statement['expr']);
                    break;

                case 'break':
                case 'continue':
                case 'unset':
                case 'cblock':
                case 'comment':
                    // empty statement != empty operator
                case 'empty':
                    break;

                default:
                    echo 'SSTI=', $statement['type'];
            }
        }
    }

    /**
     * Process the found infered types and schedule a new pass.
     *
     * @return bool
     */
    public function reduce(): bool
    {
        $pass = false;
        foreach ($this->variables as $variable => $type) {
            if ('variable' == $type || 'string' == $type || 'istring' == $type || 'array' == $type || 'null' == $type || 'numeric' == $type) {
                unset($this->variables[$variable]);
            } else {
                $pass                     = true;
                $this->infered[$variable] = $type;
            }
        }

        return $pass;
    }
}
