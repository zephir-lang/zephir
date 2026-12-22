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

namespace Zephir\Operators\Other;

use ReflectionException;
use Zephir\Class\Entry;
use Zephir\CompilationContext;
use Zephir\CompiledExpression;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression;
use Zephir\LiteralCompiledExpression;
use Zephir\Name;
use Zephir\Operators\AbstractOperator;

use function implode;
use function in_array;
use function ltrim;
use function preg_match;
use function sprintf;
use function strtolower;
use function substr;

/**
 * `x instanceof C`, as PHP evaluates it: first the class (ZEND_FETCH_CLASS),
 * which only throws when C is a value that cannot name a class, then the
 * check (ZEND_INSTANCEOF), which is false for a value that is not an object
 * and for a class that is not loaded.
 *
 * @see https://github.com/zephir-lang/zephir/issues/822
 */
class InstanceOfOperator extends AbstractOperator
{
    private const KEYWORDS = ['self', 'static', 'parent'];

    private const NATIVE_TYPES = ['bool', 'int', 'uint', 'long', 'ulong', 'double', 'char', 'uchar'];

    /**
     * @throws Exception
     * @throws ReflectionException
     */
    public function compile($expression, CompilationContext $context): CompiledExpression
    {
        $left = (new Expression($expression['left']))->compile($context);

        /**
         * PHP leaves the right operand of a literal out.
         */
        if ($left instanceof LiteralCompiledExpression) {
            return new CompiledExpression('bool', 'false', $expression);
        }

        $context->headersManager->add('kernel/object');

        $object = $this->resolveObject($left, $expression, $context);
        [$function, $class] = $this->resolveClass($expression, $context);

        if (null !== $object) {
            return new CompiledExpression(
                'bool',
                $function . '(' . implode(', ', [$object, ...$class]) . ')',
                $expression
            );
        }

        /**
         * A native value is never an object, but computing it can still warn
         * or throw.
         */
        if (in_array($left->getType(), self::NATIVE_TYPES, true)) {
            return new CompiledExpression('bool', '((void) (' . $left->getBooleanCode() . '), 0)', $expression);
        }

        return new CompiledExpression('bool', 'false', $expression);
    }

    /**
     * The C code of the left operand, or null when its type can never hold an
     * object.
     */
    private function resolveObject(
        CompiledExpression $left,
        array $expression,
        CompilationContext $context
    ): ?string {
        if ('variable' !== $left->getType()) {
            return null;
        }

        $variable = $context->symbolTable->getVariableForRead($left->getCode(), $context, $expression);
        $code     = $context->backend->getVariableCode($variable);

        return $variable->isVariable() || $variable->isMixed() ? $code : null;
    }

    /**
     * The kernel function that checks the class of the right operand, and the
     * arguments that name the class.
     *
     * @return array{string, list<string>}
     *
     * @throws Exception
     * @throws ReflectionException
     */
    private function resolveClass(array $expression, CompilationContext $context): array
    {
        /**
         * PHP reads a name on the right of `instanceof` as a class name, never
         * as a constant, and an all-caps one such as `PDO` lexes as a constant.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2824
         */
        $right = $expression['right'];
        if ('constant' === $right['type']) {
            $right['type'] = 'variable';
        }

        $resolved = (new Expression($right))->compile($context);

        switch ($resolved->getType()) {
            case 'string':
            case 'istring':
                return $this->resolveStringClass((string) $resolved->getCode(), $expression, $context);

            case 'variable':
                $name = $resolved->getCode();
                if ($context->symbolTable->hasVariable($name)) {
                    return $this->resolveRunTimeClass($name, $expression, $context);
                }

                if (in_array($name, self::KEYWORDS, true)) {
                    return $this->resolveKeyword($name, $expression, $context);
                }

                return $this->resolveNamedClass($context->getFullName($name), $context);

            default:
                throw $this->notAClass($expression);
        }
    }

    /**
     * A string known at compile time is a full name, as in PHP's
     * `x instanceof ("Foo\Bar")`.
     *
     * @return array{string, list<string>}
     */
    private function resolveStringClass(string $source, array $expression, CompilationContext $context): array
    {
        $name = Name::decodeSource($source);
        if ('' !== $name && '\\' === $name[0]) {
            $name = substr($name, 1);
        }

        if (in_array(strtolower($name), self::KEYWORDS, true)) {
            throw new CompilerException(sprintf("'\\%s' is an invalid class name", $name), $expression);
        }

        /**
         * Text that cannot be the name of a class names none that is loaded.
         */
        if (1 !== preg_match('/^[a-zA-Z0-9_\x80-\xff\\\\]+$/D', $name)) {
            return ['zephir_instance_of_ev', ['NULL']];
        }

        return $this->resolveNamedClass($name, $context);
    }

    /**
     * A variable holds the class as an object or as a string. `this` and a
     * `string` always do; any other value throws, which has to stop the code
     * that follows.
     *
     * @return array{string, list<string>}
     */
    private function resolveRunTimeClass(string $name, array $expression, CompilationContext $context): array
    {
        $variable = $context->symbolTable->getVariableForRead($name, $context, $expression);
        if ($variable->isNotVariableAndMixedAndString()) {
            throw $this->notAClass($expression);
        }

        $fetch = 'zephir_fetch_class_no_autoload(' . $context->backend->getVariableCode($variable) . ')';
        if ('this' === $name || $variable->isString()) {
            return ['zephir_instance_of_ev', [$fetch]];
        }

        $classEntry = $context->symbolTable->addTemp('zend_class_entry', $context)->getName();
        $context->codePrinter->output($classEntry . ' = ' . $fetch . ';');
        $context->emitExceptionCheck();

        return ['zephir_instance_of_ev', [$classEntry]];
    }

    /**
     * @return array{string, list<string>}
     *
     * @throws Exception
     */
    private function resolveKeyword(string $keyword, array $expression, CompilationContext $context): array
    {
        if (null === $context->classScope($keyword, $expression)) {
            return ['zephir_instance_of_ev', ['NULL']];
        }

        if ('static' === $keyword) {
            return ['zephir_instance_of_ev', [$context->lateStaticClassEntry()]];
        }

        if ('parent' === $keyword) {
            return $this->resolveNamedClass(ltrim($context->parentClassName($expression), '\\'), $context);
        }

        /**
         * In a trait it is the class that uses the trait.
         */
        if ($context->selfIsResolvedAtRunTime()) {
            $context->headersManager->add('kernel/fcall');

            return ['zephir_instance_of_ev', ['zephir_get_calling_scope()']];
        }

        return $this->resolveNamedClass($context->lexicalClassDefinition()->getCompleteName(), $context);
    }

    /**
     * A class of the extension has its class entry in C. Any other class is
     * looked up by its name when the code runs.
     *
     * @return array{string, list<string>}
     *
     * @throws Exception
     */
    private function resolveNamedClass(string $className, CompilationContext $context): array
    {
        if ('Traversable' === $className) {
            return ['zephir_zval_is_traversable', []];
        }

        if ($context->compiler->isClass($className) || $context->compiler->isInterface($className)) {
            $classEntry = $context->compiler->getClassDefinition($className)->getClassEntry($context);

            return ['zephir_instance_of_ev', [$classEntry]];
        }

        return ['zephir_is_instance_of', ['SL("' . Entry::escape($className) . '")']];
    }

    private function notAClass(array $expression): CompilerException
    {
        return new CompilerException('Class name must be a valid object or a string', $expression);
    }
}
