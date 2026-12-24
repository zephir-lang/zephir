
#ifdef HAVE_CONFIG_H
#include "../ext_config.h"
#endif

#include <php.h>
#include "../php_ext.h"
#include "../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/exception.h"
#include "ext/spl/spl_exceptions.h"
#include "kernel/array.h"
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/reference.h"


/**
 * A read-only subscript read treats the value as borrowed from the container.
 *
 * That holds for a native array: the kernel hands back a ZVAL_COPY_VALUE() and
 * the hash table keeps the value alive. An ArrayAccess object synthesises the
 * value inside offsetGet() and owns nothing afterwards, so the Z_TRY_DELREF_P()
 * the read-only branch used to apply dropped it to refcount 0 with no owner.
 *
 * The reads under test are shaped so the emitter used to promote the target to
 * read-only: an untyped container parameter, a call on an earlier line than the
 * read (the throw is there for that alone), and a target assigned exactly once.
 * On the fix they emit `, 0)` and plain `PH_NOISY`; before it they emitted
 *
 *     zephir_array_isset_string_fetch(&value, container, SL("namespace"), 1)
 *     zephir_array_fetch_string(&value, container, SL("namespace"), PH_NOISY | PH_READONLY, ...)
 *
 * No local is promoted any more (#2921), only an operand borrows, and
 * Zephir\Test\CodeGen\ReadOnlyArrayAccessTest pins in C when it may.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2682
 */
ZEPHIR_INIT_CLASS(Stub_Issue2682)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2682, stub, issue2682, stub_issue2682_method_entry, 0);

	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(stub_issue2682_ce, SL("retained"), &_zc0, ZEND_ACC_PROTECTED);
	}

	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(stub_issue2682_ce, SL("shelf"), &_zc0, ZEND_ACC_PROTECTED);
	}

	{
		zval _zc0;
		array_init_size(&_zc0, 2);
		zval _zc1;
		array_init_size(&_zc1, 2);
		add_next_index_stringl(&_zc1, SL("seed"));
		add_assoc_zval_ex(&_zc0, SL("bucket"), &_zc1);
		zephir_declare_property_array(stub_issue2682_ce, SL("defaults"), &_zc0, ZEND_ACC_PROTECTED);
	}

	return SUCCESS;
}

/**
 * `fetch` family, kernel/array.c zephir_array_isset_string_fetch().
 *
 * The container's offsetGet() returns an object whose destructor reports
 * back through the container, so the test can tell "released too early"
 * from "released once, on time" without reading the freed slot.
 *
 * Released early, the copy holds the only reference and dropping it runs
 * the destructor before this method returns true. Owned correctly, the
 * refcount runs 1 -> 2 -> 1 and the destructor waits for the memory frame.
 */
PHP_METHOD(Stub_Issue2682, fetchReleasedEarly)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *container, container_sub, value, copy, _1$$4;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&copy);
	ZVAL_UNDEF(&_1$$4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(container)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &container);
	if (Z_TYPE_P(container) == IS_NULL) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(spl_ce_RuntimeException, "A container is required", "stub/issue2682.zep", 50);
		return;
	}
	zephir_memory_observe(&value);
	_0 = zephir_array_isset_key_fetch(&value, container, ZEPHIR_INTERNED(_zephir_interned[0], "namespace"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_CPY_WRT(&copy, &value);
		ZEPHIR_INIT_NVAR(&copy);
		ZVAL_NULL(&copy);
		zephir_memory_observe(&_1$$4);
		zephir_read_property_cached(&_1$$4, container, ZEPHIR_INTERNED(_zephir_interned[1], "destroyed"), 0, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&_1$$4);
	}
	RETURN_MM_BOOL(1);
}

/**
 * The same read with nothing copied out of it: with the value released and
 * no owner left, the allocation is simply lost.
 */
PHP_METHOD(Stub_Issue2682, fetchOnly)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *container, container_sub, value;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&value);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(container)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &container);
	if (Z_TYPE_P(container) == IS_NULL) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(spl_ce_RuntimeException, "A container is required", "stub/issue2682.zep", 72);
		return;
	}
	zephir_memory_observe(&value);
	_0 = zephir_array_isset_key_fetch(&value, container, ZEPHIR_INTERNED(_zephir_interned[0], "namespace"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		RETURN_MM_BOOL(1);
	}
	RETURN_MM_BOOL(0);
}

/**
 * Array-access family, kernel/array.c zephir_array_fetch_string().
 */
