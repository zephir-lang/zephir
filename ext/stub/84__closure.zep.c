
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
#include "kernel/array.h"
#include "kernel/main.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_84__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 84__closure, stub, 84__closure, stub_84__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	return SUCCESS;
}

PHP_METHOD(stub_84__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, numbers;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&numbers);
	ZEND_PARSE_PARAMETERS_START(1, -1)
		ZEPHIR_Z_PARAM_CALLABLE(a)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(1, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params_variadic(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&numbers);
	zephir_get_args_from(&numbers, 1);
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, a);
	zephir_array_fast_append(return_value, &numbers);
	RETURN_MM();
}

