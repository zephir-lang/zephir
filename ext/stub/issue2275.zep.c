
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
#include "kernel/operators.h"
#include "kernel/memory.h"
#include "kernel/concat.h"
#include "kernel/reference.h"
#include "kernel/fcall.h"
#include "kernel/array.h"
#include "kernel/generator.h"
#include "kernel/main.h"
#include "kernel/iterator.h"


/**
 * Parameters of every type PHP checks, without the strict type mark.
 *
 * @link https://github.com/zephir-lang/zephir/issues/2275
 */
ZEPHIR_INIT_CLASS(Stub_Issue2275)
{
	ZEPHIR_REGISTER_CLASS_EX(Stub, Issue2275, stub, issue2275, stub_issue2275base_ce, stub_issue2275_method_entry, 0);

	zephir_declare_class_constant_string(stub_issue2275_ce, SL("NAME"), "name");

	return SUCCESS;
}

PHP_METHOD(Stub_Issue2275, visible)
{

	RETURN_STRING("visible");
}

PHP_METHOD(Stub_Issue2275, guarded)
{

	RETURN_STRING("guarded");
}

PHP_METHOD(Stub_Issue2275, hidden)
{

	RETURN_STRING("hidden");
}

PHP_METHOD(Stub_Issue2275, intValue)
{
	zval *a_param = NULL;
	zend_long a;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a_param);
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Issue2275, doubleValue)
{
	zval *a_param = NULL;
	double a;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a_param);
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Issue2275, boolValue)
{
	zval *a_param = NULL;
	zend_bool a;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a_param);
	RETURN_BOOL(a);
}

PHP_METHOD(Stub_Issue2275, stringValue)
{
	zval a_zv;
	zend_string *a = NULL;

	ZVAL_UNDEF(&a_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(a)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&a_zv, a);
	RETURN_STR(zend_string_copy(a));
}

PHP_METHOD(Stub_Issue2275, arrayValue)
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
	RETURN_CTOR(&a);
}

PHP_METHOD(Stub_Issue2275, objectValue)
{
	zval *a, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	RETVAL_ZVAL(a, 1, 0);
	return;
}

PHP_METHOD(Stub_Issue2275, reassigned)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_param = NULL;
	zval a, _0;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_STR(a_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a_param);
	zephir_get_strval(&a, a_param);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, &a, "!");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&a, &_0);
	RETURN_CTOR(&a);
}

PHP_METHOD(Stub_Issue2275, reassignedOptional)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_param = NULL;
	zval a, _0;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_STR_OR_NULL(a_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 1, &a_param);
	if (!a_param || Z_TYPE_P(a_param) == IS_NULL) {
		ZEPHIR_INIT_VAR(&a);
	} else {
		zephir_get_strval(&a, a_param);
	}
	if (Z_TYPE_P(&a) == IS_NULL) {
		RETURN_MM_STRING("none");
	}
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, &a, "!");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&a, &_0);
	RETURN_CTOR(&a);
}

PHP_METHOD(Stub_Issue2275, reassignedDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_param = NULL;
	zval a, _0;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_STR(a_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 1, &a_param);
	if (!a_param) {
		ZEPHIR_INIT_VAR(&a);
		ZVAL_STRING(&a, "text");
	} else {
		zephir_get_strval(&a, a_param);
	}
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, &a, "!");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&a, &_0);
	RETURN_CTOR(&a);
}

