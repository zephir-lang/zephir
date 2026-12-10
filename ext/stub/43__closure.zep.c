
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


ZEPHIR_INIT_CLASS(stub_43__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 43__closure, stub, 43__closure, stub_43__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_43__closure_ce, SL("box"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_43__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval box;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&box);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&box);
	zephir_read_property_fast(&box, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "box"), PH_NOISY_CC);

	RETVAL_ZVAL(&box, 1, 0);
	RETURN_MM();
}

