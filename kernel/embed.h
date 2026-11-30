
/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code. If you did not receive
 * a copy of the license it is available through the world-wide-web at the
 * following url: https://docs.zephir-lang.com/en/latest/license
 */

#ifndef ZEPHIR_KERNEL_EMBED_H
#define ZEPHIR_KERNEL_EMBED_H

#include <php.h>
#include <Zend/zend.h>
#include <Zend/zend_API.h>

#if defined(__GNUC__) && __GNUC__ >= 4
# define ZEPHIR_EMBED_HIDDEN __attribute__((visibility("hidden")))
#else
# define ZEPHIR_EMBED_HIDDEN
#endif

/* Declares the constants of the interface on the class entry its pointer holds. */
typedef void (*zephir_embed_constants)(void);

#define ZEPHIR_EMBED_FAILED     0
#define ZEPHIR_EMBED_REGISTERED 1
#define ZEPHIR_EMBED_REUSED     2

/**
 * Provides a userland interface whose copy the extension carries.
 *
 * Looks the name up in the class table, aliases included. When it is absent
 * the copy is registered as an internal interface and linked to its parents.
 * When it is present it has to be an interface whose methods, constants and
 * interfaces match the copy exactly, inherited ones included; it is then used
 * as it is. The name of the calling extension is the module being started. A class entry that is already
 * registered is never replaced. Nothing is linked to an existing interface
 * before it was checked, because the engine only reports an incompatible link
 * as a non-blocking error.
 *
 * @param ce            receives the class entry to link against
 * @param name          the name of the interface
 * @param name_length   its length
 * @param functions     the abstract methods the interface declares itself
 * @param declare       declares the constants on the class entry *ce holds, or NULL
 * @param parents       the class entries the interface extends
 * @param parent_count  how many there are
 *
 * @return ZEPHIR_EMBED_REGISTERED when the copy was registered,
 *         ZEPHIR_EMBED_REUSED when an existing interface matches it, or
 *         ZEPHIR_EMBED_FAILED after a message was raised
 */
ZEPHIR_EMBED_HIDDEN int zephir_embed_interface(
	zend_class_entry **ce,
	const char *name,
	size_t name_length,
	const zend_function_entry *functions,
	zephir_embed_constants declare,
	zend_class_entry **parents,
	uint32_t parent_count
);

#endif /* ZEPHIR_KERNEL_EMBED_H */
