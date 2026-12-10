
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
#include "kernel/fcall.h"


/**
 * Chained method calls
 */
ZEPHIR_INIT_CLASS(Stub_McallChained)
{
	ZEPHIR_REGISTER_CLASS(Stub, McallChained, stub, mcallchained, stub_mcallchained_method_entry, 0);

	zend_declare_property_null(stub_mcallchained_ce, SL("temp"), ZEND_ACC_PRIVATE);
	return SUCCESS;
}

PHP_METHOD(Stub_McallChained, testMethod1)
{
	zval *this_ptr = getThis();
	RETURN_THISW();
}

PHP_METHOD(Stub_McallChained, testMethod2)
{
	zval *this_ptr = getThis();
	RETURN_THISW();
}

PHP_METHOD(Stub_McallChained, testMethod3)
{
	zval *this_ptr = getThis();
	RETURN_THISW();
}

PHP_METHOD(Stub_McallChained, testChained1)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "testMethod1", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "testMethod2", &_zephir_call_cache[1]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_McallChained, testChained2)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "testMethod1", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_1, &_0, "testMethod3", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_1, "testMethod2", &_zephir_call_cache[2]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_McallChained, testChained3)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "testMethod3", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_1, &_0, "testMethod2", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_1, "testMethod1", &_zephir_call_cache[2]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_McallChained, testChained4)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "temp"), 130, this_ptr);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "temp"), 130, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, &_0, "testMethod1", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_1, "testMethod2", &_zephir_call_cache[1]);
	zephir_check_call_status();
	RETURN_MM();
}

