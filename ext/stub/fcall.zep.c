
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
#include "kernel/string.h"
#include "kernel/object.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/file.h"
#include "kernel/array.h"
#include "kernel/main.h"


/**
 * Function calls
 *
 * Test global functions declaration.
 */
/**
 * Test function declaration in namespace
 */
ZEPHIR_INIT_CLASS(Stub_Fcall)
{
	ZEPHIR_REGISTER_CLASS(Stub, Fcall, stub, fcall, stub_fcall_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Fcall, testCall1)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "hello");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "h");
	zephir_fast_strpos(return_value, &_0, &_1, 0 );
	RETURN_MM();
}

PHP_METHOD(Stub_Fcall, testCall2)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0$$3, _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_2 = NULL;

	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$3);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	while (1) {
		ZVAL_LONG(&_0$$3, 0);
		ZVAL_LONG(&_1$$3, 100);
		ZEPHIR_RETURN_CALL_FUNCTION("mt_rand", &_2, 32, &_0$$3, &_1$$3);
		zephir_check_call_status();
		RETURN_MM();
	}
}

PHP_METHOD(Stub_Fcall, testCall3)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval handle, handle2, buffer, _0, _1, _3$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_2 = NULL, *_4 = NULL;

	ZVAL_UNDEF(&handle);
	ZVAL_UNDEF(&handle2);
	ZVAL_UNDEF(&buffer);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3$$4);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "inputfile.txt");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "r");
	ZEPHIR_CALL_FUNCTION(&handle, "fopen", &_2, 33, &_0, &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "outputfile.txt");
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "w");
	ZEPHIR_CALL_FUNCTION(&handle2, "fopen", &_2, 33, &_0, &_1);
	zephir_check_call_status();
	if (zephir_is_true(&handle)) {
		while (1) {
			ZVAL_LONG(&_3$$4, 4096);
			ZEPHIR_CALL_FUNCTION(&buffer, "fgets", &_4, 34, &handle, &_3$$4);
			zephir_check_call_status();
			if (ZEPHIR_IS_FALSE_IDENTICAL(&buffer)) {
				break;
			}
			zephir_fwrite(NULL, &handle2, &buffer);
		}
		zephir_fclose(&handle);
		zephir_fclose(&handle2);
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Fcall, testCall4)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval handle, handle2, buffer, _0, _1, _2, _4$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_3 = NULL, *_5 = NULL;

	ZVAL_UNDEF(&handle);
	ZVAL_UNDEF(&handle2);
	ZVAL_UNDEF(&buffer);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4$$4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "r");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "inputfile.txt");
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 2, 0);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "mode"), &_0, PH_COPY);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[1], "filename"), &_1, PH_COPY);
	ZEPHIR_CALL_FUNCTION_NAMED(&handle, "fopen", Z_ARRVAL_P(&_2));
	ZEPHIR_INIT_NVAR(&_2);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "outputfile.txt");
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "w");
	ZEPHIR_INIT_NVAR(&_2);
	zephir_create_array(&_2, 2, 0);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[1], "filename"), &_0, PH_COPY);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "mode"), &_1, PH_COPY);
	ZEPHIR_CALL_FUNCTION_NAMED(&handle2, "fopen", Z_ARRVAL_P(&_2));
	ZEPHIR_INIT_NVAR(&_2);
	zephir_check_call_status();
	if (zephir_is_true(&handle)) {
		while (1) {
			ZVAL_LONG(&_4$$4, 4096);
			ZEPHIR_CALL_FUNCTION(&buffer, "fgets", &_5, 34, &handle, &_4$$4);
			zephir_check_call_status();
			if (ZEPHIR_IS_FALSE_IDENTICAL(&buffer)) {
				break;
			}
			zephir_fwrite(NULL, &handle2, &buffer);
		}
		zephir_fclose(&handle);
		zephir_fclose(&handle2);
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Fcall, testCall5)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a, a_sub, *b, b_sub;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_RETURN_CALL_FUNCTION("str_repeat", NULL, 23, a, b);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Fcall, testCall6)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, NULL, 0, __func__);

	ZEPHIR_RETURN_CALL_FUNCTION("rand", NULL, 35);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Fcall, testCall7)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, NULL, 0, __func__);

	ZEPHIR_CALL_FUNCTION(NULL, "memory_get_usage", NULL, 36);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Fcall, zvalFcallWith1Parameter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *callback, callback_sub, *param1 = NULL, param1_sub, __$null;

	ZVAL_UNDEF(&callback_sub);
	ZVAL_UNDEF(&param1_sub);
	ZVAL_NULL(&__$null);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(callback)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(param1)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 1, &callback, &param1);
	if (!param1) {
		param1 = &param1_sub;
		param1 = &__$null;
	}
	ZEPHIR_CALL_ZVAL_FUNCTION(NULL, callback, NULL, 0, param1);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Fcall, testCall8)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a, a_sub, *b, b_sub, x;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_CALL_FUNCTION(&x, "str_repeat", NULL, 23, a, b);
	zephir_check_call_status();
	RETURN_CCTOR(&x);
}

