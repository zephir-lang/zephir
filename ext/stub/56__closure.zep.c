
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
#include "kernel/operators.h"
#include "kernel/reference.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_56__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 56__closure, stub, 56__closure, stub_56__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_56__closure_ce, SL("counter"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_56__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval counter, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&counter);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_read_property_fast(&counter, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "counter"), PH_NOISY_CC | PH_READONLY);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_zval_long(&_0, Z_REFVAL_P(&counter), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_assign(&counter, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(Z_REFVAL_P(&counter), 1, 0);
	RETURN_MM();
}

