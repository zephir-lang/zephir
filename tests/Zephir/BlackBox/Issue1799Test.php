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
use RecursiveDirectoryIterator;
use RecursiveIteratorIterator;

/**
 * `zephir api --format=json` writes the API as one api.json, in the shape of
 * the model documents phalcon/quill reads, and the HTML theme shows the same
 * data.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1799
 */
final class Issue1799Test extends TestCase
{
    use RunsZephirCommands;

    private string $cwd;

    public function testJsonHoldsTheWholeApi(): void
    {
        $this->api('--format=json');

        $this->assertSame(['api.json'], $this->outputFiles());
        $this->assertSame(
            str_replace("\r\n", "\n", file_get_contents($this->fixturesDir() . '/api/expected.json')),
            file_get_contents($this->cwd . '/out/api.json')
        );
    }

    public function testFormatComesFromTheConfig(): void
    {
        $config                  = json_decode(file_get_contents($this->cwd . '/config.json'), true);
        $config['api']['format'] = 'json';
        file_put_contents($this->cwd . '/config.json', json_encode($config));

        $this->api();
        $this->assertSame(['api.json'], $this->outputFiles());

        $this->api('--format=html');
        $this->assertContains('index.html', $this->outputFiles());
    }

    public function testUnknownFormatIsAnError(): void
    {
        $result = $this->runZephir('api --no-ansi --format=xml', $this->cwd);

        $this->assertSame(1, $result['exitCode']);
        $this->assertStringContainsString('Unknown API format "xml", use one of: html, json', $result['stderr']);
        $this->assertStringNotContainsString('Fatal error', $result['stderr']);
    }

    public function testHtmlNamesTheKindOfAClass(): void
    {
        $this->api();

        $this->assertStringStartsWith('Class Acme Shape Circle', $this->page('Acme/Shape/Circle'));
        $this->assertStringStartsWith('Interface Acme Shape ShapeInterface', $this->page('Acme/Shape/ShapeInterface'));
        $this->assertStringStartsWith('Trait Acme Shape HasLabel', $this->page('Acme/Shape/HasLabel'));
    }

    public function testHtmlLinksToTheSourceOnGitHub(): void
    {
        $this->api();

        $url = 'href="https://github.com/acme/shapes.git/tree/master/acme/Shape/Circle.zep"';
        $this->assertStringContainsString($url, $this->html('Acme/Shape/Circle'));
        $this->assertStringContainsString($url, file_get_contents($this->cwd . '/out/source/Acme/Shape/Circle.html'));
    }

    public function testHtmlShowsTheClassDocblock(): void
    {
        $this->api();

        $page = $this->html('Acme/Shape/Circle');
        $this->assertStringContainsString("<p>A circle of a given radius, which\nmay carry a &lt;label&gt;.</p>", $page);
        $this->assertStringContainsString(
            '<p>Its area is **pi** * r * r. Ask shapes@example.com for more.</p><code>// @todo is part of the sample',
            $page
        );
        $this->assertStringContainsString("{\n    echo \$circle-&gt;label();\n}</code>", $page);
        $this->assertStringNotContainsString('```', $page);
        $this->assertStringNotContainsString('This file is part of', $page);
    }

    public function testHtmlShowsConstantsAndProperties(): void
    {
        $this->api();

        $page = $this->page('Acme/Shape/Circle');
        $this->assertStringContainsString('const BUFFER = 1024 * 8 ', $page);
        $this->assertStringContainsString('const STROKE = self::FILL << 1 ', $page);
        $this->assertStringContainsString('const MAX_LABEL = 80 ', $page);
        $this->assertStringContainsString('const NOTHING = null ', $page);
        $this->assertStringContainsString('The unit, "cm" by default.', $page);
        $this->assertStringContainsString('protected float $radius = 1.5 How far it reaches.', $page);
        $this->assertStringContainsString('protected array<string, Acme\Label> | null $labels by name', $page);
        $this->assertStringContainsString('private static Acme\Label | null $shared = null', $page);
        $this->assertStringContainsString(
            'protected InvalidArgumentException | resource | null $error the last error',
            $page
        );
        $this->assertStringContainsString('public $options = [\'a\' => 1, \'b\' => [true]]', $page);
        $this->assertStringContainsString('protected Acme\Label | null $label = null the label itself', $page);

        $this->assertStringContainsString('public readonly string $text', $this->page('Acme/Label'));

        $this->assertStringNotContainsString('Constants', $this->page('Acme/Label'));
        $this->assertStringNotContainsString('Properties', $this->page('Acme/Shape/ShapeInterface'));
    }

