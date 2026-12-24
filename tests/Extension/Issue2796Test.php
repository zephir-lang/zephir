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

namespace Extension;

use PHPUnit\Framework\TestCase;
use Stub\Issue2796;
use Stub\Issue2796Trait;
use Throwable;

use function array_walk_recursive;
use function get_class;
use function is_string;
use function restore_error_handler;
use function set_error_handler;
use function strtr;

/**
 * `this->p[k]` writes, appends and unsets, a write-context fetch of
 * `this->p`, and `isset`, `empty` and `unset` of it go through the property's
 * inline cache slot. The slot only remembers where the property of a class
 * lives, so every scenario runs once against Stub\Issue2796 and once against
 * a PHP class written the same way, and expects the same values, notices and
 * errors, with the class names made alike.
 *
 * The objects alternate classes through one call site, so the slot is filled
 * for one class and then met by another.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */
final class Issue2796Test extends TestCase
{
    private const ZEPHIR = [
        'base'      => Issue2796::class,
        'shadow'    => Issue2796Shadow::class,
        'magic'     => Issue2796Magic::class,
        'hooked'    => 'Extension\Issue2796Hooked',
        'user'      => Issue2796TraitUser::class,
        'userChild' => Issue2796TraitUserChild::class,
    ];

    private const PHP = [
        'base'      => Issue2796Mirror::class,
        'shadow'    => Issue2796MirrorShadow::class,
        'magic'     => Issue2796MirrorMagic::class,
        'hooked'    => 'Extension\Issue2796MirrorHooked',
        'user'      => Issue2796MirrorTraitUser::class,
        'userChild' => Issue2796MirrorTraitUserChild::class,
    ];

    public function testOffsetWritesAppendsAndUnsetsMatchPhp(): void
    {
        $this->assertSameAsPhp(static function (array $c): array {
            $o = new $c['base']();
            $o->set('a', 1);
            $o->add(2);
            $o->setNested('n', 'x', 3);
            $o->addNested('n', 4);
            $o->concat('a', 'z');
            $o->concat('missing', 'z');
            $before = $o->all();
            $o->remove('a');
            $o->removeNested('n', 'x');
            $o->remove('nope');

            return [$before, $o->all(), $o->shift(), $o->all(), $o->has(), $o->isEmpty()];
        });
    }

    public function testUnsetPropertyThenWriteMatchesPhp(): void
    {
        $this->assertSameAsPhp(static function (array $c): array {
            $o = new $c['base']();
            $o->set('a', 1);
            $o->drop();
            $gone = [$o->has(), $o->isEmpty(), $o->all()];
            $o->set('b', 2);
            $back = $o->all();
            $o->dropBrace();

            return [$gone, $back, $o->has(), $o->isEmpty()];
        });
    }

    public function testChangingKeysThroughOneSiteMatchPhp(): void
    {
        $this->assertSameAsPhp(static fn (array $c): array => (new $c['base']())->churn(100));
    }

    /**
     * The child declares a public `priv` of its own, so the parent's code
     * still reaches its private one at another offset.
     */
    public function testAlternatingWithAChildShadowingThePropertyMatchesPhp(): void
    {
        $this->assertSameAsPhp(static function (array $c): array {
            $base   = new $c['base']();
            $shadow = new $c['shadow']();

            for ($i = 0; $i < 50; ++$i) {
                $base->set($i, $i);
                $shadow->set($i, -$i);

                if ($i % 2) {
                    $shadow->remove($i - 1);
                    $base->remove($i - 1);
                }
            }

            $shadowed = [$shadow->all(), $shadow->has(), $shadow->priv];
            $shadow->drop();

            return [$base->all(), $shadowed, $shadow->has(), $shadow->priv, isset($shadow->priv)];
        });
    }

    /**
     * The child unsets `pub` and answers it with __get(), so there is no slot
     * to write through: PHP writes into what __get() returned and says so.
     */
    public function testAlternatingWithAMagicChildMatchesPhp(): void
    {
        $this->assertSameAsPhp(static function (array $c): array {
            $out = [];

            for ($i = 0; $i < 3; ++$i) {
                $magic = new $c['magic']();
                $magic->setPub('k', $i);
                $magic->removePub('k');
                $magic->dropPub();

                $base = new $c['base']();
                $base->setPub('k', $i);
                $base->removePub('missing');

                $out[] = [$magic->hasPub(), $base->allPub(), $base->hasPub()];
            }

            return $out;
        });
    }

    /**
     * @requires PHP >= 8.4
     */
    public function testAChildAddingHooksMatchesPhp(): void
    {
        $this->declareHookedChildren();

        $this->assertSameAsPhp(static function (array $c): array {
            $attempt = static function (callable $step) {
                try {
                    return $step();
                } catch (Throwable $e) {
                    return get_class($e) . ': ' . $e->getMessage();
                }
            };

            $out = [];
            foreach ([$c['hooked'], $c['base'], $c['hooked']] as $class) {
                $o     = new $class();
                $out[] = [
                    $attempt(static fn () => $o->setPub('k', 1)),
                    $attempt(static fn () => $o->removePub('k')),
                    $attempt(static fn () => $o->hasPub()),
                    $attempt(static fn () => $o->dropPub()),
                    $attempt(static fn () => $o->allPub()),
                ];
            }

            return $out;
        });
    }

