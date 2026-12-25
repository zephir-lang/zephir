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

namespace Zephir\Class\Definition;

use ReflectionClass;
use ReflectionException;
use Zephir\AliasManager;
use Zephir\Class\Attribute;
use Zephir\Class\Constant;
use Zephir\Class\Entry;
use Zephir\Class\Method\Method;
use Zephir\Class\Method\Parameters;
use Zephir\Class\Property;
use Zephir\Code\ArgInfoDefinition;
use Zephir\Code\Printer;
use Zephir\CompilationContext;
use Zephir\Compiler;
use Zephir\Documentation\Docblock;
use Zephir\Documentation\DocblockParser;
use Zephir\Exception;
use Zephir\Exception\CompilerException;
use Zephir\Exception\InvalidArgumentException;
use Zephir\HeadersManager;
use Zephir\Name;
use Zephir\StatementsBlock;

use function array_filter;
use function array_values;
use function count;
use function gettype;
use function ltrim;
use function metaphone;
use function method_exists;
use function sprintf;
use function str_replace;
use function str_starts_with;
use function strlen;
use function strtolower;
use function substr;

use const DIRECTORY_SEPARATOR;
use const PHP_VERSION_ID;

/**
 * Represents a class/interface and their properties and methods.
 */
final class Definition extends AbstractDefinition
{
    public const TYPE_CLASS     = 'class';
    public const TYPE_INTERFACE = 'interface';
    public const TYPE_TRAIT     = 'trait';

    /**
     * PHP's ZEND_ACC_PUBLIC < ZEND_ACC_PROTECTED < ZEND_ACC_PRIVATE order: a
     * method may keep or widen what it overrides, never raise it.
     */
    private const VISIBILITY_RANK = [
        'public'    => 1,
        'protected' => 2,
        'private'   => 4,
    ];

    /**
     * Contains "abstract" in the definition
     */
    protected bool $abstract = false;

    protected ?AliasManager $aliasManager = null;

    protected Compiler $compiler;
    /**
     * @var Constant[]
     */
    protected array $constants = [];

    protected int $dependencyRank = 0;

    protected string $docBlock = '';

    /**
     * Name of inherited class
     */
    protected ?string $extendsClass = null;

    /**
     * Definition object of inherited class
     */
    protected ?AbstractDefinition $extendsClassDefinition = null;

    /**
     * For closure classes: the enclosing class definition where the closure is defined.
     * Used for compile-time method/property resolution when `this` is used inside a closure.
     */
    protected ?Definition $enclosingClassDefinition = null;

    /**
     * For closure classes: the names PHP gives the closure before 8.4 and
     * from 8.4 on, which `__FUNCTION__` reports and a closure written inside
     * it names itself after. See #2825.
     *
     * @var array{0: string, 1: string}|null
     */
    protected ?array $closureNames = null;

    /**
     * For closure classes: the trait the closure is written in, if any.
     */
    protected ?string $closureTrait = null;

    /**
     * For closure classes: the namespace of the code the closure is written in.
     * Names in the closure body resolve against it, while the class itself
     * stays in the extension namespace.
     */
    protected ?string $sourceNamespace = null;

    /**
     * When class is from external dependency
     */
    protected bool $external = false;

    /**
     * Contains "final" in the definition
     */
    protected bool $final = false;

    /**
     * Whether this is the class Zephir generates for a closure.
     */
    protected bool $closure = false;

    protected array $implementedInterfaceDefinitions = [];

    /**
     * List of implemented interfaces of current class
     */
    protected array $interfaces = [];

    protected bool $isBundled = false;

    /**
     * Fully-qualified trait names used via in-class `use` statements
     */
    protected array $usedTraits = [];

    /**
     * Resolved trait Definitions, keyed by lowercased fully-qualified name
     *
     * @var Definition[]
     */
    protected array $usedTraitDefinitions = [];

    /**
     * Names of members copied in from used traits, so stub generation can
     * skip them: ['methods' => string[], 'properties' => string[], 'constants' => string[]]
     */
    protected array $mergedMemberNames = ['methods' => [], 'properties' => [], 'constants' => []];

    /**
     * @var Method[]
     */
    protected array $methods = [];

    protected array $originalNode = [];
    private ?array $attributes  = null;

    protected ?Docblock $parsedDocblock = null;

    /**
     * @var Property[]
     */
    protected array $properties = [];

    /**
     * Class short name
     *
     * If didn't specify, then equals to $name
     *
     * @see Definition::name
     */
    protected string $shortName;

    /**
     * Definition type
     */
    protected string $type = self::TYPE_CLASS;

    public function __construct(
        protected string $namespace,
        protected string $name,
        ?string $shortName = null,
    ) {
        $this->shortName = $shortName ?: $name;
    }

    /**
     * Adds a constant to the definition.
     *
     * @throws CompilerException
     */
    public function addConstant(Constant $constant): void
    {
        if (isset($this->constants[$constant->getName()])) {
            throw new CompilerException("Constant '" . $constant->getName() . "' was defined more than one time");
        }

        $constant->setDefinition($this);
        $this->constants[$constant->getName()] = $constant;
    }

    /**
     * Creates the initialization method.
     */
    public function addInitMethod(StatementsBlock $statementsBlock): void
    {
        if ($statementsBlock->isEmpty()) {
            return;
        }

        $initClassName = $this->getCNamespace() . '_' . $this->getName();
        $classMethod   = new Method(
            $this,
            ['internal'],
            'zephir_init_properties_' . $initClassName,
            null,
            $statementsBlock
        );

        $classMethod->setIsInitializer(true);
        $this->addMethod($classMethod);
    }

    /**
     * Adds a method to the class definition.
     *
     * @throws CompilerException
     */
    public function addMethod(Method $method, array $statement = []): void
    {
        $methodName = strtolower($method->getName());
        if (isset($this->methods[$methodName])) {
            throw new CompilerException(
                "Method '" . $method->getName() . "' was defined more than one time",
                $statement
            );
        }

        $this->methods[$methodName] = $method;
    }

    /**
     * Adds a property to the definition.
     *
     * @throws CompilerException
     */
    public function addProperty(Property $property): void
    {
        if (isset($this->properties[$property->getName()])) {
            throw new CompilerException(
                "Property '" . $property->getName() . "' was defined more than one time",
                $property->getOriginal()
            );
        }

        $this->properties[$property->getName()] = $property;
    }

    /**
     * Creates the static initialization method.
     */
    public function addStaticInitMethod(StatementsBlock $statementsBlock): void
    {
        $initClassName = $this->getCNamespace() . '_' . $this->getName();

        $classMethod = new Method(
            $this,
            ['internal'],
            'zephir_init_static_properties_' . $initClassName,
            null,
            $statementsBlock
        );

        $classMethod->setIsInitializer(true);
        $classMethod->setIsStatic(true);
        $this->addMethod($classMethod);
    }

