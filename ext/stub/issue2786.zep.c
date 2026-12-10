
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
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/object.h"


/**
 * Method calls on objects whose class answers method lookups itself through
 * its get_method handler, as PHP's method calls ask it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2786
 */
ZEPHIR_INIT_CLASS(Stub_Issue2786)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2786, stub, issue2786, stub_issue2786_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue2786, invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *f, f_sub, *x, x_sub;

	ZVAL_UNDEF(&f_sub);
	ZVAL_UNDEF(&x_sub);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(f)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &f, &x);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(f, "__invoke", &_zephir_call_cache[0], x);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2786, invokeAsStatement)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *f, f_sub, *x, x_sub;

	ZVAL_UNDEF(&f_sub);
	ZVAL_UNDEF(&x_sub);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(f)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &f, &x);
	ZEPHIR_CALL_METHOD_CACHED(NULL, f, "__invoke", &_zephir_call_cache[0], x);
	zephir_check_call_status();
	RETURN_MM_STRING("done");
}

PHP_METHOD(Stub_Issue2786, invokeByName)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *name = NULL;
	zval *f, f_sub, name_zv, *x, x_sub;

	ZVAL_UNDEF(&f_sub);
	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&x_sub);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(f)
		Z_PARAM_STR(name)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	f = ZEND_CALL_ARG(execute_data, 1);
	x = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_RETURN_CALL_METHOD_ZVAL(f, &name_zv, NULL, 0, x);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2786, invokeOwnClosure)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *x, x_sub, f;

	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&f);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &x);
	ZEPHIR_INIT_VAR(&f);
	zephir_create_closure_ex(&f, NULL, stub_76__closure_ce, SL("__invoke"));
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&f, "__invoke", &_zephir_call_cache[0], x);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2786, forwardedCount)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *it, it_sub;

	ZVAL_UNDEF(&it_sub);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(it)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &it);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(it, "count", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2786, methodExistsKeepsObject)
{
	zval *it, it_sub;

	ZVAL_UNDEF(&it_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(it)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &it);
	if (!((zephir_method_exists_ex(it, ZEND_STRL("getarraycopy")) == SUCCESS))) {
		RETURN_STRING("missing");
	}
	zephir_get_class(return_value, it, 0);
	return;
}

