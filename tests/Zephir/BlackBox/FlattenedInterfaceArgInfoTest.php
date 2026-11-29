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

namespace Zephir\Test\BlackBox;

use PHPUnit\Framework\TestCase;
use Zephir\Test\Fixture\Flatten\Lazy\ByReference;
use Zephir\Test\Fixture\Flatten\Lazy\Contract;
use Zephir\Test\Fixture\Flatten\Lazy\Target;

use function file_get_contents;
use function file_put_contents;
use function glob;
use function json_decode;
use function json_encode;
use function preg_match;
use function sprintf;
use function substr_count;

/**
 * An interface that extends a userland interface carries that interface's
 * signatures into its generated arg-info, found by the autoloader of the
 * process that runs Zephir.
 */
final class FlattenedInterfaceArgInfoTest extends TestCase
{
    use RunsZephirCommands;

    private const NS = 'Zephir\\\\Test\\\\Fixture\\\\Flatten\\\\Lazy\\\\';

    protected function setUp(): void
    {
        $this->setUpZephirRunner();
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    public function testClassTypesResolveToTheirAbsoluteClass(): void
    {
        $info = $this->getArgInfo('classtypes');

        $this->assertStringContainsString('arginfo_flat_compiled_classtypes, 0, 4, IS_VOID, 0)', $info);
        $this->assertStringContainsString('ZEND_ARG_OBJ_INFO(0, a, ' . self::NS . 'Target, 0)', $info);
        $this->assertStringContainsString(
            'ZEND_ARG_OBJ_TYPE_MASK(0, b, ' . self::NS . 'Target, MAY_BE_NULL, NULL)',
            $info
        );
        $this->assertStringContainsString('ZEND_ARG_OBJ_INFO(0, c, ' . self::NS . 'Contract, 0)', $info);
        $this->assertStringContainsString(
            'ZEND_ARG_OBJ_TYPE_MASK(0, d, ' . self::NS . 'Target, MAY_BE_STRING|MAY_BE_NULL, NULL)',
            $info
        );
        $this->assertStringNotContainsString('Flat\\\\', $info);
    }

    public function testBuiltinUnionsAndNullableTypesKeepTheirMask(): void
    {
        $info = $this->getArgInfo('uniontypes');

        $this->assertStringContainsString('ZEND_ARG_TYPE_MASK(0, a, MAY_BE_STRING|MAY_BE_LONG, NULL)', $info);
        $this->assertStringContainsString('ZEND_ARG_TYPE_MASK(0, b, MAY_BE_ARRAY|MAY_BE_BOOL, NULL)', $info);
        $this->assertStringContainsString('ZEND_ARG_TYPE_MASK(0, c, MAY_BE_LONG|MAY_BE_NULL, NULL)', $info);
        $this->assertStringContainsString('ZEND_ARG_TYPE_MASK(0, d, MAY_BE_ANY, NULL)', $info);
    }

    public function testObjectAndCallableParametersAreTyped(): void
    {
        $info = $this->getArgInfo('objecttypes');

        $this->assertStringContainsString('ZEND_ARG_TYPE_INFO(0, a, IS_OBJECT, 0)', $info);
        $this->assertStringContainsString('ZEND_ARG_TYPE_MASK(0, b, MAY_BE_OBJECT|MAY_BE_NULL, NULL)', $info);
        $this->assertStringContainsString('ZEND_ARG_TYPE_INFO(0, c, IS_CALLABLE, 0)', $info);
        $this->assertStringContainsString('ZEND_ARG_TYPE_MASK(0, d, MAY_BE_CALLABLE|MAY_BE_NULL, NULL)', $info);
        $this->assertStringContainsString('ZEND_ARG_TYPE_MASK(0, e, MAY_BE_CALLABLE|MAY_BE_STRING, NULL)', $info);
    }

    public function testVariadicParametersKeepTheirType(): void
    {
        $c = $this->generate();

        $this->assertStringContainsString(
            'ZEND_ARG_VARIADIC_OBJ_INFO(0, items, ' . self::NS . 'Target, 0)',
            $this->getArgInfo('variadicclass', $c)
        );
        $this->assertStringContainsString(
            'ZEND_ARG_VARIADIC_OBJ_INFO(0, items, ' . self::NS . 'Target, 1)',
            $this->getArgInfo('variadicnullableclass', $c)
        );
        $classes = $this->getArgInfo('variadicclasses', $c);
        $this->assertStringContainsString('#if PHP_VERSION_ID >= 80100', $classes);
        $this->assertStringContainsString(
            'ZEND_ARG_VARIADIC_OBJ_TYPE_MASK(0, items, ' . self::NS . 'Target|' . self::NS . 'Contract, 0)',
            $classes
        );
        $this->assertStringContainsString(
            '{ "items", ZEND_TYPE_INIT_CLASS_CONST_MASK("' . self::NS . 'Target|' . self::NS . 'Contract", '
            . '0 | _ZEND_ARG_INFO_FLAGS(0, 1)), NULL },',
            $classes
        );
        $this->assertStringContainsString(
            'ZEND_ARG_VARIADIC_TYPE_INFO(0, items, IS_STRING, 0)',
            $this->getArgInfo('variadicbuiltin', $c)
        );
        $this->assertStringContainsString(
            'ZEND_ARG_VARIADIC_TYPE_INFO(0, items, IS_LONG, 1)',
            $this->getArgInfo('variadicnullablebuiltin', $c)
        );
        $this->assertStringContainsString(
            'ZEND_ARG_VARIADIC_TYPE_INFO(0, items, IS_OBJECT, 0)',
            $this->getArgInfo('variadicobject', $c)
        );
        $this->assertStringContainsString('ZEND_ARG_VARIADIC_INFO(0, items)', $this->getArgInfo('variadicuntyped', $c));
    }

    public function testMixedParametersKeepTheirDefault(): void
    {
        $info = $this->getArgInfo('mixedtypes');

        $this->assertStringContainsString('arginfo_flat_compiled_mixedtypes, 0, 1, IS_VOID, 0)', $info);
        $this->assertStringContainsString('ZEND_ARG_TYPE_MASK(0, y, MAY_BE_ANY, NULL)', $info);
        $this->assertStringContainsString('ZEND_ARG_TYPE_MASK(0, x, MAY_BE_ANY, "null")', $info);
        $this->assertStringContainsString('ZEND_ARG_TYPE_MASK(0, z, MAY_BE_ANY, "\'d\'")', $info);
    }

    public function testBuiltinUnionVariadicsAreWrittenOut(): void
    {
        $info = $this->getArgInfo('variadicunion');

        $this->assertStringContainsString('#if PHP_VERSION_ID >= 80100', $info);
        $this->assertStringContainsString(
            '{ "items", ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_LONG | _ZEND_ARG_INFO_FLAGS(0, 1, 0)), NULL },',
            $info
        );
        $this->assertStringContainsString(
            '{ "items", ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_LONG | _ZEND_ARG_INFO_FLAGS(0, 1)), NULL },',
            $info
        );
    }

    public function testAStringConstantWithQuotesIsEscapedWhereverItIsFolded(): void
    {
        $quoted = '"it\'s \"q\" \\\\ $x"';
        $source = "namespace Flat;\n\nclass Caller\n{\n"
            . "    const FLAT = \\Flat\\Compiled::QUOTED;\n"
            . "    const BUNDLED = \\" . Target::class . "::QUOTED;\n\n"
            . "    public function flat()\n    {\n        return [\\Flat\\Compiled::QUOTED];\n    }\n\n"
            . "    public function bundled()\n    {\n        return [\\" . Target::class . "::QUOTED];\n    }\n}\n";

        $result = $this->generateSource($this->getInterfaceSource(), $source);
        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);

        $c = '';
        foreach (glob($this->outputDir() . '/flat/ext/flat/*.zep.[ch]') as $file) {
            $c .= (string) file_get_contents($file);
        }

        $this->assertSame(4, substr_count($c, $quoted), $quoted);
        $this->assertStringNotContainsString('"it\'s "q"', $c);
    }