PHP_METHOD(Stub_Issue2682, readReleasedEarly)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *container, container_sub, value, copy, _0;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&copy);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(container)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &container);
	if (Z_TYPE_P(container) == IS_NULL) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(spl_ce_RuntimeException, "A container is required", "stub/issue2682.zep", 90);
		return;
	}
	zephir_memory_observe(&value);
	zephir_array_fetch_key(&value, container, ZEPHIR_INTERNED(_zephir_interned[0], "namespace"), PH_NOISY, "stub/issue2682.zep", 93);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&copy, &value);
	ZEPHIR_INIT_NVAR(&copy);
	ZVAL_NULL(&copy);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, container, ZEPHIR_INTERNED(_zephir_interned[1], "destroyed"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue2682, plainRead)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *container, container_sub, value;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&value);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(container)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &container);
	if (Z_TYPE_P(container) == IS_NULL) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(spl_ce_RuntimeException, "A container is required", "stub/issue2682.zep", 105);
		return;
	}
	zephir_memory_observe(&value);
	zephir_array_fetch_key(&value, container, ZEPHIR_INTERNED(_zephir_interned[0], "namespace"), PH_NOISY, "stub/issue2682.zep", 108);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(Z_TYPE_P(&value) != IS_NULL);
}

/**
 * Both families, `iterations` times. The container's offsetGet() returns a
 * fresh 64 byte string, so an unreleased result shows up as growth.
 * Nothing in the loop retains anything.
 */
PHP_METHOD(Stub_Issue2682, leakProbe)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_0 = NULL;
	zend_long iterations, ZEPHIR_LAST_CALL_STATUS, i = 0;
	zval *container, container_sub, *iterations_param = NULL, before, after, sink;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&after);
	ZVAL_UNDEF(&sink);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(container)
		Z_PARAM_LONG(iterations)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &container, &iterations_param);
	ZEPHIR_INIT_VAR(&sink);
	ZVAL_NULL(&sink);
	ZEPHIR_CALL_FUNCTION(&before, "memory_get_usage", &_0, 38);
	zephir_check_call_status();
	i = 0;
	while (1) {
		if (!(i < iterations)) {
			break;
		}
		ZEPHIR_CALL_METHOD_CACHED(&sink, this_ptr, "fetchOnly", &_zephir_call_cache[0], container);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&sink, this_ptr, "plainRead", &_zephir_call_cache[1], container);
		zephir_check_call_status();
		i++;
	}
	ZEPHIR_CALL_FUNCTION(&after, "memory_get_usage", &_0, 38);
	zephir_check_call_status();
	zephir_sub_function(return_value, &after, &before);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * The positive control for the probe above: it retains what it allocates,
 * so it must report growth. Without it a flat reading would also be what a
 * probe that cannot measure at all reports.
 */
PHP_METHOD(Stub_Issue2682, leakProbeControl)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_0 = NULL, *_4 = NULL;
	zval *iterations_param = NULL, before, after, _1$$3, _2$$3, _3$$3;
	zend_long iterations, ZEPHIR_LAST_CALL_STATUS, i = 0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&after);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(iterations)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &iterations_param);
	ZEPHIR_CALL_FUNCTION(&before, "memory_get_usage", &_0, 38);
	zephir_check_call_status();
	i = 0;
	while (1) {
		if (!(i < iterations)) {
			break;
		}
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "x");
		ZVAL_LONG(&_2$$3, 64);
		ZEPHIR_CALL_FUNCTION(&_3$$3, "str_repeat", &_4, 25, &_1$$3, &_2$$3);
		zephir_check_call_status();
		zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "retained"), 83, &_3$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		i++;
	}
	ZEPHIR_CALL_FUNCTION(&after, "memory_get_usage", &_0, 38);
	zephir_check_call_status();
	zephir_sub_function(return_value, &after, &before);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * The read-only shortcut has to survive for a container that provably holds
 * a native array, which is where it pays for itself. Assigned from a literal
 * and never aliased, so the generated C must keep PH_READONLY here.
 */
PHP_METHOD(Stub_Issue2682, nativeArrayStaysReadOnly)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *mode_param = NULL, table, value;
	zend_long mode;

	ZVAL_UNDEF(&table);
	ZVAL_UNDEF(&value);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(mode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &mode_param);
	if (mode < 0) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(spl_ce_RuntimeException, "Not reachable, it only moves the last call line", "stub/issue2682.zep", 171);
		return;
	}
	ZEPHIR_INIT_VAR(&table);
	zephir_create_array(&table, 1, 0);
	zephir_array_add_key_stringl(&table, ZEPHIR_INTERNED(_zephir_interned[0], "namespace"), SL("kept"));
	zephir_memory_observe(&value);
	zephir_array_fetch_key(&value, &table, ZEPHIR_INTERNED(_zephir_interned[0], "namespace"), PH_NOISY, "stub/issue2682.zep", 175);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&value);
}

/**
 * A subscript handed to a by-reference parameter, with a native array
 * container someone else also holds.
 *
 * PHP fetches the dimension in write context: it separates the bucket and
 * turns it into a real reference, so the push reaches the container however
 * many holders there were, and the alias taken beforehand keeps the value
 * it was given. Zephir borrows the container's value and wraps the borrow
 * in a reference, which only writes through while the inner array is
 * unshared. Take the alias first and array_push() separates the borrowed
 * temp instead, so the write lands on a copy nobody can reach.
 */
