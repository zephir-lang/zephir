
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

#ifdef HAVE_CONFIG_H
#include "ext_config.h"
#endif

#include <php.h>
#include <Zend/zend_API.h>
#include <Zend/zend_hash.h>
#include <Zend/zend_string.h>

#include "kernel/embed.h"

/* The lower-case name the copy is registered under while it is compared. */
#define ZEPHIR_EMBED_SCRATCH "zephir embedded interface scratch"

/* The method flags that are part of a signature, and what a difference in each one is called. */
static const struct {
	uint32_t flag;
	const char *difference;
} zephir_embed_flags[] = {
	{ ZEND_ACC_STATIC, "differs in being static" },
	{ ZEND_ACC_ABSTRACT, "differs in being abstract" },
	{ ZEND_ACC_VARIADIC, "differs in having a variadic parameter" },
	{ ZEND_ACC_HAS_RETURN_TYPE, "differs in declaring a return type" },
	{ ZEND_ACC_RETURN_REFERENCE, "differs in returning by reference" }
};

static const char *zephir_embed_get_module_name(const zend_class_entry *ce)
{
	if (ce->type == ZEND_INTERNAL_CLASS && ce->info.internal.module) {
		return ce->info.internal.module->name;
	}

	return "user code";
}

static uint32_t zephir_embed_count_class_names(zend_type type)
{
	if (ZEND_TYPE_HAS_LIST(type)) {
		return ZEND_TYPE_LIST(type)->num_types;
	}

	return ZEND_TYPE_HAS_NAME(type) ? 1 : 0;
}

static zend_string *zephir_embed_get_class_name(zend_type type, uint32_t index)
{
	if (ZEND_TYPE_HAS_LIST(type)) {
		return ZEND_TYPE_NAME(ZEND_TYPE_LIST(type)->types[index]);
	}

	return ZEND_TYPE_NAME(type);
}

static zend_bool zephir_embed_has_class_name(zend_type type, zend_string *name)
{
	uint32_t index, count = zephir_embed_count_class_names(type);

	for (index = 0; index < count; index++) {
		if (zend_string_equals_ci(zephir_embed_get_class_name(type, index), name)) {
			return 1;
		}
	}

	return 0;
}

/* Two types are the same when they allow the same builtin types and name the same classes. */
static zend_bool zephir_embed_is_same_type(zend_type first, zend_type second)
{
	uint32_t index, count = zephir_embed_count_class_names(first);

	if (ZEND_TYPE_PURE_MASK(first) != ZEND_TYPE_PURE_MASK(second) || count != zephir_embed_count_class_names(second)) {
		return 0;
	}

#if PHP_VERSION_ID >= 80100
	if (ZEND_TYPE_IS_INTERSECTION(first) != ZEND_TYPE_IS_INTERSECTION(second)) {
		return 0;
	}
#endif

	for (index = 0; index < count; index++) {
		if (!zephir_embed_has_class_name(second, zephir_embed_get_class_name(first, index))) {
			return 0;
		}
	}

	return 1;
}

/* Returns what makes the arguments of two methods differ, or NULL. */
static const char *zephir_embed_get_argument_difference(zend_function *existing, zend_function *copy)
{
	uint32_t index, count;

	if (existing->common.num_args != copy->common.num_args) {
		return "declares another number of parameters";
	}

	if (existing->common.required_num_args != copy->common.required_num_args) {
		return "requires another number of parameters";
	}

	count = copy->common.num_args + ((copy->common.fn_flags & ZEND_ACC_VARIADIC) ? 1 : 0);

	for (index = 0; index < count; index++) {
		zend_arg_info *first = &existing->common.arg_info[index];
		zend_arg_info *second = &copy->common.arg_info[index];

		if (ZEND_ARG_SEND_MODE(first) != ZEND_ARG_SEND_MODE(second)) {
			return "passes a parameter by another mode";
		}

		if (!zephir_embed_is_same_type(first->type, second->type)) {
			return "declares another type for a parameter";
		}
	}

	return NULL;
}

/* Returns what makes two methods differ, or NULL. */
static const char *zephir_embed_get_difference(zend_function *existing, zend_function *copy)
{
	uint32_t index;

	for (index = 0; index < sizeof(zephir_embed_flags) / sizeof(zephir_embed_flags[0]); index++) {
		if ((existing->common.fn_flags & zephir_embed_flags[index].flag) != (copy->common.fn_flags & zephir_embed_flags[index].flag)) {
			return zephir_embed_flags[index].difference;
		}
	}

	if (copy->common.fn_flags & ZEND_ACC_HAS_RETURN_TYPE) {
		zend_arg_info *first = &existing->common.arg_info[-1];
		zend_arg_info *second = &copy->common.arg_info[-1];

		if (!zephir_embed_is_same_type(first->type, second->type)) {
			return "declares another return type";
		}

#if PHP_VERSION_ID >= 80100
		if (ZEND_ARG_TYPE_IS_TENTATIVE(first) != ZEND_ARG_TYPE_IS_TENTATIVE(second)) {
			return "declares its return type as tentative or not, unlike the copy";
		}
#endif
	}

	return zephir_embed_get_argument_difference(existing, copy);
}

/**
 * Compares the copy, linked to its parents, with the existing interface:
 * every method and constant either has, with the same signature or value,
 * and the interfaces both extend. Returns the first difference as a
 * description, or NULL when there is none. *subject names the method or
 * constant, and *is_method tells which.
 */
