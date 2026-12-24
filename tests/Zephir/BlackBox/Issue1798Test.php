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

use FilesystemIterator;
use PHPUnit\Framework\TestCase;
use RecursiveDirectoryIterator;
use RecursiveIteratorIterator;

/**
 * `zephir api --format=markdown` writes the API as Markdown pages, from the
 * built-in `markdown` theme or from the user's own.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1798
 */
final class Issue1798Test extends TestCase
{
    use RunsZephirCommands;

    private string $cwd;

    public function testMarkdownHasAPageForEachClassAndNamespace(): void
    {
        $this->api('--format=markdown');

        $this->assertPagesAreAsExpected();
    }

    public function testEveryLinkLeadsToAPage(): void
    {
        $this->api('--format=markdown');

        $this->assertLinksLeadToPages();
    }

    /**
     * The sources may be in a nested directory, in another case than the
     * namespace (#1626, #1883).
     */
    public function testANestedNamespaceHasItsPages(): void
    {
        $this->write('config.json', json_encode(['namespace' => 'Main\First', 'name' => 'first']));
        $this->write('main/first/Item.zep', "namespace Main\First;\nclass Item extends \Main\First\Sub\Part {}\n");
        $this->write(
            'main/first/Sub/Part.zep',
            "namespace Main\First\Sub;\nuse Main\First\Item;\n"
            . "class Part { public function item() -> <Item> | null { return null; } }\n"
        );

        $this->api('--format=markdown');

        $this->assertSame(
            [
                'class/Main/First/Item.md',
                'class/Main/First/Sub/Part.md',
                'index.md',
                'namespace/Main.md',
                'namespace/Main/First.md',
                'namespace/Main/First/Sub.md',
            ],
            $this->files($this->cwd . '/out')
        );
        $this->assertLinksLeadToPages();
    }

    public function testFormatComesFromTheConfig(): void
    {
        $this->configure(['format' => 'markdown']);

        $this->api();
        $this->assertFileExists($this->cwd . '/out/index.md');
        $this->assertFileDoesNotExist($this->cwd . '/out/index.html');
    }

    /**
     * A theme says what it writes, so its user need not.
     */
    public function testAThemeMayReplaceOnePartOfTheMarkdown(): void
    {
        $this->writeTheme('mine', ['extends' => 'markdown'], [
            'partials/method.phtml' => "* <?= \$this->code(\$method->getSignature()) ?> of <?= \$class->shortName ?>\n",
        ]);

        $this->api('--path=themes/mine');

        $page = file_get_contents($this->cwd . '/out/class/Acme/Shape/Circle.md');
        $this->assertStringContainsString("# Acme\\Shape\\Circle\n", $page);
        $this->assertStringContainsString('* `public function area(): float` of Circle', $page);
        $this->assertStringNotContainsString('### area()', $page);
    }

    /**
     * As in a Windows checkout, where the pages must be the same.
     */
    public function testAThemeWithWindowsLineEndingsWritesTheSamePages(): void
    {
        $theme     = \constant('ZEPHIRPATH') . '/templates/Api/themes/markdown';
        $templates = [];
        foreach ($this->files($theme) as $file) {
            if (str_ends_with($file, '.phtml')) {
                $templates[$file] = preg_replace('/\R/', "\r\n", file_get_contents($theme . '/' . $file));
            }
        }

        $this->writeTheme('mine', ['extends' => 'markdown'], $templates);
        $this->api('--path=themes/mine');
        $this->assertPagesAreAsExpected();
    }

    public function testAThemeFromTheConfig(): void
    {
        $this->writeTheme('mine', ['extends' => 'markdown'], ['index.phtml' => "# Mine\n"]);
        $this->configure(['theme-directories' => ['themes'], 'theme' => ['name' => 'mine', 'options' => []]]);

        $this->api();
        $this->assertSame("# Mine\n", file_get_contents($this->cwd . '/out/index.md'));

        // The built-in theme of the other format stands in for it.
        $this->api('--format=html');
        $this->assertFileExists($this->cwd . '/out/index.html');
    }