PHP_METHOD(Stub_Issue2275, constantDefault)
{
	zval a_zv;
	zend_string *a = NULL;

	ZVAL_UNDEF(&a_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(a)
	ZEND_PARSE_PARAMETERS_END();
	if (!a) {
		a = ZEPHIR_INTERNED(_zephir_interned[0], "name");
		ZVAL_STR(&a_zv, a);
	} else {
		ZVAL_STR(&a_zv, a);
	}
	RETURN_STR(zend_string_copy(a));
}

/** Only the PHP that runs the extension knows the default. */
PHP_METHOD(Stub_Issue2275, runTimeDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_param = NULL;
	zval a, _0;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_STR(a_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 1, &a_param);
	if (!a_param) {
		ZEPHIR_INIT_VAR(&a);
		if (UNEXPECTED(zephir_default_value(&a, "PHP_VERSION", stub_issue2275_ce, MAY_BE_STRING, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_get_strval(&a, a_param);
	}
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, &a, "!");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&a, &_0);
	RETURN_CTOR(&a);
}

PHP_METHOD(Stub_Issue2275, captured)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval a_byref_zv, a, add, _0;
	zend_string *a_byref = NULL;

	ZVAL_UNDEF(&a_byref_zv);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&add);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_memory_observe(&a_byref_zv);
	ZVAL_STR_COPY(&a_byref_zv, a_byref);
	ZVAL_COPY(Z_REFVAL_P(&a), &a_byref_zv);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_83__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "a"), &a);
	ZEPHIR_INIT_VAR(&add);
	zephir_create_closure_bound(&add, &_0, NULL, stub_83__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_ZVAL_FUNCTION(NULL, &add, NULL, 0);
	zephir_check_call_status();
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue2275, staticReassigned)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_param = NULL;
	zval a, _0;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_STR(a_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a_param);
	zephir_get_strval(&a, a_param);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, &a, "!");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&a, &_0);
	RETURN_CTOR(&a);
}

PHP_METHOD(Stub_Issue2275, callableValue)
{
	zval *a, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_CALLABLE(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	RETVAL_ZVAL(a, 1, 0);
	return;
}

PHP_METHOD(Stub_Issue2275, callableReassigned)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a = NULL, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_CALLABLE(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_SEPARATE_PARAM(a);
	ZEPHIR_INIT_NVAR(a);
	ZVAL_STRING(a, "reassigned");
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, callableOptional)
{
	zval *a = NULL, a_sub, __$null;

	ZVAL_UNDEF(&a_sub);
	ZVAL_NULL(&__$null);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_CALLABLE_OR_NULL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(0, 1, &a);
	if (!a) {
		a = &a_sub;
		a = &__$null;
	} else {
		}
	RETVAL_ZVAL(a, 1, 0);
	return;
}

PHP_METHOD(Stub_Issue2275, callableOptionalReassigned)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a = NULL, a_sub, __$null;

	ZVAL_UNDEF(&a_sub);
	ZVAL_NULL(&__$null);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_CALLABLE_OR_NULL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 0, 1, &a);
	if (!a) {
		a = &a_sub;
		ZEPHIR_CPY_WRT(a, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(a);
	}
	if (Z_TYPE_P(a) == IS_NULL) {
		ZEPHIR_INIT_NVAR(a);
		ZVAL_STRING(a, "strlen");
	}
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, staticCallable)
{
	zval *a, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_CALLABLE(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	RETVAL_ZVAL(a, 1, 0);
	return;
}

PHP_METHOD(Stub_Issue2275, objectOptional)
{
	zval *a = NULL, a_sub, __$null;

	ZVAL_UNDEF(&a_sub);
	ZVAL_NULL(&__$null);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OR_NULL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(0, 1, &a);
	if (!a) {
		a = &a_sub;
		a = &__$null;
	} else {
		}
	RETVAL_ZVAL(a, 1, 0);
	return;
}

PHP_METHOD(Stub_Issue2275, mixedOptional)
{
	zval *a = NULL, a_sub, __$null;

	ZVAL_UNDEF(&a_sub);
	ZVAL_NULL(&__$null);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(0, 1, &a);
	if (!a) {
		a = &a_sub;
		a = &__$null;
	} else {
		}
	RETVAL_ZVAL(a, 1, 0);
	return;
}

PHP_METHOD(Stub_Issue2275, mixedDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a = NULL, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 0, 1, &a);
	if (!a) {
		a = &a_sub;
		ZEPHIR_INIT_VAR(a);
		ZVAL_LONG(a, 5);
	} else {
		}
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, mixedRunTimeDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a = NULL, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 0, 1, &a);
	if (!a) {
		a = &a_sub;
		ZEPHIR_INIT_VAR(a);
		if (UNEXPECTED(zephir_default_value(a, "PHP_VERSION_ID", stub_issue2275_ce, MAY_BE_ANY, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		}
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, order)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long third = 1;
	zval second, _0;
	zval *first, first_sub, *second_param = NULL, *third_param = NULL, _1;

	ZVAL_UNDEF(&first_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&second);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 3)
		ZEPHIR_Z_PARAM_CALLABLE(first)
		ZEPHIR_Z_PARAM_STR(second_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(third)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 1, &first, &second_param, &third_param);
	zephir_get_strval(&second, second_param);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, &second, "!");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&second, &_0);
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, first);
	zephir_array_fast_append(return_value, &second);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, third);
	zephir_array_fast_append(return_value, &_1);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, optionals)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *third = NULL;
	zval *first_param = NULL, *second = NULL, second_sub, third_zv, __$null, _0;
	zend_long first = 1;

	ZVAL_UNDEF(&second_sub);
	ZVAL_UNDEF(&third_zv);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 3)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(first)
		ZEPHIR_Z_PARAM_CALLABLE_OR_NULL(second)
		Z_PARAM_STR(third)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	if (ZEND_NUM_ARGS() > 0) {
		first_param = ZEND_CALL_ARG(execute_data, 1);
	}
	if (ZEND_NUM_ARGS() > 1) {
		second = ZEND_CALL_ARG(execute_data, 2);
	}
	if (!second) {
		second = &second_sub;
		second = &__$null;
	} else {
		}
	if (!third) {
		third = ZEPHIR_INTERNED(_zephir_interned[0], "third");
		ZVAL_STR(&third_zv, third);
	} else {
		zephir_memory_observe(&third_zv);
	ZVAL_STR_COPY(&third_zv, third);
	}
	zephir_create_array(return_value, 3, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, first);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, second);
	zephir_array_fast_append(return_value, &third_zv);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, inClosure)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *argument, argument_sub, *number = NULL, number_sub, check;

	ZVAL_UNDEF(&argument_sub);
	ZVAL_UNDEF(&number_sub);
	ZVAL_UNDEF(&check);
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(argument)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(number)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 1, &argument, &number);
	if (!number) {
		number = &number_sub;
		ZEPHIR_INIT_VAR(number);
		ZVAL_LONG(number, 1);
	}
	ZEPHIR_INIT_VAR(&check);
	zephir_create_closure_ex(&check, NULL, stub_84__closure_ce, SL("__invoke"));
	ZEPHIR_RETURN_CALL_ZVAL_FUNCTION(&check, NULL, 0, argument, number);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, steps)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_param = NULL, *b, b_sub;
	zval a;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_STR(a_param)
		ZEPHIR_Z_PARAM_CALLABLE(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &a_param, &b);
	zephir_get_strval(&a, a_param);
	zephir_generator_create(return_value, this_ptr, stub_issue2275_ce, zep_Stub_Issue2275_zephir_gen_step_steps, 2);
	zephir_generator_slot_set(return_value, 0, &a);
	zephir_generator_slot_set(return_value, 1, b);
	ZEPHIR_MM_RESTORE();
	return;
}

