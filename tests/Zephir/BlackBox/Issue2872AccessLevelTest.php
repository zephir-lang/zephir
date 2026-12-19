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

use function escapeshellarg;
use function file_put_contents;
use function preg_match;
use function putenv;
use function shell_exec;
use function strtolower;
use function sys_get_temp_dir;
use function tempnam;
use function unlink;

/**
 * A method may not narrow the visibility of the parent or interface method it
 * overrides. PHP reports that when it links the class. In an extension, it
 * links the class at startup, so the build stops with PHP's message instead.
 * Each case compares Zephir with the same classes written in PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2872
 */
final class Issue2872AccessLevelTest extends TestCase
{
    use RunsZephirCommands;

    private const BASE = <<<'ZEP'
        namespace Accesslevel;

        class Base
        {
            public function getX()
            {
                return 1;
            }

            protected function run()
            {
            }

            private function hidden()
            {
            }

            public function __construct()
            {
            }
        }
        ZEP;

    private const BASE_PHP = <<<'PHP'
        class Base
        {
            public function getX() { return 1; }
            protected function run() {}
            private function hidden() {}
            public function __construct() {}
        }
        PHP;

    private const RUNNER = <<<'ZEP'
        namespace Accesslevel;

        interface Runner
        {
            public function go();
        }
        ZEP;

    private const RUNNER_PHP = 'interface Runner { public function go(); }';

    protected function setUp(): void
    {
        $this->setUpZephirRunner();
        // The shortcut syntax needs the pure-PHP parser until an
        // ext-zephir_parser release parses it.
        putenv('ZEPHIR_FORCE_PHP_PARSER=1');
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
        putenv('ZEPHIR_FORCE_PHP_PARSER');
    }

    public function testShortcutNarrowingAPublicMethodIsACompileError(): void
    {
        $this->assertSameAsPhp(
            ['base' => self::BASE, 'narrow' => <<<'ZEP'
                namespace Accesslevel;

                class Narrow extends Base
                {
                    protected x { protected get };
                }
                ZEP],
            self::BASE_PHP . 'class Narrow extends Base { protected $x; protected function getX() { return $this->x; } }',
        );
    }

    public function testMethodNarrowingAPublicMethodIsACompileError(): void
    {
        $this->assertSameAsPhp(
            ['base' => self::BASE, 'narrow' => <<<'ZEP'
                namespace Accesslevel;

                class Narrow extends Base
                {
                    private function getX()
                    {
                    }
                }
                ZEP],
            self::BASE_PHP . 'class Narrow extends Base { private function getX() {} }',
        );
    }

    public function testMethodNarrowingAProtectedMethodIsACompileError(): void
    {
        $this->assertSameAsPhp(
            ['base' => self::BASE, 'narrow' => <<<'ZEP'
                namespace Accesslevel;

                class Narrow extends Base
                {
                    private function run()
                    {
                    }
                }
                ZEP],
            self::BASE_PHP . 'class Narrow extends Base { private function run() {} }',
        );
    }

    public function testMethodNarrowingAGrandparentMethodIsACompileError(): void
    {
        $this->assertSameAsPhp(
            [
                'base'   => self::BASE,
                'middle' => "namespace Accesslevel;\n\nclass Middle extends Base\n{\n}",
                'narrow' => <<<'ZEP'
                    namespace Accesslevel;

                    class Narrow extends Middle
                    {
                        protected function getX()
                        {
                        }
                    }
                    ZEP,
            ],
            self::BASE_PHP . 'class Middle extends Base {} class Narrow extends Middle { protected function getX() {} }',
        );
    }

    public function testInterfaceMethodImplementedProtectedIsACompileError(): void
    {
        $this->assertSameAsPhp(
            ['runner' => self::RUNNER, 'impl' => <<<'ZEP'
                namespace Accesslevel;

                class Impl implements Runner
                {
                    protected function go()
                    {
                    }
                }
                ZEP],
            self::RUNNER_PHP . 'class Impl implements Runner { protected function go() {} }',
        );
    }

    public function testAbstractClassImplementingAnInterfaceMethodProtectedIsACompileError(): void
    {
        $this->assertSameAsPhp(
            ['runner' => self::RUNNER, 'impl' => <<<'ZEP'
                namespace Accesslevel;

                abstract class Impl implements Runner
                {
                    protected function go()
                    {
                    }
                }
                ZEP],
            self::RUNNER_PHP . 'abstract class Impl implements Runner { protected function go() {} }',
        );
    }

    public function testMethodNarrowingABundledParentMethodIsACompileError(): void
    {
        $this->assertSameAsPhp(
            ['counter' => <<<'ZEP'
                namespace Accesslevel;

                class Counter extends \ArrayIterator
                {
                    protected function count() -> int
                    {
                        return 0;
                    }
                }
                ZEP],
            'class Counter extends \ArrayIterator { protected function count(): int { return 0; } }',
        );
    }

    public function testMethodNarrowingAnInterfaceMethodOfAnAbstractParentIsACompileError(): void
    {
        $this->assertSameAsPhp(
            [
                'runner'         => self::RUNNER,
                'abstractrunner' => "namespace Accesslevel;\n\nabstract class AbstractRunner implements Runner\n{\n}",
                'impl'           => <<<'ZEP'
                    namespace Accesslevel;

                    class Impl extends AbstractRunner
                    {
                        protected function go()
                        {
                        }
                    }
                    ZEP,
            ],
            self::RUNNER_PHP . 'abstract class AbstractRunner implements Runner {}'
            . 'class Impl extends AbstractRunner { protected function go() {} }',
        );
    }

