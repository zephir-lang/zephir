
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


ZEPHIR_INIT_CLASS(stub_73__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 73__closure, stub, 73__closure, stub_73__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_73__closure_ce, SL("x"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_73__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval x;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&x);
	zephir_read_property_fast(&x, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "x"), PH_NOISY_CC);

	zephir_gettype(return_value, &x);
	RETURN_MM();
}

