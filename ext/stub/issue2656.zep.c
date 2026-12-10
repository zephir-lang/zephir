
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
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/operators.h"
#include "kernel/fcall.h"
#include "kernel/exception.h"


/**
 * kernel/array.c's ArrayAccess branches got three lifetimes wrong.
 *
 * zephir_array_isset_string_fetch() released the zend_string it built for the
 * offset between the offsetExists() and the offsetGet() call, so offsetGet()
 * was handed a freed string. The failure is not a crash: the very next
 * allocation is ZVAL_STRINGL(&method, "offsetget", 9) inside
 * zephir_call_class_method_aparams(), which lands in the same ZEND_MM bin and
 * pops the slot the offset just vacated, so the object silently receives the
 * key "offsetget".
 *
 * All six isset helpers additionally dropped the offsetExists() return value
 * on the floor, and none of them held a reference to the container across the
 * two userland calls. PHP's own zend_std_read_dimension() owns the offset, the
 * container and the offsetExists() result; these helpers now do the same.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2656
 */
ZEPHIR_INIT_CLASS(Stub_Issue2656)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2656, stub, issue2656, stub_issue2656_method_entry, 0);

	zend_declare_property_null(stub_issue2656_ce, SL("container"), ZEND_ACC_PROTECTED);
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(stub_issue2656_ce, SL("retained"), &_zc0, ZEND_ACC_PROTECTED);
	}

	return SUCCESS;
}

PHP_METHOD(Stub_Issue2656, setContainer)
{
	zval *container, container_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&container_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(container)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &container);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 75, container);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * The reported shape. `let value = null` is a second mutation on purpose:
 * it keeps the fetch off the read-only path, so this method measures the
 * offset lifetime and nothing else.
 *
 * The key is nine characters on purpose. _ZSTR_STRUCT_SIZE(9) is 34, the
 * same 40-byte bin as "offsetget", which is what makes the corruption
 * deterministic on every supported PHP version. A shorter key only
 * reproduces on 8.4+ and would pass silently on 8.0 to 8.2.
 */
PHP_METHOD(Stub_Issue2656, fetchLiteral)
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
	ZEPHIR_INIT_VAR(&value);
	ZVAL_NULL(&value);
	ZEPHIR_OBS_NVAR(&value);
	_0 = zephir_array_isset_key_fetch(&value, container, ZEPHIR_INTERNED(_zephir_interned[0], "cache.key"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		RETURN_CCTOR(&value);
	}
	RETURN_MM_BOOL(0);
}

PHP_METHOD(Stub_Issue2656, fetchLiteralMissing)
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
	ZEPHIR_INIT_VAR(&value);
	ZVAL_NULL(&value);
	ZEPHIR_OBS_NVAR(&value);
	_0 = zephir_array_isset_key_fetch(&value, container, ZEPHIR_INTERNED(_zephir_interned[0], "absent.k1"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		RETURN_CCTOR(&value);
	}
	RETURN_MM_BOOL(0);
}

/**
 * empty() on an array-access reaches the same helper through
 * zephir_isempty_dim_string().
 */
PHP_METHOD(Stub_Issue2656, emptyLiteral)
{
	zend_bool _0;
	zval *container, container_sub;

	ZVAL_UNDEF(&container_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(container)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &container);
	_0 = zephir_isempty_dim_key(container, ZEPHIR_INTERNED(_zephir_interned[0], "cache.key"));
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue2656, issetLiteral)
{
	zend_bool _0;
	zval *container, container_sub;

	ZVAL_UNDEF(&container_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(container)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &container);
	_0 = zephir_array_isset_value_key(container, ZEPHIR_INTERNED(_zephir_interned[0], "cache.key"));
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue2656, fetchLong)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *container, container_sub, value;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&value);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(container)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &container);
	ZEPHIR_INIT_VAR(&value);
	ZVAL_NULL(&value);
	ZEPHIR_OBS_NVAR(&value);
	_0 = zephir_array_isset_long_fetch(&value, container, 7, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		RETURN_CCTOR(&value);
	}
	RETURN_MM_BOOL(0);
}

