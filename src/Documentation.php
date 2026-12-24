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

namespace Zephir;

use Psr\Log\LoggerAwareTrait;
use Psr\Log\NullLogger;
use Zephir\Class\Definition\Definition;
use Zephir\Documentation\File;
use Zephir\Documentation\ModelBuilder;
use Zephir\Documentation\NamespaceAccessor;
use Zephir\Documentation\QuillDocument;
use Zephir\Documentation\Theme;
use Zephir\Exception\InvalidArgumentException;

use function array_filter;
use function array_map;
use function array_merge;
use function file_exists;
use function file_get_contents;
use function file_put_contents;
use function getcwd;
use function implode;
use function in_array;
use function is_array;
use function is_dir;
use function is_writable;
use function json_decode;
use function ksort;
use function mkdir;
use function preg_match;
use function realpath;
use function rtrim;
use function sprintf;
use function str_replace;
use function str_starts_with;
use function strtolower;
use function trim;

use const DIRECTORY_SEPARATOR;

/**
 * Documentation Generator.
 */
class Documentation
{
    use LoggerAwareTrait;

    /**
     * What `zephir api --format` writes.
     */
    public const FORMATS = ['html', 'json', 'markdown'];

    /**
     * The built-in theme of each format that has themes.
     */
    private const THEMES = ['html' => 'zephir', 'markdown' => 'markdown'];

    protected $baseUrl;
    /** @var CompilerFile[] */
    protected $classes;
    /** @var Config */
    protected $config;
    /** @var array */
    protected $options;
    protected $outputDirectory;
    /** @var Theme */
    protected $theme;
    protected $themesDirectories;

    /**
     * The documented classes, by lower-case name.
     *
     * @var array<string, string>
     */
    private array $classNames = [];

    private string $format;

    private ModelBuilder $modelBuilder;

    /**
     * Theme options, from config.json and the command line.
     */
    private array $themeOptions = [];

    /** @var string|null */
    private $templatesPath;

    /**
     * Documentation constructor.
     *
     * @param CompilerFile[] $classes
     * @param Config         $config
     * @param string         $templatesPath
     * @param array          $options
     * @param string         $sourceDir     the directory with the project's sources
     *
     * @throws ConfigException
     * @throws Exception
     */
    public function __construct(
        array $classes,
        Config $config,
        $templatesPath,
        array $options,
        private string $sourceDir
    ) {
        ksort($classes);

        $this->config        = $config;
        $this->modelBuilder  = new ModelBuilder($classes);
        // A dependency's classes belong to its own extension.
        $this->classes       = array_filter($classes, static fn ($file): bool => !$file->isExternal());
        $this->logger        = new NullLogger();
        $this->templatesPath = $templatesPath;
        $this->options       = $options;

        foreach ($this->classes as $file) {
            $name = $file->getClassDefinition()->getCompleteName();

            $this->classNames[strtolower($name)] = $name;
        }

        $this->initialize();
    }

    /**
     * @throws Exception
     */
    public function build(): void
    {
        if ('json' === $this->format) {
            $this->buildJson();

            return;
        }

        $isHtml = 'html' === $this->format;
        $models = [];
        foreach ($this->classes as $class) {
            $model                = $this->modelBuilder->build($class);
            $models[$model->name] = $model;

            // class files (class/ns1/n2/class.html)
            $cfile = new File\ClassFile($class, $model);
            $this->theme->drawFile($cfile);

            if ($isHtml) {
                // class source file (source/ns1/n2/class.html)
                $sfile = new File\SourceFile($class, $model);
                $this->theme->drawFile($sfile);
            }
        }

        $namespaceAccessor = new NamespaceAccessor($this->classes);
        $namespaceAccessor->build();

        $byNamespace = $namespaceAccessor->getByNamespace();

        foreach ($byNamespace as $namespaceName => $nh) {
            // namespace files (namespace/ns1/n2/namespace.html)
            $nfile = new File\NamespaceFile($nh, $models);
            $this->theme->drawFile($nfile);
        }

        // index (index.html)
        $indexfile = new File\IndexFile($namespaceAccessor, $models);
        $this->theme->drawFile($indexfile);

        if (!$isHtml) {
            return;
        }

        // classes file (classes.html)
        $file = new File\ClassesFile($this->classes);
        $this->theme->drawFile($file);

        $sitemapFile = new File\Sitemap(
            $this->templatesPath,
            $this->baseUrl,
            $this->classes,
            $byNamespace
        );

        $this->theme->drawFile($sitemapFile);

        // namespaces files (namespaces.html)
        $nsfile = new File\NamespacesFile($namespaceAccessor);
        $this->theme->drawFile($nsfile);

        $this->theme->buildStaticDirectory();

        $JsonClassDef = $this->theme->buildJsonClassDefinition($this->classes, $namespaceAccessor);
        $this->theme->createFile('asset/api_definition.js', "var ZephirApi = $JsonClassDef;");
    }

