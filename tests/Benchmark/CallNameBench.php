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

namespace Benchmark;

use ArrayObject;
use PhpBench\Attributes as Bench;
use Stub\Bench as Workload;
use Stub\Bench\SiteChild;

/**
 * Calls that resolve their method by name on each call: a call site reaching
 * objects of two classes in turn, a method name held in a variable and the
 * kernel's offsetGet() call for an ArrayAccess object (#2793).
 */
#[Bench\BeforeMethods('setUp')]
#[Bench\Iterations(10)]
#[Bench\Revs(200)]
#[Bench\Warmup(3)]
#[Bench\OutputTimeUnit('microseconds')]
final class CallNameBench
{
    private Workload $stub;
    private SiteChild $child;
    private ArrayObject $object;
    private int $iterations = 2000;

    public function setUp(): void
    {
        $this->stub   = new Workload();
        $this->child  = new SiteChild();
        $this->object = new ArrayObject(['k' => 7]);
    }

    public function benchZephirPolymorphicSite(): void
    {
        $this->stub->polymorphicSiteLoop($this->stub, $this->child, $this->iterations);
    }

    public function benchZephirDynamicName(): void
    {
        $this->stub->dynamicNameLoop('RETURNCONST', $this->iterations);
    }

    public function benchZephirArrayAccessObject(): void
    {
        $this->stub->arrayAccessObjectLoop($this->object, $this->iterations);
    }

    public function benchPhpPolymorphicSite(): void
    {
        $first  = new PhpReturnConstA();
        $second = new PhpReturnConstB();
        $sum    = 0;

        for ($i = 0; $i < $this->iterations; $i++) {
            $o    = 0 === $i % 2 ? $first : $second;
            $sum += $o->returnConst();
        }
    }
}

class PhpReturnConstA
{
    public function returnConst(): int
    {
        return 7;
    }
}

final class PhpReturnConstB extends PhpReturnConstA
{
}
