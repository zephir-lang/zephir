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

use ReflectionException;
use ReflectionFunction;
use Zephir\Branch;
use Zephir\BranchManager;
use Zephir\Cache\Manager;
use Zephir\Call;
use Zephir\Class\Attribute;
use Zephir\Class\Definition\Definition;
use Zephir\Class\Definition\GeneratorTransformer;
use Zephir\Class\Entry as ClassEntry;
use Zephir\Code\Printer;
use Zephir\CompilationContext;
use Zephir\Detectors\ReferenceDetector;
use Zephir\Detectors\StaticVariableDetector;
use Zephir\Detectors\WriteDetector;
use Zephir\Detectors\YieldDetector;
use Zephir\Documentation\Docblock;
use Zephir\Documentation\DocblockParser;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Expression;
use Zephir\Expression\Closure;
use Zephir\Expression\EngineConstants;
use Zephir\KnownCallee;
use Zephir\Name;
use Zephir\Passes\CallGathererPass;
use Zephir\Passes\DefiniteAssignmentPass;
use Zephir\Passes\LocalContextPass;
use Zephir\Passes\NativeArrayPass;
use Zephir\Passes\StaticTypeInference;
use Zephir\Statements\ReturnStatement;
use Zephir\StatementsBlock;
use Zephir\SymbolTable;
use Zephir\Types\Types;
use Zephir\Variable\Variable;

use function array_column;
use function array_diff;
use function array_filter;
use function array_key_exists;
use function array_keys;
use function array_search;
use function array_unique;
use function array_values;
use function count;
use function implode;
use function in_array;
use function is_array;
use function is_object;
use function is_string;
use function json_decode;
use function json_encode;
use function ltrim;
use function preg_replace;
use function sprintf;
use function str_replace;
use function strtolower;

use const PHP_EOL;

/**
 * Represents a class method
 */
class Method
{
    /**
     * Control runs off the end of the statement list and carries on after it.
     */
    private const OUTCOME_FALLS = 'falls';
    /**
     * Control leaves the enclosing `switch`/loop without leaving the method
     * (a `break` or a `continue`).
     */
    private const OUTCOME_JUMPS = 'jumps';
    /**
     * Control leaves the method through a `return`.
     */
    private const OUTCOME_RETURNS = 'returns';
    /**
     * Control leaves the method through a `throw`. Distinct from
     * OUTCOME_RETURNS because a `try` without `catch` clauses clears the
     * exception, so a throw inside one does not leave the method after all.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2716
     */
    private const OUTCOME_THROWS = 'throws';
    /**
     * Statement types that loop, and so can capture a `break`/`continue`.
     */
    private const LOOP_TYPES = ['while', 'do-while', 'for', 'loop'];

    private ?array $attributes = null;

    /**
     * Whether this is the C copy `internal-call-transformation` makes of a
     * method. Its call sites check every argument's type first (#2791).
     */
    private bool $isTwin = false;

    public bool $optimizable = true;

    /**
     * Call Gatherer Pass.
     */
    protected ?CallGathererPass $callGathererPass = null;

    /**
     * The context preCompile() ran in, kept for the code generated outside
     * the method body (arginfo, attributes).
     */
    protected ?CompilationContext $preCompilationContext = null;

    /**
     * Whether the method is abstract or not.
     */
    protected bool $isAbstract = false;
    /**
     * Whether the method is bundled with PHP or not.
     */
    protected bool $isBundled = false;
    /**
     * Whether the method is final or not.
     */
    protected bool $isFinal = false;
    /**
     * Whether the method is an initializer or not.
     */
    protected bool $isInitializer = false;
    /**
     * Whether the method is internal or not.
     */
    protected bool $isInternal = false;
    /**
     * Whether the method is public or not.
     */
    protected bool $isPublic = true;

    /**
     * Whether the method is static or not.
     */
    protected bool              $isStatic     = false;
    protected ?DefiniteAssignmentPass $definiteAssignment = null;
    protected ?LocalContextPass       $localContext       = null;
    protected ?NativeArrayPass        $nativeArray        = null;
    /**
     * Maps a Zephir return-type name to its Zend `MAY_BE_*` type-mask bit.
     *
     * Used both to decide whether a union return type can be expressed as an
     * arginfo type mask (see areReturnTypesCompatible()) and to build that
     * mask (see ArgInfoDefinition). Only non-null, non-class scalar types live
     * here; `null` and class/object types are handled separately.
     */
    protected array $mayBeArgTypes = [
        'int'    => 'MAY_BE_LONG',
        'uint'   => 'MAY_BE_LONG',
        'long'   => 'MAY_BE_LONG',
        'ulong'  => 'MAY_BE_LONG',
        'char'   => 'MAY_BE_LONG',
        'uchar'  => 'MAY_BE_LONG',
        'double' => 'MAY_BE_DOUBLE',
        'bool'   => 'MAY_BE_BOOL',
        'false'  => 'MAY_BE_FALSE',
        'string' => 'MAY_BE_STRING',
        'array'  => 'MAY_BE_ARRAY',
    ];
    /**
     * Whether the variable is mixed.
     *
     * Only for PHP >= 8.0
     */
    protected bool      $mixed          = false;
    protected ?Docblock $parsedDocblock = null;
    /**
     * Class type hints returned by the method.
     */
    protected array $returnClassTypes = [];
    /**
     * Types returned by the method.
     */
    protected array $returnTypes = [];
    /**
     * Raw-types returned by the method.
     */
    protected ?array $returnTypesRaw  = null;
    /**
     * Carrier property holding the enclosing object of a capturing closure.
     *
     * A capturing closure spends its only per-instance slot - the bound
     * `$this` - on the capture carrier, so the enclosing object travels as one
     * more capture. `$` cannot appear in a Zephir identifier, so no user
     * capture can collide with this name.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2652
     */
    public const CLOSURE_BOUND_THIS = '__$zephir_this';

    /**
     * Suffix of the C local a by-reference captured parameter keeps its native
     * shape under.
     *
     * The parameter's own name becomes a `zend_reference` shared with the
     * closure, so arg-info, the `ZEND_PARSE_PARAMETERS` block, the fetch, the
     * type coercion and the default value all keep working against this shadow
     * and the reference is seeded from it once they are done.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2668
     */
    private const BYREF_SHADOW_SUFFIX = Parameters::BYREF_SHADOW_SUFFIX;

    /**
     * Closure `use (...)` captures, keyed by name.
     */
    protected array  $staticVariables = [];
    /**
     * The static variables the body declares, `static n = 0;`, by name and in
     * order. Null until they are asked for.
     *
     * @see https://github.com/zephir-lang/zephir/issues/941
     */
    private ?array   $ownStaticVariables = null;
    /**
     * Parameters a closure in this method's body captures by reference, keyed
     * by name. Those are the ones that get a shadow.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2668
     */
    private array    $byRefParameters = [];
    /**
     * Captures read off the carrier with a ZVAL_COPY, keyed by name. They are
     * the ones the memory frame has to release again.
     */
    private array    $capturesToRelease = [];
    /**
     * By-value captures of a native scalar type, keyed by name. Reading one
     * takes no reference, but the body can overwrite it with a string or an
     * array, so whenever the closure has a memory frame anyway the frame
     * releases them as well.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2736
     */
    private array    $scalarCaptures = [];
    /**
     * By-value captures the body takes a reference to, keyed by name.
     */
    private array    $referencedCaptures = [];
    /**
     * The locals bound to a reference, see referencedNames(). Null until they
     * are asked for.
     *
     * @var null|list<string>
     */
    private ?array   $referencedNames = null;
    /**
     * The declared types of the locals and parameters, by name. Null until
     * they are asked for.
     *
     * @var null|array<string, string>
     */
    private ?array   $declaredLocalTypes = null;
    /**
     * Static Type Inference Pass.
     */
    protected ?StaticTypeInference $typeInference = null;
    /**
     * Whether the variable is void.
     */
    protected bool $void = false;

    /**
     * Cached generator-detection result. Populated lazily by isGenerator().
     */
    protected ?bool $isGenerator = null;

    /**
     * Generator split roles (issue #1849). A generator method is split by
     * GeneratorTransformer into a visible "creator" (returns the kernel
     * <Ns>\Generator object) and a hidden internal "step" method holding the
     * original body compiled as a resumable state machine.
     */
    protected ?Method $generatorStep    = null;
    protected ?Method $generatorCreator = null;
    /**
     * Number of yield suspension points allocated while compiling a step body.
     */
    protected int $yieldPoints = 0;

    /**
     * The method name as written in the .zep source.
     *
     * The compiler emits copies of a method under a mangled name — the
     * `internal-call-transformation` twin (`<name>_zephir_internal_call`) and a
     * generator's step (`zephir_gen_step_<name>`). Those copies are compiled as
     * methods in their own right, so anything user-visible that reads the
     * method name — `__FUNCTION__`, `__METHOD__`, compile diagnostics — must
     * read the declared name instead of the mangled one.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2643
     */
    protected ?string $declaredName = null;

    public function __construct(
        protected ?Definition $classDefinition = null,
        protected array $visibility = [],
        protected string $name = '',
        protected ?Parameters $parameters = null,
        protected ?StatementsBlock $statements = null,
        protected ?string $docblock = null,
        ?array $returnType = null,
        protected ?array $expression = [],
        array $staticVariables = [],
    ) {
        $this->staticVariables = $staticVariables;

        $this->checkVisibility($visibility, $name, $expression);
        $this->setReturnTypes($returnType);

        if ($this->returnsReference()) {
            if ($this->isInternal()) {
                throw new CompilerException(
                    "The internal method '" . $name . "' cannot return by reference (#609)",
                    $expression
                );
            }

            if (null !== $statements) {
                $this->statements = new StatementsBlock(
                    ReturnStatement::byReference($statements->getStatements())
                );
            }
        }
    }

    /**
     * Whether it is a `function &name()`, whose result refers to what it
     * returns.
     *
     * @see https://github.com/zephir-lang/zephir/issues/609
     */
    public function returnsReference(): bool
    {
        return !empty($this->expression['reference']);
    }

    /**
     * Checks whether at least one return type hint is bool compatible.
     */
    public function areReturnTypesBoolCompatible(): bool
    {
        return isset($this->returnTypes['bool']);
    }

    /**
     * Checks if the method's return type(s) can be expressed in arginfo.
     *
     * A return type is renderable when every declared member is something the
     * engine can describe: `void`, `null`, `mixed`, a class/object, or a scalar
     * that has a `MAY_BE_*` mask bit. Any other member (e.g. `variable`,
     * `callable`, `resource`) makes the whole return type undeterminable, so we
     * emit no return-type arginfo at all. Unions of renderable members — of any
     * arity, scalar and/or class — are fully supported and enforced by PHP,
     * just like a hand-written union return type.
     */
    public function areReturnTypesCompatible(): bool
    {
        if ($this->isVoid()) {
            return true;
        }

        foreach (array_keys($this->returnTypes) as $type) {
            if (in_array($type, ['object', 'null', 'mixed'], true)) {
                continue;
            }

            if (!isset($this->mayBeArgTypes[$type])) {
                return false;
            }
        }

        return true;
    }

    /**
     * Checks whether at least one return type hint is double compatible.
     */
    public function areReturnTypesDoubleCompatible(): bool
    {
        return isset($this->returnTypes['double']);
    }

    /**
     * Checks whether at least one return type hint is false compatible.
     */
    public function areReturnTypesFalseCompatible(): bool
    {
        return isset($this->returnTypes['false']);
    }

    /**
     * Checks whether at least one return type hint is integer compatible.
     */
    public function areReturnTypesIntCompatible(): bool
    {
        $types = ['int', 'uint', 'char', 'uchar', 'long', 'ulong'];

        foreach ($this->returnTypes as $returnType => $definition) {
            if (in_array($returnType, $types)) {
                return true;
            }
        }

        return false;
    }

    /**
     * Checks whether at least one return type hint is null compatible.
     */
    public function areReturnTypesNullCompatible(): bool
    {
        return isset($this->returnTypes['null']);
    }

    public function areReturnTypesObjectCompatible(): bool
    {
        return isset($this->returnTypes['object']);
    }

    /**
     * Checks whether at least one return type hint is string compatible.
     */
    public function areReturnTypesStringCompatible(): bool
    {
        return isset($this->returnTypes['string']);
    }

    /**
     * Assigns a default value.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function assignDefaultValue(array $parameter, CompilationContext $compilationContext): string
    {
        /**
         * Class-Hinted parameters only can be null?
         */
        if (isset($parameter['cast'])) {
            if ('null' !== $parameter['default']['type']) {
                throw new CompilerException(
                    'Class-Hinted parameters only can have "null" as default parameter',
                    $parameter
                );
            }
        }

        EngineConstants::addNodeHeaders($parameter['default'], $compilationContext);

        $oldCodePrinter = $compilationContext->codePrinter;
        $codePrinter    = new Printer();
        $codePrinter->increaseLevel();
        $codePrinter->increaseLevel();
        $compilationContext->codePrinter = $codePrinter;

        if (ParameterDefaults::RUN_TIME === $parameter['default']['type']) {
            $this->evaluateDefault($parameter, $compilationContext);
            $compilationContext->codePrinter = $oldCodePrinter;

            return $codePrinter->getOutput();
        }

        $paramVariable = $compilationContext->symbolTable->getVariableForWrite($parameter['name'], $compilationContext);

        $dataType = $this->getParamDataType($parameter);
        switch ($dataType) {
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
            case 'double':
            case 'bool':
                $codePrinter->output(
                    $parameter['name'] . ' = ' . $this->scalarDefaultValue($parameter) . ';'
                );
                break;

            case 'string':
                /**
                 * Native zend_string * params. A string default is the literal
                 * made once for the process (see Backend::internedString()),
                 * and a null default leaves the zend_string * NULL: neither is
                 * refcounted, so the companion zval needs no release and the
                 * default opens no memory frame.
                 *
                 * @see https://github.com/zephir-lang/zephir/issues/2798
                 */
                if ($paramVariable->isNativeString()) {
                    switch ($parameter['default']['type']) {
                        case 'string':
                            $codePrinter->output(
                                $parameter['name'] . ' = '
                                . $compilationContext->backend->internedString(
                                    $parameter['default']['value'],
                                    $compilationContext
                                )
                                . ';'
                            );
                            $codePrinter->output(
                                'ZVAL_STR(&' . $parameter['name'] . '_zv, '
                                . $parameter['name'] . ');'
                            );
                            break;

                        case 'null':
                            /**
                             * The companion zval is IS_NULL so that downstream
                             * ZEPHIR_IS_NULL() checks work.
                             */
                            $codePrinter->output(
                                'ZVAL_NULL(&' . $parameter['name'] . '_zv);'
                            );
                            break;

                        default:
                            throw new CompilerException(
                                sprintf(
                                    'Default parameter value type: %s cannot be assigned to native string variable',
                                    $parameter['default']['type']
                                ),
                                $parameter
                            );
                    }
                    break;
                }

                $compilationContext->symbolTable->mustGrownStack(true);
                $compilationContext->headersManager->add('kernel/memory');

                switch ($parameter['default']['type']) {
                    case 'null':
                        $compilationContext->backend->initVar($paramVariable, $compilationContext);
                        $compilationContext->backend->assignString($paramVariable, null, $compilationContext);
                        break;

                    case 'string':
                        $compilationContext->backend->initVar($paramVariable, $compilationContext);
                        $compilationContext->backend->assignString(
                            $paramVariable,
                            Name::addSlashes($parameter['default']['value']),
                            $compilationContext
                        );
                        break;

                    default:
                        throw new CompilerException(
                            sprintf(
                                'Default parameter value type: %s cannot be assigned to variable(string)',
                                $parameter['default']['type']
                            ),
                            $parameter
                        );
                }
                break;

            case 'array':
                $compilationContext->symbolTable->mustGrownStack(true);
                $compilationContext->headersManager->add('kernel/memory');
                switch ($parameter['default']['type']) {
                    case 'null':
                        $compilationContext->backend->initVar($paramVariable, $compilationContext);
                        break;

                    case 'empty-array':
                        $compilationContext->backend->initVar($paramVariable, $compilationContext);
                        $compilationContext->backend->initArray($paramVariable, $compilationContext);
                        break;

                    case 'array':
                        $this->compileArrayDefault($parameter['default'], $paramVariable, $compilationContext);
                        break;

                    default:
                        throw new CompilerException(
                            'Default parameter value type: '
                            . $parameter['default']['type']
                            . ' cannot be assigned to variable(array)',
                            $parameter
                        );
                }
                break;

            case 'object':
            case 'callable':
            case 'resource':
            case 'mixed':
            case 'variable':
                $symbolVariable = $compilationContext->symbolTable->getVariableForWrite(
                    $parameter['name'],
                    $compilationContext,
                    $parameter['default']
                );
                switch ($parameter['default']['type']) {
                    case 'int':
                    case 'uint':
                    case 'long':
                    case 'ulong':
                        $compilationContext->symbolTable->mustGrownStack(true);
                        $compilationContext->headersManager->add('kernel/memory');
                        $compilationContext->backend->initVar($symbolVariable, $compilationContext);
                        $compilationContext->backend->assignLong(
                            $symbolVariable,
                            $parameter['default']['value'],
                            $compilationContext
                        );
                        break;

                    case 'double':
                        $compilationContext->symbolTable->mustGrownStack(true);
                        $compilationContext->headersManager->add('kernel/memory');
                        $compilationContext->backend->initVar($symbolVariable, $compilationContext);
                        $compilationContext->backend->assignDouble(
                            $symbolVariable,
                            $parameter['default']['value'],
                            $compilationContext
                        );
                        break;

                    case 'string':
                        $compilationContext->symbolTable->mustGrownStack(true);
                        $compilationContext->headersManager->add('kernel/memory');
                        $compilationContext->backend->initVar($symbolVariable, $compilationContext);
                        $compilationContext->backend->assignString(
                            $paramVariable,
                            Name::addSlashes($parameter['default']['value']),
                            $compilationContext
                        );
                        break;

                    case 'bool':
                        if (!$this->ownsDefault($parameter['name'], $compilationContext)) {
                            if ('true' == $parameter['default']['value']) {
                                $compilationContext->backend->assignZval(
                                    $paramVariable,
                                    $compilationContext->backend->resolveValue('true', $compilationContext),
                                    $compilationContext
                                );
                            } else {
                                $compilationContext->backend->assignZval(
                                    $paramVariable,
                                    $compilationContext->backend->resolveValue('false', $compilationContext),
                                    $compilationContext
                                );
                            }
                        } else {
                            $compilationContext->symbolTable->mustGrownStack(true);
                            $compilationContext->headersManager->add('kernel/memory');
                            if ('true' == $parameter['default']['value']) {
                                $compilationContext->backend->copyOnWrite(
                                    $paramVariable,
                                    $compilationContext->backend->resolveValue('true', $compilationContext),
                                    $compilationContext
                                );
                            } else {
                                $compilationContext->backend->copyOnWrite(
                                    $paramVariable,
                                    $compilationContext->backend->resolveValue('false', $compilationContext),
                                    $compilationContext
                                );
                            }
                        }
                        break;

                    case 'null':
                        if (!$this->ownsDefault($parameter['name'], $compilationContext)) {
                            $compilationContext->backend->assignZval(
                                $symbolVariable,
                                $compilationContext->backend->resolveValue('null', $compilationContext),
                                $compilationContext
                            );
                        } else {
                            $compilationContext->symbolTable->mustGrownStack(true);
                            $compilationContext->headersManager->add('kernel/memory');
                            $compilationContext->backend->copyOnWrite(
                                $paramVariable,
                                $compilationContext->backend->resolveValue('null', $compilationContext),
                                $compilationContext
                            );
                        }
                        break;

                    case 'empty-array':
                        $compilationContext->symbolTable->mustGrownStack(true);
                        $compilationContext->headersManager->add('kernel/memory');
                        $compilationContext->backend->initVar($symbolVariable, $compilationContext);
                        $compilationContext->backend->initArray($symbolVariable, $compilationContext);
                        break;

                    case 'array':
                        $this->compileArrayDefault($parameter['default'], $symbolVariable, $compilationContext);
                        break;

                    default:
                        throw new CompilerException(
                            'Default parameter value type: ' . $parameter['default']['type'] . ' cannot be assigned to variable(variable)',
                            $parameter
                        );
                }
                break;

            default:
                throw new CompilerException('Default parameter type: ' . $dataType, $parameter);
        }