    public function testTraitMethodNarrowingAParentMethodIsACompileError(): void
    {
        $this->assertSameAsPhp(
            [
                'base'   => self::BASE,
                'getter' => <<<'ZEP'
                    namespace Accesslevel;

                    trait Getter
                    {
                        protected function getX()
                        {
                        }
                    }
                    ZEP,
                'narrow' => "namespace Accesslevel;\n\nclass Narrow extends Base\n{\n    use Getter;\n}",
            ],
            self::BASE_PHP . 'trait Getter { protected function getX() {} } class Narrow extends Base { use Getter; }',
        );
    }

    public function testTraitShortcutNarrowingAParentMethodIsACompileError(): void
    {
        $this->assertSameAsPhp(
            [
                'base'   => self::BASE,
                'getter' => <<<'ZEP'
                    namespace Accesslevel;

                    trait Getter
                    {
                        protected x { protected get };
                    }
                    ZEP,
                'narrow' => "namespace Accesslevel;\n\nclass Narrow extends Base\n{\n    use Getter;\n}",
            ],
            self::BASE_PHP . 'trait Getter { protected $x; protected function getX() { return $this->x; } }'
            . 'class Narrow extends Base { use Getter; }',
        );
    }

    public function testConstructorNarrowingAnAbstractConstructorIsACompileError(): void
    {
        $this->assertSameAsPhp(
            [
                'shape'  => <<<'ZEP'
                    namespace Accesslevel;

                    abstract class Shape
                    {
                        abstract public function __construct();
                    }
                    ZEP,
                'square' => <<<'ZEP'
                    namespace Accesslevel;

                    class Square extends Shape
                    {
                        protected function __construct()
                        {
                        }
                    }
                    ZEP,
            ],
            'abstract class Shape { abstract public function __construct(); }'
            . 'class Square extends Shape { protected function __construct() {} }',
        );
    }

    public function testConstructorNarrowingAConcreteConstructorCompiles(): void
    {
        $this->assertSameAsPhp(
            ['base' => self::BASE, 'narrow' => <<<'ZEP'
                namespace Accesslevel;

                class Narrow extends Base
                {
                    protected function __construct()
                    {
                    }
                }
                ZEP],
            self::BASE_PHP . 'class Narrow extends Base { protected function __construct() {} }',
        );
    }

    public function testRedeclaringAPrivateMethodCompiles(): void
    {
        $this->assertSameAsPhp(
            ['base' => self::BASE, 'narrow' => <<<'ZEP'
                namespace Accesslevel;

                class Narrow extends Base
                {
                    private function hidden()
                    {
                    }
                }
                ZEP],
            self::BASE_PHP . 'class Narrow extends Base { private function hidden() {} }',
        );
    }

    public function testWideningCompiles(): void
    {
        $this->assertSameAsPhp(
            ['base' => self::BASE, 'narrow' => <<<'ZEP'
                namespace Accesslevel;

                class Narrow extends Base
                {
                    public function run()
                    {
                    }
                }
                ZEP],
            self::BASE_PHP . 'class Narrow extends Base { public function run() {} }',
        );
    }

    /**
     * Generates the Zephir classes and runs the PHP twin. Either both report
     * the same "Access level" error, or both succeed.
     *
     * @param array<string, string> $files Zephir source by lowercase class name
     */
    private function assertSameAsPhp(array $files, string $php): void
    {
        $expected = $this->phpAccessLevelError($php);
        $result   = $this->generate($files);
        $output   = $result['stdout'] . $result['stderr'];

        if ($expected === null) {
            $this->assertSame(0, $result['exitCode'], $output);

            return;
        }

        $this->assertNotSame(0, $result['exitCode'], $output);
        $this->assertStringContainsString($expected, $output);
    }

    /**
     * The "Access level" error PHP reports for the given classes, or null
     * when it links them without one.
     */
    private function phpAccessLevelError(string $php): ?string
    {
        $file = (string) tempnam(sys_get_temp_dir(), 'zephir-2872-');
        file_put_contents($file, "<?php\nnamespace Accesslevel;\n" . $php . "\necho 'linked';\n");

        $output = (string) shell_exec(
            escapeshellarg($this->phpBin()) . ' -n -d display_errors=1 ' . escapeshellarg($file) . ' 2>&1'
        );
        unlink($file);

        if (preg_match('/Access level to .+?\(as in class [^)]+\)(?: or weaker)?/', $output, $matches)) {
            return $matches[0];
        }

        $this->assertStringContainsString('linked', $output, 'the PHP twin must run');

        return null;
    }

    /**
     * @param array<string, string> $files
     *
     * @return array{exitCode: int, stdout: string, stderr: string}
     */
    private function generate(array $files): array
    {
        $projectDir = $this->outputDir() . '/accesslevel';
        $this->removePath($projectDir);
        $this->cleanupPath($projectDir);

        $this->assertSame(0, $this->runZephir('init accesslevel', $this->outputDir())['exitCode']);
        foreach ($files as $name => $source) {
            file_put_contents($projectDir . '/accesslevel/' . strtolower($name) . '.zep', $source . "\n");
        }

        return $this->runZephir('generate --no-ansi', $projectDir);
    }
}