    /**
     * Builds a class definition from reflection.
     */
    public static function buildFromReflection(ReflectionClass $class): self
    {
        $classDefinition = new self($class->getNamespaceName(), $class->getName(), $class->getShortName());

        foreach ($class->getMethods() as $method) {
            $parameters = [];

            foreach ($method->getParameters() as $row) {
                $params = [
                    'type'      => 'parameter',
                    'name'      => $row->getName(),
                    'const'     => 0,
                    'data-type' => 'variable',
                    'variadic'  => $row->isVariadic(),
                    'reference' => $row->isPassedByReference(),
                ];

                if ($row->isOptional()) {
                    try {
                        $params['default'] = $row->getDefaultValue();
                    } catch (ReflectionException $e) {
                        // TODO: dummy default value
                        $params['default'] = true;
                    }
                }

                $parameters[] = $params;
            }

            $classMethod = new Method(
                $classDefinition,
                [],
                $method->getName(),
                new Parameters($parameters)
            );
            $classMethod->setIsStatic($method->isStatic());
            $classMethod->setIsBundled(true);
            $classDefinition->addMethod($classMethod);
        }

        foreach ($class->getConstants() as $constantName => $constantValue) {
            $type = self::convertPhpConstantType(gettype($constantValue));
            if ('string' === $type) {
                // A string literal node carries its Zephir source spelling (#2825).
                $constantValue = Name::encodeSource($constantValue);
            }

            $classConstant = new Constant($constantName, ['value' => $constantValue, 'type' => $type], null);
            $classDefinition->addConstant($classConstant);
        }

        foreach ($class->getProperties() as $property) {
            $visibility = [];

            if ($property->isPublic()) {
                $visibility[] = 'public';
            }

            if ($property->isPrivate()) {
                $visibility[] = 'private';
            }

            if ($property->isProtected()) {
                $visibility[] = 'protected';
            }

            if ($property->isStatic()) {
                $visibility[] = 'static';
            }

            $classProperty = new Property(
                $classDefinition,
                $visibility,
                $property->getName(),
                null,
                null,
                null
            );
            $classDefinition->addProperty($classProperty);
        }

        $classDefinition->setIsBundled(true);

        return $classDefinition;
    }

    /**
     * Checks if a class implements an interface.
     *
     * @throws CompilerException
     */
    public function checkInterfaceImplements(self $classDefinition, self $interfaceDefinition): void
    {
        /**
         * Requirements are inherited: implementing `Outer extends Inner` also
         * commits the class to everything `Inner` declares. Bundled interfaces
         * need no recursion here, their reflected method list is already flat.
         *
         * @see https://github.com/zephir-lang/zephir/issues/2635
         */
        foreach ($interfaceDefinition->getImplementedInterfaceDefinitions() as $parentInterface) {
            if ($parentInterface instanceof self) {
                $this->checkInterfaceImplements($classDefinition, $parentInterface);
            }
        }

        foreach ($interfaceDefinition->getMethods() as $method) {
            if (!$classDefinition->hasMethod($method->getName())) {
                throw new CompilerException(
                    sprintf(
                        'Class %s must implement a method called: "%s" as requirement of interface: "%s"',
                        $classDefinition->getCompleteName(),
                        $method->getName(),
                        $interfaceDefinition->getCompleteName()
                    )
                );
            }

            if (!$method->hasParameters()) {
                continue;
            }

            $implementedMethod = $classDefinition->getMethod($method->getName());
            if (
                $implementedMethod->getNumberOfRequiredParameters() > $method->getNumberOfRequiredParameters() ||
                $implementedMethod->getNumberOfParameters() < $method->getNumberOfParameters()
            ) {
                throw new CompilerException(
                    sprintf(
                        'Method %s::%s() does not have the same number of required parameters in interface: "%s"',
                        $classDefinition->getCompleteName(),
                        $method->getName(),
                        $interfaceDefinition->getCompleteName()
                    )
                );
            }
        }
    }

    /**
     * Ensures a concrete class implements every abstract method inherited from
     * its Zephir-defined ancestors. PHP only reports this at runtime as
     * "Cannot instantiate abstract class", so the error is surfaced at build
     * time instead.
     *
     * @see https://github.com/zephir-lang/zephir/issues/1628
     */
    public function checkAbstractMethodsImplemented(): void
    {
        $concrete = [];
        $abstract = [];

        $definition = $this;
        while ($definition instanceof self && !$definition->isBundled()) {
            foreach ($definition->getMethods() as $name => $method) {
                if ($method->isAbstract()) {
                    if (!isset($abstract[$name])) {
                        $abstract[$name] = [$definition, $method];
                    }
                } else {
                    $concrete[$name] = true;
                }
            }

            $definition = $definition->getExtendsClassDefinition();
        }

        foreach ($abstract as $name => [$declaringClass, $method]) {
            if (isset($concrete[$name])) {
                continue;
            }

            throw new CompilerException(
                sprintf(
                    'Class %s contains abstract method %s and must therefore be declared abstract ' .
                    'or implement the remaining method (%s::%s)',
                    $this->getCompleteName(),
                    $method->getName(),
                    $declaringClass->getCompleteName(),
                    $method->getName()
                ),
                $this->originalNode
            );
        }
    }

    /**
     * Ensures no method narrows the visibility of the method it overrides.
     * PHP rejects that with "Access level to C::m() must be public (as in
     * class P)" when it links the class; an extension links its classes at
     * startup, where that error stops PHP from starting at all.
     *
     * Mirrors do_inheritance_check_on_method(): a private parent method is
     * not checked, nor is a constructor unless it implements an abstract one.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2872
     *
     * @throws CompilerException
     * @throws ReflectionException
     */
    public function checkMethodAccessLevels(): void
    {
        foreach ($this->methods as $method) {
            if ($method->isInternal()) {
                continue;
            }

            $name       = $method->getName();
            $overridden = [$this->ancestorMethodAccess($name)];
            foreach ($this->implementedInterfaceDefinitions as $interface) {
                $overridden[] = self::interfaceMethodAccess($interface, $name);
            }

            foreach (array_filter($overridden) as [$visibility, $declaringClass]) {
                if (self::VISIBILITY_RANK[self::methodVisibility($method)] <= self::VISIBILITY_RANK[$visibility]) {
                    continue;
                }

                throw new CompilerException(
                    sprintf(
                        'Access level to %s::%s() must be %s (as in class %s)%s',
                        $this->accessLevelScopeName($method),
                        $name,
                        $visibility,
                        $declaringClass,
                        'public' === $visibility ? '' : ' or weaker'
                    ),
                    $method->getExpression()
                );
            }
        }
    }

    /**
     * The visibility and declaring class of the ancestor method PHP checks a
     * method against, or null when it checks none. A method an ancestor
     * declares wins over one an ancestor's interface declares, as in PHP's
     * function table.
     *
     * @return array{0: string, 1: string}|null
     *
     * @throws ReflectionException
     */
    private function ancestorMethodAccess(string $name): ?array
    {
        $isConstructor = '__construct' === strtolower($name);
        $ancestors     = [];

        $ancestor = $this->getExtendsClassDefinition();
        while ($ancestor instanceof self) {
            if ($ancestor->isBundled()) {
                return self::bundledMethodAccess($ancestor->getCompleteName(), $name, $isConstructor);
            }

            $ancestors[] = $ancestor;
            $method      = $ancestor->getMethod($name, false);

            // A concrete constructor has no prototype unless it implements an
            // abstract one further up, which is then the one checked.
            if ($method !== null && !$method->isInternal() && (!$isConstructor || $method->isAbstract())) {
                if ($method->isPrivate() && !$method->isAbstract()) {
                    return null;
                }

                return [self::methodVisibility($method), $ancestor->getCompleteName()];
            }

            $ancestor = $ancestor->getExtendsClassDefinition();
        }

        foreach ($ancestors as $ancestor) {
            foreach ($ancestor->getImplementedInterfaceDefinitions() as $interface) {
                $access = self::interfaceMethodAccess($interface, $name);
                if ($access !== null) {
                    return $access;
                }
            }
        }

        return null;
    }

