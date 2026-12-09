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
 * No strict_types on purpose: Zephir code is never strict, and a typed
 * property checks a compound assignment's result in the mode of the code
 * that runs it.
 */

/**
 * Stub\Issue2797 written in PHP: every method is the same statement, so the
 * test can compare the two, value for value and byte for byte of memory.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2797
 */
final class Issue2797Mirror
{
    public $items = [];

    protected array $seeded = [
        'k0' => 0, 'k1' => 1, 'k2' => 2, 'k3' => 3, 'k4' => 4, 'k5' => 5, 'k6' => 6, 'k7' => 7,
        'k8' => 8, 'k9' => 9, 'k10' => 10, 'k11' => 11, 'k12' => 12, 'k13' => 13, 'k14' => 14, 'k15' => 15,
        'k16' => 16, 'k17' => 17, 'k18' => 18, 'k19' => 19, 'k20' => 20, 'k21' => 21, 'k22' => 22, 'k23' => 23,
        'k24' => 24, 'k25' => 25, 'k26' => 26, 'k27' => 27, 'k28' => 28, 'k29' => 29, 'k30' => 30, 'k31' => 31,
        'k32' => 32, 'k33' => 33, 'k34' => 34, 'k35' => 35, 'k36' => 36, 'k37' => 37, 'k38' => 38, 'k39' => 39,
        'k40' => 40, 'k41' => 41, 'k42' => 42, 'k43' => 43, 'k44' => 44, 'k45' => 45, 'k46' => 46, 'k47' => 47,
        'k48' => 48, 'k49' => 49, 'k50' => 50, 'k51' => 51, 'k52' => 52, 'k53' => 53, 'k54' => 54, 'k55' => 55,
        'k56' => 56, 'k57' => 57, 'k58' => 58, 'k59' => 59, 'k60' => 60, 'k61' => 61, 'k62' => 62, 'k63' => 63,
        'k64' => 64, 'k65' => 65, 'k66' => 66, 'k67' => 67, 'k68' => 68, 'k69' => 69, 'k70' => 70, 'k71' => 71,
        'k72' => 72, 'k73' => 73, 'k74' => 74, 'k75' => 75, 'k76' => 76, 'k77' => 77, 'k78' => 78, 'k79' => 79,
        'k80' => 80, 'k81' => 81, 'k82' => 82, 'k83' => 83, 'k84' => 84, 'k85' => 85, 'k86' => 86, 'k87' => 87,
        'k88' => 88, 'k89' => 89, 'k90' => 90, 'k91' => 91, 'k92' => 92, 'k93' => 93, 'k94' => 94, 'k95' => 95,
        'k96' => 96, 'k97' => 97, 'k98' => 98, 'k99' => 99, 'k100' => 100, 'k101' => 101, 'k102' => 102, 'k103' => 103,
        'k104' => 104, 'k105' => 105, 'k106' => 106, 'k107' => 107, 'k108' => 108, 'k109' => 109, 'k110' => 110, 'k111' => 111,
        'k112' => 112, 'k113' => 113, 'k114' => 114, 'k115' => 115, 'k116' => 116, 'k117' => 117, 'k118' => 118, 'k119' => 119,
    ];

    public static $shared = [];

    public static $value = null;

    public static int $count = 0;

    public static string $text = '';

    public static $bound = null;

    public function setItem($k, $v): void
    {
        $this->items[$k] = $v;
    }

    public function appendItem($v): void
    {
        $this->items[] = $v;
    }

    public function unsetItem($k): void
    {
        unset($this->items[$k]);
    }

    public function setNested($k, $j, $v): void
    {
        $this->items[$k][$j] = $v;
    }

    public function appendNested($k, $v): void
    {
        $this->items[$k][] = $v;
    }

    public function unsetNested($k, $j): void
    {
        unset($this->items[$k][$j]);
    }

    public function addItem($k, $v): void
    {
        $this->items[$k] += $v;
    }

    public function setOn($target, $k, $v): void
    {
        $target->items[$k] = $v;
    }

    public function shiftItems()
    {
        return array_shift($this->items);
    }

