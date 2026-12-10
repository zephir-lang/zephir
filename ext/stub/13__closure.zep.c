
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
#include "kernel/concat.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_13__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 13__closure, stub, 13__closure, stub_13__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_13__closure_ce, SL("name"), ZEND_ACC_PUBLIC);
	zend_declare_property_null(stub_13__closure_ce, SL("__$zephir_this"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_13__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name, __$zephir_this, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&__$zephir_this);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_read_property_fast(&__$zephir_this, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "__$zephir_this"), PH_NOISY_CC | PH_READONLY);
	zephir_memory_observe(&name);
	zephir_read_property_fast(&name, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY_CC);
	this_ptr = &__$zephir_this;

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "issue2497Helper", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VSV(return_value, &_0, ":", &name);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