    /**
     * `['public', <interface>]` when the interface or one of its parents
     * declares the method, else null.
     *
     * @return array{0: string, 1: string}|null
     *
     * @throws ReflectionException
     */
    private static function interfaceMethodAccess(AbstractDefinition $interface, string $name): ?array
    {
        if (!$interface instanceof self) {
            return null;
        }

        if ($interface->isBundled()) {
            $class = new ReflectionClass(ltrim($interface->getCompleteName(), '\\'));

            return $class->hasMethod($name)
                ? ['public', $class->getMethod($name)->getDeclaringClass()->getName()]
                : null;
        }

        if ($interface->getMethod($name, false) !== null) {
            return ['public', $interface->getCompleteName()];
        }

        foreach ($interface->getImplementedInterfaceDefinitions() as $parentInterface) {
            $access = self::interfaceMethodAccess($parentInterface, $name);
            if ($access !== null) {
                return $access;
            }
        }

        return null;
    }

    /**
     * The same as {@see ancestorMethodAccess()} for a class PHP itself
     * provides, read through Reflection: its methods carry no visibility here.
     *
     * @return array{0: string, 1: string}|null
     *
     * @throws ReflectionException
     */
    private static function bundledMethodAccess(string $className, string $name, bool $isConstructor): ?array
    {
        $class = new ReflectionClass(ltrim($className, '\\'));
        if (!$class->hasMethod($name)) {
            return null;
        }

        $method = $class->getMethod($name);
        if ($isConstructor && !$method->isAbstract()) {
            try {
                $method = $method->getPrototype();
            } catch (ReflectionException) {
                return null;
            }

            if (!$method->isAbstract()) {
                return null;
            }
        }

        if ($method->isPrivate() && !$method->isAbstract()) {
            return null;
        }

        $visibility = $method->isPrivate() ? 'private' : ($method->isProtected() ? 'protected' : 'public');

        return [$visibility, $method->getDeclaringClass()->getName()];
    }

    /**
     * The class PHP names for a method in an "Access level" error. Before 8.5
     * it checks the parent before binding traits, so a trait method is still
     * the trait's; 8.5 binds traits first (php-src 011795bcbeb).
     */
    private function accessLevelScopeName(Method $method): string
    {
        if (PHP_VERSION_ID < 80500 && null !== $method->getDeclaringTrait()) {
            return $method->getDeclaringTrait();
        }

        return $this->getCompleteName();
    }

    private static function methodVisibility(Method $method): string
    {
        if ($method->isPrivate()) {
            return 'private';
        }

        return $method->isProtected() ? 'protected' : 'public';
    }

