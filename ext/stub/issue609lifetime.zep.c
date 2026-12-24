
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
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/reference.h"
#include "kernel/array.h"
#include "kernel/operators.h"
#include "kernel/fcall.h"
#include "kernel/iterator.h"
#include "kernel/concat.h"
#include "ext/spl/spl_array.h"
#include "kernel/exception.h"
#include "kernel/main.h"
#include "kernel/string.h"


/**
 * How long a reference lives: what it is bound to for the length of a call,
 * and what is let go when the call, the condition or the statement is over.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
ZEPHIR_INIT_CLASS(Stub_Issue609Lifetime)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue609Lifetime, stub, issue609lifetime, stub_issue609lifetime_method_entry, 0);

	{
		zval _zc0;
		array_init_size(&_zc0, 3);
		zval _zc1;
		array_init_size(&_zc1, 2);
		add_next_index_long(&_zc1, 1);
		add_next_index_zval(&_zc0, &_zc1);
		zval _zc2;
		array_init_size(&_zc2, 2);
		add_next_index_long(&_zc2, 2);
		add_next_index_zval(&_zc0, &_zc2);
		zephir_declare_property_array(stub_issue609lifetime_ce, SL("items"), &_zc0, ZEND_ACC_PUBLIC);
	}

	zend_declare_property_long(stub_issue609lifetime_ce, SL("value"), 1, ZEND_ACC_PUBLIC);
	zend_declare_property_null(stub_issue609lifetime_ce, SL("inner"), ZEND_ACC_PUBLIC);
	zend_declare_property_null(stub_issue609lifetime_ce, SL("key"), ZEND_ACC_PUBLIC);
	zend_declare_property_null(stub_issue609lifetime_ce, SL("shared"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	zend_declare_property_null(stub_issue609lifetime_ce, SL("held"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue609Lifetime, assign)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x_byref, x_byref_sub, *value, value_sub, x, _0;

	ZVAL_UNDEF(&x_byref_sub);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(x_byref)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 2, 0, &x_byref, &value);
	zephir_reference_bind(&x, x_byref);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, value);
	zephir_reference_assign(&x, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_STRING("assigned");
}

PHP_METHOD(Stub_Issue609Lifetime, append)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x_byref, x_byref_sub, *value, value_sub, x;

	ZVAL_UNDEF(&x_byref_sub);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(x_byref)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 2, 0, &x_byref, &value);
	zephir_reference_bind(&x, x_byref);
	zephir_array_append(&x, value, PH_SEPARATE, "stub/issue609lifetime.zep", 32);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue609Lifetime, pair)
{
	zval *a, a_sub, *b, b_sub;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &a, &b);
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, a);
	zephir_array_fast_append(return_value, b);
	return;
}

PHP_METHOD(Stub_Issue609Lifetime, three)
{
	zval *a, a_sub, *b, b_sub, *c, c_sub;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&c_sub);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
		Z_PARAM_ZVAL(c)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(3, 0, &a, &b, &c);
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, a);
	zephir_array_fast_append(return_value, b);
	zephir_array_fast_append(return_value, c);
	return;
}

PHP_METHOD(Stub_Issue609Lifetime, same)
{
	zval *x, x_sub;

	ZVAL_UNDEF(&x_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &x);
	RETVAL_ZVAL(x, 1, 0);
	return;
}

PHP_METHOD(Stub_Issue609Lifetime, counts)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x_param = NULL;
	zval x;

	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(x, x_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &x_param);
	zephir_get_arrval(&x, x_param);
	RETURN_MM_LONG(zephir_fast_count_int(&x));
}

PHP_METHOD(Stub_Issue609Lifetime, wrap)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x_byref, x_byref_sub, x;

	ZVAL_UNDEF(&x_byref_sub);
	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 1, 0, &x_byref);
	zephir_reference_bind(&x, x_byref);
	zephir_create_array(return_value, 1, 0);
	zephir_array_bind(return_value, &x, SL("a"), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, keep)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x_byref, x_byref_sub, x;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_byref_sub);
	ZVAL_UNDEF(&x);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 1, 0, &x_byref);
	zephir_reference_bind(&x, x_byref);
	zephir_property_bind_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153, &x);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * The copy is written, which the array shows if they are tied.
 */
PHP_METHOD(Stub_Issue609Lifetime, copied)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *list, list_sub, copy, _0, _1;

	ZVAL_UNDEF(&list_sub);
	ZVAL_UNDEF(&copy);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(list)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &list);
	ZEPHIR_CPY_WRT(&copy, list);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "copy");
	zephir_array_update_multi(&copy, &_0, SL("la"), 2, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "copy");
	zephir_array_update_multi(&copy, &_1, SL("la"), 2, (zend_long) 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, list);
	zephir_array_fast_append(return_value, &copy);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, nestedElement)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval _0, _1;
	zval a, b, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_array_fast_append(&_1, &_2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 2);
	zephir_array_fast_append(&_1, &_2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(3, &_0, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_reference(&_3, &a, SL("lll"), 3, (zend_long) 0, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_4, 6);
	ZEPHIR_MAKE_WRITE_REF(&_3);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[0], &_3, &_4);
	zephir_release_temporaries(1, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&b, &a);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 8);
	zephir_array_update_multi(&b, &_2, SL("lll"), 3, (zend_long) 0, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 9);
	zephir_array_update_multi(&b, &_2, SL("ll"), 2, (zend_long) 0, (zend_long) 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &a);
	zephir_array_fast_append(return_value, &b);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, nestedNewElement)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval a, b, _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);

	ZEPHIR_INIT_VAR(&a);
	array_init(&a);
	zephir_memory_observe(&_0);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_reference(&_0, &a, SL("kkk"), 3, ZEPHIR_INTERNED(_zephir_interned[0], "x"), ZEPHIR_INTERNED(_zephir_interned[1], "y"), ZEPHIR_INTERNED(_zephir_interned[2], "z"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_1, 6);
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "append", &_zephir_call_cache[0], &_0, &_1);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&b, &a);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 8);
	zephir_array_update_multi(&b, &_2, SL("kkka"), 4, ZEPHIR_INTERNED(_zephir_interned[0], "x"), ZEPHIR_INTERNED(_zephir_interned[1], "y"), ZEPHIR_INTERNED(_zephir_interned[2], "z"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &a);
	zephir_array_fast_append(return_value, &b);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, nestedProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval copy, other, _0, *_1, _2, _3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&copy);
	ZVAL_UNDEF(&other);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	zephir_memory_observe(&_0);
	_1 = zephir_fetch_property_dim_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 154, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	zephir_array_fetch_reference(&_2, _1, SL("ll"), 2, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_3, 7);
	ZEPHIR_MAKE_WRITE_REF(&_2);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[0], &_2, &_3);
	zephir_release_temporaries(2, &_0, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&other);
	if (zephir_clone(&other, this_ptr) == FAILURE) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_STRING(&_4, "other");
	zephir_update_property_array_multi_cached(&other, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 0, &_4, SL("ll"), 2, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&copy);
	zephir_read_property_cached(&copy, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 154, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "copy");
	zephir_array_update_multi(&copy, &_4, SL("ll"), 2, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_memory_observe(&_5);
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 154, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_5);
	zephir_array_fast_append(return_value, &copy);
	ZEPHIR_OBS_NVAR(&_5);
	zephir_read_property_cached(&_5, &other, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_5);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, nestedStatic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval copy, _0, *_1, _2, _3, _4, *_5, _6, _7, _8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&copy);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	zephir_memory_observe(&_0);
	_1 = zephir_fetch_static_property_write_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	zephir_array_fetch_reference(&_2, _1, SL("ll"), 2, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_3, 7);
	ZEPHIR_MAKE_WRITE_REF(&_2);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[0], &_2, &_3);
	zephir_release_temporaries(2, &_0, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	_5 = zephir_fetch_static_property_write_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[1], &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	zephir_array_fetch_long(&_6, _5, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 123);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_6);
	ZEPHIR_CALL_FUNCTION(NULL, "sort", NULL, 4, &_6);
	zephir_release_temporaries(2, &_4, &_6);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&copy);
	zephir_read_static_property_cached(&copy, stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[2], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_7);
	ZVAL_STRING(&_7, "copy");
	zephir_array_update_multi(&copy, &_7, SL("la"), 2, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_memory_observe(&_8);
	zephir_read_static_property_cached(&_8, stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[3], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_8);
	zephir_array_fast_append(return_value, &copy);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, nestedSort)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _0, _1;
	zval a, b, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 3, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 3);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 2);
	zephir_array_fast_append(&_1, &_2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_reference(&_3, &a, SL("ll"), 2, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	ZEPHIR_CALL_FUNCTION(NULL, "sort", NULL, 4, &_3);
	zephir_reference_release(&_3);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&b, &a);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 8);
	zephir_array_update_multi(&b, &_2, SL("lll"), 3, (zend_long) 0, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 8);
	zephir_array_update_multi(&b, &_2, SL("ll"), 2, (zend_long) 0, (zend_long) 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &a);
	zephir_array_fast_append(return_value, &b);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, nestedBinding)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _0;
	zval a, b, r, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&r);
	zephir_make_local_reference(&r);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_reference(&_2, &a, SL("ll"), 2, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&r, &_2);
	zephir_reference_release(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&b, &a);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 8);
	zephir_array_update_multi(&b, &_1, SL("ll"), 2, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 9);
	zephir_array_update_multi(&b, &_1, SL("ll"), 2, (zend_long) 0, (zend_long) 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, &a);
	zephir_array_fast_append(return_value, &b);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&r));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, nestedLoop)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval _0, _1;
	zval a, b, v, _2, _3, *_4, _6, _5$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 2, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 2);
	zephir_array_fast_append(&_1, &_2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(3, &_0, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_reference(&_3, &a, SL("ll"), 2, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	zephir_foreach_init_reference(&_2, &_3);
	zephir_reference_release(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_4 = zephir_foreach_next_reference(&_2, NULL);
		if (!_4) {
			break;
		}
		zephir_reference_bind(&v, _4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_5$$3);
			ZEPHIR_INIT_NVAR(&_5$$3);
			zephir_add_zval_long(&_5$$3, Z_REFVAL_P(&v), 1);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_assign(&v, &_5$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_5$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_3, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_unset(&v);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&b, &a);
	ZEPHIR_INIT_VAR(&_6);
	ZVAL_LONG(&_6, 9);
	zephir_array_update_multi(&b, &_6, SL("lll"), 3, (zend_long) 0, (zend_long) 0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &a);
	zephir_array_fast_append(return_value, &b);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, nestedOrder)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zval _0, _1;
	zval a, _2, _3, _4, _5, _6, _7, _8, _9;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 0);
	zephir_array_fast_append(&_1, &_2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(3, &_0, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_4, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "logged", &_zephir_call_cache[0], &_4);
	zephir_check_call_status();
	ZVAL_LONG(&_4, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "logged", &_zephir_call_cache[1], &_4);
	zephir_check_call_status();
	zephir_memory_observe(&_6);
	ZVAL_LONG(&_4, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "logged", &_zephir_call_cache[2], &_4);
	zephir_check_call_status();
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_reference(&_6, &a, SL("zzz"), 3, &_3, &_5, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_4, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_8, this_ptr, "logged", &_zephir_call_cache[3], &_4);
	zephir_check_call_status();
	ZEPHIR_MAKE_WRITE_REF(&_6);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[4], &_6, &_8);
	zephir_release_temporaries(5, &_3, &_5, &_6, &_7, &_8);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &a);
	zephir_memory_observe(&_9);
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_9);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, logged)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x, x_sub, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &x);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CONCAT_VSV(&_1, &_0, ",", x);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, inLiteral)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _0, _3, _4;
	zval a, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 2, 0);
	zephir_memory_observe(&_2);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_2, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 191);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_0, &_2, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[0], "k"));
	zephir_reference_release(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 1, 0);
	ZEPHIR_OBS_NVAR(&_2);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_2, &a, 1, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 191);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_4, &_2, SL("a"), 1);
	zephir_reference_release(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_3, &_4);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "n"), &_3, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "same", &_zephir_call_cache[0], &_0);
	zephir_release_temporaries(4, &_0, &_2, &_3, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "copied", &_zephir_call_cache[1], &a);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, inUserFunctionArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval _0, _3, _5;
	zval a, _1, _2, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 2, 0);
	zephir_array_fast_append(&_0, this_ptr);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "append");
	zephir_array_fast_append(&_0, &_2);
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 2, 0);
	zephir_memory_observe(&_4);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_4, &a, 1, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 200);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_3, &_4, SL("a"), 1);
	zephir_reference_release(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	zephir_create_array(&_5, 1, 0);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 7);
	zephir_array_fast_append(&_5, &_2);
	zephir_array_fast_append(&_3, &_5);
	ZEPHIR_CALL_USER_FUNC_ARRAY(&_1, &_0, &_3);
	zephir_release_temporaries(5, &_0, &_2, &_3, &_4, &_5);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "copied", &_zephir_call_cache[0], &a);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, inNewObject)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _0;
	zval a, _1, n, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&n);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, spl_ce_ArrayObject);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	zephir_memory_observe(&_2);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_2, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 209);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_0, &_2, SL("a"), 1);
	zephir_reference_release(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[0], &_0);
	zephir_release_temporaries(2, &_0, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_constructor_finish(&_1);
	ZEPHIR_CALL_METHOD_CACHED(&n, &_1, "count", &_zephir_call_cache[1]);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &n);
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "copied", &_zephir_call_cache[2], &a);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_3);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, inClosure)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _0;
	zval a, _1, r, f, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&f);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&r);
	zephir_make_local_reference(&r);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_2, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 218);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&r, &_2);
	zephir_reference_release(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, stub_100__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "r"), &r);
	ZEPHIR_INIT_VAR(&f);
	zephir_create_closure_bound(&f, &_1, NULL, stub_100__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&f);
	ZVAL_NULL(&f);
	zephir_reference_unset(&r);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "copied", &_zephir_call_cache[0], &a);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, inPassedClosure)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval _0;
	zval a, _1, r, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&r);
	zephir_make_local_reference(&r);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_2, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 232);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&r, &_2);
	zephir_reference_release(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, stub_101__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "r"), &r);
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	zephir_create_closure_bound(&_3, &_1, NULL, stub_101__closure_ce, SL("__invoke"));
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 2, 0);
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_LONG(&_4, 5);
	zephir_array_fast_append(&_0, &_4);
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_LONG(&_4, 6);
	zephir_array_fast_append(&_0, &_4);
	ZEPHIR_CALL_FUNCTION(NULL, "array_map", NULL, 5, &_3, &_0);
	zephir_release_temporaries(4, &_1, &_3, &_0, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_unset(&r);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "copied", &_zephir_call_cache[0], &a);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, inResult)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _0;
	zval a, _1, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_2, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 245);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_2);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "wrap", &_zephir_call_cache[0], &_2);
	zephir_release_temporaries(1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_4, &a, 1, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 246);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "wrap", &_zephir_call_cache[1], &_4);
	zephir_release_temporaries(1, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "same", &_zephir_call_cache[2], &_3);
	zephir_release_temporaries(1, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "copied", &_zephir_call_cache[3], &a);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, inReceiver)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _0;
	zval a, _1, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, stub_issue609lifetime_ce);
	if (zephir_has_constructor(&_1)) {
		zephir_constructor_start(&_1);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1);
	}

	ZEPHIR_RESOLVE_METHOD_CACHED(&_1, "keep", &_zephir_call_cache[1]);
	zephir_check_call_status();
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_3, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 255);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	ZEPHIR_CALL_METHOD_CACHED(&_2, &_1, "keep", &_zephir_call_cache[1], &_3);
	zephir_release_temporaries(1, &_3);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_4, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "same", &_zephir_call_cache[2], &_4);
	zephir_release_temporaries(1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "copied", &_zephir_call_cache[3], &a);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, inAssigned)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _0;
	zval a, _1, c, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_VAR(&c);
	array_init(&c);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 1, 0);
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_3, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 264);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_2, &_3, SL("a"), 1);
	zephir_reference_release(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&c, &_2);
	zephir_release_temporaries(2, &_2, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_OBS_NVAR(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_3, &a, 1, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 265);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_0, &_3, SL("a"), 1);
	zephir_reference_release(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&c, ZEPHIR_INTERNED(_zephir_interned[0], "x"), &_0, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&c);
	ZVAL_NULL(&c);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "copied", &_zephir_call_cache[0], &a);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, inLaterArgument)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval _0;
	zval a, _1, _2, _3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	zephir_memory_observe(&_4);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_4, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 275);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_0, &_4, SL("a"), 1);
	zephir_reference_release(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "counts", &_zephir_call_cache[0], &_0);
	zephir_release_temporaries(2, &_0, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "copied", &_zephir_call_cache[1], &a);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "pair", &_zephir_call_cache[2], &_3, &_5);
	zephir_release_temporaries(2, &_3, &_5);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_2);
	zephir_array_fast_append(return_value, &a);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, inCondition)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zend_bool _4, _7;
	zval _0;
	zval a, _1, b, _2, _3, _5, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_VAR(&b);
	ZVAL_NULL(&b);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "same", &_zephir_call_cache[0], &_3);
	zephir_check_call_status();
	_4 = zephir_is_true(&_2);
	if (_4) {
		zephir_memory_observe(&_6);
		ZEPHIR_OBSERVE_IF_UNDEF(&a);
		zephir_array_fetch_long(&_6, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 282);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_MAKE_WRITE_REF(&_6);
		ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "wrap", &_zephir_call_cache[1], &_6);
		zephir_release_temporaries(1, &_6);
		zephir_check_call_status();
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4 = zephir_is_true(&_5);
	}
	_7 = _4;
	zephir_release_temporaries(2, &_2, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_7) {
		ZEPHIR_CALL_METHOD_CACHED(&b, this_ptr, "copied", &_zephir_call_cache[2], &a);
		zephir_check_call_status();
	} else if (zephir_is_true(&a)) {
		RETURN_MM_STRING("none");
	}
	RETURN_CCTOR(&b);
}