    /**
     * Each copy of a trait method runs in the scope of the class it was
     * copied into: the parent's copy reaches the parent's private `bag`, also
     * on an object of the child.
     */
    public function testTraitMethodsOfParentAndChildReachTheirOwnPrivateProperty(): void
    {
        $this->assertSameAsPhp(static function (array $c): array {
            $child = new $c['userChild']();
            $child->put('own', 1);
            $child->putParent('parent', 2);
            $first = [$child->bag(), $child->bagParent()];

            $other = new $c['userChild']();
            $other->putParent('parent', 3);
            $other->put('own', 4);

            $user = new $c['user']();
            $user->put('user', 5);

            return [$first, $other->bagParent(), $other->bag(), $user->bag()];
        });
    }

    private function assertSameAsPhp(callable $scenario): void
    {
        $this->assertSame(
            $this->outcome($scenario, self::PHP),
            $this->outcome($scenario, self::ZEPHIR)
        );
    }

    /**
     * What a scenario returns or throws, and every notice it raises, with
     * the class names replaced by their role.
     *
     * @param array<string, string> $classes
     */
    private function outcome(callable $scenario, array $classes): array
    {
        $raised = [];
        set_error_handler(static function (int $level, string $message) use (&$raised): bool {
            $raised[] = $level . ': ' . $message;

            return true;
        });

        try {
            $result = $scenario($classes);
        } catch (Throwable $e) {
            $result = get_class($e) . ': ' . $e->getMessage();
        } finally {
            restore_error_handler();
        }

        $outcome = ['result' => $result, 'raised' => $raised];
        $roles   = [];
        foreach ($classes as $role => $class) {
            $roles[$class] = '{' . $role . '}';
        }

        array_walk_recursive($outcome, static function (&$value) use ($roles): void {
            if (is_string($value)) {
                $value = strtr($value, $roles);
            }
        });

        return $outcome;
    }

    /**
     * Property hooks do not parse before PHP 8.4.
     */
    private function declareHookedChildren(): void
    {
        if (class_exists(self::ZEPHIR['hooked'], false)) {
            return;
        }

        $hooked = ' { public $pub = [] { get => $this->pub; set => $value; } }';
        eval('namespace Extension; final class Issue2796Hooked extends \Stub\Issue2796' . $hooked);
        eval('namespace Extension; final class Issue2796MirrorHooked extends Issue2796Mirror' . $hooked);
    }
}

final class Issue2796Shadow extends Issue2796
{
    public $priv = ['child' => true];
}

final class Issue2796Magic extends Issue2796
{
    public function __construct()
    {
        unset($this->pub);
    }

    public function __get($name)
    {
        return ['magic' => $name];
    }
}

final class Issue2796TraitUser
{
    use Issue2796Trait;
}

class Issue2796TraitUserBase
{
    use Issue2796Trait;
}

final class Issue2796TraitUserChild extends Issue2796TraitUserBase
{
    use Issue2796Trait;

    public function putParent($k, $v): void
    {
        parent::put($k, $v);
    }

    public function bagParent()
    {
        return parent::bag();
    }
}

/**
 * Stub\Issue2796 written in PHP.
 */
class Issue2796Mirror
{
    public $pub = [];

    private $priv = [];

    public function set($k, $v): void
    {
        $this->priv[$k] = $v;
    }

    public function add($v): void
    {
        $this->priv[] = $v;
    }

    public function setNested($k, $j, $v): void
    {
        $this->priv[$k][$j] = $v;
    }

    public function addNested($k, $v): void
    {
        $this->priv[$k][] = $v;
    }

    public function remove($k): void
    {
        unset($this->priv[$k]);
    }

    public function removeNested($k, $j): void
    {
        unset($this->priv[$k][$j]);
    }

    public function concat($k, string $v): void
    {
        $this->priv[$k] .= $v;
    }

    public function shift()
    {
        return array_shift($this->priv);
    }

    public function has(): bool
    {
        return isset($this->priv);
    }

    public function isEmpty(): bool
    {
        return empty($this->priv);
    }

    public function drop(): void
    {
        unset($this->priv);
    }

    public function dropBrace(): void
    {
        unset($this->{"priv"});
    }

    public function all()
    {
        return $this->priv;
    }

    public function churn(int $n): array
    {
        for ($i = 1; $i <= $n; ++$i) {
            $this->priv[$i] = $i;
            if ($i > 1) {
                unset($this->priv[$i - 1]);
            }
        }

        return $this->priv;
    }

    public function setPub($k, $v): void
    {
        $this->pub[$k] = $v;
    }

    public function removePub($k): void
    {
        unset($this->pub[$k]);
    }

    public function hasPub(): bool
    {
        return isset($this->pub);
    }

    public function dropPub(): void
    {
        unset($this->pub);
    }

    public function allPub()
    {
        return $this->pub;
    }
}

final class Issue2796MirrorShadow extends Issue2796Mirror
{
    public $priv = ['child' => true];
}

final class Issue2796MirrorMagic extends Issue2796Mirror
{
    public function __construct()
    {
        unset($this->pub);
    }

    public function __get($name)
    {
        return ['magic' => $name];
    }
}

/**
 * Stub\Issue2796Trait written in PHP.
 */
trait Issue2796MirrorTrait
{
    private $bag = [];

    public function put($k, $v): void
    {
        $this->bag[$k] = $v;
    }

    public function bag()
    {
        return $this->bag;
    }
}

final class Issue2796MirrorTraitUser
{
    use Issue2796MirrorTrait;
}

class Issue2796MirrorTraitUserBase
{
    use Issue2796MirrorTrait;
}

final class Issue2796MirrorTraitUserChild extends Issue2796MirrorTraitUserBase
{
    use Issue2796MirrorTrait;

    public function putParent($k, $v): void
    {
        parent::put($k, $v);
    }

    public function bagParent()
    {
        return parent::bag();
    }
}