        $compilationContext->codePrinter = $oldCodePrinter;

        return $codePrinter->getOutput();
    }

    /**
     * Whether a parameter keeps its `null` or `bool` default in a variable of
     * its own, which the memory frame releases: the body assigns it, or a
     * reference may write it.
     */
    private function ownsDefault(string $name, CompilationContext $compilationContext): bool
    {
        if ($compilationContext->symbolTable->getExpectedMutations($name) > 1) {
            return true;
        }

        return in_array($name, $this->writtenByReference($compilationContext), true);
    }

    /**
     * The locals a reference may write, or an element of them.
     *
     * @return list<string>
     */
    private function writtenByReference(CompilationContext $compilationContext): array
    {
        return (new ReferenceDetector($this->referencePositions($compilationContext)))
            ->detectWritten($this->statements?->getStatements() ?? []);
    }

    /**
     * Assigns a zval value to a static low-level type.
     *
     * Types that ZEND_PARSE_PARAMETERS populates directly into the native local
     * (`int`, `long`, `bool`) normally need nothing emitted here. Internal
     * methods are the exception: they run no ZPP block at all, because they are
     * called C-to-C with the *caller's* execute_data and receive their own
     * arguments through the trailing `_ext` pointers instead (see #2021). For
     * those, the conversion has to be emitted explicitly.
     *
     * @throws CompilerException
     */
    public function assignZvalValue(array $parameter, CompilationContext $compilationContext): string
    {
        $dataType = $this->getParamDataType($parameter);

        if (in_array($dataType, ['variable', 'callable', 'object', 'resource', 'mixed'])) {
            return '';
        }

        /**
         * Native zend_string * params: Z_PARAM_STR already populated the
         * value. Just populate the companion zval. Must check before the
         * _param variable lookup since native strings no longer have one.
         */
        if ($dataType === 'string') {
            $inputParamVar = $compilationContext->symbolTable->getVariableForWrite(
                $parameter['name'],
                $compilationContext
            );
            if ($inputParamVar->isNativeString()) {
                // Populate the companion zval from the native zend_string *.
                // When memory-grow is active, take an owning reference via
                // ZVAL_STR_COPY and register the companion in the memory frame
                // so ZEPHIR_MM_RESTORE() decrements the refcount on return.
                // Without the matching observe, the refcount incremented by
                // ZVAL_STR_COPY would never be released (memory leak, #2500).
                // When memory-grow is NOT active, the caller's zend_string is
                // alive for the entire function duration, so a non-owning
                // ZVAL_STR view is sufficient and needs no cleanup.
                if ($compilationContext->symbolTable->getMustGrownStack()) {
                    return "\t" . 'zephir_memory_observe(&' . $parameter['name'] . '_zv);' . PHP_EOL
                        . "\t" . 'ZVAL_STR_COPY(&' . $parameter['name'] . '_zv, ' . $parameter['name'] . ');' . PHP_EOL;
                }

                return "\t" . 'ZVAL_STR(&' . $parameter['name'] . '_zv, ' . $parameter['name'] . ');' . PHP_EOL;
            }
        }

        $compilationContext->headersManager->add('kernel/operators');
        $parameterVariable = $compilationContext->symbolTable->getVariableForWrite(
            $parameter['name'] . '_param',
            $compilationContext
        );
        $parameterCode     = $compilationContext->backend->getVariableCode($parameterVariable);
        $inputParamVar     = $compilationContext->symbolTable->getVariableForWrite(
            $parameter['name'],
            $compilationContext
        );
        $inputParamCode    = $compilationContext->backend->getVariableCode($inputParamVar);

        switch ($dataType) {
            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
                if ($this->isInternal()) {
                    return "\t" . $parameter['name'] . ' = zephir_get_intval(' . $parameterCode . ');' . PHP_EOL;
                }

                // Value already passed in `Z_PARAM_LONG()`
                return '';

            case 'char':
            case 'uchar':
                // zephir_get_charval() yields a zend_long; the declared C
                // type (char / unsigned char) narrows it to the byte. See #1629.
                return "\t" . $parameter['name'] . ' = zephir_get_charval(' . $parameterCode . ');' . PHP_EOL;

            case 'bool':
                if ($this->isInternal()) {
                    return "\t" . $parameter['name'] . ' = zephir_get_boolval(' . $parameterCode . ');' . PHP_EOL;
                }

                // Value already passed in `Z_PARAM_BOOL()`
                return '';

            case 'double':
                if ($this->isInternal()) {
                    return "\t" . $parameter['name'] . ' = zephir_get_doubleval(' . $parameterCode . ');' . PHP_EOL;
                }

                // Value already passed in `Z_PARAM_DOUBLE()`
                return '';

            case 'string':
                $compilationContext->symbolTable->mustGrownStack(true);

                return "\t" . 'zephir_get_strval(' . $inputParamCode . ', ' . $parameterCode . ');' . PHP_EOL;

            case 'array':
                $compilationContext->symbolTable->mustGrownStack(true);

                return "\t" . 'zephir_get_arrval(' . $inputParamCode . ', ' . $parameterCode . ');' . PHP_EOL;

            default:
                throw new CompilerException('Parameter type: ' . $dataType, $parameter);
        }
    }

    /**
     * Checks for visibility congruence.
     *
     * @throws CompilerException
     */
    public function checkVisibility(array $visibility, string $name, ?array $original = null): void
    {
        if (count($visibility) > 1) {
            if (in_array('public', $visibility) && in_array('protected', $visibility)) {
                throw new CompilerException(
                    "Method '$name' cannot be 'public' and 'protected' at the same time",
                    $original
                );
            }

            if (in_array('public', $visibility) && in_array('private', $visibility)) {
                throw new CompilerException(
                    "Method '$name' cannot be 'public' and 'private' at the same time",
                    $original
                );
            }

            if (in_array('private', $visibility) && in_array('protected', $visibility)) {
                throw new CompilerException(
                    "Method '$name' cannot be 'protected' and 'private' at the same time",
                    $original
                );
            }

            if (in_array('private', $visibility) && in_array('internal', $visibility)) {
                throw new CompilerException(
                    "Method '$name' cannot be 'internal' and 'private' at the same time",
                    $original
                );
            }

            if (in_array('protected', $visibility) && in_array('internal', $visibility)) {
                throw new CompilerException(
                    "Method '$name' cannot be 'internal' and 'protected' at the same time",
                    $original
                );
            }

            if (in_array('public', $visibility) && in_array('internal', $visibility)) {
                throw new CompilerException(
                    "Method '$name' cannot be 'internal' and 'public' at the same time",
                    $original
                );
            }
        }

        if ('__construct' === $name) {
            if (in_array('static', $visibility)) {
                throw new CompilerException("Constructors cannot be 'static'", $original);
            }
        } elseif ('__destruct' === $name) {
            if (in_array('static', $visibility)) {
                throw new CompilerException("Destructors cannot be 'static'", $original);
            }
        }

        $this->isAbstract = in_array('abstract', $visibility);
        $this->isStatic   = in_array('static', $visibility);
        $this->isFinal    = in_array('final', $visibility);
        $this->isPublic   = in_array('public', $visibility);
        $this->isInternal = in_array('internal', $visibility);
    }

    /**
     * Compiles the method.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function compile(CompilationContext $compilationContext): void
    {
        /**
         * Set the method currently being compiled
         */
        $compilationContext->currentMethod = $this;

        /**
         * Assign pre-made compilation passes.
         */
        $typeInference    = $this->typeInference;
        $callGathererPass = $this->callGathererPass;

        /**
         * Initialization of parameters happens in a fictitious external branch.
         */
        $branch = new Branch();
        $branch->setType(Branch::TYPE_EXTERNAL);

        /**
         * BranchManager helps to create graphs of conditional/loop/root/jump branches.
         */
        $branchManager = new BranchManager();
        $branchManager->addBranch($branch);

        $compilationContext->branchManager = $branchManager;

        /**
         * Every method has its own symbol table.
         */
        $symbolTable = new SymbolTable($compilationContext);
        if ($this->localContext instanceof LocalContextPass) {
            $symbolTable->setLocalContext($this->localContext);
        }

        if ($this->definiteAssignment instanceof DefiniteAssignmentPass) {
            /** Only now is it known what the calls take by reference. */
            $this->definiteAssignment = new DefiniteAssignmentPass($this->referencePositions($compilationContext));
            $this->definiteAssignment->pass($this->statements);
            $symbolTable->setDefiniteAssignment($this->definiteAssignment);
        }

        if ($this->nativeArray instanceof NativeArrayPass) {
            $this->nativeArray->passReferences($this->writtenByReference($compilationContext));
            $symbolTable->setNativeArray($this->nativeArray);
        }

        /**
         * A reference makes one storage slot shared between two names, so a
         * local bound to one has to be a reference from its very first use.
         * That means knowing about it before the body is compiled.
         *
         * @see https://github.com/zephir-lang/zephir/issues/609
         * @see https://github.com/zephir-lang/zephir/issues/2652
         */
        $references            = $this->referencedNames($compilationContext);
        $this->byRefParameters = array_fill_keys($this->referencedParameterNames($compilationContext), true);
        $this->assertReferencedParametersAreWritable();
        $symbolTable->setClosureReferences($references);
        if ($this->takesReferences($compilationContext)) {
            $symbolTable->temporaries()->track();
        }

        /** Refuses a name PHP does not accept, before the body is compiled. */
        $this->ownStaticVariables();

        $this->capturesToRelease  = [];
        $this->scalarCaptures     = [];
        $this->referencedCaptures = [];
        foreach ($this->staticVariables as $var) {
            /**
             * A by-value capture the body takes a reference to is a reference
             * of its own, holding the copy.
             */
            $isReferenced = !$var->isClosureReference() && $symbolTable->isClosureReference($var->getName());
            if ($isReferenced) {
                $this->referencedCaptures[$var->getName()] = true;
                $this->capturesToRelease[$var->getName()]  = true;
            }

            /**
             * A refcountable capture is read off the carrier with a ZVAL_COPY,
             * so the closure needs a memory frame to release it again -
             * without one, every invocation leaked one reference of the
             * captured value. The enclosing object is excluded: it is borrowed
             * with PH_READONLY, pinned by the carrier for the whole call.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2652
             */
            if (
                self::CLOSURE_BOUND_THIS !== $var->getName()
                && !$var->isClosureReference()
                && in_array(
                    $var->getType(),
                    ['variable', 'string', 'array', 'resource', 'callable', 'object', 'mixed'],
                    true
                )
            ) {
                $this->capturesToRelease[$var->getName()] = true;
            }

            if (!$var->isClosureReference() && in_array($var->getType(), Closure::SCALAR_CAPTURE_TYPES, true)) {
                $this->scalarCaptures[$var->getName()] = true;
            }

            /**
             * The clone carries what the local-context pass decided about the
             * enclosing method's local, which says nothing about how the
             * closure body uses it: a capture can be mutated in place.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2736
             */
            $localVar = clone $var;
            $localVar->setIsExternal(true);
            $localVar->setIsClosureCapture(true);
            $localVar->setLocalOnly(false);
            $localVar->setDynamicTypes($localVar->getType());
            $localVar->setType('variable');
            $localVar->setIsDoublePointer(false);
            // Captured string params are zend_string * outside, but inside the
            // closure they live as a zval on the carrier. See #2562.
            $localVar->setIsNativeString(false);
            $localVar->setIsClosureReference($var->isClosureReference() || $isReferenced);
            $symbolTable->addRawVariable($localVar);
        }

        /**
         * Set here and not next to the read itself: ReturnStatement consults
         * this flag while the body is compiled, to choose between the MM and
         * non-MM form of its return macros.
         */
        if ([] !== $this->capturesToRelease) {
            $symbolTable->mustGrownStack(true);
        }

        /**
         * Generator step bodies always use a memory frame, and the creator's
         * parameters become plain locals restored from the generator object's
         * slots (the creator seeds slot i with parameter i).
         */
        if ($this->isGeneratorStep()) {
            $symbolTable->mustGrownStack(true);
            $compilationContext->headersManager->add('kernel/generator');

            foreach ($this->getGeneratorCreator()->getCreatorParametersForStep() as $parameter) {
                $paramVar = new Variable(
                    $this->generatorParamLocalType($parameter),
                    $parameter['name'],
                    $compilationContext->branchManager->getCurrentBranch()
                );
                $paramVar->setIsInitialized(true, $compilationContext);
                /* external => declared even when unused */
                $paramVar->setIsExternal(true);

                if (isset($parameter['cast'])) {
                    $paramVar->setDynamicTypes('object');
                    $paramVar->setClassTypes($compilationContext->getFullName($parameter['cast']['value']));
                } elseif ('variable' === $paramVar->getType()) {
                    $paramVar->setDynamicTypes('undefined');
                } else {
                    $paramVar->setDynamicTypes($paramVar->getType());
                }

                $symbolTable->addRawVariable($paramVar);
            }
        }

        /**
         * Parameters has an additional extra mutation.
         */
        if ($this->localContext instanceof LocalContextPass && $this->parameters instanceof Parameters) {
            foreach ($this->parameters->getParameters() as $parameter) {
                $this->localContext->increaseMutations($parameter['name']);
            }
        }

        /**
         * Cache Manager manages function calls, method calls and class entries caches.
         */
        $cacheManager = new Manager();
        $cacheManager->setGatherer($callGathererPass);

        $compilationContext->cacheManager  = $cacheManager;
        $compilationContext->typeInference = $typeInference;
        $compilationContext->symbolTable   = $symbolTable;

        $oldCodePrinter = $compilationContext->codePrinter;

        /**
         * Change the code printer to a single method instance.
         */
        $codePrinter                     = new Printer();
        $compilationContext->codePrinter = $codePrinter;

        /**
         * Set an empty function cache
         */
        $compilationContext->functionCache = null;

        /**
         * Reset try/catch and loop counter
         */
        $compilationContext->insideCycle     = 0;
        $compilationContext->switchTargets   = [];
        $compilationContext->switchLabelId   = 0;
        $compilationContext->doWhileTargets  = [];
        $compilationContext->doWhileLabelId  = 0;
        $compilationContext->insideTryCatch  = 0;
        $compilationContext->currentTryCatch = 0;
        $compilationContext->tryCatchLabelId = 0;

        /**
         * Reset per-method literal keys and names.
         */
        $compilationContext->internedStrings = [];

        /**
         * Reset per-method call site inline caches.
         */
        $compilationContext->callCacheCounter = 0;

        /**
         * Reset per-method static property access caches.
         */
        $compilationContext->staticPropertyCacheCounter = 0;

        if ($this->parameters instanceof Parameters) {
            /**
             * Round 1. Create variables in parameters in the symbol table.
             */
            $substituteVars = [];
            foreach ($this->parameters->getParameters() as $declaredParameter) {
                /**
                 * A by-reference captured parameter keeps its native C shape
                 * under a shadow name, because its own name is taken by the
                 * `zend_reference` it shares with the closure. Everything below
                 * registers the shadow; the reference is registered after it.
                 *
                 * @see https://github.com/zephir-lang/zephir/issues/2668
                 */
                $parameter   = $this->shadowParameter($declaredParameter);
                $symbolParam = null;

                /**
                 * Variadic parameter: it is not fetched from the call frame
                 * like a normal parameter. Instead it is a local array that we
                 * fill with the trailing arguments. Register it as a plain zval
                 * variable and skip the regular parameter wiring.
                 */
                if (!empty($parameter['variadic'])) {
                    $symbol = $symbolTable->addVariable('variable', $parameter['name'], $compilationContext);
                    $symbol->setMustInitNull(true);
                    $symbol->setIsExternal(true);
                    $symbol->setIsInitialized(true, $compilationContext);
                    $symbol->setDynamicTypes('array');
                    $symbol->setOriginal($parameter);
                    $symbol->increaseUses();
                    $symbolTable->mustGrownStack(true);
                    $compilationContext->headersManager->add('kernel/memory');
                    continue;
                }

                if (isset($parameter['data-type'])) {
                    switch ($parameter['data-type']) {
                        case 'object':
                        case 'callable':
                        case 'resource':
                        case 'variable':
                        case 'mixed':
                            $symbol = $symbolTable->addVariable(
                                $parameter['data-type'],
                                $parameter['name'],
                                $compilationContext
                            );
                            /* TODO: Move this to the respective backend, which requires refactoring how this works */
                            $symbol->setIsDoublePointer(true);
                            $substituteVars[$parameter['name']] = $symbolTable->addVariable(
                                'variable',
                                $parameter['name'] . '_sub',
                                $compilationContext
                            );
                            break;

                        case 'string':
                            /**
                             * Only use native zend_string * for string parameters
                             * that are NOT re-assigned inside the method body.
                             * Mutation count of 1 = the parameter itself; >1 = has
                             * let-assignments in the body.
                             *
                             * Eligible default types: no default, or string literal.
                             * Null defaults → nullable semantics.
                             * static-constant-access defaults → follow-up.
                             */
                            $mutations = ($this->localContext instanceof LocalContextPass)
                                ? $this->localContext->getNumberOfMutations($declaredParameter['name'])
                                : PHP_INT_MAX;

                            /**
                             * A by-reference captured parameter's shadow is
                             * filled once in the prologue and never written
                             * again - every assignment in the body lands in the
                             * reference instead - so it always qualifies for
                             * the native `zend_string *` strategy, however many
                             * times the source mutates the name.
                             *
                             * @see https://github.com/zephir-lang/zephir/issues/2668
                             */
                            if ($this->isByRefCapturedParameter($declaredParameter['name'])) {
                                $mutations = 0;
                            }

                            $defaultType = $parameter['default']['type'] ?? null;

                            /**
                             * Internal methods are excluded: the native-string
                             * strategy sources the zend_string * from the
                             * caller's frame (Z_PARAM_STR, or ZEND_CALL_ARG for
                             * mixed methods), which an internal method does not
                             * own. They take the zval path so the trailing _ext
                             * pointer stays the single source of truth (#2021).
                             *
                             * A method's C copy is the exception: its call
                             * sites pass a string, or null where the parameter
                             * allows it, so it borrows the zend_string * from
                             * its _ext pointer (#2791).
                             */
                            $canUseNativeString = (!$this->isInternal() || $this->isTwin)
                                && $mutations <= 1
                                && (!isset($parameter['default']) || $defaultType === 'string' || $defaultType === 'null');

                            $symbol = $symbolTable->addVariable(
                                'string',
                                $parameter['name'],
                                $compilationContext
                            );

                            if ($canUseNativeString) {
                                $symbol->setIsNativeString(true);
                                $symbol->setMustInitNull(true);

                                if ($defaultType === 'null') {
                                    $symbol->setIsNullableNativeString(true);
                                }

                                /**
                                 * Companion zval used transparently by getVariableCode()
                                 * so that all existing zval-expecting operations work
                                 * without any bridge patches.
                                 */
                                $companion = $symbolTable->addVariable(
                                    'variable',
                                    $parameter['name'] . '_zv',
                                    $compilationContext
                                );
                                $companion->setIsInitialized(true, $compilationContext);
                                $companion->increaseUses();
                            } else {
                                /* Mutated or unsupported-default string param: fall back to zval approach */
                                $symbol->setMustInitNull(true);
                            }

                            /**
                             * Only create the _param companion variable for
                             * non-native-string params. Native-string params
                             * are populated directly by Z_PARAM_STR and use
                             * per-param ZEND_CALL_ARG in mixed methods, so
                             * no _param sink is needed.
                             */
                            if (!$canUseNativeString) {
                                $symbolParam = $symbolTable->addVariable(
                                    'variable',
                                    $parameter['name'] . '_param',
                                    $compilationContext
                                );
                                $symbolParam->setIsDoublePointer(true);
                            }
                            break;

                        default:
                            $symbol      = $symbolTable->addVariable(
                                $parameter['data-type'],
                                $parameter['name'],
                                $compilationContext
                            );
                            $symbolParam = $symbolTable->addVariable(
                                'variable',
                                $parameter['name'] . '_param',
                                $compilationContext
                            );
                            $symbolParam->setIsDoublePointer(true);

                            if ('array' == $parameter['data-type']) {
                                $symbol->setMustInitNull(true);
                            }
                            break;
                    }
                } else {
                    $symbol = $symbolTable->addVariable('variable', $parameter['name'], $compilationContext);
                }

                /**
                 * ZE3 only
                 */
                if (isset($substituteVars[$parameter['name']])) {
                    $substituteVar = $substituteVars[$parameter['name']];
                    $substituteVar->increaseUses();
                }

                /**
                 * Some parameters can be read-only
                 */
                if (!empty($parameter['const'])) {
                    $symbol->setReadOnly(true);
                    if (is_object($symbolParam)) {
                        $symbolParam->setReadOnly(true);
                    }
                }

                if (is_object($symbolParam)) {
                    /**
                     * Parameters are marked as 'external'
                     */
                    $symbolParam->setIsExternal(true);

                    /**
                     * Assuming they're initialized
                     */
                    $symbolParam->setIsInitialized(true, $compilationContext);

                    /**
                     * Initialize auxiliary parameter zvals to null
                     */
                    $symbolParam->setMustInitNull(true);

                    /**
                     * Increase uses
                     */
                    $symbolParam->increaseUses();
                } elseif (isset($parameter['default'])) {
                    /* An omitted argument is recognised by its NULL pointer */
                    $symbol->setMustInitNull(true);
                }

                /**
                 * Original node where the variable was declared
                 */
                $symbol->setOriginal($parameter);

                /**
                 * Parameters are marked as 'external'
                 */
                $symbol->setIsExternal(true);

                /**
                 * Assuming they're initialized
                 */
                $symbol->setIsInitialized(true, $compilationContext);

                /**
                 * Variables with class/type must be objects across the execution.
                 * Any other zval parameter gets a dynamic type too: one left
                 * 'unknown' failed every property write as not initialized (#2770).
                 */
                $declaredType = $parameter['data-type'] ?? 'variable';
                if (isset($parameter['cast'])) {
                    $symbol->setDynamicTypes('object');
                    $symbol->setClassTypes($compilationContext->getFullName($parameter['cast']['value']));
                } elseif ('object' === $declaredType) {
                    $symbol->setDynamicTypes('object');
                } elseif (in_array($declaredType, ['variable', 'mixed', 'callable', 'resource'], true)) {
                    $symbol->setDynamicTypes('undefined');
                }
            }

            /**
             * The declared name itself is a plain zval local that the prologue
             * turns into a PHP reference and seeds from the shadow registered
             * above. addVariable() stamps it as a closure reference, because
             * the name is already in the symbol table's by-ref capture set, so
             * every read and write in the body routes through `Z_REFVAL_P()`
             * from here on.
             *
             * A separate pass so the variadic parameter, whose branch above
             * short-circuits the rest of the loop, gets one too.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2668
             */
            foreach ($this->parameters->getParameters() as $declaredParameter) {
                if (!$this->isByRefCapturedParameter($declaredParameter['name'])) {
                    continue;
                }

                $reference = $symbolTable->addVariable(
                    'variable',
                    $declaredParameter['name'],
                    $compilationContext
                );
                $reference->setMustInitNull(true);
                $reference->setIsInitialized(true, $compilationContext);
                $reference->setOriginal($declaredParameter);
                $reference->increaseUses();

                if (isset($declaredParameter['cast'])) {
                    $reference->setDynamicTypes('object');
                    $reference->setClassTypes(
                        $compilationContext->getFullName($declaredParameter['cast']['value'])
                    );
                } else {
                    $reference->setDynamicTypes('undefined');
                }

                $symbolTable->mustGrownStack(true);
                $compilationContext->headersManager->add('kernel/memory');
                $compilationContext->headersManager->add('kernel/object');
            }
        }

        $compilationContext->backend->onPreCompile($this, $compilationContext);

        /**
         * Set for every method, not only one with statements: a generator's
         * creator has none and reads `this` below, so it took the context of
         * the method compiled before it (#2785).
         */
        $compilationContext->staticContext = $this->hasModifier('static');

        /**
         * Compile the block of statements if any
         */
        if (is_object($this->statements)) {
            /**
             * Compile the statements block as a 'root' branch
             */
            $this->statements->compile($compilationContext, false, Branch::TYPE_ROOT);
        }

        /**
         * Generator step: prepend the resume dispatch (restore suspended
         * locals from the generator object, then jump to the yield point).
         * preOutput() prepends, so this lands right before the body and
         * after every later-preOutput'ed preamble section.
         */
        if ($this->isGeneratorStep()) {
            $codePrinter->preOutput($this->generatorDispatchCode($compilationContext));
        }

        /**
         * Generator creator: the visible method's body is replaced by
         * "create the <Ns>\Generator object, seed it with the parameters,
         * return it". Parameter fetching/coercion above runs unchanged, so
         * argument errors surface at call time exactly like PHP generators.
         */
        if ($this->isGeneratorCreator()) {
            $this->generatorCreatorCode($compilationContext);
        }

        /**
         * Fetch parameters from vm-top.
         */
        $initCode       = '';
        $code           = '';
        $requiredParams = [];
        $optionalParams = [];
        if ($this->parameters instanceof Parameters) {
            /**
             * Round 2. Fetch the parameters in the method.
             */
            $params               = $this->parameters->fetchParameters($this->isInternal, $this->byRefParameters);
            $numberRequiredParams = $this->parameters->countRequiredParameters();
            $numberOptionalParams = $this->parameters->countOptionalParameters();
            $requiredParams       = $this->parameters->getRequiredParameters();
            $optionalParams       = $this->parameters->getOptionalParameters();

            /**
             * Count native-string params to determine fetch strategy.
             * - All native: skip fetching entirely (Phase 5).
             * - Mixed (some native, some zval): emit per-param
             *   ZEND_CALL_ARG for non-native params (Phase 5b).
             * - No native: use zephir_fetch_params as before.
             */
            $nativeStringCount = 0;
            $totalParamCount = 0;
            foreach ($this->parameters->getParameters() as $parameter) {
                if (!empty($parameter['variadic'])) {
                    continue;
                }
                $totalParamCount++;
                $name = $this->shadowName($parameter['name']);
                $variable = $compilationContext->symbolTable->getVariable($name);
                if ($variable && $variable->isNativeString()) {
                    $nativeStringCount++;
                }
            }

            /**
             * An internal method takes every argument from its _ext pointers,
             * native strings included, so it keeps its whole list.
             */
            $perParamFetchCode = '';
            if ($this->isInternal()) {
                $nativeStringCount = 0;
            }

            if ($nativeStringCount === $totalParamCount && $totalParamCount > 0) {
                // All params are native strings — skip zephir_fetch_params
                $params = [];
            } elseif ($nativeStringCount > 0) {
                // Mixed method — replace zephir_fetch_params with per-param
                // ZEND_CALL_ARG() calls for non-native params.
                $params = [];
                $allParams = $this->parameters->getParameters();
                foreach ($allParams as $index => $parameter) {
                    if (!empty($parameter['variadic'])) {
                        continue;
                    }
                    $position = $index + 1; // 1-based
                    $pName = $this->shadowName($parameter['name']);
                    $pVariable = $compilationContext->symbolTable->getVariable($pName);
                    if ($pVariable && $pVariable->isNativeString()) {
                        continue; // Z_PARAM_STR already populates it
                    }

                    $pDataType = Parameters::storageType($parameter);
                    $target = match ($pDataType) {
                        'object', 'callable', 'resource', 'variable', 'mixed' => $pName,
                        default => $pName . '_param',
                    };

                    if ($position <= $numberRequiredParams) {
                        $perParamFetchCode .= "\t"
                            . $target . ' = ZEND_CALL_ARG(execute_data, ' . $position . ');'
                            . PHP_EOL;
                    } else {
                        $perParamFetchCode .= "\t"
                            . 'if (ZEND_NUM_ARGS() > ' . ($position - 1) . ') {'
                            . PHP_EOL
                            . "\t\t" . $target . ' = ZEND_CALL_ARG(execute_data, ' . $position . ');'
                            . PHP_EOL
                            . "\t" . '}'
                            . PHP_EOL;
                    }
                }
            }

            /**
             * Pass the write detector to the method statement block to check if the parameter
             * variable is modified so as do the proper separation.
             */
            $parametersToSeparate = [];
            if (is_object($this->statements)) {
                if (!$this->localContext instanceof LocalContextPass) {
                    $writeDetector = new WriteDetector();
                }

                foreach ($this->parameters->getParameters() as $parameter) {
                    if (!empty($parameter['variadic'])) {
                        continue;
                    }

                    /**
                     * A by-reference captured parameter is read once, into a
                     * reference the body then writes through, so its shadow is
                     * never mutated and there is nothing to separate from the
                     * caller's argument.
                     *
                     * @see https://github.com/zephir-lang/zephir/issues/2668
                     */
                    if ($this->isByRefCapturedParameter($parameter['name'])) {
                        continue;
                    }

                    $dataType = $parameter['data-type'] ?? 'variable';

                    switch ($dataType) {
                        case 'variable':
                        case 'string':
                        case 'array':
                        case 'resource':
                        case 'object':
                        case 'callable':
                            $name = $parameter['name'];
                            if (!$this->localContext instanceof LocalContextPass) {
                                if ($writeDetector->detect($name, $this->statements->getStatements())) {
                                    $parametersToSeparate[$name] = true;
                                }
                            } else {
                                if ($this->localContext->getNumberOfMutations($name) > 1) {
                                    $parametersToSeparate[$name] = true;
                                }
                            }
                            break;
                    }
                }
            }

            /**
             * Initialize required parameters
             */
            foreach ($requiredParams as $parameter) {
                $parameter = $this->shadowParameter($parameter);
                $dataType  = $this->getParamDataType($parameter);

                if ('variable' !== $dataType) {
                    /**
                     * Assign value from zval to low level type
                     */
                    $initCode .= $this->assignZvalValue($parameter, $compilationContext);
                }

                switch ($dataType) {
                    case 'variable':
                    case 'resource':
                    case 'object':
                    case 'callable':
                        if (isset($parametersToSeparate[$parameter['name']])) {
                            $symbolTable->mustGrownStack(true);
                            $initCode .= "\t" . 'ZEPHIR_SEPARATE_PARAM(' . $parameter['name'] . ');' . PHP_EOL;
                        }
                        break;
                }
            }

            /**
             * Initialize optional parameters
             */
            foreach ($optionalParams as $parameter) {
                $parameter = $this->shadowParameter($parameter);
                $dataType  = $this->getParamDataType($parameter);
                $isParsed  = $this->parsesParameters()
                    && in_array($dataType, ['bool', 'int', 'uint', 'long', 'ulong', 'double'], true);

                /**
                 * ZEND_PARSE_PARAMETERS writes a `bool`, `int` or `double`
                 * local only when the argument is passed, so the local is
                 * declared with its default, as PHP's own functions do. Given
                 * the default afterwards in `if (!x_param)`, it held nothing
                 * until then, and gcc 11 merged the two into a read of it: a
                 * bool that was neither 0 nor 1.
                 *
                 * @see https://github.com/zephir-lang/zephir/issues/2857
                 */
                if ($isParsed) {
                    $isRunTime = ParameterDefaults::RUN_TIME === $parameter['default']['type'];
                    $compilationContext->symbolTable
                        ->getVariableForWrite($parameter['name'], $compilationContext)
                        ->setDefaultInitValue($isRunTime ? '0' : $this->scalarDefaultValue($parameter));

                    /* A default evaluated at run time still needs its block. */
                    if (!$isRunTime) {
                        continue;
                    }
                }

                $name = match ($dataType) {
                    'object',
                    'callable',
                    'resource',
                    'variable',
                    'mixed' => $parameter['name'],
                    default => $parameter['name'] . '_param',
                };

                /**
                 * Native zend_string * optional params use the bare variable
                 * name — the null-pointer check `if (!name)` replaces the
                 * double-pointer check `if (!name_param)`.
                 */
                if ($dataType === 'string') {
                    $variable = $compilationContext->symbolTable->getVariable($parameter['name']);
                    if ($variable && $variable->isNativeString()) {
                        $name = $parameter['name'];
                    }
                }

                /**
                 * Assign the default value according to the variable's type.
                 */
                $targetVar = $compilationContext->symbolTable->getVariableForWrite($name, $compilationContext);
                $condition = $compilationContext->backend->ifVariableValueUndefined(
                    $targetVar,
                    $compilationContext,
                    true,
                    false
                );
                if ($this->convertsNullArgument($parameter, $dataType, $targetVar)) {
                    $condition .= ' || Z_TYPE_P(' . $targetVar->getName() . ') == IS_NULL';
                }
                $initCode .= "\t" . 'if (' . $condition . ') {' . PHP_EOL;

                if ($targetVar->isDoublePointer() && isset($substituteVars[$parameter['name']])) {
                    $substituteVar = $substituteVars[$parameter['name']];
                    $initCode      .= "\t\t"
                        . $targetVar->getName()
                        . ' = &'
                        . $substituteVar->getName()
                        . ';'
                        . PHP_EOL;
                }
                $initCode .= $this->assignDefaultValue($parameter, $compilationContext);

                // The value of a passed argument is in a parsed local already.
                if (!$isParsed && (isset($parametersToSeparate[$name]) || 'variable' !== $dataType)) {
                    $initCode .= "\t" . '} else {' . PHP_EOL;

                    if (isset($parametersToSeparate[$name])) {
                        $initCode .= "\t\t" . 'ZEPHIR_SEPARATE_PARAM(' . $name . ');' . PHP_EOL;
                    } else {
                        $initCode .= "\t" . $this->assignZvalValue($parameter, $compilationContext);
                    }
                }

                $initCode .= "\t" . '}' . PHP_EOL;
            }

            /**
             * Fetch the parameters to zval pointers
             */
            $codePrinter->preOutputBlankLine();

            if (!$this->isInternal()) {
                /**
                 * Skip zephir_fetch_params entirely when all params are native
                 * strings (populated directly by Z_PARAM_STR / Z_PARAM_STR_OR_NULL)
                 * or when using per-param ZEND_CALL_ARG (mixed methods).
                 */
                if (!empty($perParamFetchCode)) {
                    $code .= $perParamFetchCode;
                } elseif ($this->parameters->hasVariadicParameter() && !empty($params)) {
                    /**
                     * Fetch only the fixed (leading) parameters; the variadic
                     * fetch tolerates calls with more arguments than declared.
                     */
                    $compilationContext->headersManager->add('kernel/memory');
                    $code .= "\t"
                        . 'zephir_fetch_params_variadic(1, '
                        . $numberRequiredParams
                        . ', '
                        . $numberOptionalParams
                        . ', '
                        . implode(', ', $params)
                        . ');'
                        . PHP_EOL;
                } elseif (!empty($params)) {
                    $compilationContext->headersManager->add('kernel/memory');
                    if ($symbolTable->getMustGrownStack()) {
                        $code .= "\t"
                            . 'zephir_fetch_params(1, '
                            . $numberRequiredParams
                            . ', '
                            . $numberOptionalParams
                            . ', '
                            . implode(', ', $params)
                            . ');'
                            . PHP_EOL;
                    } else {
                        $code .= "\t"
                            . 'zephir_fetch_params_without_memory_grow('
                            . $numberRequiredParams
                            . ', '
                            . $numberOptionalParams
                            . ', '
                            . implode(', ', $params)
                            . ');'
                            . PHP_EOL;
                    }
                }
            } else {
                $declaredNames = [];
                foreach ($this->parameters->getParameters() as $parameter) {
                    if (empty($parameter['variadic'])) {
                        $declaredNames[] = $this->shadowName($parameter['name']);
                    }
                }

                foreach ($params as $position => $param) {
                    $declared = $declaredNames[$position] ?? null;
                    $native   = null !== $declared
                        ? $compilationContext->symbolTable->getVariable($declared)
                        : null;

                    if (null !== $native && $native->isNativeString()) {
                        $compilationContext->headersManager->add('kernel/main');
                        $code .= "\t" . $declared . ' = zephir_internal_str_arg(' . $param . '_ext);' . PHP_EOL;

                        continue;
                    }

                    /* TODO: Migrate all this code to codeprinter, get rid of temp code printer */
                    $tempCodePrinter                 = new Printer();
                    $realCodePrinter                 = $compilationContext->codePrinter;
                    $compilationContext->codePrinter = $tempCodePrinter;
                    $paramVar                        = $compilationContext->symbolTable->getVariableForRead(
                        $param,
                        $compilationContext
                    );
                    $compilationContext->backend->assignZval($paramVar, $param . '_ext', $compilationContext);
                    $code                            .= "\t" . $tempCodePrinter->getOutput() . PHP_EOL;
                    $compilationContext->codePrinter = $realCodePrinter;
                }
            }
        }

        $code .= $initCode;

        /**
         * Populate the variadic parameter with the trailing arguments.
         */
        if ($this->parameters instanceof Parameters && $this->parameters->hasVariadicParameter()) {
            $variadicParameter = $this->parameters->getVariadicParameter();
            $variadicName      = $this->shadowName($variadicParameter['name']);
            $fixedCount        = 0;
            foreach ($this->parameters->getParameters() as $parameter) {
                if (empty($parameter['variadic'])) {
                    $fixedCount++;
                }
            }

            $compilationContext->headersManager->add('kernel/memory');
            $compilationContext->headersManager->add('kernel/main');
            $code .= "\t" . 'ZEPHIR_INIT_VAR(&' . $variadicName . ');' . PHP_EOL;
            $code .= "\t"
                . (empty($variadicParameter['reference']) ? 'zephir_get_args_from(&' : 'zephir_get_reference_args_from(&')
                . $variadicName . ', ' . $fixedCount . ');' . PHP_EOL;
        }

        $code .= $this->byRefParameterSeedCode($compilationContext);

        $codePrinter->preOutput($code);

        $compilationContext->headersManager->add('kernel/object');

        /**
         * Promote every `use (&x)` local to a PHP reference before the body
         * runs, so the closure and this method share one storage slot.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2652
         */
        foreach ($symbolTable->getVariables() as $variable) {
            if ($variable->isClosureReference() && !$variable->isClosureCapture()) {
                /** The `static` statement makes the reference. */
                $codePrinter->preOutput(
                    "\t" . ($variable->isStaticVariable() ? 'ZVAL_NULL(&' : 'zephir_make_local_reference(&')
                    . $variable->getName() . ');'
                );
                $codePrinter->preOutput(
                    "\t" . 'zephir_memory_observe(&' . $variable->getName() . ');'
                );
            }
        }

        /**
         * A capturing closure binds its capture carrier as `$this`, so the
         * captures are read off it below and `this_ptr` is then re-pointed at
         * the enclosing object that rode along on the carrier. `preOutput()`
         * prepends, so the re-point is emitted first in order to land last.
         *
         * Resolving the carrier through getVariableCode() instead of writing
         * `this_ptr` literally is load-bearing: it marks `this` as used, and
         * otherwise the strip in compile() deletes the
         * `zval *this_ptr = getThis();` line these reads need, for any closure
         * whose body never mentions `this`.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2652
         */
        $carrierCode = null;
        if ($this->hasCaptures()) {
            $carrierCode = $compilationContext->backend->getVariableCode($symbolTable->getVariable('this'));

            if ($symbolTable->hasVariable(self::CLOSURE_BOUND_THIS)) {
                $codePrinter->preOutput("\t" . 'this_ptr = &' . self::CLOSURE_BOUND_THIS . ';');
            }
        }

        /**
         * Fetch used superglobals and closure captures
         */
        foreach ($symbolTable->getVariables() as $name => $variable) {
            if ($variable->isSuperGlobal()) {
                $globalVar = $symbolTable->getVariable($name);
                $codePrinter->preOutput(
                    "\t" . $compilationContext->backend->fetchGlobal($globalVar, $compilationContext, false)
                );
            }

            if ($variable->isClosureCapture()) {
                $capture     = $symbolTable->getVariable($name);
                $captureName = $capture->getName();
                $mustRelease = isset($this->capturesToRelease[$captureName])
                    || (isset($this->scalarCaptures[$captureName]) && $symbolTable->getMustGrownStack());

                if (isset($this->referencedCaptures[$captureName])) {
                    $codePrinter->preOutput("\t" . 'ZVAL_MAKE_REF(&' . $captureName . ');');
                }

                $codePrinter->preOutput(
                    sprintf(
                        "\t" . 'zephir_read_property_fast(&%s, %s, %s, %s);',
                        $captureName,
                        $carrierCode,
                        $compilationContext->backend->internedString($captureName, $compilationContext),
                        $mustRelease ? 'PH_NOISY_CC' : 'PH_NOISY_CC | PH_READONLY'
                    )
                );

                if ($mustRelease) {
                    $codePrinter->preOutput("\t" . 'zephir_memory_observe(&' . $captureName . ');');
                }
            }
        }

        /**
         * Grow the stack if needed
         */
        $frameDeclarations = [];
        if ($symbolTable->getMustGrownStack()) {
            $compilationContext->headersManager->add('kernel/memory');
            if (!$compilationContext->symbolTable->hasVariable('ZEPHIR_METHOD_GLOBALS_PTR')) {
                $methodGlobals = new Variable('zephir_method_globals', 'ZEPHIR_METHOD_GLOBALS_PTR', $compilationContext->branchManager->getCurrentBranch());
                $methodGlobals->setMustInitNull(true);
                $methodGlobals->increaseUses();
                $methodGlobals->setReusable(false);
                $methodGlobals->setReadOnly(true);
                $methodGlobals->setUsed(true);
                $compilationContext->symbolTable->addRawVariable($methodGlobals);
            }

            /**
             * The frame and its slots are declared on the C stack with the
             * other variables (see below), so opening it allocates nothing.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2798
             */
            $frameSlots = $this->memoryFrameSlots($symbolTable);
            $codePrinter->preOutput(
                "\t" . sprintf(
                    'zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, %s, %d, __func__);',
                    $frameSlots > 0 ? 'ZEPHIR_METHOD_SLOTS' : 'NULL',
                    $frameSlots
                )
            );
            $codePrinter->preOutput("\t" . 'ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;');

            if ($frameSlots > 0) {
                $frameDeclarations[] = "\t" . 'zval *ZEPHIR_METHOD_SLOTS[' . $frameSlots . '];';
            }
            $frameDeclarations[] = "\t" . 'zephir_method_globals ZEPHIR_METHOD_GLOBALS;';
        }

        /**
         * Check if there are unused variables.
         */
        $usedVariables = [];
        $completeName  = $this->getClassDefinition()?->getCompleteName() ?: '[unknown]';
        $thisUnused = false;

        foreach ($symbolTable->getVariables() as $variable) {
            if ($variable->getNumberUses() <= 0) {
                if (!$variable->isExternal()) {
                    $compilationContext->logger->warning(
                        'Variable "'
                        . $variable->getName()
                        . '" declared but not used in '
                        . $completeName
                        . '::'
                        . $this->getDeclaredName(),
                        ['unused-variable', $variable->getOriginal()]
                    );
                    continue;
                }

                $compilationContext->logger->warning(
                    'Variable "'
                    . $variable->getName()
                    . '" declared but not used in '
                    . $completeName
                    . '::'
                    . $this->getDeclaredName(),
                    ['unused-variable-external', $variable->getOriginal()]
                );
            }

            if (
                'this_ptr' !== $variable->getName() &&
                'return_value' !== $variable->getName() &&
                'return_value_ptr' !== $variable->getName()
            ) {
                $type = $variable->getType();
                // Native string params use zend_string * instead of zval for declaration
                if ($type === 'string' && $variable->isNativeString()) {
                    $type = 'zend_string';
                }
                if (!isset($usedVariables[$type])) {
                    $usedVariables[$type] = [];
                }

                $usedVariables[$type][] = $variable;
            }

            if ('this_ptr' === $variable->getName() && !$variable->isUsed()) {
                $thisUnused = true;
            }
        }

        /**
         * Check if there are assigned but not used variables
         * Warn whenever a variable is unused aside from its declaration. What
         * is assigned to a reference is read under its other names.
         */
        foreach ($symbolTable->getVariables() as $variable) {
            if ($variable->isExternal() || $variable->isTemporal() || $symbolTable->isAliased($variable)) {
                continue;
            }

            if (
                'this_ptr' === $variable->getName() ||
                'return_value' === $variable->getName() ||
                'return_value_ptr' === $variable->getName() ||
                'ZEPHIR_LAST_CALL_STATUS' === $variable->getName()
            ) {
                continue;
            }

            if (!$variable->isUsed()) {
                $node = $variable->getLastUsedNode();
                if (is_array($node)) {
                    $expression = $node['expr'] ?? $node;
                    $compilationContext->logger->warning(
                        'Variable "'
                        . $variable->getName()
                        . '" assigned but not used in '
                        . $completeName
                        . '::'
                        . $this->getDeclaredName(),
                        ['unused-variable', $expression]
                    );
                } else {
                    $compilationContext->logger->warning(
                        'Variable "'
                        . $variable->getName()
                        . '" assigned but not used in '
                        . $completeName
                        . '::'
                        . $this->getDeclaredName(),
                        ['unused-variable', $variable->getOriginal()]
                    );
                }
            }

            /**
             * The counterpart of the check above: read, but nothing ever wrote
             * to it. The value now reads as null, which is what PHP evaluates
             * an unset variable to, and PHP says so at runtime. Zephir knows it
             * at compile time, so it says so here.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2654
             */
            if ($variable->getNumberUses() > 0 && $variable->isNeverAssigned()) {
                $compilationContext->logger->warning(
                    'Variable "'
                    . $variable->getName()
                    . '" read but never assigned in '
                    . $completeName
                    . '::'
                    . $this->getDeclaredName(),
                    ['unassigned-variable', $variable->getOriginal()]
                );
            }

            /**
             * The middle case between the two above: something does write to
             * it, but not on every path that reaches a read. PHP evaluates such
             * a read as null and says so at runtime; the compiler now makes the
             * value null too and says so here.
             *
             * Never both this and `unassigned-variable`: registering the slot
             * leaves a variant init behind, which is what isNeverAssigned()
             * rules out.
             *
             * `??`, `isset` and `empty` take an unset variable silently in PHP.
             * A native local is still reported: it reads as 0, not as null.
             *
             * @see Variable::isReadBeforeAssignment()
             * @see https://github.com/zephir-lang/zephir/issues/2679
             */
            if (
                $variable->isReadBeforeAssignment()
                && !($variable->isComplexZval() && $symbolTable->isOnlyReadSilently($variable->getName()))
            ) {
                $compilationContext->logger->warning(
                    'Variable "'
                    . $variable->getName()
                    . '" may be read before it is assigned in '
                    . $completeName
                    . '::'
                    . $this->getDeclaredName()
                    . ', consider initializing it at its declaration',
                    ['conditional-initialization', $variable->getOriginal()]
                );
            }
        }

        if (count($usedVariables)) {
            $codePrinter->preOutputBlankLine();
        }

        /**
         * ZEND_PARSE_PARAMETERS
         *
         * Generator steps skip it: they are invoked C-to-C by the kernel with
         * the resuming caller's execute_data, whose argument frame has no
         * relation to the step's own parameter (the generator object arrives
         * via the trailing _ext pointer).
         *
         * Internal methods skip it for exactly the same reason: the
         * ZEPHIR_CALL_INTERNAL_METHOD_P* macros pass the caller's execute_data
         * straight through and hand the real arguments over as trailing _ext
         * pointers. Parsing that frame read the caller's arguments instead of
         * the callee's, and crashed outright whenever the two arities differed
         * (#2021).
         */
        $tempCodePrinter = new Printer();
        if (
            $this->parameters instanceof Parameters
            && $this->parameters->count() > 0
            && $this->parsesParameters()
        ) {
            // Do not declare variable when it is not needed.
            if ($this->parameters->hasNullableParameters()) {
                $tempCodePrinter->output("\t" . 'bool is_null_true = 1;');
            }

            $maxParameters = $this->parameters->hasVariadicParameter()
                ? '-1'
                : (string) $this->parameters->count();

            $tempCodePrinter->output(
                sprintf(
                    "\t" . 'ZEND_PARSE_PARAMETERS_START(%d, %s)',
                    $this->parameters->countRequiredParameters(),
                    $maxParameters
                )
            );

            foreach ($requiredParams as $requiredParam) {
                $tempCodePrinter->output(
                    "\t\t" . $this->detectParam($this->shadowParameter($requiredParam), $compilationContext)
                );
            }

            if (!empty($optionalParams)) {
                $tempCodePrinter->output("\t\t" . 'Z_PARAM_OPTIONAL');

                foreach ($optionalParams as $optionalParam) {
                    $tempCodePrinter->output(
                        "\t\t" . $this->detectParam($this->shadowParameter($optionalParam), $compilationContext)
                    );
                }
            }

            $tempCodePrinter->output("\t" . 'ZEND_PARSE_PARAMETERS_END();');

            foreach ($this->unionParameterChecks() as $check) {
                $tempCodePrinter->output("\t" . $check);
            }
        }

        $codePrinter->preOutput($tempCodePrinter->getOutput());

        /**
         * Declare the inline cache records of the call sites in this function,
         * at function scope so every nested block reaches them. `ZEND_TLS` is
         * `static`, and thread local under ZTS.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2790
         */
        if ($compilationContext->callCacheCounter > 0) {
            $codePrinter->preOutput(
                "\t" . 'ZEND_TLS zephir_method_cache _zephir_call_cache['
                . $compilationContext->callCacheCounter . '];'
            );
        }

        /**
         * The same for the cache records of the static property accesses.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2805
         */
        if ($compilationContext->staticPropertyCacheCounter > 0) {
            $codePrinter->preOutput(
                "\t" . 'ZEND_TLS zephir_static_property_cache _zephir_sprop_cache['
                . $compilationContext->staticPropertyCacheCounter . '];'
            );
        }

        /**
         * The same for the literal array keys, property names and superglobal
         * names, each made once for the process the first time it is used (see
         * Backend::internedString()).
         *
         * @see https://github.com/zephir-lang/zephir/issues/2794
         */
        if (!empty($compilationContext->internedStrings)) {
            $codePrinter->preOutput(
                "\t" . 'ZEND_TLS zend_string *_zephir_interned['
                . count($compilationContext->internedStrings) . '];'
            );
        }

        /**
         * Generate the variable definition for variables used.
         */
        $initCode = sprintf(
            "\t%s",
            implode(
                PHP_EOL . "\t",
                $compilationContext->backend->declareVariables(
                    $this,
                    $usedVariables
                )
            )
        );

        $codePrinter->preOutput($initCode);

        foreach ($frameDeclarations as $frameDeclaration) {
            $codePrinter->preOutput($frameDeclaration);
        }

        /**
         * Finalize the method compilation.
         *
         * Whether control can reach the closing brace of the body that was just
         * emitted. A method with no body at all reaches it: converting its
         * parameters already opened the memory frame, and there is nothing left
         * to close it. A generator creator does not - generatorCreatorCode()
         * replaced its body and ended it with its own restore and `return`.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2716
         */
        $reachesEnd = !$this->isGeneratorCreator()
            && !$this->leavesMethod(
                $this->statementsOutcome($this->statements?->getStatements() ?? [])
            );

        if ($reachesEnd) {
            if ($this->isGeneratorStep()) {
                /* Falling off the end finishes the generator (getReturn() => NULL). */
                $genVariable = $compilationContext->symbolTable->getVariableForRead(
                    GeneratorTransformer::GEN_PARAM,
                    $compilationContext
                );
                $codePrinter->output(
                    "\t" . 'zephir_generator_finish('
                    . $compilationContext->backend->getVariableCode($genVariable)
                    . ', NULL);'
                );
            }

            if ($this->returnsReference()) {
                $compilationContext->headersManager->add('kernel/reference');
                $codePrinter->output("\t" . 'zephir_return_reference(return_value, NULL);');
            }

            if ($symbolTable->getMustGrownStack()) {
                $compilationContext->headersManager->add('kernel/memory');
                $codePrinter->output("\t" . 'ZEPHIR_MM_RESTORE();');
            }

            /**
             * If a method has return-type hints we need to ensure the last
             * statement is a 'return' statement.
             *
             * A method with no body of its own is exempt. Writing `{}` is how
             * an interface-shaped stub is declared in Zephir - see
             * stub/oo/oonativeimplements.zep - and the error has no statement to
             * point at, which is exactly when getLastStatement() is empty.
             */
            if ($this->hasReturnTypes() && !empty($this->statements?->getLastStatement())) {
                throw new CompilerException(
                    'Reached end of the method without returning a valid type specified in the return-type hints',
                    $this->expression['return-type']
                );
            }
        }

        $compilationContext->backend->onPostCompile($this, $compilationContext);

        /**
         * Remove macros that grow/restore the memory frame stack if it wasn't used.
         */
        $code = $this->removeMemoryStackReferences($symbolTable, $codePrinter->getOutput());

        /**
         * Generator step post-processing:
         *  - expand every yield-point save marker with the per-slot save
         *    sequence (the full local set is only known now);
         *  - make first-init macros resume-safe: restored locals are already
         *    observed in the fresh frame, so plain INIT/observe would
         *    double-observe (debug builds abort) or leak.
         */
        if ($this->isGeneratorStep()) {
            $code = str_replace(
                '//%ZEPHIR_GEN_SAVE%',
                $this->generatorSaveCode($compilationContext),
                $code
            );
            $code = str_replace('ZEPHIR_INIT_VAR(', 'ZEPHIR_INIT_NVAR(', $code);
            $code = str_replace('zephir_memory_observe(', 'ZEPHIR_OBS_NVAR(', $code);
        }

        /**
         * Remove unused this_ptr variable.
         */
        if ($thisUnused) {
            $code = str_replace("\t" . 'zval *this_ptr = getThis();' . PHP_EOL, '', $code);
        }

        $code = preg_replace("/(\R){3,}/", "$1", $code);

        /**
         * Restore the compilation context
         */
        $oldCodePrinter->output($code, false);
        $compilationContext->codePrinter = $oldCodePrinter;

        $compilationContext->branchManager = null;
        $compilationContext->cacheManager  = null;
        $compilationContext->typeInference = null;

        $codePrinter->clear();
    }

    /**
     * Determine Z_PARAM_*
     *
     * @throws Exception
     */
    public function detectParam(array $parameter, CompilationContext $compilationContext): string
    {
        $name = $parameter['name'];
        if (!isset($parameter['data-type'])) {
            return sprintf('Z_PARAM_ZVAL(%s)', $name);
        }

        /**
         * In case of unknown type, just return generic param type.
         */
        $hasDefaultNull = isset($parameter['default']['type']) && $parameter['default']['type'] === 'null';
        if ($hasDefaultNull) {
            $param = sprintf('Z_PARAM_ZVAL_OR_NULL(%s)', $name);
        } else {
            $param = sprintf('Z_PARAM_ZVAL(%s)', $name);
        }

        switch ($parameter['data-type']) {
            case 'array':
                if ($hasDefaultNull) {
                    $param = sprintf('ZEPHIR_Z_PARAM_ARRAY_OR_NULL(%s, %s_param)', $name, $name);
                } else {
                    $param = sprintf('ZEPHIR_Z_PARAM_ARRAY(%s, %s_param)', $name, $name);
                }

                break;

            case 'bool':
                if ($hasDefaultNull) {
                    $param = sprintf('Z_PARAM_BOOL_OR_NULL(%s, is_null_true)', $name);
                } else {
                    $param = sprintf('Z_PARAM_BOOL(%s)', $name);
                }

                break;

            case 'double':
            case 'float':
                if ($hasDefaultNull) {
                    $param = sprintf('Z_PARAM_DOUBLE_OR_NULL(%s, is_null_true)', $name);
                } else {
                    $param = sprintf('Z_PARAM_DOUBLE(%s)', $name);
                }

                break;

            case 'int':
            case 'uint':
            case 'long':
            case 'ulong':
                if ($hasDefaultNull) {
                    $param = sprintf('Z_PARAM_LONG_OR_NULL(%s, is_null_true)', $name);
                } else {
                    $param = sprintf('Z_PARAM_LONG(%s)', $name);
                }

                break;

            case 'char':
            case 'uchar':
                if ($hasDefaultNull) {
                    $param = sprintf('Z_PARAM_ZVAL_OR_NULL(%s_param)', $name);
                } else {
                    $param = sprintf('Z_PARAM_ZVAL(%s_param)', $name);
                }

                break;

            case 'object':
                if ($hasDefaultNull) {
                    $param = sprintf('Z_PARAM_OBJECT_OR_NULL(%s)', $name);
                } else {
                    $param = sprintf('Z_PARAM_OBJECT(%s)', $name);
                }

                break;

            case 'callable':
                if ($hasDefaultNull) {
                    $param = sprintf('ZEPHIR_Z_PARAM_CALLABLE_OR_NULL(%s)', $name);
                } else {
                    $param = sprintf('ZEPHIR_Z_PARAM_CALLABLE(%s)', $name);
                }

                break;

            case 'resource':
                if ($hasDefaultNull) {
                    $param = sprintf('Z_PARAM_RESOURCE_OR_NULL(%s)', $name);
                } else {
                    $param = sprintf('Z_PARAM_RESOURCE(%s)', $name);
                }

                break;

            case 'string':
                $variable = $compilationContext->symbolTable->getVariable($name);
                if ($variable && $variable->isNativeString()) {
                    if ($hasDefaultNull) {
                        $param = sprintf('Z_PARAM_STR_OR_NULL(%s)', $name);
                    } else {
                        $param = sprintf('Z_PARAM_STR(%s)', $name);
                    }
                } else {
                    if ($hasDefaultNull) {
                        $param = sprintf('ZEPHIR_Z_PARAM_STR_OR_NULL(%s_param)', $name);
                    } else {
                        $param = sprintf('ZEPHIR_Z_PARAM_STR(%s_param)', $name);
                    }
                }

                break;

            case 'variable':
                if (
                    isset($parameter['cast']) &&
                    $parameter['cast']['type'] === 'variable' &&
                    $parameter['cast']['value'] &&
                    $this->classDefinition !== null
                ) {
                    $classEntry = (new ClassEntry($parameter['cast']['value'], $compilationContext))->get();
                    if ($hasDefaultNull) {
                        $param = sprintf('Z_PARAM_OBJECT_OF_CLASS_OR_NULL(%s, %s)', $name, $classEntry);
                    } else {
                        $param = sprintf('Z_PARAM_OBJECT_OF_CLASS(%s, %s)', $name, $classEntry);
                    }
                }

                break;
        }

        return $param;
    }

    /**
     * Returns arginfo name for current method.
     */
    public function getArgInfoName(?Definition $classDefinition = null): string
    {
        if ($classDefinition instanceof Definition) {
            return sprintf(
                'arginfo_%s_%s_%s',
                strtolower($classDefinition->getCNamespace()),
                strtolower($classDefinition->getName()),
                strtolower($this->getName())
            );
        }

        return sprintf('arginfo_%s', strtolower($this->getInternalName()));
    }

    /**
     * Returns the call gatherer pass information.
     */
    public function getCallGathererPass(): CallGathererPass
    {
        return $this->callGathererPass;
    }

    /**
     * Whether the call gatherer pass ran, which it only does for a method with
     * a body. Callers that reach for the pass outside compilation have to ask,
     * because the getter above is not nullable.
     */
    public function hasCallGathererPass(): bool
    {
        return null !== $this->callGathererPass;
    }

    /**
     * The context preCompile() ran in, or null before it has run.
     *
     * Functions used to reach it through the call gatherer pass, which only
     * exists for a non-empty body with that optimization on, so turning it
     * off or writing `function f() {}` crashed the compiler (#2731).
     */
    public function getPreCompilationContext(): ?CompilationContext
    {
        return $this->preCompilationContext;
    }

    /**
     * Returns the class definition where the method was declared.
     */
    public function getClassDefinition(): ?Definition
    {
        return $this->classDefinition;
    }

    /**
     * Returns the raw docblock.
     */
    public function getDocBlock(): ?string
    {
        return $this->docblock;
    }

    public function getInternalName(): string
    {
        $classDefinition = $this->getClassDefinition();

        return 'zep_' . $classDefinition->getCNamespace() . '_' . $classDefinition->getName() . '_' . $this->getName();
    }

    /**
     * the starting line of the method in the source file.
     */
    public function getLine(): mixed
    {
        return $this->expression['line'] ?? null;
    }

    public function getMayBeArgTypes(): array
    {
        return $this->mayBeArgTypes;
    }

    /**
     * Returns the C-modifier flags the method of a class or a trait registers with.
     *
     * An `abstract static` method registers without ZEND_ACC_ABSTRACT, which
     * zend_register_functions() refuses there with a startup warning; the class
     * marks it once registered (see Definition::compileAbstractStaticMethods()).
     *
     * @throws Exception
     */
    public function getModifiers(): string
    {
        $modifiers = [];
        foreach ($this->visibility as $visibility) {
            switch ($visibility) {
                case 'public':
                    $modifiers['ZEND_ACC_PUBLIC'] = $visibility;
                    break;

                case 'protected':
                    $modifiers['ZEND_ACC_PROTECTED'] = $visibility;
                    break;

                case 'private':
                    $modifiers['ZEND_ACC_PRIVATE'] = $visibility;
                    break;

                case 'static':
                    $modifiers['ZEND_ACC_STATIC'] = $visibility;
                    break;

                case 'final':
                    $modifiers['ZEND_ACC_FINAL'] = $visibility;
                    break;

                case 'abstract':
                    $modifiers['ZEND_ACC_ABSTRACT'] = $visibility;
                    break;

                case 'deprecated':
                    $modifiers['ZEND_ACC_DEPRECATED'] = $visibility;
                    break;

                case 'inline':
                case 'scoped':
                case 'internal':
                    break;

                default:
                    throw new Exception('Unknown modifier "' . $visibility . '"');
            }
        }

        if ('__construct' === $this->name) {
            $modifiers['ZEND_ACC_CTOR'] = true;
        } elseif ('__destruct' === $this->name) {
            $modifiers['ZEND_ACC_DTOR'] = true;
        }

        if (isset($modifiers['ZEND_ACC_STATIC'])) {
            unset($modifiers['ZEND_ACC_ABSTRACT']);
        }

        return implode('|', array_keys($modifiers));
    }

    /**
     * Returns the method name as written in the .zep source.
     *
     * Same as {@see getName()} unless this method is a compiler-generated copy
     * of another one, in which case it is the name of the method it copies.
     */
    public function getDeclaredName(): string
    {
        return $this->declaredName ?? $this->name;
    }

    /**
     * Returns the method name.
     */
    public function getName(): string
    {
        return $this->name;
    }

    /**
     * Returns the number of parameters the method has.
     */
    public function getNumberOfParameters(): int
    {
        if ($this->parameters instanceof Parameters) {
            return $this->parameters->count();
        }

        return 0;
    }

    /**
     * Whether the method declares a variadic parameter (e.g. `...rest`) and
     * therefore accepts an unbounded number of trailing arguments.
     */
    public function isVariadic(): bool
    {
        return $this->parameters instanceof Parameters
            && $this->parameters->hasVariadicParameter();
    }

    /**
     * Returns the number of required parameters the method has.
     */
    public function getNumberOfRequiredParameters(): int
    {
        if ($this->parameters === null) {
            return 0;
        }

        $required = 0;
        foreach ($this->parameters->getParameters() as $parameter) {
            if (!empty($parameter['variadic'])) {
                continue;
            }
            /**
             * Presence, not value: a reflected parameter stores the raw PHP
             * default, which is `null` for `?T $x = null` (#2763).
             */
            if (!array_key_exists('default', $parameter)) {
                ++$required;
            }
        }

        return $required;
    }

    public function getOptimizedMethod(): self
    {
        $optimizedName   = $this->getName() . '_zephir_internal_call';
        $optimizedMethod = $this->classDefinition->getMethod($optimizedName, false);
        if (!$optimizedMethod || !$this->optimizable) {
            return $this;
        }

        return $optimizedMethod;
    }

    /**
     * Returns the parameters.
     */
    public function getParameters(): ?Parameters
    {
        return $this->parameters;
    }

    /**
     * Returns the parsed docblock.
     */
    public function getParsedDocBlock(): ?Docblock
    {
        if ($this->parsedDocblock) {
            return $this->parsedDocblock;
        }

        if ($this->docblock === null) {
            return null;
        }

        $parser               = new DocblockParser('/' . $this->docblock . '/');
        $this->parsedDocblock = $parser->parse();

        return $this->parsedDocblock;
    }

    /**
     * Returned class-type hints by the method.
     */
    public function getReturnClassTypes(): array
    {
        return $this->returnClassTypes;
    }

    /**
     * The returned class-type hints as fully qualified names, for a call
     * made on `$receiver` from any file.
     *
     * A name resolves where the method is written: through the namespace and
     * `use` aliases of its file, or of its trait's file when the method was
     * merged from a trait, never through those of the calling file.
     * `self` and `static` stand for the receiver and `parent` for the class it
     * extends, so a chained call is checked on the class the call was made on.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2824
     * @see https://github.com/zephir-lang/zephir/issues/2505
     *
     * @return string[]
     */
    public function resolveReturnClassTypes(Definition $receiver, CompilationContext $context): array
    {
        $scope = $this->declaringScope($context);

        $resolved = [];
        foreach ($this->returnClassTypes as $classType) {
            $resolved[] = match (strtolower($classType)) {
                'self', 'static' => $receiver->getCompleteName(),
                'parent'         => $receiver->getExtendsClass() ?: $classType,
                default          => null === $scope?->getAliasManager()
                    ? $context->getFullName($classType)
                    : Name::fetchFQN($classType, $scope->getSourceNamespace(), $scope->getAliasManager()),
            };
        }

        return $resolved;
    }

    /**
     * The definition whose file the method is written in: its trait's when it
     * was merged from one, or else its class's.
     */
    private function declaringScope(CompilationContext $context): ?Definition
    {
        $trait = $this->getDeclaringTrait();
        if (null !== $trait) {
            $definition = $context->compiler->getClassDefinition($trait);

            return $definition instanceof Definition ? $definition : null;
        }

        return $this->classDefinition;
    }

    /**
     * Returned type hints by the method.
     */
    public function getReturnTypes(): array
    {
        return $this->returnTypes;
    }

    public function getReturnTypesRaw(): array
    {
        return $this->returnTypesRaw;
    }

    /**
     * Return shortcut method name.
     */
    public function getShortcutName(): mixed
    {
        return $this->expression['name'];
    }

    /**
     * Getter for statements block.
     */
    public function getStatementsBlock(): StatementsBlock
    {
        return $this->statements;
    }

    /**
     * Returns method visibility modifiers.
     */
    public function getVisibility(): array
    {
        return $this->visibility;
    }

    /**
     * A nullable `array` or `string` parameter held in a zval is converted by
     * zephir_get_arrval() or zephir_get_strval(), which turn an explicit null
     * into [] or "". Such a null takes the default branch, as PHP keeps it.
     */
    private function convertsNullArgument(array $parameter, string $dataType, Variable $targetVar): bool
    {
        return in_array($dataType, ['array', 'string'], true)
            && !$targetVar->isNativeString()
            && 'null' === ($parameter['default']['type'] ?? null);
    }

    /**
     * Issue #1706: how control leaves a `switch` statement.
     *
     * Every clause has to end up leaving the method, because any of them can be
     * the one that matches. A clause that neither leaves nor jumps away falls
     * through into the clause written after it (issue #1704), so it leaves
     * exactly when that next clause does - which leaves the last clause having
     * to leave on its own. Without a `default` clause a non-matching value
     * skips the whole `switch`, so it is never exhaustive.
     */
    private function switchOutcome(array $statement): string
    {
        if (empty($statement['clauses']) || !is_array($statement['clauses'])) {
            return self::OUTCOME_FALLS;
        }

        $clauses    = array_values($statement['clauses']);
        $hasDefault = false;
        foreach ($clauses as $clause) {
            if ('default' === ($clause['type'] ?? null)) {
                $hasDefault = true;
                break;
            }
        }

        if (!$hasDefault) {
            return self::OUTCOME_FALLS;
        }

        /**
         * Walk backwards so that each clause can be answered against the one it
         * falls into. Past the last clause control leaves the `switch` without
         * leaving the method, hence the initial false.
         */
        $nextClauseLeaves = false;
        $throws           = false;
        for ($index = count($clauses) - 1; $index >= 0; --$index) {
            $outcome = $this->statementsOutcome($clauses[$index]['statements'] ?? []);

            if (self::OUTCOME_JUMPS === $outcome) {
                /**
                 * A `break`/`continue` leaves the `switch` without leaving the
                 * method, so the method can still fall off its end.
                 */
                return self::OUTCOME_FALLS;
            }

            if (self::OUTCOME_FALLS === $outcome && !$nextClauseLeaves) {
                return self::OUTCOME_FALLS;
            }

            $throws           = $throws || self::OUTCOME_THROWS === $outcome;
            $nextClauseLeaves = true;
        }

        return $throws ? self::OUTCOME_THROWS : self::OUTCOME_RETURNS;
    }

    /**
     * How control leaves a list of statements, as far as the enclosing method
     * is concerned.
     *
     * The scan stops at the first statement that transfers control
     * unconditionally, so a dead `break` written after a `return` as padding is
     * never reached and cannot mask the `return` in front of it.
     *
     * @see https://github.com/zephir-lang/zephir/issues/1704
     */
    private function statementsOutcome(array $statements): string
    {
        foreach ($statements as $statement) {
            $outcome = $this->statementOutcome($statement);

            if (self::OUTCOME_FALLS !== $outcome) {
                return $outcome;
            }
        }

        return self::OUTCOME_FALLS;
    }

    /**
     * Whether an outcome takes control out of the method, by either of the two
     * ways it can go: a `return` or a `throw`. The two are told apart only so
     * that a catch-less `try` can swallow the throw; everywhere else they mean
     * the same thing.
     */
    private function leavesMethod(string $outcome): bool
    {
        return self::OUTCOME_RETURNS === $outcome || self::OUTCOME_THROWS === $outcome;
    }

    /**
     * How control leaves a single statement. Anything that does not transfer
     * control of its own accord just falls through to the next one.
     */
    private function statementOutcome(array $statement): string
    {
        $type = $statement['type'] ?? null;

        if ('return' === $type) {
            return self::OUTCOME_RETURNS;
        }

        if ('throw' === $type) {
            return self::OUTCOME_THROWS;
        }

        if ('break' === $type || 'continue' === $type) {
            return self::OUTCOME_JUMPS;
        }

        if ('if' === $type) {
            return $this->ifOutcome($statement);
        }

        if ('try-catch' === $type) {
            return $this->tryCatchOutcome($statement);
        }

        if (in_array($type, self::LOOP_TYPES, true)) {
            return $this->loopOutcome($statement);
        }

        if ('switch' === $type) {
            /**
             * A `switch` swallows its own `break`s, so it either leaves the
             * method on every path or control continues after it.
             */
            return $this->switchOutcome($statement);
        }

        return self::OUTCOME_FALLS;
    }

    /**
     * How control leaves a `try`/`catch`.
     *
     * Without `catch` clauses normal flow simply continues with the outcome of
     * the `try` body - and a body that leaves by throwing is no exception:
     * TryCatchStatement::compile() emits `zend_clear_exception()` for a
     * catch-less `try`, so the throw is swallowed and control carries on after
     * the statement. With `catch` clauses every body has to leave the method
     * for the statement as a whole to do so, because any of them can be the one
     * that runs.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2716
     */
    private function tryCatchOutcome(array $statement): string
    {
        $bodyOutcome = $this->statementsOutcome($statement['statements'] ?? []);
        $catches     = $statement['catches'] ?? [];

        if (empty($catches)) {
            return self::OUTCOME_THROWS === $bodyOutcome ? self::OUTCOME_FALLS : $bodyOutcome;
        }

        $outcomes = [$bodyOutcome];

        foreach ($catches as $catch) {
            $outcomes[] = $this->statementsOutcome($catch['statements'] ?? []);
        }

        if (in_array(self::OUTCOME_JUMPS, $outcomes, true)) {
            return self::OUTCOME_JUMPS;
        }

        if (in_array(self::OUTCOME_FALLS, $outcomes, true)) {
            return self::OUTCOME_FALLS;
        }

        /**
         * A `catch` clause may match the thrown class, so the statement is not
         * reported as throwing on to an enclosing catch-less `try`. Whether the
         * clauses really cover every thrown class is not decidable here.
         */
        return self::OUTCOME_RETURNS;
    }

    /**
     * How control leaves a loop.
     *
     * A loop whose condition is not a constant truth - and every `for`, whose
     * iterand can be empty - may run zero times, so control just continues
     * after it. An infinite loop is left only by a `break` that targets it;
     * without one the code after the loop is unreachable and the sole way out
     * is a `return`/`throw`.
     *
     * The two are not told apart here: a loop whose only exit is a `throw` is
     * reported as returning, so an enclosing catch-less `try` does not learn
     * that it would swallow that throw. Nothing in the tree writes that shape.
     */
    private function loopOutcome(array $statement): string
    {
        if (!$this->isInfiniteLoop($statement)) {
            return self::OUTCOME_FALLS;
        }

        return $this->containsLoopBreak($statement['statements'] ?? [])
            ? self::OUTCOME_FALLS
            : self::OUTCOME_RETURNS;
    }

    /**
     * Tells whether a loop can only be left by jumping out of it: a `loop`, or
     * a `while`/`do-while` whose condition is a literal truth.
     */
    private function isInfiniteLoop(array $statement): bool
    {
        $type = $statement['type'] ?? null;

        if ('loop' === $type) {
            return true;
        }

        if ('while' !== $type && 'do-while' !== $type) {
            return false;
        }

        $expr     = $statement['expr'] ?? [];
        $exprType = $expr['type'] ?? null;

        if ('bool' === $exprType) {
            return 'true' === ($expr['value'] ?? null);
        }

        return 'int' === $exprType && 0 !== (int) ($expr['value'] ?? 0);
    }

    /**
     * Tells whether a loop body holds a `break` that targets that loop.
     *
     * The walk enters `if` arms and `try`/`catch` bodies, but stops at a nested
     * loop or `switch`, each of which captures a `break` of its own.
     */
    private function containsLoopBreak(array $statements): bool
    {
        foreach ($statements as $statement) {
            $type = $statement['type'] ?? null;

            if ('break' === $type) {
                return true;
            }

            if ('if' === $type) {
                $bodies = [
                    $statement['statements'] ?? [],
                    $statement['else_statements'] ?? [],
                ];

                foreach ($statement['elseif_statements'] ?? [] as $elseIf) {
                    $bodies[] = $elseIf['statements'] ?? [];
                }
            } elseif ('try-catch' === $type) {
                $bodies = [$statement['statements'] ?? []];

                foreach ($statement['catches'] ?? [] as $catch) {
                    $bodies[] = $catch['statements'] ?? [];
                }
            } else {
                continue;
            }

            foreach ($bodies as $body) {
                if ($this->containsLoopBreak($body)) {
                    return true;
                }
            }
        }

        return false;
    }

    /**
     * How control leaves an `if` statement, taking every arm into account: the
     * `if` body, each `elseif` body, and either the `else` body or - when there
     * is none - the implicit arm on which execution simply continues.
     *
     * An arm that jumps out makes the whole statement able to jump out, which
     * is what stops a `break` hidden in a branch from being mistaken for an
     * exhaustive clause.
     */
    private function ifOutcome(array $statement): string
    {
        $arms = [$this->statementsOutcome($statement['statements'] ?? [])];

        foreach ($statement['elseif_statements'] ?? [] as $elseIf) {
            $arms[] = $this->statementsOutcome($elseIf['statements'] ?? []);
        }

        $arms[] = isset($statement['else_statements'])
            ? $this->statementsOutcome($statement['else_statements'])
            : self::OUTCOME_FALLS;

        if (in_array(self::OUTCOME_JUMPS, $arms, true)) {
            return self::OUTCOME_JUMPS;
        }

        if (in_array(self::OUTCOME_FALLS, $arms, true)) {
            return self::OUTCOME_FALLS;
        }

        /**
         * Every arm leaves the method. Saying so as a throw when any of them
         * throws keeps that visible to an enclosing catch-less `try`, which
         * would swallow it and carry on.
         */
        return in_array(self::OUTCOME_THROWS, $arms, true)
            ? self::OUTCOME_THROWS
            : self::OUTCOME_RETURNS;
    }

    /**
     * Checks whether the method has a specific modifier.
     */
    public function hasModifier(string $modifier): bool
    {
        return in_array($modifier, $this->visibility);
    }

    /**
     * Returns the number of parameters the method has.
     */
    public function hasParameters(): bool
    {
        return $this->parameters instanceof Parameters && $this->parameters->count() > 0;
    }

    /**
     * Checks if the method has return-type or cast hints.
     */
    public function hasReturnTypes(): bool
    {
        return count($this->returnTypes) || count($this->returnClassTypes);
    }

    public function hasReturnTypesRaw(): bool
    {
        return !empty($this->returnTypesRaw);
    }

    /**
     * Checks is abstract method?
     */
    public function isAbstract(): bool
    {
        return $this->isAbstract;
    }

    /**
     * Checks whether the method is bundled.
     */
    public function isBundled(): bool
    {
        return $this->isBundled;
    }

    /**
     * Check whether the current method is a constructor.
     */
    public function isConstructor(): bool
    {
        return '__construct' === $this->name;
    }

    public function isDeprecated(): bool
    {
        return !empty($this->visibility) && in_array('deprecated', $this->visibility, true);
    }

    /**
     * Checks whether the method is empty.
     */
    public function isEmpty(): bool
    {
        return $this->statements->isEmpty();
    }

    /**
     * Checks whether the method is final.
     */
    public function isFinal(): bool
    {
        return $this->isFinal;
    }

    /**
     * Checks whether the method body contains a `yield` statement, which
     * means the method is a PHP generator. Result is cached; the underlying
     * AST walk runs at most once per method instance. Returns false when the
     * method has no statements block (abstract/external methods).
     *
     * Code-generation of generator bodies is not yet implemented;
     * The API is exposed now so passes and future codegen can branch on it cleanly.
     *
     * @see https://github.com/zephir-lang/zephir/issues/1849
     */
    public function isGenerator(): bool
    {
        if ($this->isGenerator !== null) {
            return $this->isGenerator;
        }

        if (!$this->statements instanceof StatementsBlock) {
            return $this->isGenerator = false;
        }

        return $this->isGenerator = (new YieldDetector())->detect(
            $this->statements->getStatements()
        );
    }

    /**
     * Raw method AST node (used by generator diagnostics for file/line info).
     */
    public function getExpression(): array
    {
        return $this->expression ?: [];
    }

    /**
     * The trait this member was merged from, or null when the class declares
     * it itself.
     */
    public function getDeclaringTrait(): ?string
    {
        return $this->expression['declaring-trait'] ?? null;
    }

    /**
     * The `#[...]` attributes written on this method. Parameter attributes are
     * read straight off the raw parameter nodes, which Parameters keeps as-is.
     *
     * @return Attribute[]
     */
    public function getAttributes(): array
    {
        return $this->attributes ??= Attribute::listFromNode($this->expression);
    }

    /**
     * Marks this method as a generator creator and wires its hidden step
     * method. The creator keeps signature/arginfo but compiles to
     * "return new <Ns>\Generator(...)": its statements are detached (they
     * move to the step method).
     */
    public function setGeneratorStep(Method $step): void
    {
        $this->generatorStep = $step;
        $this->statements    = null;
    }

    public function setGeneratorCreator(Method $creator): void
    {
        $this->generatorCreator = $creator;
    }

    public function isGeneratorCreator(): bool
    {
        return $this->generatorStep instanceof Method;
    }

    public function isGeneratorStep(): bool
    {
        return $this->generatorCreator instanceof Method;
    }

    public function getGeneratorStep(): ?Method
    {
        return $this->generatorStep;
    }

    public function getGeneratorCreator(): ?Method
    {
        return $this->generatorCreator;
    }

    /**
     * Allocates the next 1-based yield suspension point while compiling a
     * generator step body (called by YieldStatement).
     */
    public function allocateYieldPoint(): int
    {
        return ++$this->yieldPoints;
    }

    public function getYieldPoints(): int
    {
        return $this->yieldPoints;
    }

    /**
     * Parameters of the creator method in declaration order: they occupy the
     * generator object's slots [0..P-1] (seeded by the creator, restored by
     * the step's dispatch block).
     */
    public function getCreatorParametersForStep(): array
    {
        return $this->parameters instanceof Parameters ? $this->parameters->getParameters() : [];
    }

    /**
     * Local variable type used inside the step body for a creator parameter.
     * The creator boxes every argument into a zval slot, so native-string
     * and cast parameters become plain zvals here.
     */
    private function generatorParamLocalType(array $parameter): string
    {
        if (!empty($parameter['variadic']) || isset($parameter['cast'])) {
            return 'variable';
        }

        return match ($parameter['data-type'] ?? 'variable') {
            'int', 'uint', 'long', 'ulong', 'char', 'uchar',
            'double', 'bool', 'array', 'string' => $parameter['data-type'],
            default                             => 'variable',
        };
    }

    /**
     * How a local is preserved across a suspension: boxed zval copy, boxed
     * scalar, or not at all (null). Cache pointers (fcall/ce/function/property
     * caches) are deliberately not saved — their `= NULL` declaration
     * initializers rerun on every step invocation, costing one re-lookup.
     */
    private function generatorSlotClass(Variable $variable): ?string
    {
        static $skipNames = [
            'this_ptr',
            'return_value',
            'return_value_ptr',
            'ZEPHIR_LAST_CALL_STATUS',
            'ZEPHIR_METHOD_GLOBALS_PTR',
            GeneratorTransformer::GEN_PARAM,
            GeneratorTransformer::GEN_PARAM . '_sub',
        ];

        if (in_array($variable->getName(), $skipNames, true)) {
            return null;
        }
        if (
            $variable->isSuperGlobal()
            || $variable->isClosureCapture()
            || $variable->isDoublePointer()
            || $variable->isNativeString()
            /* Non-tracked temps are statement-scoped by construction and are
             * (re)initialized with plain ZVAL_* macros: restoring a value
             * into them would leak it on the next in-place overwrite. */
            || !$variable->isMemoryTracked()
        ) {
            return null;
        }

        return match ($variable->getType()) {
            'variable', 'string', 'array', 'null', 'mixed'                   => 'zval',
            'int', 'uint', 'long', 'ulong', 'char', 'uchar', 'zend_ulong',
            'HashPosition'                                                   => 'long',
            'double'                                                         => 'double',
            'bool', 'zephir_ce_guard'                                        => 'bool',
            default                                                          => null,
        };
    }

    /**
     * Slot index map for the step's symbol table: creator parameters keep
     * their declaration index, every other suspendable local follows in
     * name order (deterministic regeneration).
     *
     * @var array<string, array{index: int, class: ?string, var: ?Variable}>
     */
    private array $generatorSlots = [];

    private function generatorBuildSlotMap(CompilationContext $compilationContext): void
    {
        $this->generatorSlots = [];
        $symbolTable          = $compilationContext->symbolTable;
        $index                = 0;

        foreach ($this->getGeneratorCreator()->getCreatorParametersForStep() as $parameter) {
            $variable = $symbolTable->getVariable($parameter['name']);

            $this->generatorSlots[$parameter['name']] = [
                'index' => $index++,
                'class' => $variable instanceof Variable ? $this->generatorSlotClass($variable) : null,
                'var'   => $variable,
            ];
        }

        $variables = $symbolTable->getVariables();
        ksort($variables, SORT_STRING);
        foreach ($variables as $name => $variable) {
            if (!$variable instanceof Variable || isset($this->generatorSlots[$name])) {
                continue;
            }
            if ($variable->getNumberUses() <= 0 && !$variable->isExternal()) {
                continue; // never declared
            }
            $class = $this->generatorSlotClass($variable);
            if (null === $class) {
                continue;
            }
            $this->generatorSlots[$name] = ['index' => $index++, 'class' => $class, 'var' => $variable];
        }
    }

    /**
     * The resume dispatch block injected between the method preamble and the
     * body: restore every suspendable local from its slot (UNDEF slots are
     * skipped), then jump to the suspension point recorded in the generator.
     */
    private function generatorDispatchCode(CompilationContext $compilationContext): string
    {
        $this->generatorBuildSlotMap($compilationContext);

        $genVariable = $compilationContext->symbolTable->getVariableForRead(
            GeneratorTransformer::GEN_PARAM,
            $compilationContext
        );
        $gen = $compilationContext->backend->getVariableCode($genVariable);

        $lines   = [];
        $lines[] = "\t" . '/* Generator resume dispatch (issue #1849) */';
        $lines[] = "\t" . 'zephir_generator_slots_ensure(' . $gen . ', ' . count($this->generatorSlots) . ');';

        foreach ($this->generatorSlots as $slot) {
            if (null === $slot['class'] || !$slot['var'] instanceof Variable) {
                continue;
            }
            $lines[] = "\t" . $this->generatorRestoreLine($slot, $gen, $compilationContext);
        }

        if ($this->yieldPoints > 0) {
            $lines[] = "\t" . 'switch (zephir_generator_get_state(' . $gen . ')) {';
            for ($n = 1; $n <= $this->yieldPoints; ++$n) {
                $lines[] = "\t\t" . 'case ' . $n . ': goto zephir_yield_resume_' . $n . ';';
            }
            $lines[] = "\t\t" . 'default: break;';
            $lines[] = "\t" . '}';
        }

        return implode(PHP_EOL, $lines);
    }

    private function generatorRestoreLine(array $slot, string $gen, CompilationContext $compilationContext): string
    {
        /** @var Variable $variable */
        $variable = $slot['var'];
        $index    = $slot['index'];

        /** A reference is suspended as it is, so whatever shares it goes on sharing it. */
        if ($variable->isClosureReference()) {
            return sprintf('zephir_generator_restore_reference(%s, %d, &%s);', $gen, $index, $variable->getName());
        }

        $slotExpr = 'zephir_generator_slot(' . $gen . ', ' . $index . ')';

        switch ($slot['class']) {
            case 'zval':
                return 'ZEPHIR_GEN_RESTORE_ZVAL('
                    . $gen . ', ' . $index . ', '
                    . $compilationContext->backend->getVariableCode($variable) . ');';

            case 'long':
                [, $cType] = $compilationContext->backend->getTypeDefinition($variable->getType());

                return 'if (Z_TYPE_P(' . $slotExpr . ') != IS_UNDEF) { '
                    . $variable->getName() . ' = (' . $cType . ') Z_LVAL_P(' . $slotExpr . '); }';

            case 'double':
                return 'if (Z_TYPE_P(' . $slotExpr . ') != IS_UNDEF) { '
                    . $variable->getName() . ' = Z_DVAL_P(' . $slotExpr . '); }';

            case 'bool':
                return 'if (Z_TYPE_P(' . $slotExpr . ') != IS_UNDEF) { '
                    . $variable->getName() . ' = (Z_TYPE_P(' . $slotExpr . ') == IS_TRUE); }';
        }

        return '';
    }

    /**
     * The per-slot save sequence substituted for every yield point's
     * //%ZEPHIR_GEN_SAVE% marker once the full symbol table is known.
     * zval saves are copies: the frame's reference is released by the
     * ZEPHIR_MM_RESTORE() that follows the marker, leaving the slot as the
     * single owner while suspended.
     */
    private function generatorSaveCode(CompilationContext $compilationContext): string
    {
        $genVariable = $compilationContext->symbolTable->getVariableForRead(
            GeneratorTransformer::GEN_PARAM,
            $compilationContext
        );
        $gen = $compilationContext->backend->getVariableCode($genVariable);

        $lines = [];
        foreach ($this->generatorSlots as $slot) {
            if (null === $slot['class'] || !$slot['var'] instanceof Variable) {
                continue;
            }
            /** @var Variable $variable */
            $variable = $slot['var'];
            $index    = $slot['index'];

            if ($variable->isClosureReference()) {
                $lines[] = sprintf('zephir_generator_slot_set(%s, %d, &%s);', $gen, $index, $variable->getName());
                continue;
            }

            $lines[] = match ($slot['class']) {
                'zval'   => 'zephir_generator_slot_set(' . $gen . ', ' . $index . ', '
                    . $compilationContext->backend->getVariableCode($variable) . ');',
                'long'   => 'zephir_generator_slot_set_long(' . $gen . ', ' . $index . ', (zend_long) '
                    . $variable->getName() . ');',
                'double' => 'zephir_generator_slot_set_double(' . $gen . ', ' . $index . ', '
                    . $variable->getName() . ');',
                'bool'   => 'zephir_generator_slot_set_bool(' . $gen . ', ' . $index . ', (int) '
                    . $variable->getName() . ');',
            };
        }

        return implode(PHP_EOL . "\t\t", $lines);
    }

    /**
     * Body of a generator creator: parameter fetching/coercion above runs
     * unchanged; here the <Ns>\Generator object is created, seeded with the
     * (already coerced) arguments and returned.
     */
    private function generatorCreatorCode(CompilationContext $compilationContext): void
    {
        $codePrinter = $compilationContext->codePrinter;
        $symbolTable = $compilationContext->symbolTable;

        $compilationContext->headersManager->add('kernel/generator');

        $thisArg = 'NULL';
        if (!$this->isStatic()) {
            /* The symbol is named 'this' (low name this_ptr); reading it marks
             * the getThis() preamble line as required. */
            $thisVariable = $symbolTable->getVariableForRead('this', $compilationContext);
            $thisVariable->setUsed(true);
            $thisArg = 'this_ptr';
        }

        $parameters = $this->getCreatorParametersForStep();

        $codePrinter->output(
            "\t" . 'zephir_generator_create(return_value, ' . $thisArg . ', '
            . $this->classDefinition->getClassEntry($compilationContext) . ', '
            . $this->generatorStep->getInternalName() . ', '
            . count($parameters) . ');'
        );

        foreach ($parameters as $index => $parameter) {
            $variable = $symbolTable->getVariableForRead($parameter['name'], $compilationContext);

            $codePrinter->output("\t" . $this->generatorSeedLine($variable, (int)$index, $compilationContext));
        }

        $codePrinter->output("\t" . 'ZEPHIR_MM_RESTORE();');
        $codePrinter->output("\t" . 'return;');
    }

    private function generatorSeedLine(Variable $variable, int $index, CompilationContext $compilationContext): string
    {
        $name = $variable->getName();

        if ($variable->isNativeString()) {
            return 'zephir_generator_slot_set_str(return_value, ' . $index . ', ' . $name . ');';
        }

        return match ($variable->getType()) {
            'int', 'uint', 'long', 'ulong', 'char', 'uchar', 'zend_ulong'
                     => 'zephir_generator_slot_set_long(return_value, ' . $index . ', (zend_long) ' . $name . ');',
            'double' => 'zephir_generator_slot_set_double(return_value, ' . $index . ', ' . $name . ');',
            'bool'   => 'zephir_generator_slot_set_bool(return_value, ' . $index . ', (int) ' . $name . ');',
            default  => 'zephir_generator_slot_set(return_value, ' . $index . ', '
                . $compilationContext->backend->getVariableCode($variable) . ');',
        };
    }

    /**
     * Checks whether the method is an initializer.
     */
    public function isInitializer(): bool
    {
        return $this->isInitializer;
    }

    /**
     * Whether ZEND_PARSE_PARAMETERS reads the arguments into the parameter
     * locals. A generator step and an internal method get theirs from the C
     * caller instead (see the ZEND_PARSE_PARAMETERS block in compile()).
     */
    private function parsesParameters(): bool
    {
        return !$this->isGeneratorStep() && !$this->isInternal();
    }

    /**
     * Checks whether the method is internal.
     */
    public function isInternal(): bool
    {
        return $this->isInternal;
    }

    /**
     * Checks if the methods return type is `mixed`.
     */
    public function isMixed(): bool
    {
        return $this->mixed;
    }

    /**
     * Checks if the method is private.
     */
    public function isPrivate(): bool
    {
        return in_array('private', $this->visibility);
    }

    /**
     * Checks if the method is protected.
     */
    public function isProtected(): bool
    {
        return in_array('protected', $this->visibility);
    }

    /**
     * Checks if the method is public.
     */
    public function isPublic(): bool
    {
        return $this->isPublic;
    }

    /**
     * Checks if method's return type is nullable object `?object`.
     */
    public function isReturnTypeNullableObject(): bool
    {
        return count($this->returnTypes) === 2
            && isset($this->returnTypes['object'])
            && isset($this->returnTypes['null']);
    }

    /**
     * Checks if method's return type is object `object`.
     */
    public function isReturnTypeObject(): bool
    {
        return count($this->returnTypes) === 1 && isset($this->returnTypes['object']);
    }

    /**
     * Is method have determined return type hint.
     *
     * This method is used to generate:
     *
     * - ZEND_BEGIN_ARG_INFO_EX
     * - ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX
     *
     * Examples:
     *
     * - TRUE: function foo() -> void;
     * - TRUE: function foo() -> null;
     * - TRUE: function foo() -> bool|string|...;
     * - TRUE: function foo() -> <\stdClass>;
     * - FALSE: function foo();
     * - FALSE: function foo() -> var;
     * - FALSE: function foo() -> resource|callable;
     */
    public function isReturnTypesHintDetermined(): bool
    {
        if ($this->isVoid()) {
            return true;
        }

        if (0 === count($this->returnTypes)) {
            return false;
        }

        foreach ($this->returnTypes as $returnType => $definition) {
            switch ($returnType) {
                case 'variable':
                case 'callable':
                case 'resource':
                    return false;
            }

            if (isset($definition['type']) && 'return-type-annotation' === $definition['type']) {
                if (
                    $this->areReturnTypesBoolCompatible() ||
                    $this->areReturnTypesDoubleCompatible() ||
                    $this->areReturnTypesIntCompatible() ||
                    $this->areReturnTypesNullCompatible() ||
                    $this->areReturnTypesStringCompatible() ||
                    $this->areReturnTypesFalseCompatible() ||
                    $this->areReturnTypesObjectCompatible() ||
                    array_key_exists('array', $this->getReturnTypes())
                ) {
                    continue;
                }

                /**
                 * TODO: Probably we should detect return type more more carefully.
                 * It is hard to process return type from the annotations at this time.
                 * Thus we just return false here.
                 */
                return false;
            }
        }

        return true;
    }

    /**
     * Checks if method is a shortcut.
     */
    public function isShortcut(): bool
    {
        return $this->expression && 'shortcut' === $this->expression['type'];
    }

    /**
     * Checks whether the method is static.
     */
    public function isStatic(): bool
    {
        return $this->isStatic;
    }

    /**
     * Checks if the method must not return any value.
     */
    public function isVoid(): bool
    {
        return $this->void;
    }

    /**
     * Pre-compiles the method making compilation pass data (static inference, local-context-pass) available to other
     * methods.
     *
     * @throws CompilerException
     */
    public function preCompile(CompilationContext $compilationContext): void
    {
        $definiteAssignment = null;
        $localContext       = null;
        $typeInference      = null;
        $callGathererPass   = null;
        $nativeArray        = null;

        $this->preCompilationContext = $compilationContext;

        if (is_object($this->statements)) {
            $compilationContext->currentMethod = $this;

            /**
             * Which locals the user declared without a value are read before
             * anything assigns them. Not an optimization and so not switchable:
             * it decides whether such a read produces null, as PHP does, or
             * hands userland the IS_UNDEF the declaration left behind.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2679
             */
            $definiteAssignment = new DefiniteAssignmentPass();
            $definiteAssignment->pass($this->statements);

            /**
             * Which locals can only hold a native array, so a subscript read
             * of one may borrow the value the container owns instead of taking
             * a reference to it. Not an optimization either: an ArrayAccess
             * container owns nothing after offsetGet() returns, so borrowing
             * from one leaks the value or frees it under its own target.
             *
             * @see https://github.com/zephir-lang/zephir/issues/2682
             */
            $nativeArray = new NativeArrayPass();
            if ($this->parameters instanceof Parameters) {
                $nativeArray->passParameters($this->parameters->getParameters());
            }
            $nativeArray->pass($this->statements);

            /**
             * This pass checks for zval variables than can be potentially
             * used without allocating memory and track it
             * these variables are stored in the stack
             *
             * Generator step bodies skip it: suspension moves locals into the
             * generator object, so stack-only allocation assumptions no
             * longer hold across yield points.
             */
            if (!$this->isGeneratorStep() && $compilationContext->config->get('local-context-pass', 'optimizations')) {
                $localContext = new LocalContextPass();
                $localContext->pass($this->statements);
            }

            /**
             * This pass tries to infer types for dynamic variables
             * replacing them by low level variables
             *
             * Also skipped for generator step bodies: values that cross a
             * yield point are boxed/unboxed through the generator object, so
             * conservative dynamic typing is the safe default.
             */
            if (!$this->isGeneratorStep() && $compilationContext->config->get('static-type-inference', 'optimizations')) {
                $typeInference = new StaticTypeInference();

                /**
                 * A native type cannot hold the null such a local starts with:
                 * `x ?? 2` found the 0 of an `int`. See #1824.
                 */
                foreach ($definiteAssignment->nullInitialized() as $name) {
                    $typeInference->markVariable($name, 'undefined');
                }

                $typeInference->pass($this->statements);
                if ($compilationContext->config->get('static-type-inference-second-pass', 'optimizations')) {
                    $typeInference->reduce();
                    $typeInference->pass($this->statements);
                }
            }

            /**
             * This pass counts how many times a specific
             */
            if ($compilationContext->config->get('call-gatherer-pass', 'optimizations')) {
                $callGathererPass = new CallGathererPass($compilationContext);
                $callGathererPass->pass($this->statements);
            }
        }

        $this->definiteAssignment = $definiteAssignment;
        $this->localContext       = $localContext;
        $this->nativeArray        = $nativeArray;
        $this->typeInference      = $typeInference;
        $this->callGathererPass   = $callGathererPass;
    }

    /**
     * How many variables the memory frame has slots for: one for each zval the
     * function declares, the variables Backend::generateInitCode() starts
     * undefined. Only those are registered with the frame. Registering more,
     * which a variable registered twice or C code does, moves the frame's
     * addresses to the heap.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2798
     */
    private function memoryFrameSlots(SymbolTable $symbolTable): int
    {
        $slots = 0;
        foreach ($symbolTable->getVariables() as $variable) {
            if (
                $variable->getNumberUses() > 0
                && !in_array($variable->getName(), ['this_ptr', 'return_value', 'return_value_ptr'], true)
                && in_array($variable->getType(), Variable::COMPLEX_ZVAL_TYPES, true)
                && !$variable->isNativeString()
                && !$variable->isDoublePointer()
                && !in_array($variable->getRealName(), ['__$null', '__$true', '__$false'], true)
            ) {
                ++$slots;
            }
        }

        return $slots;
    }

    /**
     * Replace macros.
     *
     * @deprecated
     */
    public function removeMemoryStackReferences(SymbolTable $symbolTable, string $containerCode): string
    {
        if ($symbolTable->getMustGrownStack()) {
            return $containerCode;
        }

        $containerCode = str_replace('ZEPHIR_THROW_EXCEPTION_STR', 'ZEPHIR_THROW_EXCEPTION_STRW', $containerCode);
        $containerCode = str_replace(
            'ZEPHIR_THROW_EXCEPTION_DEBUG_STR',
            'ZEPHIR_THROW_EXCEPTION_DEBUG_STRW',
            $containerCode
        );
        $containerCode = str_replace('ZEPHIR_THROW_EXCEPTION_ZVAL', 'ZEPHIR_THROW_EXCEPTION_ZVALW', $containerCode);
        $containerCode = str_replace('RETURN_THIS', 'RETURN_THISW', $containerCode);
        $containerCode = str_replace('RETURN_LCTOR', 'RETURN_LCTORW', $containerCode);
        $containerCode = str_replace('RETURN_CTOR', 'RETURN_CTORW', $containerCode);
        $containerCode = str_replace('RETURN_NCTOR', 'RETURN_NCTORW', $containerCode);
        $containerCode = str_replace('RETURN_CCTOR', 'RETURN_CCTORW', $containerCode);
        $containerCode = str_replace('RETURN_MM_NULL', 'RETURN_NULL', $containerCode);
        $containerCode = str_replace('RETURN_MM_BOOL', 'RETURN_BOOL', $containerCode);
        $containerCode = str_replace('RETURN_MM_FALSE', 'RETURN_FALSE', $containerCode);
        $containerCode = str_replace('RETURN_MM_TRUE', 'RETURN_TRUE', $containerCode);
        $containerCode = str_replace('RETURN_MM_STRING', 'RETURN_STRING', $containerCode);
        $containerCode = str_replace('RETURN_MM_STR(', 'RETURN_STR(', $containerCode);
        $containerCode = str_replace('RETURN_MM_LONG', 'RETURN_LONG', $containerCode);
        $containerCode = str_replace('RETURN_MM_DOUBLE', 'RETURN_DOUBLE', $containerCode);
        $containerCode = str_replace('RETURN_MM_FALSE', 'RETURN_FALSE', $containerCode);
        $containerCode = str_replace('RETURN_MM_EMPTY_STRING', 'RETURN_MM_EMPTY_STRING', $containerCode);
        $containerCode = str_replace('RETURN_MM_EMPTY_ARRAY', 'RETURN_EMPTY_ARRAY', $containerCode);
        $containerCode = str_replace('RETURN_MM_MEMBER', 'RETURN_MEMBER', $containerCode);
        $containerCode = str_replace('RETURN_MM()', 'return', $containerCode);

        return preg_replace('/[ \t]+ZEPHIR_MM_RESTORE\(\);' . PHP_EOL . '/s', '', $containerCode);
    }

    /**
     * A `const` parameter is read only, and a reference is a write channel: a
     * callee or a closure would write what this scope is refused.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2668
     */
    private function assertReferencedParametersAreWritable(): void
    {
        if ([] === $this->byRefParameters || null === $this->parameters) {
            return;
        }

        $captured = $this->byRefCapturedParameterNames();
        foreach ($this->parameters->getParameters() as $parameter) {
            if (empty($parameter['const']) || !$this->isByRefCapturedParameter($parameter['name'])) {
                continue;
            }

            throw new CompilerException(
                in_array($parameter['name'], $captured, true)
                    ? "Cannot capture read-only parameter '" . $parameter['name'] . "' by reference in "
                        . $this->getDeclaredName() . '(); a by-reference capture is a write channel'
                    : "Cannot take a reference to read-only parameter '" . $parameter['name'] . "' in "
                        . $this->getDeclaredName() . '(); a reference is a write channel',
                $parameter
            );
        }
    }

    /**
     * Seeds every by-reference captured parameter's reference from its shadow.
     *
     * The reference itself is created by the `use (&x)` loop further down,
     * which `preOutput()` places between `ZEPHIR_MM_GROW` and the parameter
     * fetch. This runs at the end of the prologue instead, once the fetch, the
     * type coercion and any default value have finished filling the shadow.
     *
     * A parameter declared `&x` shares the reference the caller passed. Any
     * other is copied: the argument is the caller's by-value copy and a write
     * through the capture must stay inside this call, which is exactly what
     * PHP does for `use (&$param)`.
     *
     * Never point a `ZEPHIR_*` macro at `Z_REFVAL_P()`: those observe their
     * destination, which would register the reference's inner slot with the
     * memory frame and free it twice.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2668
     */
    private function byRefParameterSeedCode(CompilationContext $compilationContext): string
    {
        if ([] === $this->byRefParameters || !$this->parameters instanceof Parameters) {
            return '';
        }

        $code = '';
        foreach ($this->parameters->getParameters() as $parameter) {
            $name = $parameter['name'];
            if (!$this->isByRefCapturedParameter($name)) {
                continue;
            }

            $shadow = $this->shadowName($name);
            $slot   = 'Z_REFVAL_P(&' . $name . ')';

            if (!empty($parameter['reference']) && empty($parameter['variadic'])) {
                $compilationContext->headersManager->add('kernel/reference');
                $code .= "\t" . 'zephir_reference_bind(&' . $name . ', ' . $shadow . ');' . PHP_EOL;

                continue;
            }

            /**
             * A variadic is already a plain zval holding the collected array.
             */
            if (!empty($parameter['variadic'])) {
                $code .= "\t" . 'ZVAL_COPY(' . $slot . ', &' . $shadow . ');' . PHP_EOL;

                continue;
            }

            $code .= "\t" . match ($parameter['data-type'] ?? 'variable') {
                'int', 'uint', 'long', 'ulong', 'char', 'uchar' => 'ZVAL_LONG('
                    . $slot . ', ' . $shadow . ');',
                'double' => 'ZVAL_DOUBLE(' . $slot . ', ' . $shadow . ');',
                'bool'   => 'ZVAL_BOOL(' . $slot . ', ' . $shadow . ');',
                /**
                 * A `zval *` borrowed straight out of the call frame, which
                 * zephir_fetch_parameters() hands over without dereferencing.
                 */
                'object', 'callable', 'resource', 'variable', 'mixed' => 'ZVAL_COPY_DEREF('
                    . $slot . ', ' . $shadow . ');',
                /**
                 * A native `zend_string *` parameter has no zval of its own,
                 * but the prologue always fills its `_zv` companion, and that
                 * one is also what an optional `string s = null` leaves behind.
                 */
                'string' => $compilationContext->symbolTable->getVariable($shadow)?->isNativeString()
                    ? 'ZVAL_COPY(' . $slot . ', &' . $shadow . '_zv);'
                    : 'ZVAL_COPY(' . $slot . ', &' . $shadow . ');',
                default  => 'ZVAL_COPY(' . $slot . ', &' . $shadow . ');',
            } . PHP_EOL;
        }

        return $code;
    }

    /**
     * Whether this parameter is a reference in the body: it is declared `&x`,
     * or a closure captures it by reference, or the body takes a reference to
     * it.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2668
     */
    private function isByRefCapturedParameter(string $name): bool
    {
        return isset($this->byRefParameters[$name]);
    }

    /**
     * The C identifier a parameter's native value lives under.
     *
     * Identical to the declared name except for a by-reference captured
     * parameter, whose own name is taken by the shared `zend_reference`.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2668
     */
    private function shadowName(string $name): string
    {
        return $this->isByRefCapturedParameter($name)
            ? $name . self::BYREF_SHADOW_SUFFIX
            : $name;
    }

    /**
     * Union-typed parameters and typed ones taken by reference are fetched as
     * a plain zval and a variadic one is collected from the call frame, so
     * nothing checks them on entry. Each passed argument is checked against
     * its arg-info, and coerced, the way the engine checks a PHP parameter; a
     * reference is coerced in place.
     *
     * @see https://github.com/zephir-lang/zephir/issues/609
     * @see https://github.com/zephir-lang/zephir/issues/2761
     * @see https://github.com/zephir-lang/zephir/issues/2275
     *
     * @return string[]
     */
    private function unionParameterChecks(): array
    {
        $checks = [];

        foreach (array_values($this->parameters->getParameters()) as $position => $parameter) {
            $isVariadic = !empty($parameter['variadic']);
            $isChecked  = $isVariadic || !empty($parameter['reference'])
                ? $this->hasCheckedType($parameter)
                : !empty($parameter['data-types']);
            if (!$isChecked) {
                continue;
            }

            /* The arg-info has no type for these three. */
            $type = match ($parameter['data-type'] ?? null) {
                'callable' => 'IS_CALLABLE',
                'object'   => 'IS_OBJECT',
                'resource' => 'IS_RESOURCE',
                default    => null,
            };

            if ($isVariadic) {
                $checks[] = sprintf(
                    'if (UNEXPECTED(!zephir_verify_variadic_args(%d, %s))) {',
                    $position,
                    $type ?? 'IS_UNDEF'
                );
                $checks[] = "\t" . 'RETURN_THROWS();';
                $checks[] = '}';

                continue;
            }

            $name  = $this->shadowName($parameter['name']);
            $check = null === $type
                ? sprintf('zephir_verify_union_arg(%s, %d)', $name, $position + 1)
                : sprintf(
                    'zephir_verify_type_arg(%s, %d, %s, %d)',
                    $name,
                    $position + 1,
                    $type,
                    (int)('null' === ($parameter['default']['type'] ?? null))
                );

            $checks[] = sprintf('if (%s && UNEXPECTED(!%s)) {', $name, $check);
            $checks[] = "\t" . 'RETURN_THROWS();';
            $checks[] = '}';
        }

        return $checks;
    }

    /**
     * Whether a parameter taken by reference, or a variadic one, has a type to
     * check. PHP has no `char`: it is not checked, like a plain `char`
     * parameter.
     */
    private function hasCheckedType(array $parameter): bool
    {
        return isset($parameter['cast'])
            || !empty($parameter['data-types'])
            || !in_array($parameter['data-type'] ?? 'variable', ['variable', 'mixed', 'char', 'uchar'], true);
    }

    /**
     * The same parameter node, renamed to the C identifier its native value
     * lives under.
     *
     * Handed to every emitter that treats `name` as a C identifier, so none of
     * them has to know about the shadow. `$this->parameters` is never mutated:
     * arg-info, named arguments, Reflection and the stub generator read the
     * declared name straight off the AST.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2668
     */
    private function shadowParameter(array $parameter): array
    {
        $parameter['name'] = $this->shadowName($parameter['name']);
        if (!empty($parameter['reference']) && empty($parameter['variadic'])) {
            unset($parameter['cast'], $parameter['data-types']);
            $parameter['data-type'] = Parameters::storageType($parameter);
        }

        return $parameter;
    }

    /**
     * This method's own parameters a closure in its body captures by
     * reference.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2668
     *
     * @return string[]
     */
    public function byRefCapturedParameterNames(): array
    {
        return $this->parameterNamesAmong(
            (new ReferenceDetector())->detectCaptures($this->statements?->getStatements() ?? [])
        );
    }

    /**
     * This method's own parameters that are a reference in its body. Those
     * keep their C shape under a `<name>_byref` shadow while the name itself
     * becomes the reference.
     *
     * @return string[]
     */
    public function referencedParameterNames(CompilationContext $compilationContext): array
    {
        return $this->parameterNamesAmong($this->referencedNames($compilationContext));
    }

    /**
     * @param string[] $names
     *
     * @return string[]
     */
    private function parameterNamesAmong(array $names): array
    {
        $parameters = [];
        foreach ($this->parameters?->getParameters() ?? [] as $parameter) {
            if (in_array($parameter['name'], $names, true)) {
                $parameters[] = $parameter['name'];
            }
        }

        return $parameters;
    }

    /**
     * The locals of this scope bound to a PHP reference anywhere in it: a
     * parameter declared `&x`, what ReferenceDetector finds in the body, and
     * the arguments of a callee known here that takes them by reference.
     *
     * @see https://github.com/zephir-lang/zephir/issues/609
     *
     * @return list<string>
     */
    private function referencedNames(CompilationContext $compilationContext): array
    {
        if (null !== $this->referencedNames) {
            return $this->referencedNames;
        }

        $callee = $this->knownCallee($compilationContext);
        $names  = $compilationContext->inDeclaringScope(
            $this->getDeclaringTrait(),
            fn () => (new ReferenceDetector(fn (array $call) => $this->referencedArguments($call, $callee)))
                ->detect($this->statements?->getStatements() ?? [])
        );

        foreach ($this->parameters?->getParameters() ?? [] as $parameter) {
            if (!empty($parameter['reference']) && empty($parameter['variadic'])) {
                $names[] = $parameter['name'];
            }
        }

        /** A generator's parameters are restored on each resume, see GeneratorTransformer. */
        if ($this->isGeneratorStep()) {
            $names = array_diff($names, array_column(
                $this->getGeneratorCreator()->getCreatorParametersForStep(),
                'name'
            ));
        }

        return $this->referencedNames = array_values(array_unique($names));
    }

    /**
     * What the calls of this method are known to reach.
     */
    public function knownCallee(CompilationContext $compilationContext): KnownCallee
    {
        $parameters = $this->isGeneratorStep()
            ? $this->getGeneratorCreator()->getCreatorParametersForStep()
            : $this->parameters?->getParameters() ?? [];

        return new KnownCallee($compilationContext, $parameters, $this->statements?->getStatements() ?? []);
    }

    /**
     * Whether the body takes a reference, for a temporary to hold: with `&`, or
     * for a method or a Zephir function. A PHP function lets go of the ones it
     * takes, and so does what is passed to it.
     */
    private function takesReferences(CompilationContext $compilationContext): bool
    {
        $knownCallee = $this->knownCallee($compilationContext);
        $detector    = new ReferenceDetector(
            static fn (array $call): array => ($knownCallee->candidates($call)[0] ?? null) instanceof ReflectionFunction
                ? []
                : $knownCallee->writtenArguments($call)
        );

        return $compilationContext->inDeclaringScope(
            $this->getDeclaringTrait(),
            fn () => $detector->takesReferences($this->statements?->getStatements() ?? [])
        );
    }

    /**
     * Gives the positions, as keys, of the arguments a callee of the call node
     * it is asked for takes by reference.
     *
     * @return \Closure(array): array<int, bool>
     */
    private function referencePositions(CompilationContext $compilationContext): \Closure
    {
        $knownCallee = $this->knownCallee($compilationContext);

        return fn (array $call): array => $compilationContext->inDeclaringScope(
            $this->getDeclaringTrait(),
            static function () use ($call, $knownCallee): array {
                $positions = [];
                foreach ($knownCallee->candidates($call) as $callee) {
                    $positions += KnownCallee::byReferencePositions($callee, $call['parameters'] ?? []);
                }

                return $positions;
            }
        );
    }

    /**
     * The positions of a call's arguments whose variables have to be
     * references for it. A PHP function gets a variable as a reference for the
     * length of the call only, which a native local cannot be.
     *
     * @return array<int, true>
     */
    private function referencedArguments(array $call, KnownCallee $knownCallee): array
    {
        $referenced = [];
        foreach ($knownCallee->candidates($call) as $callee) {
            foreach (KnownCallee::byReferencePositions($callee, $call['parameters']) as $position => $_) {
                $argument = $call['parameters'][$position]['parameter'] ?? null;
                $argument = is_array($argument) ? Call::withoutParentheses($argument) : null;
                if (
                    $callee instanceof self
                    || 'variable' !== ($argument['type'] ?? null)
                    || $this->isNativeLocal($argument['value'])
                ) {
                    $referenced[$position] = true;
                }
            }
        }

        return $referenced;
    }

    /**
     * Whether a local is kept in a C scalar, as declared or as inferred.
     */
    private function isNativeLocal(string $name): bool
    {
        $this->declaredLocalTypes ??= self::declaredTypes($this->statements?->getStatements() ?? [])
            + array_column($this->parameters?->getParameters() ?? [], 'data-type', 'name');

        $type = $this->declaredLocalTypes[$name] ?? null;
        if (Types::T_VARIABLE === $type) {
            $type = $this->typeInference?->getInferedType($name) ?: $type;
        }

        return in_array($type, Closure::SCALAR_CAPTURE_TYPES, true);
    }

    /**
     * @return array<string, string> the types of the locals the statements declare, by name
     */
    private static function declaredTypes(array $statements): array
    {
        $types = [];
        foreach ($statements as $key => $node) {
            if (!is_array($node)) {
                continue;
            }

            if ('declare' === ($node['type'] ?? null)) {
                foreach ($node['variables'] as $variable) {
                    $types[$variable['variable']] = $node['data-type'];
                }
            }

            $types += self::declaredTypes($node);
        }

        return $types;
    }

    /**
     * Whether this method is a closure `__invoke` whose `$this` is a capture
     * carrier rather than the enclosing object. The carrier also holds the
     * static variables of the closure.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2652
     */
    public function hasCaptures(): bool
    {
        return [] !== $this->staticVariables
            || (true === $this->classDefinition?->isClosure() && [] !== $this->ownStaticVariables());
    }

    /**
     * The C expression of the slot of a static variable of a closure, a
     * property of its carrier. Null in any other method, whose static
     * variables the kernel keeps for the request.
     *
     * @see https://github.com/zephir-lang/zephir/issues/941
     */
    public function staticVariableSlot(string $name): ?string
    {
        if (true !== $this->classDefinition?->isClosure()) {
            return null;
        }

        return sprintf(
            'ZEPHIR_CLOSURE_STATIC_SLOT(%d)',
            count($this->staticVariables) + array_search($name, array_keys($this->ownStaticVariables()), true)
        );
    }

    /**
     * @return array<string, array<string, mixed>>
     */
    private function ownStaticVariables(): array
    {
        return $this->ownStaticVariables ??= (new StaticVariableDetector())->detect(
            $this->statements?->getStatements() ?? []
        );
    }

    /**
     * Sets if the method is bundled or not.
     */
    public function setIsBundled(bool $bundled): void
    {
        $this->isBundled = $bundled;
    }

    /**
     * Sets if the method is an initializer or not.
     */
    public function setIsInitializer(bool $initializer): void
    {
        $this->isInitializer = $initializer;
    }

    /**
     * Sets if the method is internal or not.
     */
    public function setIsStatic(bool $static): void
    {
        $this->isStatic = $static;
    }

    /**
     * Records the name of the method this one is a generated copy of.
     */
    public function setDeclaredName(string $name): void
    {
        $this->declaredName = $name;
    }

    /**
     * Sets the method name.
     */
    public function setName(string $name): void
    {
        $this->name = $name;
    }

    /**
     * Process RAW return types structure.
     *
     * Example:
     *
     * ```
     * $returnType = [
     *  'type' => 'return-type',
     *  'list' => [
     *      [
     *          'type' => 'return-type-parameter',
     *          'cast' => [
     *              'type' => 'variable',
     *              'value' => '\StdClass',
     *              'file' => './stubs.zep',
     *              'line' => 21,
     *              'char' => 48
     *          ],
     *          'collection' => 1,
     *          'file' => './stubs.zep',
     *          'line' => 21,
     *          'char' => 48
     *      ],
     *      [
     *          'type' => 'return-type-parameter',
     *          'data-type' => 'bool',
     *          'file' => './stubs.zep',
     *          'line' => 22,
     *          'char' => 5
     *      ]
     *  ],
     *  'void' => 0,
     *  'file' => './stubs.zep',
     *  'line' => 22,
     *  'char' => 5
     * ];
     * ```
     *
     * @param array|null $returnType
     */
    public function setReturnTypes(?array $returnType = null): void
    {
        $this->returnTypesRaw = $returnType;
        if (null === $returnType) {
            return;
        }

        if (isset($returnType['void']) && $returnType['void']) {
            $this->void = true;

            return;
        }

        if (!isset($returnType['list'])) {
            return;
        }

        $types     = [];
        $castTypes = [];

        foreach ($returnType['list'] as $returnTypeItem) {
            /**
             * We continue the loop, because it only works for PHP >= 8.0.
             */
            if (isset($returnTypeItem['data-type']) && $returnTypeItem['data-type'] === 'mixed') {
                $this->mixed = true;
            }

            if (!isset($returnTypeItem['cast'])) {
                $types[$returnTypeItem['data-type']] = $returnTypeItem;
                continue;
            }

            if (isset($returnTypeItem['cast']['collection'])) {
                continue;
            }

            if (isset($returnTypeItem['collection']) && $returnTypeItem['collection']) {
                $types['array'] = [
                    'type'      => 'return-type-parameter',
                    'data-type' => 'array',
                    'file'      => $returnTypeItem['cast']['file'],
                    'line'      => $returnTypeItem['cast']['line'],
                    'char'      => $returnTypeItem['cast']['char'],
                ];
            } else {
                $castTypes[$returnTypeItem['cast']['value']] = $returnTypeItem['cast']['value'];
            }
        }

        if (count($castTypes) > 0) {
            $types['object']        = [];
            $this->returnClassTypes = $castTypes;
        }

        if (count($types) > 0) {
            $this->returnTypes = $types;
        }
    }

    /**
     * Setter for statements block.
     */
    public function setStatementsBlock(StatementsBlock $statementsBlock): void
    {
        $this->statements = $statementsBlock;
    }

    /**
     * Generate internal method's based on the equivalent PHP methods,
     * allowing bypassing php userspace for internal method calls.
     */
    public function setupOptimized(CompilationContext $compilationContext): self
    {
        if (!$compilationContext->config->get('internal-call-transformation', 'optimizations')) {
            return $this;
        }

        $classDefinition = $this->getClassDefinition();

        /**
         * Skip for closures
         */
        if ('__invoke' === $this->getName() || $classDefinition->isInterface()) {
            return $this;
        }

        if (!$this->isInternal() && !$classDefinition->isBundled() && $this->canHaveTwin()) {
            $optimizedName = $this->getName() . '_zephir_internal_call';

            /**
             * Twins are made for every class before any of them compiles, so
             * that a call into a class compiled later finds one, and again
             * when a class compiles on its own.
             */
            if (null !== $classDefinition->getMethod($optimizedName, false)) {
                return $this;
            }

            /**
             * `static` has to be carried over: the twin's body is compiled with
             * a static context iff the method it copies had one. Visibility
             * itself is irrelevant to an internal method (it is deliberately
             * left out of the method_entry) but `static` is not.
             */
            $visibility = ['internal'];
            if ($this->isStatic()) {
                $visibility[] = 'static';
            }

            $statements = new StatementsBlock(
                json_decode(json_encode($this->statements->getStatements()), true)
            );

            /**
             * The twin gets its own Parameters instance: fetchParameters()
             * appends to the required/optional lists without ever resetting
             * them, so sharing the original's instance made the twin see every
             * parameter twice and emit each conversion twice — a leak for
             * `string` and `array` parameters, which allocate.
             */
            $parameters = null;
            if ($this->parameters instanceof Parameters) {
                $parameters = new Parameters($this->parameters->getParameters());
            }

            $optimizedMethod                = new self(
                $classDefinition,
                $visibility,
                $optimizedName,
                $parameters,
                $statements,
                $this->docblock,
                null,
                $this->expression
            );
            $optimizedMethod->setReturnTypes($this->returnTypes);
            $optimizedMethod->setDeclaredName($this->getName());
            $optimizedMethod->isTwin = true;

            /**
             * The twin's body gets its own analysis, as the method's did:
             * which locals every path assigns (#2679), which hold only native
             * arrays (#2682), how often each is written. Without it a local
             * assigned on one path only was returned uninitialized (#2791).
             * The results are not shared, since compiling a body adds to them.
             */
            $currentMethod = $compilationContext->currentMethod;
            $optimizedMethod->preCompile($compilationContext);
            $compilationContext->currentMethod = $currentMethod;

            $classDefinition->addMethod($optimizedMethod);
        }

        return $this;
    }

    /**
     * Whether the method can be copied into a C function that is called
     * C-to-C, on a frame that holds no arguments (`internal-call-transformation`).
     *
     * Left out:
     *  - a method with no body of its own: the twin's visibility is just
     *    `internal`, so it does not inherit `isAbstract()` and would be
     *    emitted as a body-less function that silently returns nothing.
     *    Generator creators are the same shape: GeneratorTransformer moves the
     *    body into a step and nulls the statements before this runs;
     *  - a variadic method, whose rest parameter is read from the arguments in
     *    the call frame;
     *  - a method with a parameter taken by reference, whose type is checked
     *    against the call frame;
     *  - a method that returns by reference, whose result the kernel unwraps;
     *  - a deprecated method, which PHP reports in zend_call_function();
     *  - a method calling func_get_args(), func_num_args() or func_get_arg(),
     *    which read the arguments in the call frame;
     *  - a trait's method, which runs with the scope of the class using it;
     *  - a method with static variables, which the call frame tells whose they
     *    are, and which a second copy of the body would have twice.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2791
     */
    private function canHaveTwin(): bool
    {
        if ($this->isAbstract() || null === $this->statements || $this->isGeneratorCreator()) {
            return false;
        }

        if ($this->isVariadic() || $this->isDeprecated() || $this->getClassDefinition()->isTrait()) {
            return false;
        }

        if ($this->returnsReference()) {
            return false;
        }

        if ([] !== array_filter(array_column($this->parameters?->getParameters() ?? [], 'reference'))) {
            return false;
        }

        if ([] !== $this->ownStaticVariables()) {
            return false;
        }

        return !self::callsFunction(
            $this->statements->getStatements(),
            ['func_get_args', 'func_num_args', 'func_get_arg']
        );
    }

    /**
     * Whether the statements call one of the named functions anywhere.
     *
     * @param list<string> $names Lower-case function names.
     */
    private static function callsFunction(array $node, array $names): bool
    {
        if (
            'fcall' === ($node['type'] ?? null)
            && is_string($node['name'] ?? null)
            && in_array(strtolower(ltrim($node['name'], '\\')), $names, true)
        ) {
            return true;
        }

        foreach ($node as $child) {
            if (is_array($child) && self::callsFunction($child, $names)) {
                return true;
            }
        }

        return false;
    }

    /**
     * Get data type of method's parameter
     */
    private function getParamDataType(array $parameter): string
    {
        return $parameter['data-type'] ?? 'variable';
    }

    /**
     * Builds an array literal default when the argument is left out. It used
     * to be an empty array. #2825.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    private function compileArrayDefault(
        array $default,
        Variable $variable,
        CompilationContext $compilationContext
    ): void {
        $compilationContext->symbolTable->mustGrownStack(true);
        $compilationContext->headersManager->add('kernel/memory');

        $expression = new Expression($default);
        $expression->setExpectReturn(true, $variable);
        $compiled = $expression->compile($compilationContext);

        // The array may be built in a temporary, as for a `let`.
        if ($compiled->getCode() !== $variable->getName()) {
            $compilationContext->backend->copyOnWrite(
                $variable,
                $compilationContext->symbolTable->getVariableForRead($compiled->getCode(), $compilationContext),
                $compilationContext
            );
        }
    }

    /**
     * The C value of the default of a `bool`, `int` or `double` parameter:
     * `1`, `1337` or `(double) 2`.
     *
     * @throws CompilerException
     */
    private function scalarDefaultValue(array $parameter): string
    {
        $dataType     = $this->getParamDataType($parameter);
        $variableType = in_array($dataType, ['int', 'uint', 'long', 'ulong'], true) ? 'int' : $dataType;
        $default      = $parameter['default'];

        $value = match ($variableType . ':' . $default['type']) {
            'int:null', 'double:null', 'bool:null' => '0',
            'int:int', 'int:uint', 'int:long', 'double:double' => (string) $default['value'],
            'int:double'    => '(int) ' . $default['value'],
            'double:int', 'double:uint', 'double:long' => '(double) ' . $default['value'],
            'bool:bool'     => 'true' === $default['value'] ? '1' : '0',
            default         => null,
        };

        if (null === $value) {
            throw new CompilerException(
                'Default parameter value type: '
                . $default['type']
                . ' cannot be assigned to variable(' . $variableType . ')',
                $parameter
            );
        }

        return $value;
    }

    /**
     * Emits a default only the PHP that runs the extension can evaluate. The
     * engine does it, from the source arg_info has, as it does for a call with
     * named arguments that skips the parameter.
     *
     * @throws Exception
     *
     * @see https://github.com/zephir-lang/zephir/issues/1824
     */
    private function evaluateDefault(array $parameter, CompilationContext $compilationContext): void
    {
        $symbolTable = $compilationContext->symbolTable;
        $backend     = $compilationContext->backend;
        $codePrinter = $compilationContext->codePrinter;
        $dataType    = $this->getParamDataType($parameter);
        $variable    = $symbolTable->getVariableForWrite($parameter['name'], $compilationContext);

        $symbolTable->mustGrownStack(true);
        $compilationContext->headersManager->add('kernel/memory');

        [$type, $native] = match ($dataType) {
            'int', 'uint', 'long', 'ulong' => ['MAY_BE_LONG', 'Z_LVAL_P(%s)'],
            'double'                       => ['MAY_BE_DOUBLE', 'Z_DVAL_P(%s)'],
            'bool'                         => ['MAY_BE_BOOL', '(Z_TYPE_P(%s) == IS_TRUE)'],
            'string'                       => ['MAY_BE_STRING', null],
            'array'                        => ['MAY_BE_ARRAY', null],
            'variable', 'mixed'            => ['MAY_BE_ANY', null],
            default                        => throw new CompilerException('Default parameter type: ' . $dataType, $parameter),
        };

        if (null === $native) {
            $value = $variable;
            $backend->initVar($value, $compilationContext);
        } else {
            $value = $symbolTable->getTempVariableForWrite('variable', $compilationContext);
        }

        if ($compilationContext->selfIsResolvedAtRunTime()) {
            $compilationContext->headersManager->add('kernel/fcall');
            $scope = 'zephir_get_calling_scope()';
        } else {
            $scope = $compilationContext->lexicalClassDefinition()?->getClassEntry($compilationContext) ?? 'NULL';
        }

        $names = [];
        foreach ($this->parameters->getParameters() as $declared) {
            $names[] = $this->shadowName($declared['name']);
        }

        $valueCode = $backend->getVariableCode($value);
        $codePrinter->output(sprintf(
            'if (UNEXPECTED(zephir_default_value(%s, "%s", %s, %s, %d) == FAILURE)) {',
            $valueCode,
            $parameter['default']['value'],
            $scope,
            $type,
            (int) array_search($parameter['name'], $names, true) + 1
        ));
        $codePrinter->increaseLevel();
        $compilationContext->emitExceptionExit();
        $codePrinter->decreaseLevel();
        $codePrinter->output('}');

        if (null !== $native) {
            $codePrinter->output($parameter['name'] . ' = ' . sprintf($native, $valueCode) . ';');
        }
    }
}