    /**
     * Compiles a class/interface.
     *
     * @throws Exception
     * @throws ReflectionException
     */
    public function compile(CompilationContext $compilationContext): void
    {
        $this->compiler = $compilationContext->compiler;

        /**
         * Sets the current object as global class definition
         */
        $compilationContext->classDefinition = $this;

        /**
         * Get the global codePrinter.
         */
        $codePrinter = $compilationContext->codePrinter;

        /**
         * The ZEPHIR_INIT_CLASS defines properties and constants exported by the class.
         */
        $initClassName = $this->getCNamespace() . '_' . $this->getName();
        $codePrinter->output('ZEPHIR_INIT_CLASS(' . $initClassName . ')');
        $codePrinter->output('{');
        $codePrinter->increaseLevel();

        /**
         * Method entry.
         */
        $methods    = &$this->methods;
        $initMethod = $this->getLocalOrParentInitMethod();

        if (count($methods) > 0 || $initMethod) {
            $methodEntry = strtolower($this->getCNamespace()) . '_' . strtolower($this->getName()) . '_method_entry';
        } else {
            $methodEntry = 'NULL';
        }

        $this->setupOptimizedMethods($compilationContext);

        // C symbols are lower case, whatever the case of the configured namespace.
        $namespace = strtolower(str_replace('\\', '_', $compilationContext->config->get('namespace')));

        $flags = '0';
        if ($this->isAbstract()) {
            $flags = 'ZEND_ACC_EXPLICIT_ABSTRACT_CLASS';
        }

        if ($this->isFinal()) {
            if ('0' === $flags) {
                $flags = 'ZEND_ACC_FINAL_CLASS';
            } else {
                $flags .= '|ZEND_ACC_FINAL_CLASS';
            }
        }

        /**
         * Register the class with extends + interfaces.
         */
        $classExtendsDefinition = null;
        if ($this->extendsClass) {
            $classExtendsDefinition = $this->extendsClassDefinition;
            if ($classExtendsDefinition instanceof self && !$classExtendsDefinition->isBundled()) {
                $classEntry = $classExtendsDefinition->getClassEntry($compilationContext);
            } else {
                $className  = method_exists(
                    $classExtendsDefinition,
                    'getCompleteName'
                ) ? $classExtendsDefinition->getCompleteName() : $classExtendsDefinition->getName();
                $classEntry = (new Entry('\\' . ltrim($className, '\\'), $compilationContext))->get();
            }

            if (self::TYPE_CLASS === $this->getType()) {
                $codePrinter->output(
                    'ZEPHIR_REGISTER_CLASS_EX(' . $this->getNCNamespace() . ', ' . $this->getName(
                    ) . ', ' . $namespace . ', ' . strtolower(
                        $this->getSCName($namespace)
                    ) . ', ' . $classEntry . ', ' . $methodEntry . ', ' . $flags . ');'
                );
            } else {
                $codePrinter->output(
                    'ZEPHIR_REGISTER_INTERFACE_EX(' . $this->getNCNamespace() . ', ' . $this->getName(
                    ) . ', ' . $namespace . ', ' . strtolower(
                        $this->getSCName($namespace)
                    ) . ', ' . $classEntry . ', ' . $methodEntry . ');'
                );
            }
        } else {
            if (self::TYPE_CLASS === $this->getType()) {
                $codePrinter->output(
                    'ZEPHIR_REGISTER_CLASS(' . $this->getNCNamespace() . ', ' . $this->getName(
                    ) . ', ' . $namespace . ', ' . strtolower(
                        $this->getSCName($namespace)
                    ) . ', ' . $methodEntry . ', ' . $flags . ');'
                );
            } elseif ($this->isTrait()) {
                $codePrinter->output(
                    'ZEPHIR_REGISTER_TRAIT(' . $this->getNCNamespace() . ', ' . $this->getName(
                    ) . ', ' . $namespace . ', ' . strtolower($this->getSCName($namespace)) . ', ' . $methodEntry . ');'
                );
            } else {
                $codePrinter->output(
                    'ZEPHIR_REGISTER_INTERFACE(' . $this->getNCNamespace() . ', ' . $this->getName(
                    ) . ', ' . $namespace . ', ' . strtolower($this->getSCName($namespace)) . ', ' . $methodEntry . ');'
                );
            }
        }

        if (!$this->isInterface()) {
            $this->compileAbstractStaticMethods($codePrinter);
        }

        $codePrinter->outputBlankLine();

        /**
         * Attach the attributes of the class itself and of every method and
         * parameter. This has to precede zend_class_implements() below; see
         * AttributeEmitter::emitClassLevel().
         */
        $attributeEmitter = new AttributeEmitter($compilationContext);
        $attributeEmitter->emitClassLevel($this);

        /**
         * Compile properties.
         */
        foreach ($this->getProperties() as $property) {
            $docBlock = $property->getDocBlock();
            if ($docBlock) {
                $codePrinter->outputDocBlock($docBlock);
            }

            /**
             * A property declare is emitted without a trailing EOL, so this
             * blank line terminates it — which is why the property's
             * attributes can only be attached after it, unlike a constant's.
             */
            $compilationContext->inDeclaringScope(
                $property->getDeclaringTrait(),
                function () use ($compilationContext, $codePrinter, $attributeEmitter, $property): void {
                    $property->compile($compilationContext);
                    $codePrinter->outputBlankLine();
                    $attributeEmitter->emitProperty($this, $property);
                }
            );
        }

        $initMethod = $this->getInitMethod();
        if ($initMethod) {
            $codePrinter->output(
                $namespace . '_' . strtolower(
                    $this->getSCName($namespace)
                ) . '_ce->create_object = ' . $initMethod->getName() . ';'
            );
        }

        /**
         * Compile constants.
         */
        foreach ($this->getConstants() as $constant) {
            $docBlock = $constant->getDocBlock();
            if ($docBlock) {
                $codePrinter->outputDocBlock($docBlock);
            }

            $compilationContext->inDeclaringScope(
                $constant->getDeclaringTrait(),
                function () use ($compilationContext, $attributeEmitter, $constant): void {
                    $constant->compile($compilationContext);
                    $attributeEmitter->emitConstant($this, $constant);
                }
            );
            $codePrinter->outputBlankLine();
        }

        /**
         * Implemented interfaces.
         */
        $codePrinter->outputBlankLine(true);
        foreach ($this->interfaces as $interface) {
            /**
             * Try to find the interface.
             */
            $classEntry = null;

            if ($compilationContext->compiler->isInterface($interface)) {
                $classInterfaceDefinition = $compilationContext->compiler->getClassDefinition($interface);
                $classEntry               = $classInterfaceDefinition->getClassEntry($compilationContext);
            } elseif ($compilationContext->compiler->isBundledInterface($interface)) {
                $classInterfaceDefinition = $compilationContext->compiler->getInternalClassDefinition($interface);
                $classEntry               = (new Entry(
                    '\\' . $classInterfaceDefinition->getName(),
                    $compilationContext
                ))->get();
            }

            if (!$classEntry) {
                if ($compilationContext->compiler->isClass($interface)) {
                    throw new CompilerException(
                        sprintf(
                            'Cannot locate interface %s when implementing interfaces on %s. ' .
                            '%s is currently a class',
                            $interface,
                            $this->getCompleteName(),
                            $interface
                        ),
                        $this->originalNode
                    );
                } else {
                    throw new CompilerException(
                        sprintf(
                            'Cannot locate interface %s when implementing interfaces on %s',
                            $interface,
                            $this->getCompleteName()
                        ),
                        $this->originalNode
                    );
                }
            }

            /**
             * We don't check if abstract classes implement the methods in their interfaces
             */
            if (!$this->isAbstract() && !$this->isInterface()) {
                $this->checkInterfaceImplements($this, $classInterfaceDefinition);
            }

            $codePrinter->output(
                sprintf(
                    'zend_class_implements(%s, 1, %s);',
                    $this->getClassEntry(),
                    $classEntry
                )
            );
        }

        if (!$this->isAbstract() && !$this->isInterface() && !$this->isTrait()) {
            /**
             * Interfaces in extended classes may have
             */
            if ($classExtendsDefinition instanceof self && !$classExtendsDefinition->isBundled()) {
                $interfaces = $classExtendsDefinition->getImplementedInterfaces();
                foreach ($interfaces as $interface) {
                    $classInterfaceDefinition = null;
                    if ($compilationContext->compiler->isInterface($interface)) {
                        $classInterfaceDefinition = $compilationContext->compiler->getClassDefinition($interface);
                    } elseif ($compilationContext->compiler->isBundledInterface($interface)) {
                        $classInterfaceDefinition = $compilationContext
                            ->compiler
                            ->getInternalClassDefinition($interface)
                        ;
                    }

                    if ($classInterfaceDefinition !== null) {
                        $this->checkInterfaceImplements($this, $classInterfaceDefinition);
                    }
                }
            }

            $this->checkAbstractMethodsImplemented();
        }

        if (!$this->isInterface() && !$this->isTrait()) {
            $this->checkMethodAccessLevels();
        }

        $calledInternalMethods = $this->getCalledInternalMethods();
        foreach ($calledInternalMethods as $method) {
            $codePrinter->output(
                'zephir_init_internal_frame(&zephir_frame_' . $method->getInternalName() . ', '
                . $this->getClassEntry() . ', SL("' . $method->getDeclaredName() . '"));'
            );
        }

        $codePrinter->output('return SUCCESS;');
        $codePrinter->decreaseLevel();

        $codePrinter->output('}');
        $codePrinter->outputBlankLine();

        if ([] !== $calledInternalMethods) {
            foreach ($calledInternalMethods as $method) {
                $codePrinter->output('zend_internal_function zephir_frame_' . $method->getInternalName() . ';');
            }
            $codePrinter->outputBlankLine();
        }

        /**
         * Compile methods
         */
        foreach ($methods as $method) {
            $docBlock = $method->getDocBlock();
            if ($docBlock) {
                $codePrinter->outputDocBlock($docBlock);
            }

            if (!$this->isInterface()) {
                if (!$method->isInternal()) {
                    $codePrinter->output(
                        'PHP_METHOD(' . $this->getCNamespace() . '_' . $this->getName() . ', ' . $method->getName(
                        ) . ')'
                    );
                } else {
                    $codePrinter->output(
                        $compilationContext->backend->getInternalSignature($method, $compilationContext)
                    );
                }
                $codePrinter->output('{');

                if (!$method->isAbstract()) {
                    $compilationContext->inDeclaringScope(
                        $method->getDeclaringTrait(),
                        fn () => $method->compile($compilationContext)
                    );
                }

                $codePrinter->output('}');
                $codePrinter->outputBlankLine();
            } else {
                $codePrinter->output(
                    'ZEPHIR_DOC_METHOD(' . $this->getCNamespace() . '_' . $this->getName() . ', ' . $method->getName(
                    ) . ');'
                );
            }
        }

        /**
         * Check whether classes must be exported.
         */
        $exportClasses = $compilationContext->config->get('export-classes', 'extra');
        $exportAPI     = $exportClasses ? 'extern ZEPHIR_API' : 'extern';

        /**
         * Create a code printer for the header file.
         */
        $codePrinter = new Printer();

        $codePrinter->outputBlankLine();
        $codePrinter->output($exportAPI . ' zend_class_entry *' . $this->getClassEntry() . ';');
        $codePrinter->outputBlankLine();

        $codePrinter->output('ZEPHIR_INIT_CLASS(' . $this->getCNamespace() . '_' . $this->getName() . ');');
        $codePrinter->outputBlankLine();

        if (!$this->isInterface() && count($methods) > 0) {
            foreach ($methods as $method) {
                if (!$method->isInternal()) {
                    $codePrinter->output(
                        'PHP_METHOD(' . $this->getCNamespace() . '_' . $this->getName() . ', ' . $method->getName(
                        ) . ');'
                    );
                } elseif (!($method->isInitializer() && $method->isStatic())) {
                    // The static-property initializer prototype is intentionally NOT emitted
                    // here. It is declared at file scope in project.c instead, so a single-file
                    // (concatenated) build keeps its declaration and definition on the same
                    // translation unit and cannot mismatch linkage. See #2601.
                    $internalSignature = $compilationContext->backend->getInternalSignature(
                        $method,
                        $compilationContext
                    );
                    $codePrinter->output($internalSignature . ';');
                    if (self::isCalledInternalMethod($method)) {
                        $codePrinter->output('extern zend_internal_function zephir_frame_' . $method->getInternalName() . ';');
                    }
                }
            }
            $codePrinter->outputBlankLine();
        }

        /**
         * Specifying Argument Information
         */
        foreach ($methods as $method) {
            $argInfo = new ArgInfoDefinition(
                $method->getArgInfoName($this),
                $method,
                $codePrinter,
                $compilationContext
            );

            $argInfo->setBooleanDefinition('_IS_BOOL');
            $argInfo->setRichFormat(true);

            $compilationContext->inDeclaringScope($method->getDeclaringTrait(), fn () => $argInfo->render());
        }

        if (count($methods) > 0) {
            $codePrinter->output(
                sprintf(
                    'ZEPHIR_INIT_FUNCS(%s_%s_method_entry) {',
                    strtolower($this->getCNamespace()),
                    strtolower($this->getName())
                )
            );

            foreach ($methods as $method) {
                if (!$this->isInterface()) {
                    if (!$method->isInternal()) {
                        $richFormat = $method->isReturnTypesHintDetermined() && $method->areReturnTypesCompatible();

                        if ($richFormat || $method->hasParameters()) {
                            $codePrinter->output(
                                sprintf(
                                // TODO: Rename to ZEND_ME
                                    "\tPHP_ME(%s_%s, %s, %s, %s)",
                                    $this->getCNamespace(),
                                    $this->getName(),
                                    $method->getName(),
                                    $method->getArgInfoName($this),
                                    $method->getModifiers()
                                )
                            );
                        } else {
                            $codePrinter->output(
                                sprintf(
                                // TODO: Rename to ZEND_ME
                                    'PHP_ME(%s_%s, %s, %s, %s)',
                                    $this->getCNamespace(),
                                    $this->getName(),
                                    $method->getName(),
                                    $method->getArgInfoName($this),
                                    $method->getModifiers()
                                )
                            );
                        }
                    }
                } else {
                    $richFormat = $method->isReturnTypesHintDetermined() && $method->areReturnTypesCompatible();

                    if ($method->isStatic()) {
                        if ($richFormat || $method->hasParameters()) {
                            $codePrinter->output(
                                sprintf(
                                    "\tZEND_FENTRY(%s, NULL, %s, ZEND_ACC_STATIC|ZEND_ACC_ABSTRACT|ZEND_ACC_PUBLIC)",
                                    $method->getName(),
                                    $method->getArgInfoName($this)
                                )
                            );
                        } else {
                            $codePrinter->output(
                                sprintf(
                                    'ZEND_FENTRY(%s, NULL, %s, ZEND_ACC_STATIC|ZEND_ACC_ABSTRACT|ZEND_ACC_PUBLIC)',
                                    $method->getName(),
                                    $method->getArgInfoName($this)
                                )
                            );
                        }
                    } else {
                        $isInterface = $method->getClassDefinition()->isInterface();
                        $codePrinter->output(
                            sprintf(
                                "\tPHP_ABSTRACT_ME(%s_%s, %s, %s)",
                                $this->getCNamespace(),
                                $this->getName(),
                                $method->getName(),
                                $isInterface ? $method->getArgInfoName($this) : 'NULL'
                            )
                        );
                    }
                }
            }

            $codePrinter->output("\t" . 'PHP_FE_END');
            $codePrinter->output('};'); // ZEPHIR_INIT_FUNCS
        }

        $compilationContext->headerPrinter = $codePrinter;
    }