/** From inside the class its own private method is callable. */
PHP_METHOD(Stub_Issue2275, passHidden)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _1;
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	zephir_array_fast_append(&_0, this_ptr);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "hidden");
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "callableValue", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, passSelf)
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
	ZVAL_STRING(&_0, "self::guarded");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "callableValue", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, passToAnother)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *other, other_sub, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&other_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(other, stub_issue2275base_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &other);
	ZEPHIR_RESOLVE_METHOD_CACHED(other, "baseCallable", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	zephir_array_fast_append(&_0, this_ptr);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "hidden");
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(other, "baseCallable", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, passNumber)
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

	ZVAL_LONG(&_0, 5);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "callableValue", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, passArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _1;
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "reassigned", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/** A Zephir method calls like a PHP file without `strict_types`. */
PHP_METHOD(Stub_Issue2275, passInt)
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

	ZVAL_LONG(&_0, 5);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "reassigned", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/** A function runs in no class, so the private method does not pass. */
PHP_METHOD(Stub_Issue2275, passToFunction)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *name, name_sub, *text, text_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_sub);
	ZVAL_UNDEF(&text_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(name)
		Z_PARAM_ZVAL(text)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &name, &text);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	zephir_array_fast_append(&_0, this_ptr);
	zephir_array_fast_append(&_0, name);
	ZEPHIR_RETURN_CALL_FUNCTION("Stub\\issue2275_check", NULL, 48, &_0, text);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, intVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, doubleVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, boolVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, stringVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, arrayVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, objectVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_OBJECT))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, callableVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_CALLABLE))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, classVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, unionVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, nullableVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, mixedVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, charVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, resourceVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_RESOURCE))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, staticVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, variadicAfterOthers)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long second = 2;
	zval first_zv, *second_param = NULL, a, _0;
	zend_string *first = NULL;

	ZVAL_UNDEF(&first_zv);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, -1)
		Z_PARAM_STR(first)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(second)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(2, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		second_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&first_zv);
	ZVAL_STR_COPY(&first_zv, first);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 2);
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, &first_zv);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, second);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, &a);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2275, variadicSteps)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	zephir_generator_create(return_value, this_ptr, stub_issue2275_ce, zep_Stub_Issue2275_zephir_gen_step_variadicSteps, 1);
	zephir_generator_slot_set(return_value, 0, &a);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Issue2275, passHiddenToVariadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _1;
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	zephir_array_fast_append(&_0, this_ptr);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "hidden");
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "strlen");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "callableVariadic", &_zephir_call_cache[0], &_1, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