    public static function classUrl($c)
    {
        $cname = $c;
        if ($c instanceof Definition) {
            $cname = $c->getCompleteName();
        }

        return '/class/' . trim(str_replace('\\', '/', $cname), '/') . '.html';
    }

    /**
     * The name of a documented class as it is declared, whatever the case it
     * is given in, or null for a class this documentation does not cover.
     */
    public function findClassName(string $name): ?string
    {
        return $this->classNames[strtolower($name)] ?? null;
    }

    /**
     * Search a theme by its name.
     *
     * Return the path to it if it exists, otherwise NULL.
     *
     * @param string $name
     *
     * @return string|null
     */
    public function findThemePathByName($name): ?string
    {
        foreach ($this->themesDirectories as $themeDir) {
            $path = rtrim($themeDir, '\\/') . DIRECTORY_SEPARATOR . $name;
            if (!str_starts_with($path, 'phar://')) {
                $path = realpath($path);
            }

            if (false !== $path && is_dir($path)) {
                return $path;
            }
        }

        return null;
    }

    /**
     * get the directory where the doc is going to be generated.
     *
     * @return string
     */
    public function getOutputDirectory()
    {
        return $this->outputDirectory;
    }

    public static function namespaceUrl($ns)
    {
        return '/namespace/' . str_replace('\\', '/', $ns) . '.html';
    }

    public static function sourceUrl(Definition $c)
    {
        return '/source/' . str_replace('\\', '/', $c->getCompleteName()) . '.html';
    }

    /**
     * TODO: options => to ApiOptions object
     * TODO: Validate options.
     *
     * @throws ConfigException
     * @throws Exception
     */
    protected function initialize(): void
    {
        $format = $this->options['format'] ?? $this->config->get('format', 'api');
        if (null !== $format && !in_array($format, self::FORMATS, true)) {
            throw new ConfigException(
                sprintf('Unknown API format "%s", use one of: %s', $format, implode(', ', self::FORMATS))
            );
        }

        $themeConfig = $this->config->get('theme', 'api');
        if (!$themeConfig && 'json' !== $format) {
            throw new ConfigException('Theme configuration is not present');
        }

        $outputDir = $this->findOutputDirectory($this->options['output']);
        if (!$outputDir) {
            throw new ConfigException('Api path (output directory) is not configured');
        }

        $this->themeOptions = $this->prepareThemeOptions($themeConfig ?: [], $this->options['options']);

        if ('json' !== $format) {
            $themeConfig['options'] = $this->themeOptions;

            $this->theme = $this->findTheme($themeConfig, $format, $outputDir);
        }

        $this->format          = $format ?? $this->theme->getFormat();
        $this->outputDirectory = $outputDir;

        if (!file_exists($outputDir)) {
            if (!mkdir($outputDir, 0777, true)) {
                throw new Exception("Can't write output directory $outputDir");
            }
        }

        if (!is_writable($outputDir)) {
            throw new Exception("Can't write output directory $outputDir");
        }

        $this->baseUrl = $this->options['url'];
    }

    /**
     * The theme to use: the one given with `--path` or named in config.json,
     * or the built-in one when the latter is not for the format asked for.
     * Without a format the theme decides.
     *
     * @throws ConfigException
     */
    private function findTheme(array $themeConfig, ?string $format, string $outputDir): Theme
    {
        $path     = $this->options['path'];
        $themeDir = $this->findThemeDirectory($themeConfig, $path);
        if (null === $themeDir) {
            throw new ConfigException('There is no theme named ' . $themeConfig['name']);
        }

        $theme = new Theme($themeDir, $outputDir, $themeConfig, $this->config, $this);
        if (null === $format || $format === $theme->getFormat()) {
            return $theme;
        }

        if (!empty($path)) {
            throw new ConfigException(
                sprintf('The theme "%s" writes %s, not %s', $path, $theme->getFormat(), $format)
            );
        }

        $themeDir = $this->findThemePathByName(self::THEMES[$format]);

        return new Theme($themeDir, $outputDir, $themeConfig, $this->config, $this);
    }

