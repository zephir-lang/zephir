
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


ZEPHIR_INIT_CLASS(stub_9__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 9__closure, stub, 9__closure, stub_9__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_9__closure_ce, SL("sum"), ZEND_ACC_PRIVATE);
	return SUCCESS;
}

PHP_METHOD(stub_9__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x, x_sub, sum, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&sum);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&sum);
	ZVAL_NULL(&sum);
	zephir_fetch_params(1, 1, 0, &x);
	{
		if (!zephir_static_bind(&sum, ZEPHIR_CLOSURE_STATIC_SLOT(0))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&sum));
			ZVAL_LONG(Z_REFVAL_P(&sum), 0);
			zephir_static_init(&sum, ZEPHIR_CLOSURE_STATIC_SLOT(0));
		}
	}
	ZEPHIR_INIT_VAR(&_0);
	zephir_add_function(&_0, Z_REFVAL_P(&sum), x);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&sum), &_0);
	RETURN_CCTOR(Z_REFVAL_P(&sum));
}