PHP_METHOD(Stub_Issue609Lifetime, inSecondCondition)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zend_bool _4, _7, _10;
	zval _0;
	zval a, _1, b, _2, _3, _5, _6, _8, _9;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_VAR(&b);
	ZVAL_NULL(&b);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_3, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 295);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "wrap", &_zephir_call_cache[0], &_3);
	zephir_release_temporaries(1, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = !(zephir_is_true(&_2));
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) {
		RETURN_MM_STRING("none");
	} else {
		ZVAL_LONG(&_6, 0);
		ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "same", &_zephir_call_cache[1], &_6);
		zephir_check_call_status();
		_7 = zephir_is_true(&_5);
		if (!(_7)) {
			zephir_memory_observe(&_9);
			ZEPHIR_OBSERVE_IF_UNDEF(&a);
			zephir_array_fetch_long(&_9, &a, 1, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 297);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_MAKE_WRITE_REF(&_9);
			ZEPHIR_CALL_METHOD_CACHED(&_8, this_ptr, "wrap", &_zephir_call_cache[2], &_9);
			zephir_release_temporaries(1, &_9);
			zephir_check_call_status();
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7 = zephir_is_true(&_8);
		}
		_10 = _7;
		zephir_release_temporaries(2, &_5, &_8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_10) {
			ZEPHIR_CALL_METHOD_CACHED(&b, this_ptr, "copied", &_zephir_call_cache[3], &a);
			zephir_check_call_status();
		}
	}
	RETURN_CCTOR(&b);
}

PHP_METHOD(Stub_Issue609Lifetime, inLoopCondition)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _2, _5;
	zval _0;
	zval a, _1, b, _3, _4, _6$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, i;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_VAR(&b);
	array_init(&b);
	i = 0;
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_2 = i < 2;
		if (_2) {
			ZEPHIR_OBS_NVAR(&_4);
			ZEPHIR_OBSERVE_IF_UNDEF(&a);
			zephir_array_fetch_long(&_4, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 308);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_MAKE_WRITE_REF(&_4);
			ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "wrap", &_zephir_call_cache[0], &_4);
			zephir_release_temporaries(1, &_4);
			zephir_check_call_status();
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_2 = zephir_is_true(&_3);
		}
		_5 = _2;
		zephir_release_temporaries(1, &_3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(_5)) {
			break;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_6$$3, this_ptr, "copied", &_zephir_call_cache[1], &a);
		zephir_check_call_status();
		zephir_array_append(&b, &_6$$3, PH_SEPARATE, "stub/issue609lifetime.zep", 309);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_release_temporaries(1, &_6$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		i++;
		if (i == 1) {
			continue;
		}
	}
	RETURN_CCTOR(&b);
}

PHP_METHOD(Stub_Issue609Lifetime, inSwitch)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zend_bool _8, _9;
	zval _0, _6;
	zval a, _1, _2, _3, _4, _5, _7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_3, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 323);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_0, &_3, SL("a"), 1);
	zephir_reference_release(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_4, 1);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "pair", &_zephir_call_cache[0], &_4, &_0);
	zephir_release_temporaries(2, &_0, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_3);
	zephir_array_fetch_long(&_3, &_2, 0, PH_NOISY, "stub/issue609lifetime.zep", 323);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 2, 0);
	zephir_memory_observe(&_7);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_7, &a, 1, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 324);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_6, &_7, SL("a"), 1);
	zephir_reference_release(&_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_6, &_1);
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "same", &_zephir_call_cache[1], &_6);
	zephir_release_temporaries(3, &_6, &_7, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_7);
	zephir_array_fetch_long(&_7, &_5, 1, PH_NOISY, "stub/issue609lifetime.zep", 324);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_8 = ZEPHIR_IS_EQUAL(&_3, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_9 = _8;
	zephir_release_temporaries(2, &_5, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_9) { goto zephir_switch_0_clause_0; }
	goto zephir_switch_0_clause_1;
	zephir_switch_0_clause_0: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "copied", &_zephir_call_cache[2], &a);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_1: ;
		RETURN_MM_STRING("none");

	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
}

PHP_METHOD(Stub_Issue609Lifetime, inTernary)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _4;
	zval _0;
	zval a, _1, c, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_3, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 335);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_0, &_3, SL("a"), 1);
	zephir_reference_release(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "same", &_zephir_call_cache[0], &_0);
	zephir_release_temporaries(2, &_0, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_is_true(&_2);
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) {
		ZEPHIR_CALL_METHOD_CACHED(&c, this_ptr, "copied", &_zephir_call_cache[1], &a);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&c);
		ZVAL_NULL(&c);
	}
	RETURN_CCTOR(&c);
}

PHP_METHOD(Stub_Issue609Lifetime, inLoopSubject)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zephir_foreach_cursor _9;
	HashPosition _7;
	zval _0, _3;
	zval a, _1, b, v, _2, _4, _5, _6, *_8, _10$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_VAR(&b);
	array_init(&b);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 2, 0);
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	zephir_memory_observe(&_4);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_4, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 344);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_3, &_4, SL("a"), 1);
	zephir_reference_release(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_0, &_3);
	ZEPHIR_INIT_NVAR(&_3);
	zephir_create_array(&_3, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_3, &_1);
	zephir_array_fast_append(&_0, &_3);
	ZVAL_LONG(&_5, 1);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "pair", &_zephir_call_cache[0], &_5, &_0);
	zephir_release_temporaries(4, &_0, &_3, &_4, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_4);
	zephir_array_fetch_long(&_4, &_2, 1, PH_NOISY, "stub/issue609lifetime.zep", 344);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	zephir_array_fetch_long(&_6, &_4, 1, PH_NOISY, "stub/issue609lifetime.zep", 344);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_2, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	_7 = zephir_foreach_init(&_1, &_6, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_9 = zephir_foreach_cursor_at(&_1, _7, 0);
	while (1) {
		_8 = zephir_foreach_next(&_1, &_9, 0, NULL);
		if (!_8) {
			break;
		}
		ZEPHIR_INIT_NVAR(&v);
		ZVAL_COPY_DEREF(&v, _8);
			ZEPHIR_CALL_METHOD_CACHED(&_10$$3, this_ptr, "copied", &_zephir_call_cache[1], &a);
			zephir_check_call_status();
			zephir_array_append(&b, &_10$$3, PH_SEPARATE, "stub/issue609lifetime.zep", 345);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_10$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_6, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&b);
}