PHP_METHOD(Stub_Issue2656, issetLong)
{
	zend_bool _0;
	zval *container, container_sub;

	ZVAL_UNDEF(&container_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(container)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &container);
	_0 = zephir_array_isset_value_long(container, 7);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue2656, fetchDynamic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *container, container_sub, *key, key_sub, value;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&key_sub);
	ZVAL_UNDEF(&value);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(container)
		Z_PARAM_ZVAL(key)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &container, &key);
	ZEPHIR_INIT_VAR(&value);
	ZVAL_NULL(&value);
	ZEPHIR_OBS_NVAR(&value);
	_0 = zephir_array_isset_fetch(&value, container, key, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		RETURN_CCTOR(&value);
	}
	RETURN_MM_BOOL(0);
}

PHP_METHOD(Stub_Issue2656, issetDynamic)
{
	zend_bool _0;
	zval *container, container_sub, *key, key_sub;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&key_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(container)
		Z_PARAM_ZVAL(key)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &container, &key);
	_0 = zephir_array_isset_value(container, key);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_0);
}

/**
 * The container is read from a property, which the emitter hands over
 * borrowed. A userland offsetExists() that clears that property drops the
 * last reference, so without an owned reference across both calls the
 * helper reads a freed object.
 */
PHP_METHOD(Stub_Issue2656, fetchThroughProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _1;
	zval value, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&value);
	ZVAL_NULL(&value);
	ZEPHIR_OBS_NVAR(&value);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 75, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_key_fetch(&value, &_0, ZEPHIR_INTERNED(_zephir_interned[1], "cache.key"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		RETURN_CCTOR(&value);
	}
	RETURN_MM_BOOL(0);
}

/**
 * Every isset helper, `iterations` times. The recorder's offsetExists()
 * returns a fresh heap string, so an unreleased offsetExists() result
 * shows up as growth. Nothing in the loop retains anything.
 */
PHP_METHOD(Stub_Issue2656, leakProbe)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_0 = NULL;
	zend_long iterations, ZEPHIR_LAST_CALL_STATUS, i = 0;
	zval *container, container_sub, *key, key_sub, *iterations_param = NULL, before, after, sink;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&key_sub);
	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&after);
	ZVAL_UNDEF(&sink);
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(container)
		Z_PARAM_ZVAL(key)
		Z_PARAM_LONG(iterations)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 3, 0, &container, &key, &iterations_param);
	ZEPHIR_INIT_VAR(&sink);
	ZVAL_NULL(&sink);
	ZEPHIR_CALL_FUNCTION(&before, "memory_get_usage", &_0, 36);
	zephir_check_call_status();
	i = 0;
	while (1) {
		if (!(i < iterations)) {
			break;
		}
		ZEPHIR_CALL_METHOD_CACHED(&sink, this_ptr, "fetchLiteral", &_zephir_call_cache[0], container);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&sink, this_ptr, "fetchLiteralMissing", &_zephir_call_cache[1], container);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&sink, this_ptr, "fetchLong", &_zephir_call_cache[2], container);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&sink, this_ptr, "fetchDynamic", &_zephir_call_cache[3], container, key);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&sink, this_ptr, "issetLiteral", &_zephir_call_cache[4], container);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&sink, this_ptr, "issetLong", &_zephir_call_cache[5], container);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&sink, this_ptr, "issetDynamic", &_zephir_call_cache[6], container, key);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&sink, this_ptr, "emptyLiteral", &_zephir_call_cache[7], container);
		zephir_check_call_status();
		i++;
	}
	ZEPHIR_CALL_FUNCTION(&after, "memory_get_usage", &_0, 36);
	zephir_check_call_status();
	zephir_sub_function(return_value, &after, &before);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * The positive control for every probe in this class: it retains what it
 * allocates, so it must report growth. A control that replaces what it
 * retains reads zero and proves nothing.
 */