    /**
     * Writes the whole API to one file, api.json.
     *
     * @throws Exception
     */
    private function buildJson(): void
    {
        $document = new QuillDocument(
            array_map([$this->modelBuilder, 'build'], $this->classes),
            str_replace('\\', '/', $this->sourceDir),
            $this->repository()
        );

        $path = $this->outputDirectory . '/api.json';
        if (false === file_put_contents($path, $document->toJson())) {
            throw new Exception("Can't write $path");
        }
    }

    /**
     * The GitHub repository the `github` theme option links to, such as
     * `phalcon/cphalcon`, or the name of the extension.
     */
    private function repository(): string
    {
        $isRepository = preg_match(
            '#github\.com[/:]([^/]+/[^/]+?)(?:\.git)?/*$#',
            (string) ($this->themeOptions['github'] ?? ''),
            $matches
        );

        return $isRepository ? $matches[1] : ($this->config->get('name') ?: $this->config->get('namespace'));
    }

    /**
     * Find the directory where the doc is going to be generated depending on the command line options and the config.
     *
     * output directory is checked in this order :
     *  => check if the command line argument --output-directory was given
     *  => if not ; check if config[api][path] was given
     *
     * @param string $outputDir
     *
     * @return string|null
     */
    private function findOutputDirectory($outputDir)
    {
        $outputDir = str_replace('%version%', $this->config->get('version'), $outputDir);

        if (!Os::isAbsolutePath($outputDir)) {
            $outputDir = getcwd() . '/' . $outputDir;
        }

        return $outputDir;
    }

    /**
     * Find the theme directory depending on the command  line options and the config.
     *
     * theme directory is checked in this order :
     *  => check if the command line argument --theme-path was given
     *  => if not ; find the different theme directories on the config $config['api']['theme-directories']
     *  search the theme from the name ($config['api']['theme']['name'] in the theme directories,
     * if nothing was found, we look in the zephir install dir default themes (templates/Api/themes)
     *
     * @param array       $themeConfig
     * @param string|null $path
     *
     * @return string|null
     *
     * @throws InvalidArgumentException
     * @throws ConfigException
     */
    private function findThemeDirectory($themeConfig, $path = null)
    {
        // check if there are additional theme paths in the config
        $themeDirectoriesConfig = $this->config->get('theme-directories', 'api');
        if ($themeDirectoriesConfig) {
            if (is_array($themeDirectoriesConfig)) {
                $themesDirectories = $themeDirectoriesConfig;
            } else {
                throw new InvalidArgumentException("Invalid value for theme config 'theme-directories'");
            }
        } else {
            $themesDirectories = [];
        }

        $themesDirectories[]     = $this->templatesPath . '/Api/themes';
        $this->themesDirectories = $themesDirectories;

        // check if the path was set from the command
        if (!empty($path)) {
            if (file_exists($path) && is_dir($path)) {
                return $path;
            } else {
                throw new InvalidArgumentException(
                    sprintf(
                        "Invalid value for option 'theme-path': the theme '%s' was not found or is not a valid theme.",
                        $path
                    )
                );
            }
        }

        if (!isset($themeConfig['name']) || !$themeConfig['name']) {
            throw new ConfigException(
                'There is no theme neither in the the theme config nor as a command line argument'
            );
        }

        return $this->findThemePathByName($themeConfig['name']);
    }

    /**
     * Prepare the options by merging the one in the project config with the one in the command line arg
     * "theme-options".
     *
     * command line arg "theme-options" can be either a path to a json file containing the options or a raw json string
     *
     * @param array       $themeConfig
     * @param string|null $options
     *
     * @return array
     *
     * @throws Exception
     */
    private function prepareThemeOptions($themeConfig, $options = null)
    {
        $parsedOptions = null;
        if (!empty($options)) {
            if ('{' == $options[0]) {
                $parsedOptions = json_decode(trim($options), true);
                if (!$parsedOptions || !is_array($parsedOptions)) {
                    throw new Exception("Unable to parse json from 'theme-options' argument");
                }
            } else {
                if (file_exists($options)) {
                    $unparsed      = file_get_contents($options);
                    $parsedOptions = json_decode($unparsed, true);
                    if (!$parsedOptions || !is_array($parsedOptions)) {
                        throw new Exception(
                            sprintf("Unable to parse json from the file '%s'", $options)
                        );
                    }
                } else {
                    throw new Exception(sprintf("Unable to find file '%s'", $options));
                }
            }
        }

        if (is_array($parsedOptions)) {
            $options = array_merge($themeConfig['options'] ?? [], $parsedOptions);
        } else {
            $options = $themeConfig['options'] ?? [];
        }

        return $options;
    }
}
