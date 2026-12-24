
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
#include "kernel/operators.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/array.h"


/**
 * `!` and every conversion to bool follow PHP's truthiness for each Zephir
 * type: a string is false when it is "" or "0", an array when it is empty,
 * a double when it is 0.0, and a NAN double warns in PHP 8.5 and later.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1634
 */
ZEPHIR_INIT_CLASS(Stub_Issue1634)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue1634, stub, issue1634, stub_issue1634_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue1634, notString)
{
	zval s_zv;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&s_zv, s);
	RETURN_BOOL(!zephir_is_true(&s_zv));
}

PHP_METHOD(Stub_Issue1634, notNotString)
{
	zend_bool b;
	zval s_zv;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&s_zv, s);
	b = !(!zephir_is_true(&s_zv));
	RETURN_BOOL(b);
}

PHP_METHOD(Stub_Issue1634, notOptionalString)
{
	zval s_zv;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(s)
	ZEND_PARSE_PARAMETERS_END();
	if (!s) {
		ZVAL_NULL(&s_zv);
	} else {
		ZVAL_STR(&s_zv, s);
	}
	RETURN_BOOL(!zephir_is_true(&s_zv));
}

PHP_METHOD(Stub_Issue1634, notStringLocal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval s, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZVAL_UNDEF(&s);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &v);
	zephir_cast_to_string(&_0, v);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&s, &_0);
	RETURN_MM_BOOL(!zephir_is_true(&s));
}

PHP_METHOD(Stub_Issue1634, notStringOrNull)
{
	zend_bool _0;
	zval s_zv;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&s_zv, s);
	_0 = !zephir_is_true(&s_zv);
	if (!(_0)) {
		_0 = Z_TYPE_P(&s_zv) == IS_NULL;
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue1634, notStringAnd)
{
	zend_bool _0;
	zval s_zv, *v, v_sub;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&v_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(s)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	v = ZEND_CALL_ARG(execute_data, 2);
	ZVAL_STR(&s_zv, s);
	_0 = !zephir_is_true(&s_zv);
	if (_0) {
		_0 = zephir_is_true(v);
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue1634, notArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_param = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(a, a_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &a_param);
	zephir_get_arrval(&a, a_param);
	RETURN_MM_BOOL(!zephir_is_true(&a));
}

PHP_METHOD(Stub_Issue1634, notNotArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_param = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(a, a_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &a_param);
	zephir_get_arrval(&a, a_param);
	RETURN_MM_BOOL(!(!zephir_is_true(&a)));
}

PHP_METHOD(Stub_Issue1634, ifArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_param = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(a, a_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &a_param);
	zephir_get_arrval(&a, a_param);
	if (zephir_is_true(&a)) {
		RETURN_MM_BOOL(1);
	}
	RETURN_MM_BOOL(0);
}

PHP_METHOD(Stub_Issue1634, ifNotArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_param = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(a, a_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &a_param);
	zephir_get_arrval(&a, a_param);
	if (!(zephir_is_true(&a))) {
		RETURN_MM_BOOL(1);
	}
	RETURN_MM_BOOL(0);
}

PHP_METHOD(Stub_Issue1634, notDouble)
{
	zval *d_param = NULL;
	double d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(d)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &d_param);
	RETURN_BOOL(!zephir_is_true_double(d));
}

PHP_METHOD(Stub_Issue1634, notUlong)
{
	zval *u_param = NULL;
	zend_ulong u;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(u)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &u_param);
	RETURN_BOOL(!u);
}

PHP_METHOD(Stub_Issue1634, notChar)
{
	char c = 0;
	zval *i_param = NULL;
	zend_long i;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(i)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &i_param);
	c = (char) i;
	RETURN_BOOL(!c);
}

PHP_METHOD(Stub_Issue1634, notUchar)
{
	unsigned char c = 0;
	zval *i_param = NULL;
	zend_long i;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(i)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &i_param);
	c = (unsigned char) i;
	RETURN_BOOL(!c);
}

PHP_METHOD(Stub_Issue1634, notLiterals)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _2;
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	zephir_create_array(return_value, 10, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_BOOL(&_0, 1);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "empty"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 1);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "zero"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 0);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "abc"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 1);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "escapedZero"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 1);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[4], "zeroDouble"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 0);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "double"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, !('a'));
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[6], "char"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 1);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[7], "null"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	array_init(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_BOOL(&_1, !zephir_is_true(&_0));
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[8], "emptyArray"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_2, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, !zephir_is_true(&_2));
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[9], "array"), &_1, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1634, boolFromStringLiterals)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zend_bool isEmpty = 0, zero = 0, abc = 0, escapedZero = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	isEmpty = 0;
	zero = 0;
	abc = 1;
	escapedZero = 0;
	zephir_create_array(return_value, 4, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_BOOL(&_0, isEmpty);
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, zero);
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, abc);
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, escapedZero);
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1634, boolFromEmptyArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zend_bool b;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	b = zephir_is_true(&_0);
	RETURN_MM_BOOL(b);
}

PHP_METHOD(Stub_Issue1634, boolFromArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _1;
	zval _0;
	zend_bool b;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	b = zephir_is_true(&_0);
	RETURN_MM_BOOL(b);
}

PHP_METHOD(Stub_Issue1634, ifDouble)
{
	zval *d_param = NULL;
	double d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(d)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &d_param);
	if (zephir_is_true_double(d)) {
		RETURN_BOOL(1);
	}
	RETURN_BOOL(0);
}

PHP_METHOD(Stub_Issue1634, boolFromDouble)
{
	zend_bool b = 0;
	zval *d_param = NULL;
	double d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(d)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &d_param);
	b = zephir_is_true_double(d);
	RETURN_BOOL(b);
}

PHP_METHOD(Stub_Issue1634, castDouble)
{
	zval *d_param = NULL;
	double d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(d)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &d_param);
	RETURN_BOOL(zephir_is_true_double(d));
}

PHP_METHOD(Stub_Issue1634, ternaryDouble)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *d_param = NULL, _0;
	double d;

	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(d)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &d_param);
	ZEPHIR_INIT_VAR(&_0);
	if (zephir_is_true_double(d)) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_BOOL(&_0, 1);
	} else {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_BOOL(&_0, 0);
	}
	RETURN_CCTOR(&_0);
}

