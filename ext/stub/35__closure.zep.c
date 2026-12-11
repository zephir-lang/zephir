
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
#include "kernel/operators.h"
#include "kernel/memory.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_35__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 35__closure, stub, 35__closure, stub_35__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_35__closure_ce, SL("n"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_35__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval n, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&n);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&n);
	zephir_read_property_fast(&n, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "n"), PH_NOISY_CC);

	ZEPHIR_INIT_VAR(&_0);
	zephir_add_zval_long(&_0, &n, 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&n, &_0);
	RETVAL_ZVAL(&n, 1, 0);
	RETURN_MM();
}