    public function testDefaultsKeepTheirValue(): void
    {
        $c = $this->generate();

        $scalars = $this->getArgInfo('scalardefaults', $c);
        $this->assertStringContainsString('ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, a, IS_LONG, 0, "1")', $scalars);
        $this->assertStringContainsString('ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, b, IS_DOUBLE, 0, "0.1")', $scalars);
        $this->assertStringContainsString('ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, c, IS_STRING, 0, "\'x\'")', $scalars);
        $this->assertStringContainsString('ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, d, _IS_BOOL, 0, "false")', $scalars);
        $this->assertStringContainsString('ZEND_ARG_TYPE_MASK(0, e, MAY_BE_STRING|MAY_BE_NULL, "null")', $scalars);

        $arrays = $this->getArgInfo('arraydefaults', $c);
        $this->assertStringContainsString('IS_ARRAY, 0, "[]")', $arrays);
        $this->assertStringContainsString('IS_ARRAY, 0, "[1, 2]")', $arrays);
        $this->assertStringContainsString('IS_ARRAY, 0, "[\'a\' => 1]")', $arrays);

        $constants = $this->getArgInfo('constantdefaults', $c);
        $this->assertStringContainsString('ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, a, IS_LONG, 0, "PHP_INT_MAX")', $constants);
        $this->assertStringContainsString('ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, b, IS_LONG, 0, "1")', $constants);
        $this->assertStringContainsString('ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, c, IS_LONG, 0, "2")', $constants);
    }

