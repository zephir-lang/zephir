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

use function file_get_contents;
use function file_put_contents;
use function json_decode;
use function json_encode;
use function preg_match;
use function substr_count;

/**
 * RINIT used to look up every request-scoped directive by name and re-run its
 * on_modify handler, on every request, in case globals_set() had written the
 * global. globals_set() now hands the directive to the engine itself, as PHP's
 * error_reporting() does, and the engine puts the value back when the request
 * ends. The entry is looked up once per thread, into a member kept next to the
 * global.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2801
 */
final class Issue2801Test extends TestCase
{
    use RunsZephirCommands;

    private const PROJECT = 'issue2801';

    protected function setUp(): void
    {
        $this->setUpZephirRunner();
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    public function testShouldDoNoPerDirectiveWorkAtTheStartOfARequest(): void
    {
        $project = $this->generate()['project'];

        $this->assertStringNotContainsString('zephir_request_ini_entries', $project);
        $this->assertStringNotContainsString('zephir_ini_activate_globals', $project);
        $this->assertStringNotContainsString(
            'zephir_ini_',
            $this->block($project, '/PHP_RINIT_FUNCTION\(issue2801\)\s*\{(.*?)\n\}/s'),
        );
    }

    public function testShouldKeepTheIniEntryNextToAPlainRequestGlobal(): void
    {
        $globals = $this->block(
            $this->generate()['header'],
            '/ZEND_BEGIN_MODULE_GLOBALS\(issue2801\)(.*?)ZEND_END_MODULE_GLOBALS/s',
        );

        $this->assertMatchesRegularExpression('/\tzend_bool a_bool;\s+zend_ini_entry \* zephir_ini_a_bool;/', $globals);
        $this->assertMatchesRegularExpression(
            '/\tchar \* a_string;\s+char \* zephir_owned_a_string;\s+zend_ini_entry \* zephir_ini_a_string;/',
            $globals,
        );
        $this->assertMatchesRegularExpression('/\tzend_bool renamed;\s+zend_ini_entry \* zephir_ini_renamed;/', $globals);
    }

    public function testShouldKeepTheIniEntryNextToARequestGlobalInAStruct(): void
    {
        $struct = $this->block($this->generate()['header'], '/typedef struct _zephir_struct_db \{(.*?)\}/s');

        $this->assertMatchesRegularExpression('/\tzend_long an_int;\s+zend_ini_entry \* zephir_ini_an_int;/', $struct);
        $this->assertMatchesRegularExpression('/\tdouble a_double;\s+zend_ini_entry \* zephir_ini_a_double;/', $struct);
    }

    /**
     * A module global is set up once per process, and a hash has no
     * directive, so neither is handed to the engine.
     */
    public function testShouldKeepNoIniEntryForAModuleOrAHashGlobal(): void
    {
        $header = $this->generate()['header'];

        $this->assertStringNotContainsString('zephir_ini_per_process', $header);
        $this->assertStringNotContainsString('zephir_ini_a_hash', $header);
    }

    public function testShouldStartEveryIniEntryEmptyOncePerThread(): void
    {
        $this->assertMatchesRegularExpression(
            '/php_zephir_init_module_globals\([^)]*\)\s*\{'
            . '(?=[^}]*\tissue2801_globals->zephir_ini_a_bool = NULL;)'
            . '(?=[^}]*\tissue2801_globals->zephir_ini_a_string = NULL;)'
            . '(?=[^}]*\tissue2801_globals->db\.zephir_ini_an_int = NULL;)/',
            $this->generate()['project'],
        );
    }

    public function testShouldHandTheDirectiveToTheEngineAfterTheWrite(): void
    {
        $method = $this->generate()['method'];

        $this->assertMatchesRegularExpression(
            '/ZEPHIR_GLOBAL\(a_bool\) = zend_is_true\(value\);\s*'
            . 'zephir_ini_mark_modified\(&ZEPHIR_GLOBAL\(zephir_ini_a_bool\), SL\("issue2801\.a_bool"\)\);/',
            $method,
        );
        $this->assertMatchesRegularExpression(
            '/ZEPHIR_GLOBAL\(renamed\) = zend_is_true\(value\);\s*'
            . 'zephir_ini_mark_modified\(&ZEPHIR_GLOBAL\(zephir_ini_renamed\), SL\("issue2801-renamed\.flag"\)\);/',
            $method,
        );
        $this->assertMatchesRegularExpression(
            '/ZEPHIR_GLOBAL\(db\)\.an_int = _\d+;\s*'
            . 'zephir_ini_mark_modified\(&ZEPHIR_GLOBAL\(db\)\.zephir_ini_an_int, SL\("issue2801\.db\.an_int"\)\);/',
            $method,
        );
        $this->assertMatchesRegularExpression(
            '/ZEPHIR_GLOBAL\(db\)\.a_double = _\d+;\s*'
            . 'zephir_ini_mark_modified\(&ZEPHIR_GLOBAL\(db\)\.zephir_ini_a_double, SL\("issue2801\.db\.a_double"\)\);/',
            $method,
        );
    }

    /**
     * A conversion that throws writes nothing, so there is nothing for the
     * engine to put back either.
     */
    public function testShouldHandAStringDirectiveToTheEngineOnlyOnceTheWriteSucceeded(): void
    {
        $this->assertMatchesRegularExpression(
            '/zephir_globals_set_string\(&ZEPHIR_GLOBAL\(a_string\), &ZEPHIR_GLOBAL\(zephir_owned_a_string\), value\);'
            . '\s*if \(UNEXPECTED\(EG\(exception\)\)\) \{[^}]*\}\s*'
            . 'zephir_ini_mark_modified\(&ZEPHIR_GLOBAL\(zephir_ini_a_string\), SL\("issue2801\.a_string"\)\);/',
            $this->generate()['method'],
        );
    }

    public function testShouldHandNothingToTheEngineForAModuleOrAHashGlobal(): void
    {
        $method = $this->generate()['method'];

        // a_bool, renamed, a_string, db.an_int, db.a_double; not per_process or a_hash.
        $this->assertSame(5, substr_count($method, 'zephir_ini_mark_modified('));
        $this->assertMatchesRegularExpression('/ZEPHIR_GLOBAL\(per_process\) = _\d+;/', $method);
        $this->assertMatchesRegularExpression('/zephir_globals_set_hash\(&ZEPHIR_GLOBAL\(a_hash\), value\);/', $method);
    }

    private function block(string $code, string $pattern): string
    {
        $this->assertSame(1, preg_match($pattern, $code, $matches), 'Block not found: ' . $pattern);

        return $matches[1];
    }

    /**
     * @return array{header: string, project: string, method: string}
     */
    private function generate(): array
    {
        $projectDir = $this->outputDir() . '/' . self::PROJECT;
        $this->removePath($projectDir);
        $this->cleanupPath($projectDir);

        $this->assertSame(0, $this->runZephir('init ' . self::PROJECT, $this->outputDir())['exitCode']);

        $config            = json_decode((string) file_get_contents($projectDir . '/config.json'), true);
        $config['globals'] = [
            'a_bool'      => ['type' => 'bool', 'default' => true],
            'a_string'    => ['type' => 'string', 'default' => 'plain'],
            'renamed'     => [
                'type'      => 'bool',
                'default'   => false,
                'ini-entry' => ['name' => 'issue2801-renamed.flag', 'scope' => 'PHP_INI_SYSTEM'],
            ],
            'per_process' => ['type' => 'int', 'default' => 10, 'module' => true],
            'a_hash'      => ['type' => 'hash', 'default' => null],
            'db.an_int'   => ['type' => 'int', 'default' => 10],
            'db.a_double' => ['type' => 'double', 'default' => 1.5],
        ];
        file_put_contents($projectDir . '/config.json', json_encode($config));

        file_put_contents(
            $projectDir . '/' . self::PROJECT . '/settings.zep',
            <<<'ZEP'
                namespace Issue2801;

                class Settings
                {
                    public function setAll(value) -> void
                    {
                        globals_set("a_bool", value);
                        globals_set("renamed", value);
                        globals_set("a_string", value);
                        globals_set("db.an_int", value);
                        globals_set("db.a_double", value);
                        globals_set("per_process", value);
                        globals_set("a_hash", value);
                    }
                }

                ZEP,
        );

        $result = $this->runZephir('generate --no-ansi', $projectDir);
        $this->assertSame(0, $result['exitCode'], $result['stderr']);

        return [
            'header'  => (string) file_get_contents($projectDir . '/ext/php_' . self::PROJECT . '.h'),
            'project' => (string) file_get_contents($projectDir . '/ext/' . self::PROJECT . '.c'),
            'method'  => (string) file_get_contents($projectDir . '/ext/' . self::PROJECT . '/settings.zep.c'),
        ];
    }
}