    public function testHtmlShowsRealTypes(): void
    {
        $this->api();

        $page = $this->page('Acme/Shape/Circle');
        $this->assertStringContainsString(
            '__construct(float $radius, Acme\Label | string $label = null, array $options = [], '
            . 'string $unit = self::UNIT) ',
            $page
        );
        $this->assertStringContainsString('merge(mixed ...$shapes) : Acme\Shape\Circle[] | array', $page);
        $this->assertStringContainsString('&optionsOf(array &$seen, mixed &...$rest) : array', $page);
        $this->assertStringContainsString(
            'find(Acme\Label $label, int | string | null $key = \'k\') : Acme\Label | false Finds one.',
            $page
        );
        $this->assertStringContainsString('grow(int $by = 2) : static', $page);
        $this->assertStringContainsString('label() : Acme\Label | null', $page);
        $this->assertStringContainsString('reset() : void', $page);

        // Nothing says what a constructor returns, and `variable` is no type.
        $this->assertStringNotContainsString('self::UNIT) :', $page);
        $this->assertStringNotContainsString('variable', $page);

        $this->assertStringContainsString(
            '<a href="../../../class/Acme/Label.html">Acme\Label</a>',
            $this->html('Acme/Shape/Circle')
        );
    }

    /**
     * The compiler resolves a default that is an expression (#1824).
     */
    public function testHtmlShowsDefaultsAsWritten(): void
    {
        $this->api();

        $this->assertStringContainsString(
            'paint(int $flags = self::FILL | self::STROKE, '
            . 'mixed $colour = self::COLOURS[\'edge\'] ?? "a \"red\"\n", '
            . 'string $type = Label::class, int $width = (1 + 2) * 8, '
            . 'int $mode = \ReflectionMethod::IS_STATIC | self::FILL, '
            . 'array $sizes = [self::FILL, 2], string $version = PHP_VERSION) : void',
            $this->page('Acme/Shape/Circle')
        );
    }

    /**
     * The directory of the sources may be nested and in another case than the
     * namespace (#1626, #1883).
     *
     * @dataProvider sourceDirectoryProvider
     */
    public function testSourcesMayLiveInAnyDirectoryOfTheNamespace(string $config, string $dir, string $namespace): void
    {
        $this->cleanupPath($this->cwd . '-ns');
        $this->cwd .= '-ns';

        mkdir($this->cwd . '/' . $dir . '/Sub', 0777, true);
        file_put_contents($this->cwd . '/config.json', json_encode(['namespace' => $config, 'name' => 'any']));
        file_put_contents(
            $this->cwd . '/' . $dir . '/Item.zep',
            "namespace $namespace;\nuse $namespace\\Sub\\Part;\nclass Item extends Part {}\n"
        );
        file_put_contents(
            $this->cwd . '/' . $dir . '/Sub/Part.zep',
            "namespace $namespace\\Sub;\nuse $namespace\\Item;\n"
            . "class Part { public function item() -> <Item> | null { return null; } }\n"
        );

        $this->api('--format=json');
        $document = json_decode(file_get_contents($this->cwd . '/out/api.json'), true);
        $this->assertSame(
            [
                ['fqcn' => $namespace . '\Item', 'namespace' => $namespace, 'relPath' => 'Item.zep'],
                ['fqcn' => $namespace . '\Sub\Part', 'namespace' => $namespace . '\Sub', 'relPath' => 'Sub/Part.zep'],
            ],
            array_column($document['definitions'], 'location')
        );

        $this->api('--format=html');
        $path = str_replace('\\', '/', $namespace);
        $this->assertFileExists($this->cwd . '/out/namespace/' . $path . '/Sub.html');
        $this->assertStringContainsString("item() : $namespace\\Item | null", $this->page($path . '/Sub/Part'));
        $this->assertLinksLeadToFiles($this->cwd . '/out');
    }