    public function testReturnTypesAreReal(): void
    {
        $c = $this->generate();

        $this->assertStringContainsString('arginfo_flat_compiled_returnsvoid, 0, 0, IS_VOID, 0)', $c);
        $this->assertStringContainsString(
            'ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_flat_compiled_returnscallable, 0, 0, IS_CALLABLE, 0)',
            $c
        );
        $this->assertStringContainsString(
            'ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_flat_compiled_returnsclass, 0, 0, ' . self::NS . 'Target, 0)',
            $c
        );
        $this->assertStringContainsString(
            'ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_flat_compiled_returnsnullable, 0, 0, ' . self::NS . 'Target, 1)',
            $c
        );
        $this->assertStringContainsString(
            'arginfo_flat_compiled_returnsunion, 0, 0, MAY_BE_NULL|MAY_BE_STRING|MAY_BE_LONG)',
            $c
        );
        $this->assertStringContainsString(
            'ZEND_BEGIN_ARG_WITH_RETURN_OBJ_TYPE_MASK_EX(arginfo_flat_compiled_returnsclasses, 0, 0, '
            . self::NS . 'Target|' . self::NS . 'Contract, 0)',
            $c
        );
        $this->assertStringContainsString(
            'ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_flat_compiled_returnsself, 0, 0, ' . self::NS . 'Contract, 0)',
            $c
        );
        $this->assertStringContainsString('arginfo_flat_compiled_returnsarray, 0, 0, IS_ARRAY, 0)', $c);
        $this->assertStringContainsString('arginfo_flat_compiled_returnsmixed, 0, 0, IS_MIXED, 0)', $c);
        $this->assertStringContainsString('ZEND_BEGIN_ARG_INFO_EX(arginfo_flat_compiled_returnsuntyped, 0, 0, 0)', $c);
        $this->assertStringContainsString(
            'ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_flat_compiled_create, 0, 0, MAY_BE_STATIC)',
            $c
        );
        $this->assertStringContainsString(
            'ZEND_FENTRY(create, NULL, arginfo_flat_compiled_create, ZEND_ACC_STATIC|ZEND_ACC_ABSTRACT|ZEND_ACC_PUBLIC)',
            $c
        );
    }

    public function testConstantsAreDeclaredAndTheParentIsNotImplemented(): void
    {
        $c = $this->generate();

        $this->assertStringContainsString('zephir_declare_class_constant_long(flat_compiled_ce, SL("FOO"), 1);', $c);
        $this->assertStringNotContainsString('zend_class_implements', $c);
    }

    public function testByReferenceParametersFailTheGeneration(): void
    {
        $result = $this->generateSource($this->getInterfaceSource(ByReference::class));
        $this->assertNotSame(0, $result['exitCode']);
        $this->assertStringContainsString(
            ByReference::class . '::change() takes $items by reference',
            $result['stdout'] . $result['stderr']
        );
    }

    public function testACallWithAValidNumberOfArgumentsCompiles(): void
    {
        $result = $this->generateSource($this->getInterfaceSource(), $this->getCallerSource('scalarDefaults(1)'));

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
    }