PHP_METHOD(Stub_Issue609Lifetime, inTry)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zval _0, _2$$3;
	zval a, _1, b, e, _6, _3$$3, _4$$3, _5$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_VAR(&b);
	ZVAL_NULL(&b);
	ZEPHIR_INIT_VAR(&e);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_1: */

		ZEPHIR_INIT_VAR(&_2$$3);
		zephir_create_array(&_2$$3, 1, 0);
		zephir_memory_observe(&_3$$3);
		ZEPHIR_OBSERVE_IF_UNDEF(&a);
		zephir_array_fetch_long(&_3$$3, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 356);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_MAKE_WRITE_REF(&_3$$3);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		zephir_array_bind(&_2$$3, &_3$$3, SL("a"), 1);
		zephir_reference_release(&_3$$3);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_OBS_NVAR(&_3$$3);
		ZEPHIR_OBSERVE_IF_UNDEF(&a);
		zephir_array_fetch_long(&_3$$3, &a, 1, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 356);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_MAKE_WRITE_REF(&_3$$3);
		ZEPHIR_CALL_METHOD_CACHED(&_5$$3, this_ptr, "wrap", &_zephir_call_cache[0], &_3$$3);
		zephir_reference_release(&_3$$3);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CALL_METHOD_CACHED(&_4$$3, this_ptr, "throws", &_zephir_call_cache[1], &_5$$3);
		zephir_release_temporaries(1, &_5$$3);
		zephir_check_call_status_or_jump(try_end_1);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "pair", &_zephir_call_cache[2], &_2$$3, &_4$$3);
		zephir_release_temporaries(3, &_2$$3, &_3$$3, &_4$$3);
		zephir_check_call_status_or_jump(try_end_1);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}

	try_end_1:

	if (EG(exception)) {
		zephir_release_temporaries(4, &_2$$3, &_3$$3, &_4$$3, &_5$$3);
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_OBJ(&_1, EG(exception));
		Z_ADDREF_P(&_1);
		if (zephir_is_instance_of(&_1, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_1);
			ZEPHIR_CALL_METHOD_CACHED(&b, this_ptr, "copied", &_zephir_call_cache[3], &a);
			zephir_check_call_status();
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &b);
	ZEPHIR_CALL_METHOD_CACHED(&_6, &e, "getMessage", &_zephir_call_cache[4]);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_6);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, throws)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *x, x_sub, _0, _1;

	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &x);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, zend_ce_exception);
	zephir_constructor_start(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, zephir_fast_count_int(x));
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_CONCAT_SV(&_2, "thrown ", &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &_2);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	zephir_throw_exception_debug(&_0, "stub/issue609lifetime.zep", 366);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Issue609Lifetime, results)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zend_bool _9;
	zval a, _0, b, c, _1, _3, _5, _6, _7, _8, _10, _11, _12, _13, _2$$3, _4$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_NULL(&_0);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&b, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, Z_REFVAL_P(&a));
	if (Z_TYPE_P(&_1) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_2$$3);
		ZVAL_STRING(&_2$$3, "x");
		ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "same", &_zephir_call_cache[0], &_2$$3);
		zephir_release_temporaries(1, &_2$$3);
		zephir_check_call_status();
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_CPY_WRT(&_3, Z_REFVAL_P(&b));
	if (!(zephir_is_true(&_3))) {
		ZEPHIR_INIT_VAR(&_4$$4);
		ZVAL_STRING(&_4$$4, "y");
		ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "same", &_zephir_call_cache[1], &_4$$4);
		zephir_release_temporaries(1, &_4$$4);
		zephir_check_call_status();
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&c, this_ptr, "pair", &_zephir_call_cache[2], &_1, &_3);
	zephir_release_temporaries(2, &_1, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZEPHIR_INIT_VAR(&_6);
	ZEPHIR_CPY_WRT(&_6, Z_REFVAL_P(&a));
	if (Z_TYPE_P(&_6) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_6);
		ZVAL_STRING(&_6, "default");
	}
	ZEPHIR_CPY_WRT(&_5, &_6);
	zephir_reference_assign(&a, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_5, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_7);
	ZEPHIR_CALL_METHOD_CACHED(&_8, this_ptr, "same", &_zephir_call_cache[3], Z_REFVAL_P(&b));
	zephir_check_call_status();
	_9 = zephir_is_true(&_8);
	zephir_release_temporaries(1, &_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_9) {
		ZEPHIR_INIT_NVAR(&_6);
		ZVAL_STRING(&_6, "yes");
		ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "same", &_zephir_call_cache[4], &_6);
		zephir_release_temporaries(1, &_6);
		zephir_check_call_status();
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_NVAR(&_7);
		ZVAL_STRING(&_7, "no");
	}
	zephir_array_append(&c, &_7, PH_SEPARATE, "stub/issue609lifetime.zep", 376);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_6);
	ZVAL_STRING(&_6, "s");
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "same", &_zephir_call_cache[5], &_6);
	zephir_release_temporaries(1, &_6);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_12, 1);
	ZEPHIR_CALL_METHOD_CACHED(&_11, this_ptr, "same", &_zephir_call_cache[6], &_12);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_13);
	ZEPHIR_CONCAT_VVV(&_13, &_10, Z_REFVAL_P(&b), &_11);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&c, &_13, PH_SEPARATE, "stub/issue609lifetime.zep", 377);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(3, &_10, &_11, &_13);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	zephir_array_fast_append(return_value, &c);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, laterWrite)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zval a, _0, _1, _2, _3, _4, _5, _6, _7, _8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_array_fast_append(&a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 2);
	zephir_array_fast_append(&a, &_0);
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CPY_WRT(&_0, &a);
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_3, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 386);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_4, 5);
	ZEPHIR_MAKE_WRITE_REF(&_3);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "assign", &_zephir_call_cache[0], &_3, &_4);
	zephir_release_temporaries(1, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "pair", &_zephir_call_cache[1], &_0, &_2);
	zephir_release_temporaries(2, &_0, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_1);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CPY_WRT(&_0, &a);
	zephir_memory_observe(&_6);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_6, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 386);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_4, 6);
	ZEPHIR_MAKE_WRITE_REF(&_6);
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "assign", &_zephir_call_cache[2], &_6, &_4);
	zephir_release_temporaries(1, &_6);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_8);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_8, &a, 1, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 386);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_4, 7);
	ZEPHIR_MAKE_WRITE_REF(&_8);
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "assign", &_zephir_call_cache[3], &_8, &_4);
	zephir_release_temporaries(1, &_8);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "three", &_zephir_call_cache[4], &_0, &_5, &_7);
	zephir_release_temporaries(3, &_0, &_5, &_7);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_1);
	zephir_array_fast_append(return_value, &a);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, laterWriteOfInt)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval a, _0, b, _1, _2, _3, _4, _5, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_reference_assign(&b, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_CPY_WRT(&_3, Z_REFVAL_P(&a));
	ZVAL_LONG(&_5, 5);
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "assign", &_zephir_call_cache[0], &a, &_5);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "pair", &_zephir_call_cache[1], &_3, &_4);
	zephir_release_temporaries(2, &_3, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_2);
	ZEPHIR_INIT_NVAR(&_3);
	ZEPHIR_CPY_WRT(&_3, Z_REFVAL_P(&b));
	ZVAL_LONG(&_5, 5);
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "assign", &_zephir_call_cache[2], &b, &_5);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "pair", &_zephir_call_cache[3], &_3, &_6);
	zephir_release_temporaries(2, &_3, &_6);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_2);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, laterWriteOfArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a_param = NULL, _0, _1, _2, _4, _5;
	zval a, _3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(a, a_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 1, 0, &a_param);
	zephir_get_arrval(&a, a_param);
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, &a);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	ZEPHIR_MAKE_REF(&a);
	ZEPHIR_CALL_FUNCTION(&_2, "sort", NULL, 4, &a);
	ZEPHIR_UNREF(&a);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "pair", &_zephir_call_cache[0], &_1, &_2);
	zephir_release_temporaries(2, &_1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_CPY_WRT(&_1, &a);
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	zephir_memory_observe(&_4);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_long(&_4, &a, 0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 399);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_5, 5);
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "assign", &_zephir_call_cache[1], &_4, &_5);
	zephir_release_temporaries(1, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_3, &_0);
	ZEPHIR_CALL_FUNCTION(&_0, "array_merge", NULL, 77, &_1, &_3, &a);
	zephir_release_temporaries(2, &_1, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, neverAssigned)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zval _1;
	zval a, b, c, d, f, v, _0, _2, _3, _4, _5, *_6, _7$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&d);
	ZVAL_UNDEF(&f);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);

	ZEPHIR_INIT_VAR(&f);
	zephir_create_closure_ex(&f, NULL, stub_102__closure_ce, SL("__invoke"));
	zephir_memory_observe(&_0);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_0, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 409);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 5);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[0], &_0, &_1);
	zephir_release_temporaries(3, &_0, &_1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&b);
	zephir_array_fetch_key(&_3, &b, ZEPHIR_INTERNED(_zephir_interned[1], "m"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 410);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "string");
	ZEPHIR_MAKE_WRITE_REF(&_3);
	ZEPHIR_CALL_FUNCTION(NULL, "settype", NULL, 50, &_3, &_2);
	zephir_release_temporaries(2, &_3, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_ZVAL_FUNCTION(&f, NULL, 0);
	zephir_check_call_status();
	zephir_memory_observe(&_4);
	ZEPHIR_OBSERVE_IF_UNDEF(&c);
	zephir_array_fetch_key(&_4, &c, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 411);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_ZVAL_FUNCTION(NULL, &f, NULL, 0, &_4);
	zephir_release_temporaries(1, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	ZEPHIR_OBSERVE_IF_UNDEF(&d);
	zephir_array_fetch_key(&_5, &d, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 412);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	zephir_foreach_init_reference(&_2, &_5);
	zephir_reference_release(&_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_6 = zephir_foreach_next_reference(&_2, NULL);
		if (!_6) {
			break;
		}
		zephir_reference_bind(&v, _6);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_7$$3);
			ZEPHIR_INIT_NVAR(&_7$$3);
			ZVAL_LONG(&_7$$3, 1);
			zephir_reference_assign(&v, &_7$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_7$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_5, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 4, 0);
	zephir_array_fast_append(return_value, &a);
	zephir_array_fast_append(return_value, &b);
	zephir_array_fast_append(return_value, &c);
	zephir_array_fast_append(return_value, &d);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, neverAssignedThenLet)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zval _1, _3;
	zval a, b, _0, _2, _4, _5, _6, _7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);

	zephir_memory_observe(&_0);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_0, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 423);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 5);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[0], &_0, &_1);
	zephir_release_temporaries(3, &_0, &_1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_array_fast_append(&_3, &_2);
	ZVAL_LONG(&_4, 2);
	ZEPHIR_CALL_METHOD_CACHED(&a, this_ptr, "pair", &_zephir_call_cache[1], &_3, &_4);
	zephir_release_temporaries(2, &_3, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_reference(&_5, &a, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "k"), ZEPHIR_INTERNED(_zephir_interned[1], "n"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&b, &_5);
	zephir_reference_release(&_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 1, 0);
	ZEPHIR_INIT_VAR(&_7);
	ZVAL_LONG(&_7, 5);
	zephir_array_fast_append(&_6, &_7);
	ZEPHIR_CPY_WRT(&_2, &_6);
	zephir_reference_assign(&b, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(3, &_2, &_6, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &a);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, neverAssignedInBranch)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, _2, _3;
	zval *first, first_sub, a, i, seen, _0$$3, _4$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&first_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&seen);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_4$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(first)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &first);
	ZEPHIR_INIT_VAR(&a);
	ZEPHIR_INIT_VAR(&seen);
	array_init(&seen);
	if (zephir_is_true(first)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		ZVAL_STRING(&_0$$3, "array");
		ZEPHIR_OBSERVE_IF_UNDEF(&a);
		ZEPHIR_MAKE_REF(&a);
		ZEPHIR_CALL_FUNCTION(NULL, "settype", NULL, 50, &a, &_0$$3);
		zephir_release_temporaries(1, &_0$$3);
		ZEPHIR_UNREF(&a);
		zephir_check_call_status();
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	_3 = 2;
	_2 = 0;
	_1 = 0;
	if (_2 <= _3) {
		while (1) {
			if (_1) {
				_2++;
				if (!(_2 <= _3)) {
					break;
				}
			} else {
				_1 = 1;
			}
			ZEPHIR_INIT_NVAR(&i);
			ZVAL_LONG(&i, _2);
			zephir_array_append(&seen, &a, PH_SEPARATE, "stub/issue609lifetime.zep", 439);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_4$$4);
			ZEPHIR_OBSERVE_IF_UNDEF(&a);
			zephir_array_fetch(&_4$$4, &a, &i, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 440);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_MAKE_WRITE_REF(&_4$$4);
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[0], &_4$$4, &i);
			zephir_release_temporaries(1, &_4$$4);
			zephir_check_call_status();
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &seen);
	zephir_array_fast_append(return_value, &a);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, neverAssignedRead)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *first, first_sub, a, _0$$3;

	ZVAL_UNDEF(&first_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(first)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &first);
	ZEPHIR_INIT_VAR(&a);
	if (zephir_is_true(first)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		ZVAL_STRING(&_0$$3, "array");
		ZEPHIR_OBSERVE_IF_UNDEF(&a);
		ZEPHIR_MAKE_REF(&a);
		ZEPHIR_CALL_FUNCTION(NULL, "settype", NULL, 50, &a, &_0$$3);
		ZEPHIR_UNREF(&a);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&a);
}

