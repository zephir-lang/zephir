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

/*
 * Golden-fixture generator for the Zephir parser.
 *
 * Runs the parser over every tests/Parser/fixtures/<slug>.zep and writes
 * `json_encode($ir, JSON_PRETTY_PRINT)` — the exact same encoding
 * `CompilerFile::genIR()` writes to its `.json` cache — to <slug>.json next to
 * it. tests/Zephir/Parser/PhpParserParityTest.php then asserts the parser
 * reproduces each byte-for-byte.
 *
 * Run it after an intended change to the IR and review the diff of the golden
 * files. To add a case, add its <slug>.zep first and list the slug in
 * tests/Parser/slice-allowlist.txt.
 *
 * The file-path argument passed to the parser is always "<slug>.zep", so the
 * IR's "file" field is deterministic and machine-independent. Both this
 * generator and the parity test must use the same path.
 *
 * Usage:
 *   php tests/Parser/generate-golden.php
 */

require_once dirname(__DIR__, 2) . '/vendor/autoload.php';

use Zephir\Parser\Php\PhpParser;

$fixturesDir = __DIR__ . '/fixtures';
$count       = 0;
$unusable    = [];

foreach (glob($fixturesDir . '/*.zep') as $path) {
    $slug = basename($path, '.zep');
    $ir   = (new PhpParser())->parse(file_get_contents($path), $slug . '.zep');
    $json = json_encode($ir, JSON_PRETTY_PRINT);

    // An input such as invalid UTF-8 bytes can end up in an error message that
    // is not JSON-encodable; there is then no valid golden to assert against.
    if ($json === false) {
        $unusable[] = $slug;
        continue;
    }

    file_put_contents($fixturesDir . '/' . $slug . '.json', $json);
    $count++;
}

printf("Wrote %d golden fixtures to %s\n", $count, $fixturesDir);
if ($unusable !== []) {
    printf(
        "Skipped %d input(s) with non-JSON-encodable output:\n  %s\n",
        count($unusable),
        implode("\n  ", $unusable)
    );
}
