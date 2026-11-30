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

namespace Zephir\Code;

use Zephir\Class\Entry;
use Zephir\CompilationContext;

use function array_intersect;
use function array_values;
use function count;
use function implode;
use function sprintf;

/**
 * Emits the arg-info of a variadic parameter with the type it declares: one
 * builtin type, one class or several classes with builtin types.
 */
class VariadicArgInfo
{
    private const TYPE_CODES = [
        'int'      => 'IS_LONG',
        'uint'     => 'IS_LONG',
        'long'     => 'IS_LONG',
        'ulong'    => 'IS_LONG',
        'char'     => 'IS_LONG',
        'uchar'    => 'IS_LONG',
        'double'   => 'IS_DOUBLE',
        'bool'     => '_IS_BOOL',
        'boolean'  => '_IS_BOOL',
        'string'   => 'IS_STRING',
        'array'    => 'IS_ARRAY',
        'object'   => 'IS_OBJECT',
        'callable' => 'IS_CALLABLE',
    ];

    private const SPECIAL_MASKS = [
        'null'     => 'MAY_BE_NULL',
        'object'   => 'MAY_BE_OBJECT',
        'callable' => 'MAY_BE_CALLABLE',
    ];

    /**
     * @param array<string, string> $mayBe the mask bit of each builtin type
     */
    public function __construct(
        private Printer $codePrinter,
        private CompilationContext $compilationContext,
        private array $mayBe
    ) {
    }

    /**
     * Emits the arg-info entry of a variadic parameter.
     */
    public function emit(array $parameter): void
    {
        $classes  = [];
        $builtin  = [];
        $nullable = false;

        foreach ($this->getMembers($parameter) as $member) {
            if (isset($member['cast'])) {
                $classes[] = Entry::escape($this->compilationContext->getFullName($member['cast']['value']));
            } elseif ('null' === $member['data-type']) {
                $nullable = true;
            } else {
                $builtin[] = $member['data-type'];
            }
        }

        $reference = $parameter['reference'] ?? 0;

        if ([] === $classes) {
            $this->emitBuiltin($reference, $parameter['name'], $builtin, $nullable);

            return;
        }

        if (1 === count($classes) && [] === $builtin) {
            $this->emitLine(
                'ZEND_ARG_VARIADIC_OBJ_INFO(%d, %s, %s, %d)',
                $reference,
                $parameter['name'],
                $classes[0],
                (int) $nullable
            );

            return;
        }

        $this->emitClassMask($reference, $parameter['name'], implode('|', $classes), $this->getMask($builtin, $nullable));
    }

    /**
     * Emits a variadic parameter of several classes, or of classes and builtin
     * types. PHP 8.0 has no macro for it, so its entry is written out.
     */
    private function emitClassMask(int $reference, string $name, string $classes, string $mask): void
    {
        $this->codePrinter->output('#if PHP_VERSION_ID >= 80100');
        $this->emitLine('ZEND_ARG_VARIADIC_OBJ_TYPE_MASK(%d, %s, %s, %s)', $reference, $name, $classes, $mask);
        $this->codePrinter->output('#else');
        $this->emitLine(
            '{ "%s", ZEND_TYPE_INIT_CLASS_CONST_MASK("%s", %s | _ZEND_ARG_INFO_FLAGS(%d, 1)), NULL },',
            $name,
            $classes,
            $mask,
            $reference
        );
        $this->codePrinter->output('#endif');
    }

    /**
     * Emits a variadic parameter of several builtin types. No macro exists for
     * it, so its entry is written out, with the flags of the PHP version.
     */
    private function emitBuiltinMask(int $reference, string $name, string $mask): void
    {
        $this->codePrinter->output('#if PHP_VERSION_ID >= 80100');
        $this->emitLine(
            '{ "%s", ZEND_TYPE_INIT_MASK(%s | _ZEND_ARG_INFO_FLAGS(%d, 1, 0)), NULL },',
            $name,
            $mask,
            $reference
        );
        $this->codePrinter->output('#else');
        $this->emitLine(
            '{ "%s", ZEND_TYPE_INIT_MASK(%s | _ZEND_ARG_INFO_FLAGS(%d, 1)), NULL },',
            $name,
            $mask,
            $reference
        );
        $this->codePrinter->output('#endif');
    }

    /**
     * Emits a variadic parameter without a class: typed with one builtin type, with
     * a mask of several, or untyped when it has none or is `mixed`.
     *
     * @param list<string> $builtin
     */
    private function emitBuiltin(int $reference, string $name, array $builtin, bool $nullable): void
    {
        if (1 === count($builtin) && isset(self::TYPE_CODES[$builtin[0]])) {
            $this->emitLine(
                'ZEND_ARG_VARIADIC_TYPE_INFO(%d, %s, %s, %d)',
                $reference,
                $name,
                self::TYPE_CODES[$builtin[0]],
                (int) $nullable
            );

            return;
        }

        if ([] !== $builtin && [] === array_intersect($builtin, ['mixed', 'variable'])) {
            $this->emitBuiltinMask($reference, $name, $this->getMask($builtin, $nullable));

            return;
        }

        $this->emitLine('ZEND_ARG_VARIADIC_INFO(%d, %s)', $reference, $name);
    }

    /**
     * Returns the type members of the parameter: its union, its class or its builtin type.
     *
     * @return list<array>
     */
    private function getMembers(array $parameter): array
    {
        if (!empty($parameter['data-types'])) {
            return array_values($parameter['data-types']);
        }

        if (isset($parameter['cast'])) {
            return [['cast' => $parameter['cast']]];
        }

        return [['data-type' => $parameter['data-type'] ?? 'variable']];
    }

    /**
     * Returns the type mask of the builtin members and `null`.
     *
     * @param list<string> $builtin
     */
    private function getMask(array $builtin, bool $nullable): string
    {
        $bits = $nullable ? ['MAY_BE_NULL'] : [];

        foreach ($builtin as $type) {
            $bit = self::SPECIAL_MASKS[$type] ?? $this->mayBe[$type] ?? null;
            if (null !== $bit) {
                $bits[] = $bit;
            }
        }

        return [] === $bits ? '0' : implode('|', $bits);
    }

    /**
     * Prints one arg-info macro.
     */
    private function emitLine(string $format, mixed ...$arguments): void
    {
        $this->codePrinter->output("\t" . sprintf($format, ...$arguments));
    }
}
