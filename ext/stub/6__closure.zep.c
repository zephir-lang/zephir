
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
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_6__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 6__closure, stub, 6__closure, stub_6__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_6__closure_ce, SL("last"), ZEND_ACC_PRIVATE);
	return SUCCESS;
}

PHP_METHOD(stub_6__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value, value_sub, last, before;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&last);
	ZVAL_UNDEF(&before);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&last);
	ZVAL_NULL(&last);
	zephir_fetch_params(1, 1, 0, &value);
	{
		if (!zephir_static_bind(&last, ZEPHIR_CLOSURE_STATIC_SLOT(0))) {
			zephir_static_init(&last, ZEPHIR_CLOSURE_STATIC_SLOT(0));
		}
	}
	ZEPHIR_CPY_WRT(&before, Z_REFVAL_P(&last));
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&last), value);
	RETURN_CCTOR(&before);
}

