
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
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_29__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 29__closure, stub, 29__closure, stub_29__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_29__closure_ce, SL("box"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_29__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval box, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&box);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&box);
	zephir_read_property_fast(&box, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "box"), PH_NOISY_CC);

	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, &box, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_0);
}

