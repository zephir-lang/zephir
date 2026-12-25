<?php

namespace Stubs;

use Stubs\Events\ManagerInterface;

/**
 * Constant expressions as the default of a parameter keep the constants they
 * name, and the parentheses they need.
 */
class Issue_1824
{
    const A = 1;

    const B = 2;

    const ARR = ['k' => 1];


    /**
     * @param int $a
     * @param int $b
     * @param string $c
     * @param mixed $d
     * @param mixed $e
     * @param array $f
     * @param int $g
     * @param int $h
     * @param string $i
     * @param mixed $j
     * @return void
     */
    public function run(int $a = 3, int $b = self::A | self::B, string $c = 'it\'s here', $d = (self::A ? self::B : 3) ?? 4, $e = self::ARR['none'] ?? 'x', array $f = [self::A, 'k' => 2], int $g = (self::A + self::B) * 2, int $h = \PDO::PARAM_STR | self::A, string $i = 'Stubs\\Events\\ManagerInterface!', $j = PHP_VERSION): void
    {
    }
}