    public function getAliasManager(): ?AliasManager
    {
        return $this->aliasManager;
    }

    /**
     * Returns a valid namespace to be used in C-sources.
     */
    public function getCNamespace(): string
    {
        return str_replace('\\', '_', $this->namespace);
    }

    /**
     * Returns the name of the zend_class_entry according to the class name.
     *
     * @throws Exception
     */
    public function getClassEntry(?CompilationContext $compilationContext = null): string
    {
        if ($this->external) {
            if ($compilationContext === null) {
                throw new Exception('A compilation context is required');
            }

            $this->compiler = $compilationContext->compiler;

            /**
             * Automatically add the external header
             */
            $compilationContext->headersManager->add(
                $this->getExternalHeader($this->compiler->getExternalExtension($this->namespace)),
                HeadersManager::POSITION_LAST
            );
        }

        return strtolower(str_replace('\\', '_', $this->namespace) . '_' . $this->name) . '_ce';
    }

    /**
     * Returns the class name including its namespace.
     */
    public function getCompleteName(): string
    {
        return $this->namespace . '\\' . $this->shortName;
    }

    /**
     * Returns a constant definition by its name.
     *
     * @throws InvalidArgumentException
     */
    public function getConstant(string $constantName): ?Constant
    {
        if (isset($this->constants[$constantName])) {
            return $this->constants[$constantName];
        }

        $extendsClassDefinition = $this->getExtendsClassDefinition();
        if ($extendsClassDefinition instanceof self && $extendsClassDefinition->hasConstant($constantName)) {
            return $extendsClassDefinition->getConstant($constantName);
        }

        /**
         * Gets constant from interfaces
         */
        return $this->getConstantFromInterfaces($constantName);
    }

    /**
     * Returns all constants defined in the class.
     *
     * @return Constant[]
     */
    public function getConstants(): array
    {
        return $this->constants;
    }

    /**
     * Calculate the dependency rank of the class based on its dependencies.
     */
    public function getDependencies(): array
    {
        $dependencies = [];
        if ($this->extendsClassDefinition instanceof self) {
            $dependencies[] = $this->extendsClassDefinition;
        }

        foreach ($this->implementedInterfaceDefinitions as $interfaceDefinition) {
            if ($interfaceDefinition instanceof self) {
                $dependencies[] = $interfaceDefinition;
            }
        }

        return $dependencies;
    }

    /**
     * Returns the dependency rank for this class.
     */
    public function getDependencyRank(): int
    {
        return $this->dependencyRank;
    }

    /**
     * Returns the class/interface docBlock.
     */
    public function getDocBlock(): string
    {
        return $this->docBlock;
    }

    /**
     * Returns the extended class.
     */
    public function getExtendsClass(): ?string
    {
        return $this->extendsClass;
    }

    /**
     * Returns the class definition related to the extended class.
     */
    public function getExtendsClassDefinition(): ?AbstractDefinition
    {
        if (!$this->extendsClassDefinition && $this->extendsClass) {
            $this->setExtendsClassDefinition($this->compiler->getClassDefinition($this->extendsClass));
        }

        return $this->extendsClassDefinition;
    }