PHP_METHOD(Stub_Issue609Lifetime, nullDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *x = NULL, x_sub, __$null, _0, _2;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 0, 1, &x);
	if (!x) {
		x = &x_sub;
		ZEPHIR_CPY_WRT(x, &__$null);
	}
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, x, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 459);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 5);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[0], &_0, &_1);
	zephir_release_temporaries(3, &_0, &_1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, boolDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *x = NULL, x_sub, __$false, _0;

	ZVAL_UNDEF(&x_sub);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 1, &x);
	if (!x) {
		x = &x_sub;
		ZEPHIR_CPY_WRT(x, &__$false);
	} else {
		ZEPHIR_SEPARATE_PARAM(x);
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "array");
	ZEPHIR_MAKE_REF(x);
	ZEPHIR_CALL_FUNCTION(NULL, "settype", NULL, 50, x, &_0);
	ZEPHIR_UNREF(x);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_array_append(x, &_0, PH_SEPARATE, "stub/issue609lifetime.zep", 467);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, declaredReceiver)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zval _4, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *other, other_sub, a, _0, b, _1, c, _2, d, _3, _5, _7;

	ZVAL_UNDEF(&other_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&d);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(other, stub_issue609lifetime_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_memory_observe(&d);
	zephir_make_local_reference(&d);
	zephir_memory_observe(&c);
	zephir_make_local_reference(&c);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &other);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "1");
	zephir_reference_assign(&b, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_reference_assign(&c, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(3, &_0, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_LONG(&_3, 1);
	zephir_reference_assign(&d, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(other, "assign", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 1, 0);
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_LONG(&_5, 1);
	zephir_array_fast_append(&_4, &_5);
	ZEPHIR_CALL_METHOD_CACHED(NULL, other, "assign", &_zephir_call_cache[0], &a, &_4);
	zephir_release_temporaries(2, &_4, &_5);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(other, "assign", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 1, 0);
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_LONG(&_5, 2);
	zephir_array_fast_append(&_6, &_5);
	ZEPHIR_CALL_METHOD_CACHED(NULL, other, "assign", &_zephir_call_cache[1], &b, &_6);
	zephir_release_temporaries(2, &_6, &_5);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "text");
	ZEPHIR_CALL_METHOD_CACHED(NULL, other, "assign", &_zephir_call_cache[2], &d, &_5);
	zephir_release_temporaries(1, &_5);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, other, "keep", &_zephir_call_cache[3], &c);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_5);
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_LONG(&_5, 5);
	zephir_reference_assign(&c, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 4, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&d));
	zephir_memory_observe(&_7);
	zephir_read_property_cached(&_7, other, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_7);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, newReceiver)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval _3, _5;
	zval a, _0, b, _1, other, _2, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&other);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_reference_assign(&b, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	object_init_ex(&_2, stub_issue609lifetime_ce);
	if (zephir_has_constructor(&_2)) {
		zephir_constructor_start(&_2);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2);
	}

	ZEPHIR_CPY_WRT(&other, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&other, "assign", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_array_fast_append(&_3, &_2);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &other, "assign", &_zephir_call_cache[1], &a, &_3);
	zephir_release_temporaries(2, &_3, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	if (zephir_clone(&_4, &other) == FAILURE) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&other, &_4);
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&other, "assign", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_5);
	zephir_create_array(&_5, 1, 0);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 2);
	zephir_array_fast_append(&_5, &_2);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &other, "assign", &_zephir_call_cache[2], &b, &_5);
	zephir_release_temporaries(2, &_5, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, bindsAfterThrow)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *thrower_byref, thrower_byref_sub, thrower, a, b, _0, e, log, _1, _2, _4, _6, _3$$3, _5$$4;

	ZVAL_UNDEF(&thrower_byref_sub);
	ZVAL_UNDEF(&thrower);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&log);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_5$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(thrower_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_memory_observe(&thrower);
	zephir_make_local_reference(&thrower);
	zephir_fetch_params(1, 1, 0, &thrower_byref);
	zephir_reference_bind(&thrower, thrower_byref);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&b, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&log);
	array_init(&log);
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, Z_REFVAL_P(&thrower));
	zephir_reference_assign(&a, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_NULL(&_2);
	zephir_reference_assign(&thrower, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_1: */

		zephir_reference_bind(&a, &b);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_INIT_VAR(&_3$$3);
		ZVAL_STRING(&_3$$3, "missed");
		zephir_array_append(&log, &_3$$3, PH_SEPARATE, "stub/issue609lifetime.zep", 506);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		zephir_release_temporaries(1, &_3$$3);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}

	try_end_1:

	if (EG(exception)) {
		zephir_release_temporaries(1, &_3$$3);
		ZEPHIR_INIT_VAR(&_4);
		ZVAL_OBJ(&_4, EG(exception));
		Z_ADDREF_P(&_4);
		if (zephir_is_instance_of(&_4, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_4);
			ZEPHIR_CALL_METHOD_CACHED(&_5$$4, &e, "getMessage", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_array_append(&log, &_5$$4, PH_SEPARATE, "stub/issue609lifetime.zep", 508);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_5$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_6);
	ZEPHIR_INIT_NVAR(&_6);
	ZVAL_LONG(&_6, 2);
	zephir_reference_assign(&b, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &log);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, loopsAfterThrow)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[14];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *thrower_byref, thrower_byref_sub, thrower, a, c, _0, _1, _2, e, log, _3, _7, _4$$3, *_5$$3, _6$$4, _8$$5;

	ZVAL_UNDEF(&thrower_byref_sub);
	ZVAL_UNDEF(&thrower);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&log);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_8$$5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(thrower_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 14, __func__);
	zephir_memory_observe(&c);
	zephir_make_local_reference(&c);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_memory_observe(&thrower);
	zephir_make_local_reference(&thrower);
	zephir_fetch_params(1, 1, 0, &thrower_byref);
	zephir_reference_bind(&thrower, thrower_byref);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 2, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 2);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_CPY_WRT(&_0, &_1);
	zephir_reference_assign(&c, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&log);
	array_init(&log);
	zephir_release_temporaries(3, &_0, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZEPHIR_CPY_WRT(&_2, Z_REFVAL_P(&thrower));
	zephir_reference_assign(&a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_NULL(&_3);
	zephir_reference_assign(&thrower, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_1: */

		ZEPHIR_INIT_NVAR(&_4$$3);
		zephir_foreach_init_reference(&_4$$3, &c);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		while (1) {
			_5$$3 = zephir_foreach_next_reference(&_4$$3, NULL);
			if (!_5$$3) {
				break;
			}
			zephir_reference_bind(&a, _5$$3);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
				ZEPHIR_INIT_NVAR(&_6$$4);
				ZVAL_STRING(&_6$$4, "missed");
				zephir_array_append(&log, &_6$$4, PH_SEPARATE, "stub/issue609lifetime.zep", 523);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				zephir_release_temporaries(1, &_6$$4);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
		}
		ZEPHIR_INIT_NVAR(&_4$$3);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		zephir_release_temporaries(1, &_4$$3);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}

	try_end_1:

	if (EG(exception)) {
		zephir_release_temporaries(2, &_4$$3, &_6$$4);
		ZEPHIR_INIT_VAR(&_7);
		ZVAL_OBJ(&_7, EG(exception));
		Z_ADDREF_P(&_7);
		if (zephir_is_instance_of(&_7, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_7);
			ZEPHIR_CALL_METHOD_CACHED(&_8$$5, &e, "getMessage", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_array_append(&log, &_8$$5, PH_SEPARATE, "stub/issue609lifetime.zep", 526);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_8$$5);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_release_temporaries(1, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &log);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&c));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, suspended)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *other, other_sub, a, _0, _1;

	ZVAL_UNDEF(&other_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(other)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &other);
	{
		enum { zephir_call_flags = ZEPHIR_KEEP_REFERENCE };
		ZEPHIR_CALL_METHOD_CACHED(&_0, other, "reference", &_zephir_call_cache[0]);
	}
	zephir_check_call_status();
	zephir_reference_bind_result(&a, &_0);
	zephir_reference_release(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "written");
	zephir_reference_assign(&a, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Lifetime, bindsProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *name = NULL;
	zval *other, other_sub, name_zv, a, _0, _1, _2;

	ZVAL_UNDEF(&other_sub);
	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(other)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	other = ZEND_CALL_ARG(execute_data, 1);
	ZEPHIR_SEPARATE_PARAM(other);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 7);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_bind_zval(other, &name_zv, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 8);
	zephir_reference_assign(&a, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_memory_observe(&_2);
	zephir_read_property_zval(&_2, other, &name_zv, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_2);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, newByName)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zend_class_entry *_4, *_7;
	zval _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, a, _0, _1, _2, b, _5, _6, _8, _9;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_CPY_WRT(&_0, &_1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&b);
	zephir_create_array(&b, 1, 0);
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_array_fast_append(&_3, &_2);
	zephir_array_update_key(&b, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_3, PH_COPY | PH_SEPARATE);
	zephir_release_temporaries(4, &_0, &_1, &_2, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	_4 = zephir_fetch_class(&name_zv);
	if (!_4) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	object_init_ex(&_2, _4);
	ZEPHIR_LAST_CALL_STATUS = zephir_check_constructor_access(&_2);
	zephir_check_call_status();
	if (zephir_has_constructor(&_2)) {
		zephir_constructor_start(&_2);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "__construct", &_zephir_call_cache[0], &a);
		zephir_check_call_status();
		zephir_constructor_finish(&_2);
	}

	ZVAL_LONG(&_5, 2);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "add", &_zephir_call_cache[1], &_5);
	zephir_release_temporaries(1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_6);
	_7 = zephir_fetch_class(&name_zv);
	if (!_7) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	object_init_ex(&_6, _7);
	ZEPHIR_LAST_CALL_STATUS = zephir_check_constructor_access(&_6);
	zephir_check_call_status();
	if (zephir_has_constructor(&_6)) {
		zephir_constructor_start(&_6);
		zephir_memory_observe(&_8);
		ZEPHIR_OBSERVE_IF_UNDEF(&b);
		zephir_array_fetch_key(&_8, &b, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 557);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_MAKE_WRITE_REF(&_8);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_6, "__construct", &_zephir_call_cache[2], &_8);
		zephir_release_temporaries(1, &_8);
		zephir_check_call_status();
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_constructor_finish(&_6);
	} else {
		zephir_constructor_start(&_6);
		zephir_memory_observe(&_9);
		zephir_array_fetch_key(&_9, &b, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 557);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_constructor_finish(&_6);
	}

	ZVAL_LONG(&_5, 3);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_6, "add", &_zephir_call_cache[3], &_5);
	zephir_release_temporaries(2, &_6, &_9);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, &b);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, passesProperties)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *o, o_sub, _0, _1, _2, _3, _4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &o);
	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "5");
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[0], &_0, &_1);
	zephir_release_temporaries(2, &_0, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	zephir_property_reference_cached(&_2, o, ZEPHIR_INTERNED(_zephir_interned[1], "text"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_3, 6);
	ZEPHIR_MAKE_WRITE_REF(&_2);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[1], &_2, &_3);
	zephir_release_temporaries(1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_memory_observe(&_4);
	zephir_read_property_cached(&_4, o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_4);
	ZEPHIR_OBS_NVAR(&_4);
	zephir_read_property_cached(&_4, o, ZEPHIR_INTERNED(_zephir_interned[1], "text"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_4);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, passesWrongProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *o, o_sub, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &o);
	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "abc");
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[0], &_0, &_1);
	zephir_release_temporaries(2, &_0, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue609Lifetime, bindsLocal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, a, _0, _1;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &o);
	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
	zephir_reference_release(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "12");
	zephir_reference_assign(&a, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, bindsTyped)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, a, _0, b, _1, _2, _3, _4;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &o);
	ZEPHIR_SEPARATE_PARAM(o);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 7);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 8);
	zephir_reference_assign(&b, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_bind_cached(o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_bind_cached(o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0, &b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "free");
	zephir_reference_assign(&a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "9");
	zephir_reference_assign(&b, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	zephir_memory_observe(&_4);
	zephir_read_property_cached(&_4, o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_4);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, loopsProperties)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o_byref, o_byref_sub, o, k, v, _0, *_1, _2, _4, _3$$4;

	ZVAL_UNDEF(&o_byref_sub);
	ZVAL_UNDEF(&o);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_3$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&o);
	zephir_make_local_reference(&o);
	zephir_fetch_params(1, 1, 0, &o_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&o), o_byref);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &o);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, &_2);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			zval_ptr_dtor(&_2);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&k);
		ZVAL_COPY_VALUE(&k, &_2);
			if (ZEPHIR_IS_STRING_IDENTICAL(&k, "integer")) {
				ZEPHIR_INIT_NVAR(&_3$$4);
				ZEPHIR_INIT_NVAR(&_3$$4);
				ZVAL_STRING(&_3$$4, "77");
				zephir_reference_assign(&v, &_3$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_release_temporaries(1, &_3$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_read_property_cached(&_4, Z_REFVAL_P(&o), ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_4);
}

PHP_METHOD(Stub_Issue609Lifetime, concatenates)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, _0;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &o);
	ZEPHIR_SEPARATE_PARAM(o);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "x");
	zephir_property_assign_op(o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0, &_0, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue609Lifetime, adds)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, _0, _1, _2, _3;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &o);
	ZEPHIR_SEPARATE_PARAM(o);
	ZVAL_UNDEF(&_0);
	ZVAL_DOUBLE(&_0, 1.0);
	zephir_property_assign_op(o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0, &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_incdec(o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0, 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_INTERNED_STR(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "k"));
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 3);
	zephir_update_property_array_cached(o, ZEPHIR_INTERNED(_zephir_interned[2], "list"), 0, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_update_property_array_append_cached(o, ZEPHIR_INTERNED(_zephir_interned[2], "list"), 0, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_memory_observe(&_3);
	zephir_read_property_cached(&_3, o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_3);
	ZEPHIR_OBS_NVAR(&_3);
	zephir_read_property_cached(&_3, o, ZEPHIR_INTERNED(_zephir_interned[2], "list"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_3);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, integers)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval x;

	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&x);
	zephir_get_reference_args_from(&x, 0);
	RETVAL_ZVAL(&x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, lists)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *first, first_sub, x;

	ZVAL_UNDEF(&first_sub);
	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(1, -1)
		Z_PARAM_ZVAL(first)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(1, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params_variadic(1, 1, 0, &first);
	ZEPHIR_INIT_VAR(&x);
	zephir_get_reference_args_from(&x, 1);
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, first);
	zephir_array_fast_append(return_value, &x);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, callables)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval x;

	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_CALLABLE))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&x);
	zephir_get_reference_args_from(&x, 0);
	RETURN_MM_LONG(zephir_fast_count_int(&x));
}