    public function setSeeded($k, $v): void
    {
        $this->seeded[$k] = $v;
    }

    public function appendSeeded($v): void
    {
        $this->seeded[] = $v;
    }

    public function unsetSeeded($k): void
    {
        unset($this->seeded[$k]);
    }

    public function getSeeded(): array
    {
        return $this->seeded;
    }

    public static function setShared($k, $v): void
    {
        self::$shared[$k] = $v;
    }

    public static function appendShared($v): void
    {
        self::$shared[] = $v;
    }

    public static function unsetShared($k): void
    {
        unset(self::$shared[$k]);
    }

    public static function setSharedNested($k, $j, $v): void
    {
        self::$shared[$k][$j] = $v;
    }

    public static function addShared($k, $v): void
    {
        self::$shared[$k] += $v;
    }

    public static function add($v): void
    {
        self::$value += $v;
    }

    public static function sub($v): void
    {
        self::$value -= $v;
    }

    public static function mul($v): void
    {
        self::$value *= $v;
    }

    public static function div($v): void
    {
        self::$value /= $v;
    }

    public static function mod($v): void
    {
        self::$value %= $v;
    }

    public static function concat($v): void
    {
        self::$value .= $v;
    }

    public static function bitwiseAnd($v): void
    {
        self::$value &= $v;
    }

    public static function bitwiseOr($v): void
    {
        self::$value |= $v;
    }

    public static function bitwiseXor($v): void
    {
        self::$value ^= $v;
    }

    public static function shiftLeft($v): void
    {
        self::$value <<= $v;
    }

    public static function shiftRight($v): void
    {
        self::$value >>= $v;
    }

    public static function concatLiterals(): void
    {
        self::$value .= 's';
        self::$value .= 'c';
        self::$value .= 5;
        self::$value .= 1.5;
        self::$value .= true;
        self::$value .= false;
        self::$value .= null;
        self::$value .= '';
    }

    public static function concatObject(object $o): void
    {
        self::$value .= $o;
    }

    public static function addEmptyArray(): void
    {
        self::$value += [];
    }

    /**
     * A char is its code outside `.=`, as it is in Zephir.
     */
    public static function arithmeticLiterals(): void
    {
        self::$value += 2;
        self::$value += 99;
        self::$value -= 1.5;
        self::$value *= 3;
        self::$value += true;
        self::$value /= 4;
    }

    public static function bitwiseLiterals(): void
    {
        self::$value |= 12;
        self::$value &= 10;
        self::$value ^= 3;
        self::$value <<= 2;
        self::$value >>= 1;
        self::$value %= 7;
    }

    public static function concatNatives(int $i, string $c, float $d, bool $b, string $s): void
    {
        self::$value .= $i;
        self::$value .= $c;
        self::$value .= $d;
        self::$value .= $b;
        self::$value .= $s;
    }

    public static function arithmeticNatives(int $i, string $c, float $d, bool $b): void
    {
        self::$value += $i;
        self::$value -= ord($c);
        self::$value *= $d;
        self::$value += $b;
    }

    public static function concatCount($v): void
    {
        self::$count .= $v;
    }

    public static function addCount($v): void
    {
        self::$count += $v;
    }

    public static function divCount($v): void
    {
        self::$count /= $v;
    }

    public static function concatText($v): void
    {
        self::$text .= $v;
    }

    public static function addText($v): void
    {
        self::$text += $v;
    }

    public static function concatBound($v): void
    {
        self::$bound .= $v;
    }

    public static function addBound($v): void
    {
        self::$bound += $v;
    }

    public static function bump(): string
    {
        self::$value = 'bumped';

        return '!';
    }

    public static function concatBump(): void
    {
        self::$value .= self::bump();
    }

    public static function bumpNumber(): int
    {
        self::$value = 10;

        return 3;
    }

    public static function mulBump(): void
    {
        self::$value *= self::bumpNumber();
    }

    public static function concatItself(): void
    {
        self::$value .= self::$value;
    }

    public static function addItself(): void
    {
        self::$value += self::$value;
    }

    public static function concatAfterRead()
    {
        $before = self::$value;
        self::$value .= 'x';

        return $before;
    }
}
