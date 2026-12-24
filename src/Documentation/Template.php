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

namespace Zephir\Documentation;

use Zephir\Class\Definition\Definition;
use Zephir\CompilerFile;
use Zephir\Config;
use Zephir\Documentation;
use Zephir\Exception;
use Zephir\Documentation\Model\TypeModel;
use Zephir\Os;

use function array_merge;
use function file_exists;
use function file_put_contents;
use function htmlspecialchars;
use function is_string;
use function ltrim;
use function ob_get_clean;
use function ob_start;
use function preg_replace;
use function preg_split;
use function rtrim;
use function str_replace;
use function trim;

use const ENT_QUOTES;
use const PREG_SPLIT_DELIM_CAPTURE;

/**
 * Renders one theme template. The public helpers below (projectConfig(),
 * themeOption(), getAssets(), url(), asset(), docText(), escape(), link(),
 * type()) are called only from the theme's .phtml files, which is why a code
 * search finds no caller for them.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2431
 */
class Template
{
    protected string $pathToRoot = './';
    /**
     * @var Config
     */
    protected $projectConfig;
    protected $themeOptions;

    /**
     * @throws Exception
     */
    public function __construct(
        protected Theme $theme,
        protected array $data,
        protected string $template,
        protected int $nestedLevel = 0,
    ) {
        // todo clean buffer before exception
        if ($nestedLevel > 800) {
            throw new Exception('Recursive inclusion detected in theme creation');
        }
    }

    /**
     * The path of a theme asset, relative to the current page.
     */
    public function asset(string $name): string
    {
        return $this->getPathToRoot() . 'asset/' . rtrim($name);
    }

    /**
     * The text of a docblock as HTML: paragraphs, and the code samples that
     * are fenced or in a `<code>` element.
     */
    public function docText(string $text): string
    {
        $html  = '';
        $parts = preg_split(
            '#(^\h*```.*?^\h*```\h*$|<code>.*?</code>)#ms',
            $text,
            -1,
            PREG_SPLIT_DELIM_CAPTURE
        );

        foreach ($parts as $i => $part) {
            if (1 === $i % 2) {
                $code = preg_replace('#^\h*```\w*\n|\n?\h*```\h*$|^<code>|</code>$#', '', $part);
                $html .= '<code>' . $this->escape(trim($code, "\n")) . '</code>';
                continue;
            }

            foreach (preg_split('/\n\s*\n/', trim($part)) as $paragraph) {
                $html .= '' === $paragraph ? '' : '<p>' . $this->escape($paragraph) . '</p>';
            }
        }

        return $html;
    }

    /**
     * Text as HTML.
     */
    public function escape(string $text): string
    {
        return htmlspecialchars($text, ENT_QUOTES);
    }

    /**
     * A link with a text that is not formatted yet.
     */
    public function link(string $text, string $url): string
    {
        return '<a href="' . $this->escape($url) . '">' . $this->escape($text) . '</a>';
    }

    /**
     * A type with each documented class linked to its page: the declared
     * type, or the one the docblock gives when it says more.
     */
    public function type(?TypeModel $declared, ?TypeModel $documented = null): string
    {
        $type  = null === $declared || $declared->isMixed() ? $documented ?? $declared : $declared;
        $names = preg_split(
            '/([\w\\\\]+)/',
            str_replace('|', ' | ', (string) $type),
            -1,
            PREG_SPLIT_DELIM_CAPTURE
        );

        $text = '';
        foreach ($names as $name) {
            $url   = $this->theme->getClassUrl($name);
            $text .= null === $url ? $this->escape($name) : $this->link($name, $this->url($url));
        }

        return $text;
    }

    /**
     * The css and javascript files the theme, or a theme it extends, lists
     * in its theme.json.
     */
    public function getAssets(): array
    {
        return [
            'css'        => $this->theme->getThemeInfoExtendAware('css'),
            'javascript' => $this->theme->getThemeInfoExtendAware('javascript'),
        ];
    }

    public function getPathToRoot(): string
    {
        return $this->pathToRoot;
    }

    public function parse()
    {
        foreach ($this->data as $name => $value) {
            $$name = $value;
        }
        $path = $this->getTemplatePath($this->template);
        ob_start();
        include $path;
        $content = ob_get_clean();

        return $content;
    }

    public function partial(string $fileName, array $data = [])
    {
        $newLevel = $this->nestedLevel + 1;

        $template = new static($this->theme, array_merge($this->data, $data), $fileName, $newLevel);
        $template->setPathToRoot($this->getPathToRoot());
        $template->setThemeOptions($this->themeOptions);
        $template->setProjectConfig($this->projectConfig);

        return $template->parse();
    }

    /**
     * A setting of the project config, or null when no config was given.
     */
    public function projectConfig(string $name): mixed
    {
        return isset($this->projectConfig) ? $this->projectConfig->get($name) : null;
    }

    /**
     * the path to root for the hyperlink in the templates.
     */
    public function setPathToRoot(string $pathToRoot): void
    {
        $this->pathToRoot = $pathToRoot;
    }

    /**
     * set the config of the project (it usually wraps the version, the theme config, etc...).
     *
     * @param Config $projectConfig
     */
    public function setProjectConfig($projectConfig): void
    {
        $this->projectConfig = $projectConfig;
    }

    /**
     * add theme options to make them available during the render phase.
     */
    public function setThemeOptions(array $themeOptions): void
    {
        $this->themeOptions = $themeOptions;
    }

    /**
     * An option of the theme, or null when it is not set.
     */
    public function themeOption(string $name): mixed
    {
        return $this->themeOptions[$name] ?? null;
    }

    /**
     * An url relative to the current page. A leading "/" is resolved from the
     * output root, a class or its file resolves to the class page, and any
     * other string is returned as given.
     */
    public function url(string | Definition | CompilerFile $url): string
    {
        if ($url instanceof CompilerFile) {
            $url = $url->getClassDefinition();
        }

        if ($url instanceof Definition) {
            $url = Documentation::classUrl($url);
        }

        if (is_string($url) && '' !== $url && '/' === $url[0]) {
            return $this->getPathToRoot() . ltrim($this->theme->getPagePath($url), '/');
        }

        return $url;
    }

    public function write($outputFile): void
    {
        $content = $this->parse();
        file_put_contents($outputFile, $content);
    }

    private function getTemplatePath($fileName)
    {
        if (Os::isAbsolutePath($fileName)) {
            return $fileName;
        }

        $inputFilename = $this->theme->getThemePathExtendsAware($fileName);

        if (!file_exists($inputFilename)) {
            throw new Exception("Template not found : $inputFilename");
        }

        return $inputFilename;
    }
}
