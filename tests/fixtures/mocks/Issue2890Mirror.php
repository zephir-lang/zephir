<?php

/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view
 * the LICENSE file that was distributed with this source code.
 */

/*
 * No strict_types on purpose: Zephir code is never strict.
 */

/**
 * Stub\Issue2890 written in PHP: every method is the same statement, so the
 * test can compare the two, value for value and byte for byte of memory.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2890
 */
final class Issue2890Mirror
{
    public $items = [];

    public static $list = [];

    public function set($items): void
    {
        $this->items = $items;
    }

    public static function setList($list): void
    {
        self::$list = $list;
    }

    public function getItems(): array
    {
        return $this->items;
    }

    public static function getList(): array
    {
        return self::$list;
    }

    public function touch(): void
    {
    }

    public function localOfProperty(): array
    {
        $local = $this->items;
        $this->touch();

        return $local;
    }

    public function returnParameter($value): array
    {
        $local = $value;

        return $local;
    }

    public function build(int $n): array
    {
        $result = [];
        for ($i = 1; $i <= $n; $i++) {
            $result[] = $i;
        }

        return $result;
    }

    public function returnCall(): array
    {
        return $this->getItems();
    }

    public static function returnStaticCall(): array
    {
        return self::getList();
    }

    public function returnFunctionCall(): array
    {
        return issue2890_mirror_items($this);
    }

    public function readItems(): array
    {
        $items = $this->getItems();

        return $items;
    }

    public function holdCallResult(): array
    {
        $before = memory_get_usage();
        $items  = $this->getItems();
        $after  = memory_get_usage();

        return [$after - $before, count($items)];
    }

    public function appendToCall(): array
    {
        $x   = $this->getItems();
        $x[] = 'new';

        return $x;
    }

    public function setIndexOfCall(): array
    {
        $x    = $this->getItems();
        $x[0] = 'new';

        return $x;
    }

    public function setNestedOfCall(): array
    {
        $x               = $this->getItems();
        $x['row']['col'] = 'new';

        return $x;
    }

    public function appendNestedOfCall(): array
    {
        $x          = $this->getItems();
        $x['row'][] = 'new';

        return $x;
    }

    public function addToIndexOfCall(): array
    {
        $x     = $this->getItems();
        $x[0] += 5;

        return $x;
    }

    public function concatToIndexOfCall(): array
    {
        $x          = $this->getItems();
        $x['text'] .= 'b';

        return $x;
    }

    public function unsetIndexOfCall(): array
    {
        $x = $this->getItems();
        unset($x[0]);

        return $x;
    }

    public function unsetNestedOfCall(): array
    {
        $x = $this->getItems();
        unset($x['row']['col']);

        return $x;
    }

    public function unionWithCall(): array
    {
        $x  = $this->getItems();
        $x += [10 => 'union'];

        return $x;
    }

    public function mergeAppendToCall(): array
    {
        $x = $this->getItems();
        foreach (['merged'] as $value) {
            $x[] = $value;
        }

        return $x;
    }

    public function sortCall(): array
    {
        $x = $this->getItems();
        sort($x);

        return $x;
    }

    public function ksortCall(): array
    {
        $x = $this->getItems();
        ksort($x);

        return $x;
    }

    public function pushToCall(): array
    {
        $x = $this->getItems();
        array_push($x, 'pushed');

        return $x;
    }

    public function unshiftToCall(): array
    {
        $x = $this->getItems();
        array_unshift($x, 'first');

        return $x;
    }

    public function popFromCall(): array
    {
        $x      = $this->getItems();
        $popped = array_pop($x);

        return [$popped, $x];
    }

    public function spliceCall(): array
    {
        $x       = $this->getItems();
        $removed = array_splice($x, 1, 1);

        return [$removed, $x];
    }

    public function pushMethodOnCall(): array
    {
        $x = $this->getItems();
        array_push($x, 'pushed');

        return $x;
    }

    public function appendToTypedCall(): array
    {
        $x    = $this->getItems();
        $x[]  = 'new';
        $x[0] = 'set';
        unset($x[1]);

        return $x;
    }

    public function appendToStaticCall(): array
    {
        $x   = self::getList();
        $x[] = 'new';

        return $x;
    }

    public function appendToFunctionCall(): array
    {
        $x   = issue2890_mirror_items($this);
        $x[] = 'new';

        return $x;
    }

    public function appendToCallUserFunc(): array
    {
        $x   = call_user_func([$this, 'getItems']);
        $x[] = 'new';

        return $x;
    }

    public function appendToReturnedCall(): array
    {
        $x   = $this->returnCall();
        $x[] = 'new';

        return $x;
    }

    public function appendToReturnedLocal(): array
    {
        $x   = $this->localOfProperty();
        $x[] = 'new';

        return $x;
    }

    public function writePropertyAfterCall(): array
    {
        $x              = $this->getItems();
        $this->items[]  = 'property';
        $this->items[0] = 'set';

        return $x;
    }

    public function loopOverCallWritingProperty(): array
    {
        $seen = [];
        foreach ($this->getItems() as $value) {
            $this->items[] = $value;
            $seen[]        = $value;
        }

        return $seen;
    }

    public function setNestedOfOffsetGet($store): void
    {
        $store['row']['col'] = 'new';
    }
}

function issue2890_mirror_items($subject)
{
    return $subject->getItems();
}