    /**
     * Returns the location of the class header, as the extension defining the
     * class installs it.
     *
     * @param string $extension The directory its headers are installed in
     */
    public function getExternalHeader(string $extension): string
    {
        return 'ext/' . strtolower(
            $extension . DIRECTORY_SEPARATOR . str_replace(
                '\\',
                DIRECTORY_SEPARATOR,
                $this->namespace
            ) . DIRECTORY_SEPARATOR . $this->name
        ) . '.zep';
    }

    /**
     * Returns the class definition for the implemented interfaces.
     */
    public function getImplementedInterfaceDefinitions(): array
    {
        return $this->implementedInterfaceDefinitions;
    }

    /**
     * Returns the implemented interfaces.
     */
    public function getImplementedInterfaces(): array
    {
        return $this->interfaces;
    }

    /**
     * Returns the initialization method if any does exist.
     */
    public function getInitMethod(): ?Method
    {
        $initClassName = $this->getCNamespace() . '_' . $this->getName();

        return $this->getMethod('zephir_init_properties_' . $initClassName);
    }

    /**
     * Returns the initialization method if any does exist.
     */
    public function getLocalOrParentInitMethod(): ?Method
    {
        $method = $this->getInitMethod();
        if ($method === null) {
            return null;
        }

        $parentClassDefinition = $this->getExtendsClassDefinition();
        if ($parentClassDefinition instanceof self) {
            $method = $parentClassDefinition->getInitMethod();
            if ($method instanceof Method) {
                $this->addInitMethod($method->getStatementsBlock());
            }
        }

        return $method;
    }

    /**
     * Returns a method by its name.
     */
    public function getMethod(string $methodName, bool $checkExtends = true): ?Method
    {
        $methodNameLower = strtolower($methodName);
        foreach ($this->methods as $name => $method) {
            if ($methodNameLower === $name) {
                return $method;
            }
        }

        if (!$checkExtends) {
            return null;
        }

        $extendsClassDefinition = $this->getExtendsClassDefinition();
        if ($extendsClassDefinition instanceof self) {
            if ($extendsClassDefinition->hasMethod($methodName)) {
                return $extendsClassDefinition->getMethod($methodName);
            }
        }

        /**
         * An interface also declares whatever its parent interfaces declare.
         */
        return $this->isInterface() ? $this->getMethodFromInterfaces($methodName) : null;
    }

    /**
     * Returns all methods defined in the class.
     *
     * @return Method[]
     */
    public function getMethods(): array
    {
        return $this->methods;
    }

    /**
     * Returns a valid namespace to be used in C-sources.
     */
    public function getNCNamespace(): string
    {
        return str_replace('\\', '\\\\', $this->namespace);
    }

    /**
     * Return the class namespace.
     */
    public function getNamespace(): string
    {
        return $this->namespace;
    }

    /**
     * Return the namespace that names in the class body resolve against.
     */
    public function getSourceNamespace(): string
    {
        return $this->sourceNamespace ?? $this->namespace;
    }

    /**
     * Sets the namespace that names in a closure class body resolve against.
     */
    public function setSourceNamespace(string $sourceNamespace): void
    {
        $this->sourceNamespace = $sourceNamespace;
    }

    /**
     * Returns the parsed docBlock.
     */
    public function getParsedDocBlock(): ?DocBlock
    {
        if ($this->parsedDocblock instanceof Docblock) {
            return $this->parsedDocblock;
        }

        if ($this->docBlock === '') {
            return null;
        }

        $this->parsedDocblock = (new DocblockParser('/' . $this->docBlock . '/'))->parse();

        return $this->parsedDocblock;
    }

    /**
     * Tries to find the most similar name.
     */
    public function getPossibleMethodName(string $methodName): ?string
    {
        $methodNameLower = strtolower($methodName);

        foreach ($this->methods as $name => $method) {
            if (metaphone($methodNameLower) === metaphone($name)) {
                return $method->getName();
            }
        }

        if ($this->extendsClassDefinition instanceof self) {
            return $this->extendsClassDefinition->getPossibleMethodName($methodName);
        }

        return null;
    }

    /**
     * Returns all properties defined in the class.
     *
     * @return Property[]
     */
    public function getProperties(): array
    {
        return $this->properties;
    }

    /**
     * Returns a method definition by its name.
     */
    public function getProperty(string $propertyName): ?Property
    {
        if (isset($this->properties[$propertyName])) {
            return $this->properties[$propertyName];
        }

        $extendsClassDefinition = $this->getExtendsClassDefinition();
        if ($extendsClassDefinition instanceof self) {
            return $extendsClassDefinition->getProperty($propertyName);
        }

        return null;
    }

    /**
     * Class name without namespace prefix for class registration.
     */
    public function getSCName(string $namespace): string
    {
        $name   = strtolower($this->getCNamespace() . '_' . $this->name);
        $prefix = $namespace . '_';

        // Only in front: `main_` is also a part of `main_domain_x`.
        return str_starts_with($name, $prefix) ? substr($name, strlen($prefix)) : $name;
    }

    /**
     * Returns the class name without namespace.
     */
    public function getShortName(): string
    {
        return $this->shortName;
    }

    /**
     * Returns the initialization method if any does exist.
     */
    public function getStaticInitMethod(): ?Method
    {
        $initClassName = $this->getCNamespace() . '_' . $this->getName();

        return $this->getMethod('zephir_init_static_properties_' . $initClassName);
    }

    /**
     * Returns the class type.
     */
    public function getType(): string
    {
        return $this->type;
    }

    /**
     * Checks if class definition has a property.
     */
    public function hasConstant(string $name): bool
    {
        if (isset($this->constants[$name])) {
            return true;
        }

        $extendsClassDefinition = $this->getExtendsClassDefinition();
        if ($extendsClassDefinition instanceof self && $extendsClassDefinition->hasConstant($name)) {
            return true;
        }

        /**
         * Check if constant is defined in interfaces
         */
        return $this->hasConstantFromInterfaces($name);
    }

    /**
     * Checks if the class implements a specific name.
     */
    public function hasMethod(string $methodName): bool
    {
        $methodNameLower = strtolower($methodName);
        foreach ($this->methods as $name => $method) {
            if ($methodNameLower === $name) {
                return true;
            }
        }

        $extendsClassDefinition = $this->getExtendsClassDefinition();
        if ($extendsClassDefinition instanceof DefinitionRuntime) {
            try {
                $extendsClassDefinition = $this->compiler->getInternalClassDefinition(
                    $extendsClassDefinition->getName()
                );
            } catch (ReflectionException $e) {
                // Do nothing
                return false;
            }
        }

        while ($extendsClassDefinition instanceof self) {
            if ($extendsClassDefinition->hasMethod($methodName)) {
                return true;
            }

            $extendsClassDefinition = $extendsClassDefinition->getExtendsClassDefinition();
        }

        /**
         * An interface also declares whatever its parent interfaces declare.
         * This deliberately does not apply to classes: for a class, "has" must
         * keep meaning "provides an implementation", which is what the
         * "does not implement method" diagnostic and the call-site code
         * generation rely on.
         */
        return $this->isInterface() && $this->hasMethodFromInterfaces($methodName);
    }

    /**
     * Checks if a class definition has a property.
     */
    public function hasProperty(string $name): bool
    {
        if (isset($this->properties[$name])) {
            return true;
        }

        $extendsClassDefinition = $this->getExtendsClassDefinition();

        return $extendsClassDefinition instanceof self && $extendsClassDefinition->hasProperty($name);
    }