PHP_METHOD(Stub_Issue609Lifetime, objects)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval x;

	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_OBJECT))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&x);
	zephir_get_reference_args_from(&x, 0);
	RETURN_MM_LONG(zephir_fast_count_int(&x));
}

PHP_METHOD(Stub_Issue609Lifetime, classes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval x;

	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&x);
	zephir_get_reference_args_from(&x, 0);
	RETURN_MM_LONG(zephir_fast_count_int(&x));
}

PHP_METHOD(Stub_Issue609Lifetime, character)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x_byref, x_byref_sub, x;

	ZVAL_UNDEF(&x_byref_sub);
	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 1, 0, &x_byref);
	zephir_reference_bind(&x, x_byref);
	RETURN_CCTOR(Z_REFVAL_P(&x));
}

PHP_METHOD(Stub_Issue609Lifetime, characters)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval x;

	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&x);
	zephir_get_reference_args_from(&x, 0);
	RETVAL_ZVAL(&x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, union)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval x;

	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&x);
	zephir_get_reference_args_from(&x, 0);
	RETVAL_ZVAL(&x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, unionWithClass)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval x;

	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&x);
	zephir_get_reference_args_from(&x, 0);
	RETURN_MM_LONG(zephir_fast_count_int(&x));
}

/**
 * An object whose properties replaced() frees while a statement uses them.
 */
PHP_METHOD(Stub_Issue609Lifetime, prepared)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval _1, _2, _3, _8;
	zval _0, _4, _5, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_7 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_8);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_issue609lifetime_ce);
	if (zephir_has_constructor(&_0)) {
		zephir_constructor_start(&_0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0);
	}

	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 2, 0);
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 2, 0);
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 2, 0);
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_LONG(&_4, 3);
	zephir_array_fast_append(&_3, &_4);
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_LONG(&_4, 1);
	zephir_array_fast_append(&_3, &_4);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[1], "y"), &_3, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "z");
	ZVAL_LONG(&_5, 40);
	ZEPHIR_CALL_FUNCTION(&_6, "str_repeat", &_7, 25, &_4, &_5);
	zephir_check_call_status();
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[2], "z"), &_6, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_1, ZEPHIR_INTERNED(_zephir_interned[3], "x"), &_2, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_4);
	object_init_ex(&_4, stub_issue609lifetime_ce);
	if (zephir_has_constructor(&_4)) {
		zephir_constructor_start(&_4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_4, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_4);
	}

	zephir_array_update_key(&_1, ZEPHIR_INTERNED(_zephir_interned[4], "o"), &_4, PH_COPY | PH_SEPARATE);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "items"), 154, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "k");
	ZVAL_LONG(&_5, 40);
	ZEPHIR_CALL_FUNCTION(&_6, "str_repeat", &_7, 25, &_4, &_5);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "key"), 156, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	zephir_create_array(&_2, 1, 0);
	ZEPHIR_INIT_NVAR(&_3);
	zephir_create_array(&_3, 1, 0);
	ZEPHIR_INIT_VAR(&_8);
	zephir_create_array(&_8, 2, 0);
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_LONG(&_4, 3);
	zephir_array_fast_append(&_8, &_4);
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_LONG(&_4, 1);
	zephir_array_fast_append(&_8, &_4);
	zephir_array_update_key(&_3, ZEPHIR_INTERNED(_zephir_interned[1], "y"), &_8, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[3], "x"), &_3, PH_COPY | PH_SEPARATE);
	zephir_update_static_property_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[0], &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_4);
	object_init_ex(&_4, stub_issue609lifetime_ce);
	if (zephir_has_constructor(&_4)) {
		zephir_constructor_start(&_4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_4, "__construct", &_zephir_call_cache[2]);
		zephir_check_call_status();
		zephir_constructor_finish(&_4);
	}

	zephir_update_static_property_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("held"), &_zephir_sprop_cache[1], &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

PHP_METHOD(Stub_Issue609Lifetime, replaced)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval _0, _1, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_5 = NULL;
	zval *x, x_sub, __$null, _2, _3, _4, _7;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[6];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 1, 0, &x);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "w");
	ZVAL_LONG(&_3, 40);
	ZEPHIR_CALL_FUNCTION(&_4, "str_repeat", &_5, 25, &_2, &_3);
	zephir_check_call_status();
	zephir_array_update_key(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "w"), &_4, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[2], "x"), &_1, PH_COPY | PH_SEPARATE);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "items"), 154, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "key"), 156, &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "q");
	ZVAL_LONG(&_3, 40);
	ZEPHIR_CALL_FUNCTION(&_4, "str_repeat", &_5, 25, &_2, &_3);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "value"), 153, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 1, 0);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "w");
	ZVAL_LONG(&_3, 40);
	ZEPHIR_CALL_FUNCTION(&_7, "str_repeat", &_5, 25, &_2, &_3);
	zephir_check_call_status();
	zephir_array_update_key(&_6, ZEPHIR_INTERNED(_zephir_interned[1], "w"), &_7, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_1, ZEPHIR_INTERNED(_zephir_interned[2], "x"), &_6, PH_COPY | PH_SEPARATE);
	zephir_update_static_property_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[0], &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_static_property_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("held"), &_zephir_sprop_cache[1], &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, nextKey)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *x, x_sub, __$null, _0, _1, _2;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &x);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "key"), 156, &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "q");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", NULL, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "value"), 153, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, offsetOfInner)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _0, _1, _2, *_3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);

	ZVAL_LONG(&_1, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "replaced", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	_3 = zephir_fetch_property_dim_cached(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 0, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch(&_4, _3, &_0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 706);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_5, 5);
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[1], &_4, &_5);
	zephir_release_temporaries(3, &_0, &_2, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue609Lifetime, offsetsOfInner)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _0, _1, _2, *_3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);

	ZVAL_LONG(&_1, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "replaced", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	_3 = zephir_fetch_property_dim_cached(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 0, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch_reference(&_4, _3, SL("lz"), 2, (zend_long) 0, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_FUNCTION(NULL, "sort", NULL, 4, &_4);
	zephir_reference_release(&_4);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue609Lifetime, offsetOfInnerBound)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval r, _0, _1, _2, *_3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&r);
	zephir_make_local_reference(&r);

	ZVAL_LONG(&_1, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "replaced", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	_3 = zephir_fetch_property_dim_cached(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 0, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch(&_4, _3, &_0, PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 718);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&r, &_4);
	zephir_reference_release(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(3, &_0, &_2, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_LONG(&_5, 5);
	zephir_reference_assign(&r, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue609Lifetime, offsetOfInnerLoop)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval v, _0, _1, _2, *_3, _4, _5, *_6, _7$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7$$3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);

	ZVAL_LONG(&_1, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "replaced", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	_3 = zephir_fetch_property_dim_cached(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 0, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch_reference(&_4, _3, SL("lz"), 2, (zend_long) 0, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_5);
	zephir_foreach_init_reference(&_5, &_4);
	zephir_reference_release(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_6 = zephir_foreach_next_reference(&_5, NULL);
		if (!_6) {
			break;
		}
		zephir_reference_bind(&v, _6);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_7$$3);
			ZEPHIR_INIT_NVAR(&_7$$3);
			ZVAL_LONG(&_7$$3, 5);
			zephir_reference_assign(&v, &_7$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_7$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(4, &_0, &_2, &_4, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue609Lifetime, offsetOfHeld)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _0, _1, _2, *_3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);

	ZVAL_LONG(&_1, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "replaced", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	zephir_read_static_property_cached(&_1, stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("held"), &_zephir_sprop_cache[0], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	_3 = zephir_fetch_property_dim_cached(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 0, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch_reference(&_4, _3, SL("lz"), 2, (zend_long) 0, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_5, 5);
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[1], &_4, &_5);
	zephir_release_temporaries(3, &_0, &_2, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue609Lifetime, offsetOfElement)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval a, _0, _1, _2, _3, _4, *_5, _6, _7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[1], "o"), &_0, PH_COPY | PH_SEPARATE);
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_0, &a, ZEPHIR_INTERNED(_zephir_interned[1], "o"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 741);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "gone");
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "assign", &_zephir_call_cache[0], &_0, &_2);
	zephir_release_temporaries(2, &_0, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	zephir_array_fetch_key(&_3, &a, ZEPHIR_INTERNED(_zephir_interned[1], "o"), PH_NOISY, "stub/issue609lifetime.zep", 741);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	_5 = zephir_fetch_property_dim_cached(&_3, ZEPHIR_INTERNED(_zephir_interned[2], "items"), 0, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	zephir_array_fetch_reference(&_6, _5, SL("lz"), 2, (zend_long) 0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_7, 5);
	ZEPHIR_MAKE_WRITE_REF(&_6);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[1], &_6, &_7);
	zephir_release_temporaries(4, &_1, &_3, &_4, &_6);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&a);
}

PHP_METHOD(Stub_Issue609Lifetime, offsetOfProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _0, _1, _2, *_3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);

	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "y");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "replaced", &_zephir_call_cache[0], &_1);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	_3 = zephir_fetch_property_dim_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 154, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch_reference(&_4, _3, SL("kzl"), 3, ZEPHIR_INTERNED(_zephir_interned[1], "x"), &_0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_5, 5);
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[1], &_4, &_5);
	zephir_release_temporaries(3, &_0, &_2, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER(getThis(), "items");
}