PHP_METHOD(Stub_Issue2656, leakProbeControl)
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
	ZEPHIR_CALL_FUNCTION(&before, "memory_get_usage", &_0, 36);
	zephir_check_call_status();
	i = 0;
	while (1) {
		if (!(i < iterations)) {
			break;
		}
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "x");
		ZVAL_LONG(&_2$$3, 64);
		ZEPHIR_CALL_FUNCTION(&_3$$3, "str_repeat", &_4, 23, &_1$$3, &_2$$3);
		zephir_check_call_status();
		zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "retained"), 76, &_3$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		i++;
	}
	ZEPHIR_CALL_FUNCTION(&after, "memory_get_usage", &_0, 36);
	zephir_check_call_status();
	zephir_sub_function(return_value, &after, &before);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * `unset obj->literal` routes through kernel/object.c
 * zephir_unset_property(), which built a zend_string for the name and
 * never released it, leaking on every call.
 */
PHP_METHOD(Stub_Issue2656, unsetPropertyProbe)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_0 = NULL;
	zval *iterations_param = NULL, before, after, obj, _1$$3, _2$$3;
	zend_long iterations, ZEPHIR_LAST_CALL_STATUS, i = 0;

	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&after);
	ZVAL_UNDEF(&obj);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(iterations)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &iterations_param);
	ZEPHIR_CALL_FUNCTION(&before, "memory_get_usage", &_0, 36);
	zephir_check_call_status();
	i = 0;
	while (1) {
		if (!(i < iterations)) {
			break;
		}
		ZEPHIR_INIT_NVAR(&_1$$3);
		object_init(&_1$$3);
		ZEPHIR_CPY_WRT(&obj, &_1$$3);
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZVAL_UNDEF(&_2$$3);
		ZVAL_LONG(&_2$$3, 1);
		zephir_update_property_zval_cached(&obj, ZEPHIR_INTERNED(_zephir_interned[0], "probe"), 0, &_2$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_unset_property_cached(&obj, ZEPHIR_INTERNED(_zephir_interned[0], "probe"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		i++;
	}
	ZEPHIR_CALL_FUNCTION(&after, "memory_get_usage", &_0, 36);
	zephir_check_call_status();
	zephir_sub_function(return_value, &after, &before);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * `throw` of a non-object routes through kernel/exception.c
 * zephir_throw_exception_debug(), which wraps the value in an Exception
 * and addrefs it for zend_throw_exception_object(). Exception::__construct
 * rejects an array, so the throw is skipped and both the instance and the
 * extra reference used to leak.
 */
PHP_METHOD(Stub_Issue2656, throwArrayProbe)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_0 = NULL;
	zval *iterations_param = NULL, before, after, bad, _1$$3, _2$$3;
	zend_long iterations, ZEPHIR_LAST_CALL_STATUS, i = 0;

	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&after);
	ZVAL_UNDEF(&bad);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(iterations)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &iterations_param);
	ZEPHIR_CALL_FUNCTION(&before, "memory_get_usage", &_0, 36);
	zephir_check_call_status();
	i = 0;
	while (1) {
		if (!(i < iterations)) {
			break;
		}
		ZEPHIR_INIT_NVAR(&bad);
		zephir_create_array(&bad, 2, 0);
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZVAL_LONG(&_1$$3, 1);
		zephir_array_fast_append(&bad, &_1$$3);
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZVAL_LONG(&_1$$3, 2);
		zephir_array_fast_append(&bad, &_1$$3);

		/* try_start_1: */

			zephir_throw_exception_debug(&bad, "stub/issue2656.zep", 230);
			goto try_end_1;
		try_end_1:

		if (EG(exception)) {
			ZEPHIR_INIT_NVAR(&_1$$3);
			ZVAL_OBJ(&_1$$3, EG(exception));
			Z_ADDREF_P(&_1$$3);
			ZEPHIR_INIT_NVAR(&_2$$3);
			if (zephir_is_instance_of(&_1$$3, SL("Throwable"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(&_2$$3, &_1$$3);
			} else {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		i++;
	}
	ZEPHIR_CALL_FUNCTION(&after, "memory_get_usage", &_0, 36);
	zephir_check_call_status();
	zephir_sub_function(return_value, &after, &before);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