    /**
     * A class definition calls this method to mark this class as a dependency of another.
     *
     * @param int $rank
     */
    public function increaseDependencyRank(int $rank): void
    {
        $this->dependencyRank += $rank + 1;
    }

    /**
     * Checks whether the class is abstract or not.
     */
    public function isAbstract(): bool
    {
        return $this->abstract;
    }

    /**
     * Returns whether the class is bundled or not.
     */
    public function isBundled(): bool
    {
        return $this->isBundled;
    }

    /**
     * Returns whether the class is internal or not.
     */
    public function isExternal(): bool
    {
        return $this->external;
    }

    /**
     * Checks whether the class is abstract or not.
     */
    public function isFinal(): bool
    {
        return $this->final;
    }

    /**
     * Whether this is the class Zephir generates for a closure, in which `self`,
     * `static` and `parent` name the closure class rather than the class the
     * closure is written in.
     */
    public function isClosure(): bool
    {
        return $this->closure;
    }

    /**
     * Check if the class definition correspond to an interface.
     */
    public function isInterface(): bool
    {
        return Definition::TYPE_INTERFACE === $this->type;
    }

    public function isTrait(): bool
    {
        return Definition::TYPE_TRAIT === $this->type;
    }

    /**
     * The internal methods, and the C copies `internal-call-transformation`
     * makes, that are called C-to-C: each runs on a frame of its own, set up
     * when the class registers (see zephir_init_internal_frame()). An
     * initializer is not one of them, the engine calls it, nor is a
     * generator's step, which the generator resumes from a frame of its own.
     *
     * @return list<Method>
     */
    private function getCalledInternalMethods(): array
    {
        if ($this->isInterface()) {
            return [];
        }

        return array_values(array_filter(
            $this->methods,
            fn (Method $method) => self::isCalledInternalMethod($method)
        ));
    }

    private static function isCalledInternalMethod(Method $method): bool
    {
        return $method->isInternal() && !$method->isInitializer() && !$method->isGeneratorStep();
    }

    /**
     * Marks the `abstract static` methods of a class or a trait abstract once it
     * is registered, before any class can inherit them, and the class abstract
     * the way a PHP class declaring one is. They register without the flag (see
     * Method::getModifiers()): zend_register_functions() refuses it on a static
     * method outside an interface, with a startup warning PHP code never gets.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2789
     */
    private function compileAbstractStaticMethods(Printer $codePrinter): void
    {
        $marked = false;

        foreach ($this->methods as $method) {
            if (!$method->isAbstract() || !$method->isStatic()) {
                continue;
            }

            $codePrinter->output(
                sprintf(
                    'zephir_mark_method_flags(%s, SL("%s"), ZEND_ACC_ABSTRACT);',
                    $this->getClassEntry(),
                    strtolower($method->getName())
                )
            );
            $marked = true;
        }

        if ($marked) {
            $codePrinter->output(
                sprintf('zephir_mark_class_flags(%s, ZEND_ACC_IMPLICIT_ABSTRACT_CLASS);', $this->getClassEntry())
            );
        }
    }

    /**
     * Makes the C copies of the methods that `internal-call-transformation`
     * calls directly. Safe to repeat: a method that has its copy is skipped.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2791
     */
    public function setupOptimizedMethods(CompilationContext $compilationContext): void
    {
        foreach ($this->methods as $method) {
            $method->setupOptimized($compilationContext);
        }
    }

    /**
     * Pre-compiles a class/interface gathering method information required by other methods.
     *
     * @throws CompilerException
     */
    public function preCompile(CompilationContext $compilationContext): void
    {
        $this->compiler = $compilationContext->compiler;

        /**
         * Split generator methods (containing `yield`) into creator + hidden
         * step method before the pass pipeline runs. See issue #1849.
         */
        if (!$this->isInterface()) {
            (new GeneratorTransformer())->transform($this, $compilationContext);
        }

        /**
         * Pre-Compile methods
         */
        foreach ($this->methods as $method) {
            if (!$this->isInterface() && !$method->isAbstract()) {
                $compilationContext->inDeclaringScope(
                    $method->getDeclaringTrait(),
                    fn () => $method->preCompile($compilationContext)
                );
            }
        }
    }

    public function setAliasManager(AliasManager $aliasManager): void
    {
        $this->aliasManager = $aliasManager;
    }

    /**
     * Sets the class/interface docBlock.
     */
    public function setDocBlock(string $docBlock): void
    {
        $this->docBlock = $docBlock;
    }

    /**
     * Sets the extended class.
     */
    public function setExtendsClass(string $extendsClass): void
    {
        $this->extendsClass = $extendsClass;
    }

    /**
     * Sets the class definition for the extended class.
     */
    public function setExtendsClassDefinition(AbstractDefinition $classDefinition): void
    {
        $this->extendsClassDefinition = $classDefinition;
    }

    /**
     * Sets the enclosing class definition for closure classes.
     */
    public function setEnclosingClassDefinition(Definition $classDefinition): void
    {
        $this->enclosingClassDefinition = $classDefinition;
    }

    /**
     * Returns the enclosing class definition for closure classes.
     */
    public function getEnclosingClassDefinition(): ?Definition
    {
        return $this->enclosingClassDefinition;
    }

    public function setClosureNames(string $legacyName, string $modernName): void
    {
        $this->closureNames = [$legacyName, $modernName];
    }

    /**
     * @return array{0: string, 1: string}|null
     */
    public function getClosureNames(): ?array
    {
        return $this->closureNames;
    }

    public function setClosureTrait(?string $closureTrait): void
    {
        $this->closureTrait = $closureTrait;
    }

    public function getClosureTrait(): ?string
    {
        return $this->closureTrait;
    }

    /**
     * Sets the class definition for the implemented interfaces.
     */
    public function setImplementedInterfaceDefinitions(array $implementedInterfaceDefinitions): void
    {
        $this->implementedInterfaceDefinitions = $implementedInterfaceDefinitions;
    }

    /**
     * Sets the implemented interfaces.
     */
    public function setImplementsInterfaces(array $implementedInterfaces): void
    {
        $this->interfaces = [];
        foreach ($implementedInterfaces as $implementedInterface) {
            $this->interfaces[] = $implementedInterface['value'];
        }
    }

    /**
     * @param string[] $usedTraits Fully-qualified trait names
     */
    public function setUsedTraits(array $usedTraits): void
    {
        $this->usedTraits = $usedTraits;
    }

    /**
     * @return string[]
     */
    public function getUsedTraits(): array
    {
        return $this->usedTraits;
    }

    /**
     * @param Definition[] $usedTraitDefinitions Keyed by lowercased fully-qualified name
     */
    public function setUsedTraitDefinitions(array $usedTraitDefinitions): void
    {
        $this->usedTraitDefinitions = $usedTraitDefinitions;
    }

    /**
     * @return Definition[]
     */
    public function getUsedTraitDefinitions(): array
    {
        return $this->usedTraitDefinitions;
    }

    public function addMergedMemberName(string $bucket, string $name): void
    {
        $this->mergedMemberNames[$bucket][] = $name;
    }

    public function getMergedMemberNames(): array
    {
        return $this->mergedMemberNames;
    }

    /**
     * Sets if the class is final.
     */
    public function setIsAbstract(bool $abstract): void
    {
        $this->abstract = $abstract;
    }

