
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


ZEPHIR_INIT_CLASS(stub_63__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 63__closure, stub, 63__closure, stub_63__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	return SUCCESS;
}

PHP_METHOD(stub_63__closure, __invoke)
{
	zval *n, n_sub;

	ZVAL_UNDEF(&n_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(n)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &n);
	zephir_add_long_zval(return_value, 10, n);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	return;
}