    public function testAThemeOfAnotherFormatIsAnError(): void
    {
        $this->writeTheme('page', ['extends' => 'zephir'], []);

        $result = $this->runZephir('api --no-ansi -o out --format=markdown --path=themes/page', $this->cwd);

        $this->assertSame(1, $result['exitCode']);
        $this->assertStringContainsString('The theme "themes/page" writes html, not markdown', $result['stderr']);
        $this->assertDirectoryDoesNotExist($this->cwd . '/out');
    }

    public function testAnUnknownThemeIsAnError(): void
    {
        $this->configure(['theme-directories' => ['themes'], 'theme' => ['name' => 'none', 'options' => []]]);

        $result = $this->runZephir('api --no-ansi -o out', $this->cwd);

        $this->assertSame(1, $result['exitCode']);
        $this->assertStringContainsString('There is no theme named none', $result['stderr']);
        $this->assertStringNotContainsString('Fatal error', $result['stderr']);
    }

    public function testAThemeWithAnUnknownFormatIsAnError(): void
    {
        $this->writeTheme('odd', ['format' => 'pdf'], []);

        $result = $this->runZephir('api --no-ansi -o out --path=themes/odd', $this->cwd);

        $this->assertSame(1, $result['exitCode']);
        $this->assertStringContainsString('Unknown format "pdf" in the theme.json of "themes/odd"', $result['stderr']);
    }

    protected function setUp(): void
    {
        $this->setUpZephirRunner();

        $this->cwd = sys_get_temp_dir() . '/zephir-issue1798-' . bin2hex(random_bytes(6));
        $this->cleanupPath($this->cwd);

        foreach ($this->files($this->fixturesDir() . '/api') as $file) {
            if ('config.json' === $file || str_ends_with($file, '.zep')) {
                $this->write($file, file_get_contents($this->fixturesDir() . '/api/' . $file));
            }
        }
    }

    protected function tearDown(): void
    {
        $this->tearDownZephirRunner();
    }

    private function api(string $options = ''): void
    {
        $result = $this->runZephir('api --no-ansi -o out ' . $options, $this->cwd);

        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);
        $this->assertStringNotContainsString('PHP Warning', $result['stdout'] . $result['stderr']);
    }

    private function assertLinksLeadToPages(): void
    {
        $links = 0;
        foreach ($this->files($this->cwd . '/out') as $file) {
            preg_match_all('/\]\((\.[^)]+)\)/', file_get_contents($this->cwd . '/out/' . $file), $matches);
            foreach ($matches[1] as $link) {
                $this->assertFileExists(dirname($this->cwd . '/out/' . $file) . '/' . $link);
                ++$links;
            }
        }

        $this->assertGreaterThan(10, $links);
    }

    private function assertPagesAreAsExpected(): void
    {
        $expected = $this->fixturesDir() . '/api/markdown';
        $this->assertSame($this->files($expected), $this->files($this->cwd . '/out'));
        foreach ($this->files($expected) as $file) {
            $this->assertSame(
                str_replace("\r\n", "\n", file_get_contents($expected . '/' . $file)),
                file_get_contents($this->cwd . '/out/' . $file),
                $file
            );
        }
    }

    private function configure(array $api): void
    {
        $config = json_decode(file_get_contents($this->cwd . '/config.json'), true);

        $this->write('config.json', json_encode(['api' => $api] + $config));
    }

    /**
     * @return list<string>
     */
    private function files(string $dir): array
    {
        $files = [];
        foreach (
            new RecursiveIteratorIterator(new RecursiveDirectoryIterator($dir, FilesystemIterator::SKIP_DOTS)) as $file
        ) {
            $files[] = str_replace('\\', '/', substr((string) $file, strlen($dir) + 1));
        }

        sort($files);

        return $files;
    }

    private function write(string $file, string $content): void
    {
        $path = $this->cwd . '/' . $file;
        if (!is_dir(dirname($path))) {
            mkdir(dirname($path), 0777, true);
        }

        file_put_contents($path, $content);
    }

    /**
     * @param array<string, string> $templates
     */
    private function writeTheme(string $name, array $info, array $templates): void
    {
        $this->write('themes/' . $name . '/theme.json', json_encode($info));
        foreach ($templates as $file => $content) {
            $this->write('themes/' . $name . '/' . $file, $content);
        }
    }
}