    /**
     * Sets if the class is internal or not.
     */
    public function setIsBundled(bool $isBundled): void
    {
        $this->isBundled = $isBundled;
    }

    /**
     * Sets whether the class is external or not.
     */
    public function setIsExternal(bool $isExternal): void
    {
        $this->external = $isExternal;
    }

    /**
     * Sets if the class is final.
     */
    public function setIsFinal(bool $final): void
    {
        $this->final = $final;
    }

    /**
     * Marks the class Zephir generates for a closure.
     */
    public function setIsClosure(bool $closure): void
    {
        $this->closure = $closure;
    }

    /**
     * Set a method and its body.
     */
    public function setMethod(string $methodName, Method $method): void
    {
        $this->methods[$methodName] = $method;
    }

    /**
     * Set the original node where the class was declared.
     */
    public function setOriginalNode(array $originalNode): void
    {
        $this->originalNode = $originalNode;
    }

    public function getOriginalNode(): array
    {
        return $this->originalNode;
    }

    /**
     * The `#[...]` attributes written on the class, interface or trait itself.
     *
     * Memoized so the emitter and the stub generator share one instance: the
     * emitter reduces each argument in place, and the stub generator renders
     * the reduced form (it runs after code generation).
     *
     * @return Attribute[]
     */
    public function getAttributes(): array
    {
        return $this->attributes ??= Attribute::listFromNode($this->originalNode);
    }

    /**
     * Set the class' type (class/interface).
     */
    public function setType(string $type): void
    {
        $this->type = $type;
    }

    /**
     * Updates an existing method definition.
     *
     * @throws CompilerException
     */
    public function updateMethod(Method $method, array $statement = []): void
    {
        $methodName = strtolower($method->getName());
        if (!isset($this->methods[$methodName])) {
            throw new CompilerException("Method '" . $method->getName() . "' does not exist", $statement);
        }

        $this->methods[$methodName] = $method;
    }

    protected function getConstantFromInterfaces(string $name): ?Constant
    {
        if ($interfaces = $this->getImplementedInterfaceDefinitions()) {
            foreach ($interfaces as $interface) {
                if ($interface instanceof self && $interface->hasConstant($name)) {
                    return $interface->getConstant($name);
                }
            }
        }

        return null;
    }

    protected function hasConstantFromInterfaces(string $name): bool
    {
        if ($interfaces = $this->getImplementedInterfaceDefinitions()) {
            foreach ($interfaces as $interface) {
                if ($interface instanceof self && $interface->hasConstant($name)) {
                    return true;
                }
            }
        }

        return false;
    }

    /**
     * Looks a method up in the parent interfaces of an interface.
     *
     * A Zephir interface keeps its `extends` list where a class keeps its
     * `implements` list, so the parents are reached through
     * getImplementedInterfaceDefinitions() rather than the extends chain.
     * Recursion happens through the parent's own getMethod(), which covers
     * chains of any depth as well as an interface extending several others.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2635
     */
    protected function getMethodFromInterfaces(string $methodName): ?Method
    {
        foreach ($this->getImplementedInterfaceDefinitions() as $interface) {
            if ($interface instanceof self && $interface->hasMethod($methodName)) {
                return $interface->getMethod($methodName);
            }
        }

        return null;
    }

    /**
     * Checks whether any parent interface of an interface declares the method.
     *
     * @see self::getMethodFromInterfaces()
     */
    /**
     * Whether a parent class or an implemented interface declares $name, which
     * is what a `#[\Override]` on one of this class's own members needs in
     * order to be overriding anything.
     *
     * Deliberately excludes this class's own members, unlike hasMethod() and
     * friends. `$kind` is 'method', 'constant' or 'property' — the three
     * targets PHP allows `#[\Override]` on.
     */
    public function hasInheritedMember(string $kind, string $name): bool
    {
        $parent = $this->resolveExtendsDefinition();

        if (null !== $parent) {
            $found = match ($kind) {
                'method'   => $parent->hasMethod($name),
                'constant' => $parent->hasConstant($name),
                default    => $parent->hasProperty($name),
            };

            if ($found) {
                return true;
            }
        }

        return match ($kind) {
            'method'   => $this->hasMethodFromInterfaces($name),
            'constant' => $this->hasConstantFromInterfaces($name),
            default    => false,
        };
    }

    /**
     * Whether every ancestor of this class is visible to
     * {@see hasInheritedMember()}.
     *
     * PHP validates `#[\Override]` against the real class hierarchy, which it
     * always has. Zephir may not: a parent or interface that is neither a
     * Zephir class nor loadable by reflection is invisible here, and rejecting
     * correct code is worse than missing the diagnostic, so the check is
     * skipped instead.
     *
     * The two methods must agree on what "visible" means, which is why this
     * requires each interface to have resolved to a full Definition — the only
     * shape hasMethodFromInterfaces() can look inside.
     */
    public function hasResolvableAncestors(): bool
    {
        if ($this->extendsClass && null === $this->resolveExtendsDefinition()) {
            return false;
        }

        $resolved = 0;
        foreach ($this->getImplementedInterfaceDefinitions() as $interface) {
            if ($interface instanceof self) {
                ++$resolved;
            }
        }

        return count($this->interfaces) === $resolved;
    }

    /**
     * Whether the class is an internal one, known through reflection, or
     * extends one. An internal class may provide methods through its
     * get_method handler that reflection does not list, such as the methods
     * an IteratorIterator forwards to its inner iterator.
     *
     * @see https://github.com/zephir-lang/zephir/issues/2786
     */
    public function hasInternalLineage(): bool
    {
        $current = $this;

        while (null !== $current) {
            if ($current->isBundled()) {
                return true;
            }

            $current = $current->resolveExtendsDefinition();
        }

        return false;
    }

    /**
     * The parent definition with a reflection-backed placeholder resolved, the
     * way hasMethod() already does for its own walk, or null when the parent
     * cannot be seen at compile time.
     *
     * The registry is consulted before getExtendsClassDefinition(), because
     * that setter rejects the `false` Compiler::getClassDefinition() returns
     * for an unknown name.
     */
    public function resolveExtendsDefinition(): ?self
    {
        if (!$this->extendsClass) {
            return null;
        }

        if (!$this->compiler->isClass($this->extendsClass) && !$this->compiler->isBundledClass($this->extendsClass)) {
            return null;
        }

        $parent = $this->getExtendsClassDefinition();

        if ($parent instanceof DefinitionRuntime) {
            try {
                $parent = $this->compiler->getInternalClassDefinition($parent->getName());
            } catch (ReflectionException) {
                return null;
            }
        }

        return $parent instanceof self ? $parent : null;
    }

    protected function hasMethodFromInterfaces(string $methodName): bool
    {
        foreach ($this->getImplementedInterfaceDefinitions() as $interface) {
            if ($interface instanceof self && $interface->hasMethod($methodName)) {
                return true;
            }
        }

        return false;
    }

    private static function convertPhpConstantType(string $phpType): string
    {
        $map = [
            'boolean' => 'bool',
            'integer' => 'int',
            'double'  => 'double',
            'string'  => 'string',
            'NULL'    => 'null',
        ];

        if (!isset($map[$phpType])) {
            throw new CompilerException("Cannot parse constant type '$phpType'");
        }

        return $map[$phpType];
    }
}