PHP_METHOD(Stub_Fcall, testCall1FromVar)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval funcName, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&funcName);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&funcName);
	ZVAL_STRING(&funcName, "strpos");
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "hello");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "l");
	ZEPHIR_RETURN_CALL_ZVAL_FUNCTION(&funcName, NULL, 0, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Fcall, testStrtokFalse)
{

	RETURN_BOOL(0);
}

PHP_METHOD(Stub_Fcall, testStrtokVarBySlash)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *value, value_sub, _0;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &value);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "/");
	ZEPHIR_RETURN_CALL_FUNCTION("strtok", NULL, 37, value, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Fcall, testFunctionGetArgs)
{
	zval *param1, param1_sub, *param2, param2_sub;

	ZVAL_UNDEF(&param1_sub);
	ZVAL_UNDEF(&param2_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(param1)
		Z_PARAM_ZVAL(param2)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &param1, &param2);
	zephir_get_args(return_value);
	return;
}

PHP_METHOD(Stub_Fcall, testFunctionGetArgsAllExtra)
{

	zephir_get_args(return_value);
	return;
}

PHP_METHOD(Stub_Fcall, testStaticFunctionGetArgsAllExtra)
{

	zephir_get_args(return_value);
	return;
}

PHP_METHOD(Stub_Fcall, testFunctionGetArg)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *param1, param1_sub, *param2, param2_sub, _0, _1, _2;

	ZVAL_UNDEF(&param1_sub);
	ZVAL_UNDEF(&param2_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(param1)
		Z_PARAM_ZVAL(param2)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 0, &param1, &param2);
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_1, 0);
	zephir_get_arg(&_0, zephir_get_intval(&_1));
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_2, 1);
	zephir_get_arg(&_0, zephir_get_intval(&_2));
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Fcall, testFunctionGetArgAllExtra)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_1, 0);
	zephir_get_arg(&_0, zephir_get_intval(&_1));
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_2, 1);
	zephir_get_arg(&_0, zephir_get_intval(&_2));
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Fcall, testStaticFunctionGetArgAllExtra)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_1, 0);
	zephir_get_arg(&_0, zephir_get_intval(&_1));
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_2, 1);
	zephir_get_arg(&_0, zephir_get_intval(&_2));
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Fcall, testArrayFill)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval v1, v2, _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_3 = NULL;

	ZVAL_UNDEF(&v1);
	ZVAL_UNDEF(&v2);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);

	ZVAL_LONG(&_0, 0);
	ZVAL_LONG(&_1, 5);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "?");
	ZEPHIR_CALL_FUNCTION(&v1, "array_fill", &_3, 5, &_0, &_1, &_2);
	zephir_check_call_status();
	ZVAL_LONG(&_0, 0);
	ZVAL_LONG(&_1, 6);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "?");
	ZEPHIR_CALL_FUNCTION(&v2, "array_fill", &_3, 5, &_0, &_1, &_2);
	zephir_check_call_status();
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &v1);
	zephir_array_fast_append(return_value, &v2);
	RETURN_MM();
}

