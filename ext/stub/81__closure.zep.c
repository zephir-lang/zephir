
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
#include "kernel/array.h"
#include "kernel/memory.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_81__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 81__closure, stub, 81__closure, stub_81__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	return SUCCESS;
}

PHP_METHOD(stub_81__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		if (UNEXPECTED(zephir_default_value(p, "[1, \\ArrayObject::STD_PROP_LIST]", stub_issue1824defaults_ce, MAY_BE_ANY, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