PHP_METHOD(Stub_Issue609Lifetime, offsetOfShared)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _0, _1, _2, *_3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);

	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "y");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "replaced", &_zephir_call_cache[0], &_1);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	_3 = zephir_fetch_static_property_write_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[0], &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch_reference(&_4, _3, SL("kzl"), 3, ZEPHIR_INTERNED(_zephir_interned[0], "x"), &_0, (zend_long) 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_5, 5);
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[1], &_4, &_5);
	zephir_release_temporaries(3, &_0, &_2, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_static_property_cached(&_5, stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[1], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&_5);
}

PHP_METHOD(Stub_Issue609Lifetime, offsetsInOrder)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zval _0, _1, _2, _3, _4, _5, _6, *_7, _8, _9, _10, _11, _12, _13, *_14, _15, _16;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_16);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);

	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "o");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "logged", &_zephir_call_cache[0], &_1);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_3, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "logged", &_zephir_call_cache[1], &_3);
	zephir_check_call_status();
	ZVAL_LONG(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "logged", &_zephir_call_cache[2], &_3);
	zephir_check_call_status();
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 154, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	zephir_array_fetch(&_5, &_3, &_0, PH_NOISY, "stub/issue609lifetime.zep", 762);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	_7 = zephir_fetch_property_dim_cached(&_5, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 0, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_8);
	zephir_array_fetch_reference(&_8, _7, SL("zz"), 2, &_2, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_9, 5);
	ZEPHIR_MAKE_WRITE_REF(&_8);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[3], &_8, &_9);
	zephir_release_temporaries(6, &_0, &_2, &_4, &_5, &_6, &_8);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "itself", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "n");
	ZEPHIR_CALL_METHOD_CACHED(&_11, this_ptr, "logged", &_zephir_call_cache[5], &_1);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "m");
	ZEPHIR_CALL_METHOD_CACHED(&_12, this_ptr, "logged", &_zephir_call_cache[6], &_1);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_13);
	_14 = zephir_fetch_property_dim_cached(&_10, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 0, &_13);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_15);
	zephir_array_fetch_reference(&_15, _14, SL("zz"), 2, &_11, &_12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_9, 5);
	ZEPHIR_MAKE_WRITE_REF(&_15);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[7], &_15, &_9);
	zephir_release_temporaries(5, &_10, &_11, &_12, &_13, &_15);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_memory_observe(&_16);
	zephir_read_property_cached(&_16, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 154, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_16);
	ZEPHIR_OBS_NVAR(&_16);
	zephir_read_property_cached(&_16, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "value"), 153, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_16);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, itself)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "itself");
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "logged", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	RETURN_THIS();
}

PHP_METHOD(Stub_Issue609Lifetime, offsetReadLate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zval a, k, _0, _1, _2, _3, _4, _5, _6, _7, *_8, _9, _10, _11;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_memory_observe(&k);
	zephir_make_local_reference(&k);

	ZEPHIR_INIT_VAR(&a);
	array_init(&a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "k");
	zephir_reference_assign(&k, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "changed");
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "assign", &_zephir_call_cache[0], &k, &_3);
	zephir_release_temporaries(1, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_reference(&_1, &a, SL("zz"), 2, Z_REFVAL_P(&k), &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_4, 5);
	ZEPHIR_MAKE_WRITE_REF(&_1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[1], &_1, &_4);
	zephir_release_temporaries(2, &_1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZEPHIR_CONCAT_VS(&_5, Z_REFVAL_P(&k), "1");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "again");
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "assign", &_zephir_call_cache[2], &k, &_3);
	zephir_release_temporaries(1, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_7);
	_8 = zephir_fetch_property_dim_cached(&_4, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 0, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_9);
	zephir_array_fetch_reference(&_9, _8, SL("zzz"), 3, &_5, &_6, Z_REFVAL_P(&k));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_10, 5);
	ZEPHIR_MAKE_WRITE_REF(&_9);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[3], &_9, &_10);
	zephir_release_temporaries(4, &_5, &_6, &_7, &_9);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &a);
	zephir_read_property_cached(&_10, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_11);
	zephir_read_property_cached(&_11, &_10, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_11);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, offsetsOfTypes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_bool b, _2;
	double d, _1;
	zval *i_param = NULL, *d_param = NULL, *b_param = NULL, _3, _4, *_5, _6, _7, _8, _9, _11, _12, _13, _14, *_15, _16, _17, _18;
	zend_long i, ZEPHIR_LAST_CALL_STATUS, _0, _10;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_18);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(i)
		Z_PARAM_DOUBLE(d)
		Z_PARAM_BOOL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_fetch_params(1, 3, 0, &i_param, &d_param, &b_param);
	_0 = (i + 1);
	_1 = (d * 2.0);
	_2 = !b;
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	_5 = zephir_fetch_property_dim_cached(&_3, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 0, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	ZEPHIR_INIT_VAR(&_7);
	ZVAL_DOUBLE(&_7, _1);
	ZEPHIR_INIT_VAR(&_8);
	ZVAL_BOOL(&_8, _2);
	zephir_array_fetch_reference(&_6, _5, SL("lzz"), 3, (zend_long) _0, &_7, &_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_9, 5);
	ZEPHIR_MAKE_WRITE_REF(&_6);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[0], &_6, &_9);
	zephir_release_temporaries(4, &_4, &_6, &_7, &_8);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "key"), 156, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_10 = zephir_fast_strlen_ev(&_9);
	ZEPHIR_INIT_VAR(&_12);
	ZVAL_STRING(&_12, "n");
	ZEPHIR_CALL_METHOD_CACHED(&_11, this_ptr, "nextKey", &_zephir_call_cache[1], &_12);
	zephir_release_temporaries(1, &_12);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_13, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_14);
	_15 = zephir_fetch_property_dim_cached(&_13, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 0, &_14);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_16);
	zephir_array_fetch_reference(&_16, _15, SL("lz"), 2, (zend_long) _10, &_11);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_17, 6);
	ZEPHIR_MAKE_WRITE_REF(&_16);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[2], &_16, &_17);
	zephir_release_temporaries(3, &_11, &_14, &_16);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_17, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "inner"), 155, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_18);
	zephir_read_property_cached(&_18, &_17, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_18);
}

PHP_METHOD(Stub_Issue609Lifetime, keyInCompound)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval _1, _2, _3, _5, _6, _7, *_8;
	zval _0, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_3, "str_repeat", NULL, 25, &_1, &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 1, 0);
	zephir_array_add_key_stringl(&_4, ZEPHIR_INTERNED(_zephir_interned[0], "y"), SL("s"));
	zephir_array_update_zval(&_0, &_3, &_4, PH_COPY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 154, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "key"), 156, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "y");
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "nextKey", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "a");
	zephir_memory_observe(&_7);
	_8 = zephir_fetch_property_rw_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 154, &_7);
	zephir_array_assign_op(_8, &_1, concat_function, SL("zz"), 2, &_5, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER(getThis(), "items");
}

PHP_METHOD(Stub_Issue609Lifetime, keyInCompoundShared)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval _1, _2, _3, _5, _6, _7, *_8;
	zval _0, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_3, "str_repeat", NULL, 25, &_1, &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 1, 0);
	zephir_array_add_key_stringl(&_4, ZEPHIR_INTERNED(_zephir_interned[0], "y"), SL("s"));
	zephir_array_update_zval(&_0, &_3, &_4, PH_COPY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_static_property_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "key"), 156, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "y");
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "nextKey", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "a");
	zephir_memory_observe(&_7);
	_8 = zephir_fetch_static_property_rw_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[1], &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_assign_op(_8, &_1, concat_function, SL("zz"), 2, &_5, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_static_property_cached(&_2, stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[2], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&_2);
}

PHP_METHOD(Stub_Issue609Lifetime, keyInLocal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval a, _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);

	ZEPHIR_INIT_VAR(&a);
	array_init(&a);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "key"), 156, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "y");
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "nextKey", &_zephir_call_cache[0], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "a");
	zephir_array_update_multi(&a, &_2, SL("zz"), 2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&a);
}

PHP_METHOD(Stub_Issue609Lifetime, keyInLocalAppend)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval a, _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);

	ZEPHIR_INIT_VAR(&a);
	array_init(&a);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "key"), 156, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "y");
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "nextKey", &_zephir_call_cache[0], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "a");
	zephir_array_update_multi(&a, &_2, SL("zza"), 3, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&a);
}

PHP_METHOD(Stub_Issue609Lifetime, keyInBinding)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval a, b, _0, _1, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);

	ZEPHIR_INIT_VAR(&a);
	array_init(&a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&b, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "key"), 156, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "y");
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "nextKey", &_zephir_call_cache[0], &_3);
	zephir_release_temporaries(1, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&a, &b, SL("zz"), 2, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_LONG(&_3, 2);
	zephir_reference_assign(&b, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&a);
}

PHP_METHOD(Stub_Issue609Lifetime, keyInUnset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval _1, _2, _3, _5, _6, _7, *_8;
	zval _0, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_3, "str_repeat", NULL, 25, &_1, &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 2, 0);
	zephir_array_add_key_long(&_4, ZEPHIR_INTERNED(_zephir_interned[0], "y"), 1);
	zephir_array_add_key_long(&_4, ZEPHIR_INTERNED(_zephir_interned[1], "z"), 2);
	zephir_array_update_zval(&_0, &_3, &_4, PH_COPY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "items"), 154, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "key"), 156, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "y");
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "nextKey", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	zephir_memory_observe(&_7);
	_8 = zephir_fetch_property_write_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "items"), 154, &_7);
	{ zval *zephir_unset_offsets[] = { &_5, &_6 }; zephir_array_unset_path(_8, 2, zephir_unset_offsets); }
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER(getThis(), "items");
}

PHP_METHOD(Stub_Issue609Lifetime, keyInUnsetShared)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval _1, _2, _3, _5, _6, _7, *_8;
	zval _0, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_3, "str_repeat", NULL, 25, &_1, &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 2, 0);
	zephir_array_add_key_long(&_4, ZEPHIR_INTERNED(_zephir_interned[0], "y"), 1);
	zephir_array_add_key_long(&_4, ZEPHIR_INTERNED(_zephir_interned[1], "z"), 2);
	zephir_array_update_zval(&_0, &_3, &_4, PH_COPY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_static_property_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "key"), 156, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "y");
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "nextKey", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	zephir_memory_observe(&_7);
	_8 = zephir_fetch_static_property_write_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[1], &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	{ zval *zephir_unset_offsets[] = { &_5, &_6 }; zephir_array_unset_path(_8, 2, zephir_unset_offsets); }
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_static_property_cached(&_2, stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[2], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&_2);
}

PHP_METHOD(Stub_Issue609Lifetime, offsetInUnsetProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _0, _1, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_issue609lifetime_ce);
	if (zephir_has_constructor(&_0)) {
		zephir_constructor_start(&_0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0);
	}

	ZEPHIR_INIT_VAR(&_1);
	ZVAL_INTERNED_STR(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "w"));
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 154, &_1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "o");
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "replacedByObject", &_zephir_call_cache[1], &_0);
	zephir_check_call_status();
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 154, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch(&_4, &_3, &_2, PH_NOISY, "stub/issue609lifetime.zep", 856);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_unset_property_cached(&_4, ZEPHIR_INTERNED(_zephir_interned[2], "value"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER(getThis(), "items");
}

PHP_METHOD(Stub_Issue609Lifetime, replacedByObject)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *x, x_sub, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &x);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_issue609lifetime_ce);
	if (zephir_has_constructor(&_1)) {
		zephir_constructor_start(&_1);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1);
	}

	zephir_array_update_zval(&_0, x, &_1, PH_COPY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 154, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(x, 1, 0);
	RETURN_MM();
}

/**
 * Assigns, and allocates something else where the old value was.
 */
