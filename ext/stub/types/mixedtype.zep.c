
#ifdef HAVE_CONFIG_H
#include "../../ext_config.h"
#endif

#include <php.h>
#include "../../php_ext.h"
#include "../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/operators.h"


ZEPHIR_INIT_CLASS(Stub_Types_MixedType)
{
	ZEPHIR_REGISTER_CLASS(Stub\\Types, MixedType, stub, types_mixedtype, stub_types_mixedtype_method_entry, 0);

	return SUCCESS;
}

/**
 * Mixed only as return type methods
 */
PHP_METHOD(Stub_Types_MixedType, returnMixedObject)
{

	object_init(return_value);
	return;
}

PHP_METHOD(Stub_Types_MixedType, returnMixedArray)
{

	array_init(return_value);
	return;
}

PHP_METHOD(Stub_Types_MixedType, returnMixedString)
{

	RETURN_STRING("mixed string");
}

PHP_METHOD(Stub_Types_MixedType, returnMixedInt)
{

	RETURN_LONG(1);
}

PHP_METHOD(Stub_Types_MixedType, returnMixedFloat)
{

	RETURN_DOUBLE(3.14);
}

PHP_METHOD(Stub_Types_MixedType, returnMixedBool)
{

	RETURN_BOOL(1);
}

PHP_METHOD(Stub_Types_MixedType, returnMixedNull)
{

	RETURN_NULL();
}

PHP_METHOD(Stub_Types_MixedType, returnMixed74)
{
	zval *diff_param = NULL;
	zend_bool diff = 0;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(diff)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(0, 1, &diff_param);
	if (diff) {
		RETURN_STRING("string");
	}
	object_init(return_value);
	return;
}

PHP_METHOD(Stub_Types_MixedType, returnMultiButAlwaysMixed)
{

	RETURN_STRING("ZEND_BEGIN_ARG_INFO_EX");
}

/**
 * Mixed only as parameter in method
 */
PHP_METHOD(Stub_Types_MixedType, paramMixed)
{
	zval *val, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &val);
	RETVAL_ZVAL(val, 1, 0);
	return;
}

PHP_METHOD(Stub_Types_MixedType, paramMixedTwo)
{
	zval *val1, val1_sub, *val2, val2_sub;

	ZVAL_UNDEF(&val1_sub);
	ZVAL_UNDEF(&val2_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(val1)
		Z_PARAM_ZVAL(val2)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &val1, &val2);
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, val1);
	zephir_array_fast_append(return_value, val2);
	return;
}

PHP_METHOD(Stub_Types_MixedType, paramMixedWithMulti)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *stringVal = NULL;
	zval *intVal_param = NULL, stringVal_zv, *mixedVal, mixedVal_sub, _0;
	zend_long intVal;

	ZVAL_UNDEF(&stringVal_zv);
	ZVAL_UNDEF(&mixedVal_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(intVal)
		Z_PARAM_STR(stringVal)
		Z_PARAM_ZVAL(mixedVal)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	intVal_param = ZEND_CALL_ARG(execute_data, 1);
	mixedVal = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&stringVal_zv);
	ZVAL_STR_COPY(&stringVal_zv, stringVal);
	zephir_create_array(return_value, 3, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, intVal);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, &stringVal_zv);
	zephir_array_fast_append(return_value, mixedVal);
	RETURN_MM();
}

/**
 * Mixed as as parameter and return type in method
 */
PHP_METHOD(Stub_Types_MixedType, paramAndReturnMixed)
{
	zval *val, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &val);
	RETVAL_ZVAL(val, 1, 0);
	return;
}

PHP_METHOD(Stub_Types_MixedType, castToStringMixedAndReturnMixed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *val, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &val);
	zephir_cast_to_string(&_0, val);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&_0);
}

PHP_METHOD(Stub_Types_MixedType, castToStringInternallyMixedAndReturnMixed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *val = NULL, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &val);
	zephir_cast_to_string(&_0, val);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(val, &_0);
	RETVAL_ZVAL(val, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Types_MixedType, castToIntMixedAndReturnMixed)
{
	zval *val, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &val);
	RETURN_LONG(zephir_get_intval(val));
}

PHP_METHOD(Stub_Types_MixedType, castToIntInternallyMixedAndReturnMixed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zend_long _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *val = NULL, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &val);
	_0 = zephir_get_intval(val);
	ZEPHIR_INIT_NVAR(val);
	ZVAL_LONG(val, _0);
	RETVAL_ZVAL(val, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Types_MixedType, castToBoolMixedAndReturnMixed)
{
	zval *val, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &val);
	RETURN_BOOL(zephir_get_boolval(val));
}

PHP_METHOD(Stub_Types_MixedType, castToBoolInternallyMixedAndReturnMixed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	double _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *val = NULL, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &val);
	_0 = zephir_get_boolval(val);
	ZEPHIR_INIT_NVAR(val);
	ZVAL_BOOL(val, _0);
	RETVAL_ZVAL(val, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Types_MixedType, castToFloatMixedAndReturnMixed)
{
	zval *val, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &val);
	RETURN_DOUBLE(zephir_get_doubleval(val));
}

PHP_METHOD(Stub_Types_MixedType, castToFloatInternallyMixedAndReturnMixed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	double _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *val = NULL, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &val);
	_0 = zephir_get_doubleval(val);
	ZEPHIR_INIT_NVAR(val);
	ZVAL_DOUBLE(val, _0);
	RETVAL_ZVAL(val, 1, 0);
	RETURN_MM();
}

/**
 * Only used during generation
 */
PHP_METHOD(Stub_Types_MixedType, mixedInCondition)
{
	zval *val, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &val);
	if (UNEXPECTED(zephir_is_true(val))) {
	}
	if (ZEPHIR_IS_LONG_IDENTICAL(val, 1)) {
	}
	if (ZEPHIR_IS_LONG_IDENTICAL(val, 1)) {
	}
	zend_print_zval(val, 0);
}

