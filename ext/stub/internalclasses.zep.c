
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
#include "kernel/object.h"
#include "kernel/memory.h"


ZEPHIR_INIT_CLASS(Stub_InternalClasses)
{
	ZEPHIR_REGISTER_CLASS(Stub, InternalClasses, stub, internalclasses, stub_internalclasses_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_InternalClasses, testStaticCall)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zend_class_entry *_0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, NULL, 0, __func__);

	_0 = zephir_fetch_class_str_ex(SL("Phalcon\\Di"), ZEND_FETCH_CLASS_AUTO);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_CE_STATIC_CACHED(_0, "getDefault", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_InternalClasses, testStaticPropertyFetch)
{

	zephir_get_class_constant(return_value, zephir_fetch_class_str_ex(SL("Phalcon\\Mvc\\Model\\Query"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("TYPE_DELETE"));
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	return;
}