static void zep_g_stub_zephir_global_method_test(INTERNAL_FUNCTION_PARAMETERS);

PHP_FUNCTION(g_stub_zephir_global_method_test) {
	ZEPHIR_RUN_FUNCTION_BODY(zep_g_stub_zephir_global_method_test);
}

static void zep_g_stub_zephir_global_method_test(INTERNAL_FUNCTION_PARAMETERS) {
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *str, str_sub, _0;
		ZVAL_UNDEF(&str_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(str)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &str);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_fcall_ce);
	if (zephir_has_constructor(&_0)) {
		zephir_constructor_start(&_0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0);
	}

	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "testStrtokVarBySlash", &_zephir_call_cache[1], str);
	zephir_check_call_status();
	RETURN_MM();
}

static void zep_g_stub_zephir_global_method_with_type_casting(INTERNAL_FUNCTION_PARAMETERS);

PHP_FUNCTION(g_stub_zephir_global_method_with_type_casting) {
	ZEPHIR_RUN_FUNCTION_BODY(zep_g_stub_zephir_global_method_with_type_casting);
}

static void zep_g_stub_zephir_global_method_with_type_casting(INTERNAL_FUNCTION_PARAMETERS) {
	zval *variable, variable_sub;
		ZVAL_UNDEF(&variable_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(variable)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &variable);
	RETVAL_ZVAL(variable, 1, 0);
	return;
}

static void zep_f_Stub_zephir_namespaced_method_test(INTERNAL_FUNCTION_PARAMETERS);

PHP_FUNCTION(f_Stub_zephir_namespaced_method_test) {
	ZEPHIR_RUN_FUNCTION_BODY(zep_f_Stub_zephir_namespaced_method_test);
}

static void zep_f_Stub_zephir_namespaced_method_test(INTERNAL_FUNCTION_PARAMETERS) {
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *str, str_sub, _0, _1;
		ZVAL_UNDEF(&str_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(str)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &str);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_fcall_ce);
	if (zephir_has_constructor(&_0)) {
		zephir_constructor_start(&_0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0);
	}

	ZVAL_LONG(&_1, 5);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "testCall5", &_zephir_call_cache[1], str, &_1);
	zephir_check_call_status();
	RETURN_MM();
}

static void zep_f_Stub_test_call_relative_object_hint(INTERNAL_FUNCTION_PARAMETERS);

PHP_FUNCTION(f_Stub_test_call_relative_object_hint) {
	ZEPHIR_RUN_FUNCTION_BODY(zep_f_Stub_test_call_relative_object_hint);
}

static void zep_f_Stub_test_call_relative_object_hint(INTERNAL_FUNCTION_PARAMETERS) {
	zval *a, a_sub;
		ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	RETURN_BOOL(1);
}

static void zep_f_Stub_zephir_namespaced_method_with_type_casting(INTERNAL_FUNCTION_PARAMETERS);

PHP_FUNCTION(f_Stub_zephir_namespaced_method_with_type_casting) {
	ZEPHIR_RUN_FUNCTION_BODY(zep_f_Stub_zephir_namespaced_method_with_type_casting);
}

static void zep_f_Stub_zephir_namespaced_method_with_type_casting(INTERNAL_FUNCTION_PARAMETERS) {
	zval *variable, variable_sub;
		ZVAL_UNDEF(&variable_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(variable)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &variable);
	RETVAL_ZVAL(variable, 1, 0);
	return;
}

static void zep_f_Stub_test_call_object_hint(INTERNAL_FUNCTION_PARAMETERS);

PHP_FUNCTION(f_Stub_test_call_object_hint) {
	ZEPHIR_RUN_FUNCTION_BODY(zep_f_Stub_test_call_object_hint);
}

static void zep_f_Stub_test_call_object_hint(INTERNAL_FUNCTION_PARAMETERS) {
	zval *a, a_sub;
		ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	RETURN_BOOL(1);
}

