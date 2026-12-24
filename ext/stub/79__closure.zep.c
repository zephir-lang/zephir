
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


ZEPHIR_INIT_CLASS(stub_79__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 79__closure, stub, 79__closure, stub_79__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_79__closure_ce, SL("a"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_79__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_read_property_fast(&a, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "a"), PH_NOISY_CC | PH_READONLY);

	if (Z_TYPE_P(Z_REFVAL_P(&a)) == IS_NULL) {
		ZEPHIR_INIT_NVAR(Z_REFVAL_P(&a));
		ZVAL_LONG(Z_REFVAL_P(&a), 5);
	}
	ZEPHIR_MM_RESTORE();
}