PHP_METHOD(Stub_Issue609Lifetime, swap)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_2 = NULL;
	zval *x_byref, x_byref_sub, x, old, _0, _1, _3, _4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_byref_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&old);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 1, 0, &x_byref);
	zephir_reference_bind(&x, x_byref);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "l");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&old, "str_repeat", &_2, 25, &_0, &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "new");
	zephir_reference_assign(&x, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "q");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_4, "str_repeat", &_2, 25, &_3, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&old);
}

PHP_METHOD(Stub_Issue609Lifetime, swapList)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x_byref, x_byref_sub, x, __$null, _0, _1, _2;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_byref_sub);
	ZVAL_UNDEF(&x);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 1, 0, &x_byref);
	zephir_reference_bind(&x, x_byref);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 3, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 4);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 5);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 6);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_CPY_WRT(&_0, &_1);
	zephir_reference_assign(&x, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 3, 0);
	zephir_array_fast_append(&_3, &__$null);
	zephir_array_fast_append(&_3, &__$null);
	zephir_array_fast_append(&_3, &__$null);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_LONG(2);
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedByConcat)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval a, _0, _1, _2, _4, _5, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_3 = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "l");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", &_3, 25, &_0, &_1);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_2, PH_COPY | PH_SEPARATE);
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch_key(&_4, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 896);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_5, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 896);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "m");
	ZVAL_LONG(&_1, 50);
	ZEPHIR_CALL_FUNCTION(&_6, "str_repeat", &_3, 25, &_0, &_1);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_5);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "assign", &_zephir_call_cache[0], &_5, &_6);
	zephir_release_temporaries(2, &_5, &_6);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CONCAT_VV(return_value, &_4, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedByComparison)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _5;
	zval a, _0, _1, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "l");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", NULL, 25, &_0, &_1);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_2, PH_COPY | PH_SEPARATE);
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	zephir_array_fetch_key(&_3, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 905);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_4, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 905);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "swap", &_zephir_call_cache[0], &_4);
	zephir_release_temporaries(1, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = ZEPHIR_IS_EQUAL(&_3, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_5);
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedBySwitch)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _6, _7, _9, _10;
	zval a, _0, _1, _2, _4, _5, _8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_3 = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_8);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "l");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", &_3, 25, &_0, &_1);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_2, PH_COPY | PH_SEPARATE);
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch_key(&_4, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 913);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_5, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 914);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_5);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "swap", &_zephir_call_cache[0], &_5);
	zephir_release_temporaries(1, &_5);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = ZEPHIR_IS_EQUAL(&_4, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_7 = _6;
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_7) { goto zephir_switch_0_clause_0; }
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "l");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_8, "str_repeat", &_3, 25, &_0, &_1);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_9 = ZEPHIR_IS_EQUAL(&_4, &_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_10 = _9;
	zephir_release_temporaries(1, &_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_10) { goto zephir_switch_0_clause_1; }
	goto zephir_switch_0_end;
	zephir_switch_0_clause_0: ;
		RETURN_MM_STRING("first");
	zephir_switch_0_clause_1: ;
		RETURN_MM_STRING("second");
	zephir_switch_0_end: ;

	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&a);
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedByOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zend_bool _7, _8;
	zval _0;
	zval a, _1, _2, _3, _4, _5, _6, _9, _10;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "l");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_3, "str_repeat", NULL, 25, &_1, &_2);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_0, &_3);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), &_0, PH_COPY | PH_SEPARATE);
	zephir_release_temporaries(3, &_0, &_3, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	zephir_memory_observe(&_5);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_5, &a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 929);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_array(&_0, 2, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "l");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_6, "str_repeat", NULL, 25, &_1, &_2);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_0, &_6);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_MAKE_WRITE_REF(&_5);
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "assign", &_zephir_call_cache[0], &_5, &_0);
	zephir_release_temporaries(4, &_5, &_0, &_6, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_7 = ZEPHIR_IS_STRING(&_3, "assigned");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_8 = _7;
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_8) {
		ZEPHIR_INIT_NVAR(&_4);
		ZVAL_LONG(&_4, 0);
	} else {
		ZEPHIR_INIT_NVAR(&_4);
		ZVAL_LONG(&_4, 1);
	}
	zephir_memory_observe(&_9);
	zephir_array_fetch_key(&_9, &a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), PH_NOISY, "stub/issue609lifetime.zep", 929);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_10);
	zephir_array_fetch(&_10, &_9, &_4, PH_NOISY, "stub/issue609lifetime.zep", 929);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_10);
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedByIsset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _5;
	zval _0;
	zval a, _1, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 3, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 3);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), &_0, PH_COPY | PH_SEPARATE);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_3, &a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 938);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "swapList", &_zephir_call_cache[0], &_3);
	zephir_release_temporaries(1, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch_key(&_4, &a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), 0, "stub/issue609lifetime.zep", 938);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_array_isset_value(&_4, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_5);
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedByFunction)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval a, _0, _1, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "l");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", NULL, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_2, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&_3);
	zephir_array_fetch_key(&_3, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 947);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_4, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 947);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "int");
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_FUNCTION(&_2, "settype", NULL, 50, &_4, &_0);
	zephir_reference_release(&_4);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VV(return_value, &_3, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedByConstructor)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _5;
	zval _0;
	zval a, _1, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_0, PH_COPY | PH_SEPARATE);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	zephir_array_fetch_key(&_2, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 956);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, stub_issue609holder_ce);
	zephir_constructor_start(&_1);
	zephir_memory_observe(&_4);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_4, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 956);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[0], &_4);
	zephir_release_temporaries(1, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_constructor_finish(&_1);
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "filled", &_zephir_call_cache[1], &_1);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = ZEPHIR_IS_EQUAL(&_2, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_5);
}

