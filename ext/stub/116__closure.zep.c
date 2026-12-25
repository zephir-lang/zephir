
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
#include "kernel/static.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_116__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 116__closure, stub, 116__closure, stub_116__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_116__closure_ce, SL("inner"), ZEND_ACC_PRIVATE);
	return SUCCESS;
}

PHP_METHOD(stub_116__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval inner;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&inner);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&inner);
	ZVAL_NULL(&inner);

	{
		if (!zephir_static_bind(&inner, ZEPHIR_CLOSURE_STATIC_SLOT(0))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&inner));
			ZVAL_LONG(Z_REFVAL_P(&inner), 100);
			zephir_static_init(&inner, ZEPHIR_CLOSURE_STATIC_SLOT(0));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&inner));
	zephir_increment(Z_REFVAL_P(&inner));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&inner));
}