    public function testACallWithTooManyArgumentsIsRejectedLikeAnyInterfaceMethod(): void
    {
        $result = $this->generateSource($this->getInterfaceSource(), $this->getCallerSource('returnsVoid(1)'));

        $this->assertNotSame(0, $result['exitCode']);
        $this->assertStringContainsString(
            "Method 'Flat\\Compiled::returnsVoid' called with a wrong number of parameters",
            $result['stdout'] . $result['stderr']
        );
    }

    public function testNoneLeavesTheParentToTheRuntime(): void
    {
        $result = $this->generateSource($this->getInterfaceSource(), null, 'none');

        $this->assertNotSame(0, $result['exitCode']);
        $this->assertStringContainsString('Cannot locate', $result['stdout'] . $result['stderr']);
    }

    public function testTheSettingIsReadFromConfigJson(): void
    {
        $cwd        = $this->outputDir();
        $projectDir = $cwd . '/flat';
        $this->cleanupPath($projectDir);
        $this->assertSame(0, $this->runZephir('init flat', $cwd)['exitCode']);

        $config                                  = json_decode((string) file_get_contents($projectDir . '/config.json'), true);
        $config['extra']['interface-parents']    = 'flatten';
        file_put_contents($projectDir . '/config.json', json_encode($config));
        file_put_contents($projectDir . '/flat/compiled.zep', $this->getInterfaceSource());

        $result = $this->runZephir('generate --no-ansi', $projectDir);

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
    }

    public function testMethodsOfOtherClassesKeepTheirArgInfo(): void
    {
        $result = $this->generateSource(
            "namespace Flat;\n\nclass Compiled\n{\n    public function ordinary(object a, callable b)\n    {\n"
            . "        return null;\n    }\n}\n"
        );
        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);

        $files = glob($this->outputDir() . '/flat/ext/flat/compiled.zep.[ch]');
        $info  = $this->getArgInfo('ordinary', (string) file_get_contents($files[0]) . (string) file_get_contents($files[1]));

        $this->assertStringContainsString('ZEND_ARG_INFO(0, a)', $info);
        $this->assertStringContainsString('ZEND_ARG_INFO(0, b)', $info);
    }

    /**
     * Returns the source of the interface `Flat\Compiled` extending the userland interface.
     */
    private function getInterfaceSource(string $parent = Contract::class): string
    {
        return sprintf("namespace Flat;\n\ninterface Compiled extends \\%s\n{\n}\n", $parent);
    }

    /**
     * Returns the source of a class calling a method on a `Flat\Compiled`.
     */
    private function getCallerSource(string $call): string
    {
        return sprintf(
            "namespace Flat;\n\nclass Caller\n{\n    public function run(<Compiled> target)\n    {\n        target->%s;\n    }\n}\n",
            $call
        );
    }

    /**
     * Returns the arg-info of a method of the generated interface: its header and parameters.
     */
    private function getArgInfo(string $method, ?string $c = null): string
    {
        $c ??= $this->generate();

        $this->assertSame(
            1,
            preg_match(
                sprintf('/ZEND_BEGIN_ARG[A-Z_]*\(arginfo_flat_compiled_%s,.*?ZEND_END_ARG_INFO\(\)/s', $method),
                $c,
                $matches
            ),
            'No arg-info of ' . $method
        );

        return $matches[0];
    }

    /**
     * Generates a project with an interface extending the fixture `Contract` and returns its C source and header.
     */
    private function generate(): string
    {
        $result = $this->generateSource($this->getInterfaceSource());
        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);

        $files = glob($this->outputDir() . '/flat/ext/flat/compiled.zep.[ch]');
        $this->assertCount(2, $files);

        return (string) file_get_contents($files[0]) . (string) file_get_contents($files[1]);
    }

    /**
     * Runs `zephir generate` on a project holding the source and, when given, a class calling it.
     *
     * @return array{exitCode: int, stdout: string, stderr: string}
     */
    private function generateSource(string $source, ?string $caller = null, string $parents = 'flatten'): array
    {
        $cwd        = $this->outputDir();
        $projectDir = $cwd . '/flat';
        $this->cleanupPath($projectDir);

        $this->assertSame(0, $this->runZephir('init flat', $cwd)['exitCode']);

        file_put_contents($projectDir . '/flat/compiled.zep', $source);

        if (null !== $caller) {
            file_put_contents($projectDir . '/flat/caller.zep', $caller);
        }

        return $this->runZephir('generate --no-ansi --interface-parents=' . $parents, $projectDir);
    }
}
