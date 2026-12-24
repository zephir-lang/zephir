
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
#include "kernel/array.h"
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/operators.h"
#include "kernel/reference.h"
#include "kernel/fcall.h"
#include "kernel/main.h"


/**
 * Literal array keys and names, made once for the process. Each method is
 * compared with the same PHP code: a numeric literal key is an integer key,
 * an ArrayAccess object gets the string, and every container keeps PHP's
 * diagnostics. A key or name has to outlive the request that made it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
ZEPHIR_INIT_CLASS(Stub_Issue2794)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2794, stub, issue2794, stub_issue2794_method_entry, 0);

	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(stub_issue2794_ce, SL("items"), &_zc0, ZEND_ACC_PUBLIC);
	}

	zend_declare_property_string(stub_issue2794_ce, SL("text"), "", ZEND_ACC_PUBLIC);
	zend_declare_property_null(stub_issue2794_ce, SL("sitems"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	zend_declare_property_string(stub_issue2794_ce, SL("stext"), "", ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue2794, literalKeys)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zend_string *_zephir_interned[8];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_create_array(return_value, 8, 0);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "3"), v, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "-5"), v, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "03"), v, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "-0"), v, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[4], " 3"), v, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "9223372036854775808"), v, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[6], ""), v, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[7], "k"), v, PH_COPY | PH_SEPARATE);
	return;
}

PHP_METHOD(Stub_Issue2794, literalScalars)
{

	ZEND_TLS zend_string *_zephir_interned[5];
	zephir_create_array(return_value, 5, 0);
	zephir_array_add_key_long(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "3"), 1);
	zephir_array_add_key_double(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "-5"), 2.5);
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "03"), SL("s"));
	zephir_array_add_key_long(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "k"), 4);
	zephir_array_add_key_long(return_value, ZEPHIR_INTERNED(_zephir_interned[4], ""), 5);
	return;
}

PHP_METHOD(Stub_Issue2794, updateKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *v, v_sub;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &a, &v);
	ZEPHIR_SEPARATE_PARAM(a);
	zephir_array_update_key(a, ZEPHIR_INTERNED(_zephir_interned[0], "3"), v, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(a, ZEPHIR_INTERNED(_zephir_interned[1], "03"), v, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(a, ZEPHIR_INTERNED(_zephir_interned[2], "k"), v, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(a, ZEPHIR_INTERNED(_zephir_interned[3], ""), v, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, readThree)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "3"), PH_NOISY, "stub/issue2794.zep", 43);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue2794, readKey)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2794.zep", 48);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue2794, issetKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _0, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	zephir_create_array(return_value, 4, 0);
	_0 = zephir_array_isset_value_key(a, ZEPHIR_INTERNED(_zephir_interned[0], "3"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_BOOL(&_1, _0);
	zephir_array_fast_append(return_value, &_1);
	_2 = zephir_array_isset_value_key(a, ZEPHIR_INTERNED(_zephir_interned[1], "03"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _2);
	zephir_array_fast_append(return_value, &_1);
	_3 = zephir_array_isset_value_key(a, ZEPHIR_INTERNED(_zephir_interned[2], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _3);
	zephir_array_fast_append(return_value, &_1);
	_4 = zephir_array_isset_value_key(a, ZEPHIR_INTERNED(_zephir_interned[3], "missing"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _4);
	zephir_array_fast_append(return_value, &_1);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, fetchKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool f1 = 0, f2 = 0, f3 = 0, _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, three, key, missing, _3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&three);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&missing);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&three);
	ZVAL_NULL(&three);
	ZEPHIR_INIT_VAR(&key);
	ZVAL_NULL(&key);
	ZEPHIR_INIT_VAR(&missing);
	ZVAL_NULL(&missing);
	ZEPHIR_OBS_NVAR(&three);
	_0 = zephir_array_isset_key_fetch(&three, a, ZEPHIR_INTERNED(_zephir_interned[0], "3"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	f1 = _0;
	ZEPHIR_OBS_NVAR(&key);
	_1 = zephir_array_isset_key_fetch(&key, a, ZEPHIR_INTERNED(_zephir_interned[1], "k"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	f2 = _1;
	ZEPHIR_OBS_NVAR(&missing);
	_2 = zephir_array_isset_key_fetch(&missing, a, ZEPHIR_INTERNED(_zephir_interned[2], "missing"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	f3 = _2;
	zephir_create_array(return_value, 6, 0);
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_BOOL(&_3, f1);
	zephir_array_fast_append(return_value, &_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_BOOL(&_3, f2);
	zephir_array_fast_append(return_value, &_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_BOOL(&_3, f3);
	zephir_array_fast_append(return_value, &_3);
	zephir_array_fast_append(return_value, &three);
	zephir_array_fast_append(return_value, &key);
	zephir_array_fast_append(return_value, &missing);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, emptyKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _0, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	zephir_create_array(return_value, 3, 0);
	_0 = zephir_isempty_dim_key(a, ZEPHIR_INTERNED(_zephir_interned[0], "3"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_BOOL(&_1, _0);
	zephir_array_fast_append(return_value, &_1);
	_2 = zephir_isempty_dim_key(a, ZEPHIR_INTERNED(_zephir_interned[1], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _2);
	zephir_array_fast_append(return_value, &_1);
	_3 = zephir_isempty_dim_key(a, ZEPHIR_INTERNED(_zephir_interned[2], "missing"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _3);
	zephir_array_fast_append(return_value, &_1);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, unsetKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_SEPARATE_PARAM(a);
	zephir_array_unset_key(a, ZEPHIR_INTERNED(_zephir_interned[0], "3"), PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_unset_key(a, ZEPHIR_INTERNED(_zephir_interned[1], "k"), PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, unsetPath)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0, _1, _2, _3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_SEPARATE_PARAM(a);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_INTERNED_STR(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "x"));
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_INTERNED_STR(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "k"));
	{ zval *zephir_unset_offsets[] = { &_0, &_1 }; zephir_array_unset_path(a, 2, zephir_unset_offsets); }
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_INTERNED_STR(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "x"));
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_INTERNED_STR(&_3, ZEPHIR_INTERNED(_zephir_interned[2], "3"));
	{ zval *zephir_unset_offsets[] = { &_2, &_3 }; zephir_array_unset_path(a, 2, zephir_unset_offsets); }
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, multiKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *v, v_sub;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &a, &v);
	ZEPHIR_SEPARATE_PARAM(a);
	zephir_array_update_multi(a, v, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "x"), ZEPHIR_INTERNED(_zephir_interned[1], "3"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_multi(a, v, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[2], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_multi(a, v, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "3"), ZEPHIR_INTERNED(_zephir_interned[2], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, copyThenWrite)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, b, c, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_CPY_WRT(&b, a);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "v");
	zephir_array_update_key(&b, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_0, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&c, &b);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "w");
	zephir_array_update_multi(&c, &_1, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "x"), ZEPHIR_INTERNED(_zephir_interned[2], "3"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, a);
	zephir_array_fast_append(return_value, &b);
	zephir_array_fast_append(return_value, &c);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, assignOpKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_SEPARATE_PARAM(a);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_array_assign_op(a, &_0, add_function, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[0], "3"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "z");
	zephir_array_assign_op(a, &_0, concat_function, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[1], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, byRefCreate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_2 = NULL;
	zval *a, a_sub, _0, _1, _3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "m"), PH_NOISY | PH_WRITE, "stub/issue2794.zep", 120);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "x=1");
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_CALL_FUNCTION(NULL, "parse_str", &_2, 53, &_1, &_0);
	zephir_reference_release(&_0);
	zephir_check_call_status();
	zephir_memory_observe(&_3);
	zephir_array_fetch_key(&_3, a, ZEPHIR_INTERNED(_zephir_interned[1], "3"), PH_NOISY | PH_WRITE, "stub/issue2794.zep", 121);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "y=2");
	ZEPHIR_MAKE_WRITE_REF(&_3);
	ZEPHIR_CALL_FUNCTION(NULL, "parse_str", &_2, 53, &_1, &_3);
	zephir_reference_release(&_3);
	zephir_check_call_status();
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, keyExists)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _1, _3, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0, _2, _4, _6;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	zephir_create_array(return_value, 3, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_INTERNED_STR(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "3"));
	_1 = zephir_array_key_exists(a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_BOOL(&_2, _1);
	zephir_array_fast_append(return_value, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_INTERNED_STR(&_2, ZEPHIR_INTERNED(_zephir_interned[1], "k"));
	_3 = zephir_array_key_exists(a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_BOOL(&_4, _3);
	zephir_array_fast_append(return_value, &_4);
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_INTERNED_STR(&_4, ZEPHIR_INTERNED(_zephir_interned[2], "missing"));
	_5 = zephir_array_key_exists(a, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_6);
	ZVAL_BOOL(&_6, _5);
	zephir_array_fast_append(return_value, &_6);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, propertyKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *v, v_sub, _0, _1, _2, _3, _4, *_5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&v_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &v);
	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 120, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_INTERNED_STR(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "k"));
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 120, &_1, v);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_INTERNED_STR(&_2, ZEPHIR_INTERNED(_zephir_interned[2], "3"));
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 120, &_2, v);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 120, v);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_array_multi_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 120, v, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[3], "x"), ZEPHIR_INTERNED(_zephir_interned[4], "y"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_array_multi_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 120, v, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[3], "x"), ZEPHIR_INTERNED(_zephir_interned[2], "3"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "z");
	zephir_memory_observe(&_4);
	_5 = zephir_fetch_property_rw_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 120, &_4);
	zephir_array_assign_op(_5, &_3, concat_function, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[1], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_INTERNED_STR(&_3, ZEPHIR_INTERNED(_zephir_interned[2], "3"));
	zephir_unset_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 120, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER_TYPED(getThis(), "items", IS_ARRAY);
}

PHP_METHOD(Stub_Issue2794, staticPropertyKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *v, v_sub, _0, _1;

	ZVAL_UNDEF(&v_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[6];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &v);
	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_static_property_cached(stub_issue2794_ce, stub_issue2794_ce, SL("sitems"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_static_property_array_multi_cached(stub_issue2794_ce, stub_issue2794_ce, SL("sitems"), &_zephir_sprop_cache[1], v, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[0], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_static_property_array_multi_cached(stub_issue2794_ce, stub_issue2794_ce, SL("sitems"), &_zephir_sprop_cache[2], v, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[1], "3"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_static_property_array_multi_cached(stub_issue2794_ce, stub_issue2794_ce, SL("sitems"), &_zephir_sprop_cache[3], v, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[2], "x"), ZEPHIR_INTERNED(_zephir_interned[1], "3"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_static_property_array_multi_cached(stub_issue2794_ce, stub_issue2794_ce, SL("sitems"), &_zephir_sprop_cache[4], v, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[2], "x"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_static_property_cached(&_1, stub_issue2794_ce, stub_issue2794_ce, SL("sitems"), &_zephir_sprop_cache[5], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&_1);
}

PHP_METHOD(Stub_Issue2794, superglobals)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *v, v_sub, _GET, _SERVER, _0, _2;

	ZVAL_UNDEF(&v_sub);
	ZVAL_UNDEF(&_GET);
	ZVAL_UNDEF(&_SERVER);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_get_global_fast(&_SERVER, ZEPHIR_INTERNED(_zephir_interned[3], "_SERVER"));
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[0], "_GET"));
	zephir_fetch_params(1, 1, 0, &v);
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[0], "_GET"));
	zephir_array_update_key(&_GET, ZEPHIR_INTERNED(_zephir_interned[1], "issue2794"), v, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &_GET, ZEPHIR_INTERNED(_zephir_interned[1], "issue2794"), PH_NOISY, "stub/issue2794.zep", 160);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	_1 = zephir_array_isset_value_key(&_GET, ZEPHIR_INTERNED(_zephir_interned[1], "issue2794"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_BOOL(&_2, _1);
	zephir_array_fast_append(return_value, &_2);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, &_SERVER, ZEPHIR_INTERNED(_zephir_interned[2], "REQUEST_METHOD"), PH_NOISY, "stub/issue2794.zep", 160);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, namedArguments)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval matches, _0, _1, _2, _3, _4, _5, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&matches);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&matches);
	ZVAL_NULL(&matches);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "/b(c)/");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "abcd");
	ZEPHIR_OBSERVE_IF_UNDEF(&matches);
	ZEPHIR_MAKE_REF(&matches);
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 3, 0);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "pattern"), &_0, PH_COPY);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[1], "subject"), &_1, PH_COPY);
	Z_TRY_ADDREF_P(&matches); zend_hash_update(Z_ARRVAL_P(&_2), ZEPHIR_INTERNED(_zephir_interned[2], "matches"), &matches);
	ZEPHIR_CALL_FUNCTION_NAMED(NULL, "preg_match", Z_ARRVAL_P(&_2));
	ZEPHIR_INIT_NVAR(&_2);
	ZEPHIR_UNREF(&matches);
	zephir_check_call_status();
	zephir_create_array(return_value, 3, 0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "a");
	ZVAL_LONG(&_3, 3);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "-");
	ZEPHIR_INIT_NVAR(&_2);
	zephir_create_array(&_2, 3, 0);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[3], "string"), &_0, PH_COPY);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[4], "length"), &_3, PH_COPY);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[5], "pad_string"), &_1, PH_COPY);
	ZEPHIR_CALL_FUNCTION_NAMED(&_4, "str_pad", Z_ARRVAL_P(&_2));
	ZEPHIR_INIT_NVAR(&_2);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_4);
	zephir_array_fast_append(return_value, &matches);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "str_pad");
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "b");
	ZVAL_LONG(&_3, 3);
	ZVAL_LONG(&_5, 0);
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 3, 0);
	zephir_array_fast_append(&_6, &_2);
	zephir_array_update_key(&_6, ZEPHIR_INTERNED(_zephir_interned[4], "length"), &_3, PH_COPY);
	zephir_array_update_key(&_6, ZEPHIR_INTERNED(_zephir_interned[6], "pad_type"), &_5, PH_COPY);
	ZEPHIR_CALL_USER_FUNC_ARGS(&_0, &_1, &_6);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, buildLiteral)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *i_param = NULL, _0;
	zend_long i;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(i)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &i_param);
	zephir_create_array(return_value, 3, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, i);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "alpha"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, i);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "beta"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, i);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "gamma"), &_0, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794, buildUpdate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *i_param = NULL, r, _0, _1, _2;
	zend_long i;

	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(i)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &i_param);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, i);
	zephir_array_update_key(&r, ZEPHIR_INTERNED(_zephir_interned[0], "alpha"), &_0, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, i);
	zephir_array_update_key(&r, ZEPHIR_INTERNED(_zephir_interned[1], "beta"), &_1, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, i);
	zephir_array_update_key(&r, ZEPHIR_INTERNED(_zephir_interned[2], "gamma"), &_2, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

void zephir_init_static_properties_Stub_Issue2794()
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
		ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_static_property_cached(stub_issue2794_ce, stub_issue2794_ce, SL("sitems"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