static const char *zephir_embed_find_difference(
	zend_class_entry *existing,
	zend_class_entry *copy,
	zend_string **subject,
	zend_bool *is_method
)
{
	zend_string *key;
	zend_function *function, *found;
	zend_class_constant *constant, *existing_constant;
	uint32_t index;
	const char *difference;

	*is_method = 1;

	ZEND_HASH_FOREACH_STR_KEY_PTR(&copy->function_table, key, function) {
		*subject = function->common.function_name;
		found = zend_hash_find_ptr(&existing->function_table, key);

		if (!found) {
			return "is not declared by the existing interface";
		}

		difference = zephir_embed_get_difference(found, function);
		if (difference) {
			return difference;
		}
	} ZEND_HASH_FOREACH_END();

	ZEND_HASH_FOREACH_STR_KEY_PTR(&existing->function_table, key, function) {
		if (!zend_hash_find_ptr(&copy->function_table, key)) {
			*subject = function->common.function_name;

			return "is not declared by the copy of the extension";
		}
	} ZEND_HASH_FOREACH_END();

	*is_method = 0;

	ZEND_HASH_FOREACH_STR_KEY_PTR(&copy->constants_table, key, constant) {
		*subject = key;
		existing_constant = zend_hash_find_ptr(&existing->constants_table, key);

		if (!existing_constant) {
			return "is not declared by the existing interface";
		}

		if (!zend_is_identical(&constant->value, &existing_constant->value)) {
			return "has another value";
		}
	} ZEND_HASH_FOREACH_END();

	ZEND_HASH_FOREACH_STR_KEY_PTR(&existing->constants_table, key, constant) {
		if (!zend_hash_find_ptr(&copy->constants_table, key)) {
			*subject = key;

			return "is not declared by the copy of the extension";
		}
	} ZEND_HASH_FOREACH_END();

	*subject = NULL;

	if (existing->num_interfaces != copy->num_interfaces) {
		return "extends another number of interfaces than the copy";
	}

	for (index = 0; index < copy->num_interfaces; index++) {
		if (!instanceof_function(existing, copy->interfaces[index])) {
			return "does not extend the interfaces of the copy";
		}
	}

	return NULL;
}

/* Calls the generated function that declares the constants on the class entry the pointer holds. */
static void zephir_embed_declare_constants(zend_class_entry **ce, zend_class_entry *target, zephir_embed_constants declare)
{
	*ce = target;

	if (declare) {
		declare();
	}
}

/*
 * Registers the copy under a name nothing else has, links it to its parents, declares its
 * constants, compares it with the existing interface and removes it again.
 */
static const char *zephir_embed_compare(
	zend_class_entry *existing,
	zend_class_entry **ce,
	const zend_function_entry *functions,
	zephir_embed_constants declare,
	zend_class_entry **parents,
	uint32_t parent_count,
	zend_string **subject,
	zend_bool *is_method
)
{
	zend_class_entry scratch_entry, *scratch;
	const char *difference;
	uint32_t index;

	INIT_CLASS_ENTRY(scratch_entry, ZEPHIR_EMBED_SCRATCH, functions);
	scratch = zend_register_internal_interface(&scratch_entry);
	if (!scratch) {
		return "cannot be compared";
	}

	for (index = 0; index < parent_count; index++) {
		zend_class_implements(scratch, 1, parents[index]);
	}

	zephir_embed_declare_constants(ce, scratch, declare);

	*subject = NULL;
	difference = zephir_embed_find_difference(existing, scratch, subject, is_method);
	if (difference && *subject) {
		*subject = zend_string_copy(*subject);
	}

	*ce = NULL;
	zend_hash_str_del(CG(class_table), ZEPHIR_EMBED_SCRATCH, sizeof(ZEPHIR_EMBED_SCRATCH) - 1);

	return difference;
}

int zephir_embed_interface(
	zend_class_entry **ce,
	const char *name,
	size_t name_length,
	const zend_function_entry *functions,
	zephir_embed_constants declare,
	zend_class_entry **parents,
	uint32_t parent_count
)
{
	zend_string *lower, *subject = NULL;
	zend_class_entry *existing, copy;
	zend_bool is_method = 1;
	const char *difference, *extension = EG(current_module) ? EG(current_module)->name : "?";
	uint32_t index;

	lower = zend_string_alloc(name_length, 1);
	zend_str_tolower_copy(ZSTR_VAL(lower), name, name_length);
	existing = zend_hash_find_ptr(CG(class_table), lower);
	zend_string_release_ex(lower, 1);

	if (!existing) {
		INIT_CLASS_ENTRY_EX(copy, name, name_length, functions);
		*ce = zend_register_internal_interface(&copy);
		if (!*ce) {
			return ZEPHIR_EMBED_FAILED;
		}

		for (index = 0; index < parent_count; index++) {
			zend_class_implements(*ce, 1, parents[index]);
		}

		if (declare) {
			declare();
		}

		return ZEPHIR_EMBED_REGISTERED;
	}

	if (!(existing->ce_flags & ZEND_ACC_INTERFACE)) {
		zend_error(
			E_CORE_WARNING,
			"Extension %s cannot provide interface %s: %s is already registered by %s and is not an interface",
			extension, name, name, zephir_embed_get_module_name(existing)
		);

		return ZEPHIR_EMBED_FAILED;
	}

	difference = zephir_embed_compare(existing, ce, functions, declare, parents, parent_count, &subject, &is_method);
	if (difference) {
		zend_error(
			E_CORE_WARNING,
			"Extension %s cannot use interface %s registered by extension %s: it differs from the copy compiled into %s, %s%s%s%s %s",
			extension, name, zephir_embed_get_module_name(existing), extension,
			subject ? name : "the interface", subject ? "::" : "", subject ? ZSTR_VAL(subject) : "", (subject && is_method) ? "()" : "", difference
		);

		if (subject) {
			zend_string_release(subject);
		}

		return ZEPHIR_EMBED_FAILED;
	}

	*ce = existing;

	return ZEPHIR_EMBED_REUSED;
}
