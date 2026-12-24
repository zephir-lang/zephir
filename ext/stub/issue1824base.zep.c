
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


/**
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
ZEPHIR_INIT_CLASS(Stub_Issue1824Base)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue1824Base, stub, issue1824base, stub_issue1824base_method_entry, 0);

	zephir_declare_class_constant_long(stub_issue1824base_ce, SL("UP"), 7);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue1824Base, inherited)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = 14;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