    public static function sourceDirectoryProvider(): array
    {
        return [
            'nested, in lower case' => ['Main\First', 'main/first', 'Main\First'],
            'lower-case config'     => ['main\first', 'Main/First', 'Main\First'],
            'mixed case'            => ['AmaTeam', 'amateam', 'AmaTeam'],
        ];
    }

    public function testHtmlListsOnlyWhatPhpSees(): void
    {
        $this->api();

        $page = $this->page('Acme/Shape/Circle');
        $this->assertStringContainsString('getRadius() : float', $page);
        $this->assertStringNotContainsString('shift(', $page);
        $this->assertStringNotContainsString('zephir_init_', $page);
    }

    /**
     * PHP forgets a comment above `namespace`, so a licence there is not the
     * docblock of the class.
     */
    public function testStubsLeaveTheLicenceOut(): void
    {
        $result = $this->runZephir('stubs --no-ansi', $this->cwd);
        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);

        $stub = file_get_contents($this->cwd . '/ide/0.0.1/Acme/Label.php');
        $this->assertStringNotContainsString('This file is part of', $stub);

        $stub = file_get_contents($this->cwd . '/ide/0.0.1/Acme/Shape/Circle.php');
        $this->assertStringContainsString('A circle of a given radius', $stub);
        $this->assertStringNotContainsString('This file is part of', $stub);
    }

    /**
     * A default that reads a constant is spelled like any other (#2825).
     */
    public function testStubsEscapeALineBreakInADefault(): void
    {
        $result = $this->runZephir('stubs --no-ansi', $this->cwd);
        $this->assertSame(0, $result['exitCode'], $result['stdout'] . $result['stderr']);

        $this->assertStringContainsString(
            '$colour = self::COLOURS[\'edge\'] ?? "a \\"red\\"\\n"',
            file_get_contents($this->cwd . '/ide/0.0.1/Acme/Shape/Circle.php')
        );
    }

    protected function setUp(): void
    {
        $this->setUpZephirRunner();

        $this->cwd = sys_get_temp_dir() . '/zephir-issue1799-' . bin2hex(random_bytes(6));
        $this->cleanupPath($this->cwd);

        foreach (
            [
                'config.json',
                'acme/Label.zep',
                'acme/Shape/Circle.zep',
                'acme/Shape/HasLabel.zep',
                'acme/Shape/ShapeInterface.zep',
            ] as $file
        ) {
            @mkdir(dirname($this->cwd . '/' . $file), 0777, true);
            copy($this->fixturesDir() . '/api/' . $file, $this->cwd . '/' . $file);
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

    private function assertLinksLeadToFiles(string $dir): void
    {
        $links = 0;
        foreach (new RecursiveIteratorIterator(new RecursiveDirectoryIterator($dir)) as $file) {
            if ('html' !== $file->getExtension()) {
                continue;
            }

            preg_match_all('/href="([^"#:]+)"/', file_get_contents($file->getPathname()), $matches);
            foreach ($matches[1] as $link) {
                ++$links;
                $this->assertFileExists($file->getPath() . '/' . $link, 'linked in ' . $file->getPathname());
            }
        }

        $this->assertGreaterThan(20, $links);
    }

    private function html(string $class): string
    {
        return file_get_contents($this->cwd . '/out/class/' . $class . '.html');
    }

    /**
     * @return list<string>
     */
    private function outputFiles(): array
    {
        return array_values(array_diff(scandir($this->cwd . '/out'), ['.', '..']));
    }

    /**
     * The text of a class's page, from the kind of the class on.
     */
    private function page(string $class): string
    {
        $html = $this->html($class);
        $html = preg_replace('/<!--.*?-->/s', '', substr($html, strpos($html, '<span class="class-type">')));

        return trim(html_entity_decode(preg_replace('/\s+/', ' ', strip_tags($html)), ENT_QUOTES));
    }
}