PHP_METHOD(Stub_Issue2682, pushShared)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval key_zv, value_zv, alias, _0, _1, _2, _3, *_4, _5, _6, _7;
	zend_string *key = NULL, *value = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&key_zv);
	ZVAL_UNDEF(&value_zv);
	ZVAL_UNDEF(&alias);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(key)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_memory_observe(&key_zv);
	ZVAL_STR_COPY(&key_zv, key);
	zephir_memory_observe(&value_zv);
	ZVAL_STR_COPY(&value_zv, value);
	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "shelf"), 84, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	array_init(&_1);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "shelf"), 84, &key_zv, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "shelf"), 84, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&alias);
	zephir_array_fetch(&alias, &_2, &key_zv, PH_NOISY, "stub/issue2682.zep", 198);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	_4 = zephir_fetch_property_dim_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "shelf"), 84, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	zephir_array_fetch(&_5, _4, &key_zv, PH_NOISY | PH_WRITE, "stub/issue2682.zep", 200);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_5);
	ZEPHIR_CALL_FUNCTION(NULL, "array_push", NULL, 49, &_5, &value_zv);
	zephir_reference_release(&_5);
	zephir_check_call_status();
	zephir_create_array(return_value, 2, 0);
	zephir_read_property_cached(&_6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "shelf"), 84, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_7);
	zephir_array_fetch(&_7, &_6, &key_zv, PH_NOISY, "stub/issue2682.zep", 202);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "shelf"), &_7, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "alias"), &alias, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * The container is a persistent array default, so the table starts at
 * refcount 2 with IS_ARRAY_IMMUTABLE and is shared by every instance of
 * this class. The write context has to separate it before it turns the
 * element into a reference, or it would write into that shared table.
 */
PHP_METHOD(Stub_Issue2682, pushIntoDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval value_zv, _0, *_1, _2;
	zend_string *value = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&value_zv);
	ZVAL_STR_COPY(&value_zv, value);
	zephir_memory_observe(&_0);
	_1 = zephir_fetch_property_dim_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "defaults"), 85, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	zephir_array_fetch_key(&_2, _1, ZEPHIR_INTERNED(_zephir_interned[1], "bucket"), PH_NOISY | PH_WRITE, "stub/issue2682.zep", 213);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_2);
	ZEPHIR_CALL_FUNCTION(NULL, "array_push", NULL, 49, &_2, &value_zv);
	zephir_reference_release(&_2);
	zephir_check_call_status();
	RETURN_MM_MEMBER_TYPED(getThis(), "defaults", IS_ARRAY);
}

/**
 * The same construct with an ArrayAccess container. PHP takes an owned copy
 * and says so, `Indirect modification of overloaded element ... has no
 * effect`; the write goes nowhere and nothing is left behind. Zephir
 * borrowed a value offsetGet() owns, so nothing released it.
 */
PHP_METHOD(Stub_Issue2682, pushIntoContainer)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *value = NULL;
	zval *container, container_sub, value_zv, _0;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&value_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(container)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	container = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&value_zv);
	ZVAL_STR_COPY(&value_zv, value);
	if (Z_TYPE_P(container) == IS_NULL) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(spl_ce_RuntimeException, "A container is required", "stub/issue2682.zep", 227);
		return;
	}
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, container, ZEPHIR_INTERNED(_zephir_interned[0], "bucket"), PH_NOISY | PH_WRITE, "stub/issue2682.zep", 230);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_CALL_FUNCTION(NULL, "array_push", NULL, 49, &_0, &value_zv);
	zephir_reference_release(&_0);
	zephir_check_call_status();
	RETURN_MM_BOOL(1);
}

/**
 * `pushIntoContainer()` run `iterations` times. The container answers every
 * read with a freshly allocated array, so anything not released shows up as
 * growth. leakProbeControl() above is the positive control for this too.
 */
PHP_METHOD(Stub_Issue2682, writeLeakProbe)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_0 = NULL;
	zend_long iterations, ZEPHIR_LAST_CALL_STATUS, i = 0;
	zval *container, container_sub, *iterations_param = NULL, before, after, sink, _1$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&after);
	ZVAL_UNDEF(&sink);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(container)
		Z_PARAM_LONG(iterations)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 0, &container, &iterations_param);
	ZEPHIR_INIT_VAR(&sink);
	ZVAL_NULL(&sink);
	ZEPHIR_CALL_FUNCTION(&before, "memory_get_usage", &_0, 38);
	zephir_check_call_status();
	i = 0;
	while (1) {
		if (!(i < iterations)) {
			break;
		}
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "v");
		ZEPHIR_CALL_METHOD_CACHED(&sink, this_ptr, "pushIntoContainer", &_zephir_call_cache[0], container, &_1$$3);
		zephir_check_call_status();
		i++;
	}
	ZEPHIR_CALL_FUNCTION(&after, "memory_get_usage", &_0, 38);
	zephir_check_call_status();
	zephir_sub_function(return_value, &after, &before);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

