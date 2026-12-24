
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
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/concat.h"
#include "kernel/fcall.h"


/**
 * Class with dynamic new
 */
ZEPHIR_INIT_CLASS(Stub_Oo_OoDynamicA)
{
	ZEPHIR_REGISTER_CLASS(Stub\\Oo, OoDynamicA, stub, oo_oodynamica, stub_oo_oodynamica_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Oo_OoDynamicA, getNew)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_class_entry *_0;
	zval className, fullClassName;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&fullClassName);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&className);
	zephir_get_called_class(&className);
	ZEPHIR_INIT_VAR(&fullClassName);
	ZEPHIR_CONCAT_SV(&fullClassName, "\\", &className);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_0 = zephir_fetch_class(&fullClassName);
	if (!_0) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	object_init_ex(return_value, _0);
	ZEPHIR_LAST_CALL_STATUS = zephir_check_constructor_access(return_value);
	zephir_check_call_status();
	if (zephir_has_constructor(return_value)) {
		zephir_constructor_start(return_value);
		ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(return_value);
	}

	RETURN_MM();
}

PHP_METHOD(Stub_Oo_OoDynamicA, call2)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, NULL, 0, __func__);

	ZEPHIR_RETURN_CALL_CE_STATIC_CACHED(stub_oo_oodynamica_ce, "getNew", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Oo_OoDynamicA, call1)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, NULL, 0, __func__);

	ZEPHIR_RETURN_CALL_CE_STATIC_CACHED(stub_oo_oodynamica_ce, "call2", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Oo_OoDynamicA, execute)
{

	RETURN_STRING("A");
}

PHP_METHOD(Stub_Oo_OoDynamicA, execute2)
{

	RETURN_STRING("AA");
}