void zep_Stub_Issue2275_zephir_gen_step_steps(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval b, *zephir_gen, zephir_gen_sub;
	zval a, _0;
		ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&zephir_gen_sub);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 3);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 0, &a);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &b);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 2, &_0);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		default: break;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, &a, "!");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&a, &_0);
	zephir_generator_yield(zephir_gen, NULL, &a, 1);
	zephir_generator_slot_set(zephir_gen, 0, &a);
		zephir_generator_slot_set(zephir_gen, 1, &b);
		zephir_generator_slot_set(zephir_gen, 2, &_0);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;
	zephir_generator_yield(zephir_gen, NULL, &b, 2);
	zephir_generator_slot_set(zephir_gen, 0, &a);
		zephir_generator_slot_set(zephir_gen, 1, &b);
		zephir_generator_slot_set(zephir_gen, 2, &_0);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

void zep_Stub_Issue2275_zephir_gen_step_variadicSteps(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a, *zephir_gen, zephir_gen_sub, value, _0, *_2;
		ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 4);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 0, &a);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &_0);
	if (Z_TYPE_P(zephir_generator_slot(zephir_gen, 2)) != IS_UNDEF) { _1 = (HashPosition) Z_LVAL_P(zephir_generator_slot(zephir_gen, 2)); }
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 3, &value);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		default: break;
	}
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &a, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_3 = zephir_foreach_cursor_at(&_0, _1, 0);
		_2 = zephir_foreach_next(&_0, &_3, 0, NULL);
		_1 = _3.position;
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _2);
			zephir_generator_yield(zephir_gen, NULL, &value, 1);
			zephir_generator_slot_set(zephir_gen, 0, &a);
		zephir_generator_slot_set(zephir_gen, 1, &_0);
		zephir_generator_slot_set_long(zephir_gen, 2, (zend_long) _1);
		zephir_generator_slot_set(zephir_gen, 3, &value);
			ZEPHIR_MM_RESTORE();
			return;
			zephir_yield_resume_1:;
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

static void zep_f_Stub_issue2275_check(INTERNAL_FUNCTION_PARAMETERS);

PHP_FUNCTION(f_Stub_issue2275_check) {
	ZEPHIR_RUN_FUNCTION_BODY(zep_f_Stub_issue2275_check);
}

static void zep_f_Stub_issue2275_check(INTERNAL_FUNCTION_PARAMETERS) {
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval b, _0;
	zval *a, a_sub, *b_param = NULL;
		ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_CALLABLE(a)
		ZEPHIR_Z_PARAM_STR(b_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b_param);
	zephir_get_strval(&b, b_param);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, &b, "!");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&b, &_0);
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, a);
	zephir_array_fast_append(return_value, &b);
	RETURN_MM();
}

static void zep_f_Stub_issue2275_numbers(INTERNAL_FUNCTION_PARAMETERS);

PHP_FUNCTION(f_Stub_issue2275_numbers) {
	ZEPHIR_RUN_FUNCTION_BODY(zep_f_Stub_issue2275_numbers);
}

static void zep_f_Stub_issue2275_numbers(INTERNAL_FUNCTION_PARAMETERS) {
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;
		ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	ZEPHIR_INIT_VAR(&a);
	zephir_get_args_from(&a, 0);
	RETVAL_ZVAL(&a, 1, 0);
	RETURN_MM();
}

