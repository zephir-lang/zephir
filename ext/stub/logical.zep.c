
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
#include "kernel/array.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/string.h"


/**
 * Arithmetic operations
 */
ZEPHIR_INIT_CLASS(Stub_Logical)
{
	ZEPHIR_REGISTER_CLASS(Stub, Logical, stub, logical, stub_logical_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Logical, testAnd1)
{
	zend_bool _0;
	_0 = ((0) ? 1 : 0);
	if (_0) {
		_0 = ((0) ? 1 : 0);
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Logical, testAnd2)
{
	zend_bool _0;
	_0 = ((0) ? 1 : 0);
	if (_0) {
		_0 = ((1.5 != 0.0) ? 1 : 0);
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Logical, testAnd3)
{
	zend_bool _0, _1;
	_0 = ((0) ? 1 : 0);
	if (_0) {
		_0 = ((1.5 != 0.0) ? 1 : 0);
	}
	_1 = _0;
	if (_1) {
		_1 = (('A') ? 1 : 0);
	}
	RETURN_BOOL(_1);
}

PHP_METHOD(Stub_Logical, testAnd4)
{
	zend_bool _0, _1;
	_0 = ((1) ? 1 : 0);
	if (_0) {
		_0 = ((0) ? 1 : 0);
	}
	_1 = _0;
	if (_1) {
		_1 = 0;
	}
	RETURN_BOOL(_1);
}

PHP_METHOD(Stub_Logical, testAnd9)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long b;
	zval *a, a_sub, *b_param = NULL, _2$$3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_2$$3);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_LONG(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b_param);
	_0 = Z_TYPE_P(a) == IS_ARRAY;
	if (_0) {
		_1 = zephir_array_isset_value_long(a, b);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_0 = _1;
	}
	if (_0) {
		zephir_memory_observe(&_2$$3);
		zephir_array_fetch_long(&_2$$3, a, b, PH_NOISY, "stub/logical.zep", 35);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&_2$$3);
	}
	RETURN_MM_NULL();
}

PHP_METHOD(Stub_Logical, testOr1)
{
	zend_bool _0;
	_0 = ((0) ? 1 : 0);
	if (!(_0)) {
		_0 = ((1) ? 1 : 0);
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Logical, testOr2)
{
	zend_bool _0;
	_0 = ((0) ? 1 : 0);
	if (!(_0)) {
		_0 = 1;
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Logical, testMixed1)
{
	zend_bool _0, _1;
	zend_long first = 0, second = 0;
	first = 0;
	second = 1;
	_0 = ((first) ? 1 : 0);
	if (_0) {
		_0 = ((second) ? 1 : 0);
	}
	_1 = _0;
	if (!(_1)) {
		_1 = ((second) ? 1 : 0);
	}
	if (_1) {
		php_printf("%s", "ok");
	} else {
		php_printf("%s", "wrong");
	}
}

PHP_METHOD(Stub_Logical, testMixed2)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *match, match_sub, *minLength, minLength_sub, _2;

	ZVAL_UNDEF(&match_sub);
	ZVAL_UNDEF(&minLength_sub);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(match)
		Z_PARAM_ZVAL(minLength)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &match, &minLength);
	_0 = (Z_TYPE_P(match) == IS_ARRAY);
	if (_0) {
		_0 = zephir_fast_count_int(match) == 2;
	}
	_1 = _0;
	if (_1) {
		zephir_memory_observe(&_2);
		zephir_array_fetch_long(&_2, match, 0, PH_NOISY, "stub/logical.zep", 65);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_1 = ZEPHIR_LE_LONG(minLength, zephir_fast_strlen_ev(&_2));
	}
	if (_1) {
		RETURN_MM_BOOL(1);
	}
	RETURN_MM_BOOL(0);
}

PHP_METHOD(Stub_Logical, testMixed3)
{
	zend_bool a = 0, b = 0, _0, _1, _2, _3;
	_0 = ((0) ? 1 : 0);
	if (_0) {
		_0 = ((1) ? 1 : 0);
	}
	_1 = _0;
	if (!(_1)) {
		_1 = ((1) ? 1 : 0);
	}
	a = _1;
	_2 = ((0) ? 1 : 0);
	if (_2) {
		_2 = ((1) ? 1 : 0);
	}
	_3 = _2;
	if (!(_3)) {
		_3 = ((1) ? 1 : 0);
	}
	b = _3;
	RETURN_BOOL(a == b);
}

PHP_METHOD(Stub_Logical, testMixed4)
{
	zval *a_param = NULL, *b_param = NULL;
	zend_bool a, b, _0, _1, _2;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_BOOL(a)
		Z_PARAM_BOOL(b)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &a_param, &b_param);
	_0 = !a;
	if (_0) {
		_0 = !b;
	}
	_1 = _0;
	if (!(_1)) {
		_2 = a;
		if (_2) {
			_2 = b;
		}
		_1 = _2;
	}
	RETURN_BOOL(_1);
}