PHP_METHOD(Stub_Issue609Lifetime, filled)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *holder, holder_sub, _0, _1;

	ZVAL_UNDEF(&holder_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(holder, stub_issue609holder_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &holder);
	ZVAL_LONG(&_0, 2);
	ZEPHIR_CALL_METHOD_CACHED(NULL, holder, "add", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	zephir_create_array(return_value, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(return_value, &_1);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedByLocal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval a, v, r, other, _0, _1, _3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_2 = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&other);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "q");
	ZVAL_LONG(&_1, 39);
	ZEPHIR_CALL_FUNCTION(&other, "str_repeat", &_2, 25, &_0, &_1);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "l");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_3, "str_repeat", &_2, 25, &_0, &_1);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_3, PH_COPY | PH_SEPARATE);
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&v);
	zephir_array_fetch_key(&v, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 972);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&r);
	zephir_create_array(&r, 1, 0);
	zephir_memory_observe(&_4);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_4, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 973);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&r, &_4, SL("a"), 1);
	zephir_reference_release(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 5);
	zephir_array_update_long(&r, 0, &_0, PH_COPY | PH_SEPARATE ZEPHIR_DEBUG_PARAMS_DUMMY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZEPHIR_CONCAT_VS(&_5, &other, "q");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_5, PH_SEPARATE, "stub/issue609lifetime.zep", 975);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&v);
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedPropertyByLocal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval v, r, other, _0, _1, _3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_2 = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&other);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "q");
	ZVAL_LONG(&_1, 39);
	ZEPHIR_CALL_FUNCTION(&other, "str_repeat", &_2, 25, &_0, &_1);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "l");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_3, "str_repeat", &_2, 25, &_0, &_1);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&v);
	zephir_read_property_cached(&v, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&r);
	zephir_create_array(&r, 1, 0);
	zephir_memory_observe(&_4);
	zephir_property_reference_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&r, &_4, SL("a"), 1);
	zephir_reference_release(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 5);
	zephir_array_update_long(&r, 0, &_0, PH_COPY | PH_SEPARATE ZEPHIR_DEBUG_PARAMS_DUMMY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZEPHIR_CONCAT_VS(&_5, &other, "q");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_5, PH_SEPARATE, "stub/issue609lifetime.zep", 989);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&v);
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedFromLiteral)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval a, b, _0, _1, _2, _4, _5, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_3 = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "l");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_0, "str_repeat", &_3, 25, &_1, &_2);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_assign(&b, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	zephir_array_bind(&a, &b, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[0], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch_key(&_4, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1001);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "m");
	ZVAL_LONG(&_2, 50);
	ZEPHIR_CALL_FUNCTION(&_6, "str_repeat", &_3, 25, &_1, &_2);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "assign", &_zephir_call_cache[0], &b, &_6);
	zephir_release_temporaries(1, &_6);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CONCAT_VV(return_value, &_4, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedFromBinding)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval a, b, _0, _1, _2, _4, _5, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_3 = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);

	ZEPHIR_INIT_VAR(&a);
	array_init(&a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "l");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_0, "str_repeat", &_3, 25, &_1, &_2);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_assign(&b, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&a, &b, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[0], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch_key(&_4, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1011);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "m");
	ZVAL_LONG(&_2, 50);
	ZEPHIR_CALL_FUNCTION(&_6, "str_repeat", &_3, 25, &_1, &_2);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "assign", &_zephir_call_cache[0], &b, &_6);
	zephir_release_temporaries(1, &_6);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CONCAT_VV(return_value, &_4, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedFromCast)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zval _0, _8;
	zval a, r, _1, _2, _3, _5, *_6, _7, _9, _10;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_4 = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_8);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	zephir_memory_observe(&r);
	zephir_make_local_reference(&r);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "l");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_3, "str_repeat", &_4, 25, &_1, &_2);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_3, PH_COPY | PH_SEPARATE);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 154, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	_6 = zephir_fetch_property_dim_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 154, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_7);
	zephir_array_fetch_key(&_7, _6, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 1019);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&r, &_7);
	zephir_reference_release(&_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_5, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_7);
	zephir_read_property_cached(&_7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 154, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_get_arrval(&_8, &_7);
	ZEPHIR_CPY_WRT(&a, &_8);
	zephir_release_temporaries(1, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_9);
	zephir_array_fetch_key(&_9, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1022);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "m");
	ZVAL_LONG(&_2, 50);
	ZEPHIR_CALL_FUNCTION(&_10, "str_repeat", &_4, 25, &_1, &_2);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "assign", &_zephir_call_cache[0], &r, &_10);
	zephir_release_temporaries(1, &_10);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CONCAT_VV(return_value, &_9, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, borrowedFromParameter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a_param = NULL, *x_byref, x_byref_sub, x, _0, _1, _2, _3, _4;
	zval a;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&x_byref_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(a, a_param)
		Z_PARAM_ZVAL(x_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 2, 0, &a_param, &x_byref);
	zephir_get_arrval(&a, a_param);
	zephir_reference_bind(&x, x_byref);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1027);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "m");
	ZVAL_LONG(&_3, 50);
	ZEPHIR_CALL_FUNCTION(&_4, "str_repeat", NULL, 25, &_2, &_3);
	zephir_release_temporaries(1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "assign", &_zephir_call_cache[0], &x, &_4);
	zephir_release_temporaries(1, &_4);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CONCAT_VV(return_value, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * What is done with an element runs code that replaces the element.
 */
PHP_METHOD(Stub_Issue609Lifetime, borrowedWhileUsed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[18];
	zend_bool _6$$5, _8$$6, _9$$6, _16$$11;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *how = NULL;
	zval *fill, fill_sub, how_zv, __$null, a, x, _0, _1, _2$$3, _3$$4, _4$$5, _5$$5, _7$$6, _10$$9, _11$$9, _12$$10, _13$$10, _14$$11, _15$$11, _17$$12;

	ZVAL_UNDEF(&fill_sub);
	ZVAL_UNDEF(&how_zv);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_10$$9);
	ZVAL_UNDEF(&_11$$9);
	ZVAL_UNDEF(&_12$$10);
	ZVAL_UNDEF(&_13$$10);
	ZVAL_UNDEF(&_14$$11);
	ZVAL_UNDEF(&_15$$11);
	ZVAL_UNDEF(&_17$$12);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(fill)
		Z_PARAM_STR(how)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 18, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	fill = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&how_zv);
	ZVAL_STR_COPY(&how_zv, how);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_NULL(&_0);
	zephir_reference_assign(&x, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &__$null, PH_COPY | PH_SEPARATE);
	ZEPHIR_RESOLVE_ZVAL_FUNCTION(fill, NULL, 0);
	zephir_check_call_status();
	zephir_memory_observe(&_1);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_1, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 1038);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_1);
	ZEPHIR_CALL_ZVAL_FUNCTION(NULL, fill, NULL, 0, &_1);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_STRING(&how_zv, "method")) { goto zephir_switch_0_clause_0; }
	if (ZEPHIR_IS_STRING(&how_zv, "implode")) { goto zephir_switch_0_clause_1; }
	if (ZEPHIR_IS_STRING(&how_zv, "in_array")) { goto zephir_switch_0_clause_2; }
	if (ZEPHIR_IS_STRING(&how_zv, "switch")) { goto zephir_switch_0_clause_3; }
	if (ZEPHIR_IS_STRING(&how_zv, "offsetGet")) { goto zephir_switch_0_clause_4; }
	if (ZEPHIR_IS_STRING(&how_zv, "offsetUnset")) { goto zephir_switch_0_clause_5; }
	if (ZEPHIR_IS_STRING(&how_zv, "property")) { goto zephir_switch_0_clause_6; }
	if (ZEPHIR_IS_STRING(&how_zv, "reference")) { goto zephir_switch_0_clause_7; }
	goto zephir_switch_0_end;
	zephir_switch_0_clause_0: ;
		zephir_memory_observe(&_2$$3);
		zephir_array_fetch_key(&_2$$3, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1042);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(&_2$$3, "name", &_zephir_call_cache[0]);
		zephir_release_temporaries(1, &_2$$3);
		zephir_check_call_status();
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_1: ;
		zephir_memory_observe(&_3$$4);
		zephir_array_fetch_key(&_3$$4, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1044);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_fast_join_str(return_value, SL(","), &_3$$4);
		RETURN_MM();
	zephir_switch_0_clause_2: ;
		ZEPHIR_INIT_VAR(&_4$$5);
		ZVAL_INTERNED_STR(&_4$$5, ZEPHIR_INTERNED(_zephir_interned[1], "y"));
		zephir_memory_observe(&_5$$5);
		zephir_array_fetch_key(&_5$$5, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1046);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_6$$5 = zephir_fast_in_array(&_4$$5, &_5$$5);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM_BOOL(_6$$5);
	zephir_switch_0_clause_3: ;
		zephir_memory_observe(&_7$$6);
		zephir_array_fetch_key(&_7$$6, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1048);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_8$$6 = ZEPHIR_IS_STRING(&_7$$6, "x");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_8$$6) { goto zephir_switch_1_clause_0; }
		_9$$6 = ZEPHIR_IS_STRING(&_7$$6, "old");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_9$$6) { goto zephir_switch_1_clause_1; }
		goto zephir_switch_1_end;
		zephir_switch_1_clause_0: ;
			RETURN_MM_STRING("first");
		zephir_switch_1_clause_1: ;
			RETURN_MM_STRING("second");
		zephir_switch_1_end: ;

		zephir_release_temporaries(1, &_7$$6);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_0_end;
	zephir_switch_0_clause_4: ;
		zephir_memory_observe(&_10$$9);
		zephir_array_fetch_key(&_10$$9, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1056);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_11$$9);
		zephir_array_fetch_key(&_11$$9, &_10$$9, ZEPHIR_INTERNED(_zephir_interned[2], "q"), PH_NOISY, "stub/issue609lifetime.zep", 1056);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&_11$$9);
	zephir_switch_0_clause_5: ;
		ZEPHIR_INIT_VAR(&_12$$10);
		ZVAL_INTERNED_STR(&_12$$10, ZEPHIR_INTERNED(_zephir_interned[0], "k"));
		ZEPHIR_INIT_VAR(&_13$$10);
		ZVAL_INTERNED_STR(&_13$$10, ZEPHIR_INTERNED(_zephir_interned[2], "q"));
		{ zval *zephir_unset_offsets[] = { &_12$$10, &_13$$10 }; zephir_array_unset_path(&a, 2, zephir_unset_offsets); }
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_release_temporaries(2, &_12$$10, &_13$$10);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_0_end;
	zephir_switch_0_clause_6: ;
		zephir_memory_observe(&_14$$11);
		zephir_memory_observe(&_15$$11);
		zephir_array_fetch_key(&_15$$11, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), 0, "stub/issue609lifetime.zep", 1061);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_16$$11 = zephir_fetch_property_fast(&_14$$11, &_15$$11, ZEPHIR_INTERNED(_zephir_interned[2], "q"), PH_SILENT_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_reference_assign(&x, &_14$$11);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_release_temporaries(2, &_14$$11, &_15$$11);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_0_end;
	zephir_switch_0_clause_7: ;
		zephir_memory_observe(&_17$$12);
		ZEPHIR_OBSERVE_IF_UNDEF(&a);
		zephir_array_fetch_reference(&_17$$12, &a, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "k"), ZEPHIR_INTERNED(_zephir_interned[2], "q"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_MAKE_WRITE_REF(&_17$$12);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_reference_bind(&x, &_17$$12);
		zephir_reference_release(&_17$$12);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_release_temporaries(1, &_17$$12);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_0_end;
	zephir_switch_0_end: ;

	zephir_release_temporaries(5, &_3$$4, &_4$$5, &_5$$5, &_10$$9, &_11$$9);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&x));
	zephir_array_fast_append(return_value, &a);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, parameterWhileUsed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zend_bool _4$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *how = NULL;
	zval *a_param = NULL, how_zv, _0$$3, _1$$4, _2$$5, _3$$5, _5$$6, _6$$7, _7$$7, _8$$8, _9$$8;
	zval a;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&how_zv);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_5$$6);
	ZVAL_UNDEF(&_6$$7);
	ZVAL_UNDEF(&_7$$7);
	ZVAL_UNDEF(&_8$$8);
	ZVAL_UNDEF(&_9$$8);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(a, a_param)
		Z_PARAM_STR(how)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	a_param = ZEND_CALL_ARG(execute_data, 1);
	zephir_get_arrval(&a, a_param);
	zephir_memory_observe(&how_zv);
	ZVAL_STR_COPY(&how_zv, how);
	if (ZEPHIR_IS_STRING(&how_zv, "method")) { goto zephir_switch_0_clause_0; }
	if (ZEPHIR_IS_STRING(&how_zv, "implode")) { goto zephir_switch_0_clause_1; }
	if (ZEPHIR_IS_STRING(&how_zv, "in_array")) { goto zephir_switch_0_clause_2; }
	if (ZEPHIR_IS_STRING(&how_zv, "count")) { goto zephir_switch_0_clause_3; }
	if (ZEPHIR_IS_STRING(&how_zv, "offsetGet")) { goto zephir_switch_0_clause_4; }
	if (ZEPHIR_IS_STRING(&how_zv, "concat")) { goto zephir_switch_0_clause_5; }
	goto zephir_switch_0_end;
	zephir_switch_0_clause_0: ;
		zephir_memory_observe(&_0$$3);
		zephir_array_fetch_key(&_0$$3, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1075);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0$$3, "name", &_zephir_call_cache[0]);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_1: ;
		zephir_memory_observe(&_1$$4);
		zephir_array_fetch_key(&_1$$4, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1077);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_fast_join_str(return_value, SL(","), &_1$$4);
		RETURN_MM();
	zephir_switch_0_clause_2: ;
		ZEPHIR_INIT_VAR(&_2$$5);
		ZVAL_INTERNED_STR(&_2$$5, ZEPHIR_INTERNED(_zephir_interned[1], "y"));
		zephir_memory_observe(&_3$$5);
		zephir_array_fetch_key(&_3$$5, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1079);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4$$5 = zephir_fast_in_array(&_2$$5, &_3$$5);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM_BOOL(_4$$5);
	zephir_switch_0_clause_3: ;
		zephir_memory_observe(&_5$$6);
		zephir_array_fetch_key(&_5$$6, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1081);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM_LONG(zephir_fast_count_int(&_5$$6));
	zephir_switch_0_clause_4: ;
		zephir_memory_observe(&_6$$7);
		zephir_array_fetch_key(&_6$$7, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1083);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_7$$7);
		zephir_array_fetch_key(&_7$$7, &_6$$7, ZEPHIR_INTERNED(_zephir_interned[2], "q"), PH_NOISY, "stub/issue609lifetime.zep", 1083);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&_7$$7);
	zephir_switch_0_clause_5: ;
		zephir_memory_observe(&_8$$8);
		zephir_array_fetch_key(&_8$$8, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1085);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_9$$8);
		zephir_array_fetch_key(&_9$$8, &a, ZEPHIR_INTERNED(_zephir_interned[3], "other"), PH_NOISY, "stub/issue609lifetime.zep", 1085);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CONCAT_VV(return_value, &_8$$8, &_9$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_end: ;

	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue609Lifetime, castWhileUsed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *x, x_sub, a, _0, _2;

	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &x);
	ZEPHIR_CPY_WRT(&_0, x);
	zephir_get_arrval(&_1, &_0);
	ZEPHIR_CPY_WRT(&a, &_1);
	zephir_memory_observe(&_2);
	zephir_array_fetch_key(&_2, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609lifetime.zep", 1095);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_2, "name", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, boundWhileUsed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fill, fill_sub, x, _0, _1, *_2, _3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fill_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fill)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 1, 0, &fill);
	ZEPHIR_RESOLVE_ZVAL_FUNCTION(fill, NULL, 0);
	zephir_check_call_status();
	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_CALL_ZVAL_FUNCTION(NULL, fill, NULL, 0, &_0);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	_2 = zephir_fetch_property_dim_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	zephir_array_fetch_key(&_3, _2, ZEPHIR_INTERNED(_zephir_interned[1], "q"), PH_NOISY | PH_WRITE, "stub/issue609lifetime.zep", 1103);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&x, &_3);
	zephir_reference_release(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&x));
	ZEPHIR_OBS_NVAR(&_3);
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_3);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, unsetWhileUsed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fill, fill_sub, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fill_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fill)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &fill);
	ZEPHIR_RESOLVE_ZVAL_FUNCTION(fill, NULL, 0);
	zephir_check_call_status();
	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_CALL_ZVAL_FUNCTION(NULL, fill, NULL, 0, &_0);
	zephir_release_temporaries(1, &_0);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_INTERNED_STR(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "q"));
	zephir_unset_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 153, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER(getThis(), "value");
}

PHP_METHOD(Stub_Issue609Lifetime, referenced)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 154);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_return_reference(return_value, &_0);
	zephir_reference_release(&_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, callsBack)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval _0, _2;
	zval x, y, _1, _3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&y);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	zephir_array_fast_append(&_0, this_ptr);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "referenced");
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_VAR(&x);
	ZEPHIR_CALL_USER_FUNC(&x, &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 5);
	zephir_array_append(&x, &_1, PH_SEPARATE, "stub/issue609lifetime.zep", 1126);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 2, 0);
	zephir_array_fast_append(&_2, this_ptr);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "referenced");
	zephir_array_fast_append(&_2, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	array_init(&_1);
	ZEPHIR_INIT_VAR(&y);
	ZEPHIR_CALL_USER_FUNC_ARRAY(&y, &_2, &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_LONG(&_3, 6);
	zephir_array_append(&y, &_3, PH_SEPARATE, "stub/issue609lifetime.zep", 1128);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_4, 7);
	ZEPHIR_OBSERVE_IF_UNDEF(&y);
	ZEPHIR_MAKE_REF(&y);
	ZEPHIR_CALL_FUNCTION(NULL, "array_push", NULL, 49, &y, &_4);
	ZEPHIR_UNREF(&y);
	zephir_check_call_status();
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, &x);
	zephir_array_fast_append(return_value, &y);
	zephir_memory_observe(&_5);
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 154, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_5);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Lifetime, callsBackByReference)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _1;
	zval x, _0, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 2, 0);
	zephir_array_fast_append(&_1, this_ptr);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "referenced");
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_CALL_USER_FUNC(&_0, &_1);
	zephir_release_temporaries(2, &_1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind_result(&x, &_0);
	zephir_reference_release(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 5);
	zephir_reference_assign(&x, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&x));
	zephir_memory_observe(&_3);
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 154, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_3);
	RETURN_MM();
}

void zephir_init_static_properties_Stub_Issue609Lifetime()
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _2;
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
		ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_array_fast_append(&_1, &_2);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 2);
	zephir_array_fast_append(&_1, &_2);
	zephir_array_fast_append(&_0, &_1);
	zephir_update_static_property_cached(stub_issue609lifetime_ce, stub_issue609lifetime_ce, SL("shared"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

