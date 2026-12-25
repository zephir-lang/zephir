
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
#include "kernel/object.h"
#include "kernel/memory.h"


ZEPHIR_INIT_CLASS(stub_106__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 106__closure, stub, 106__closure, stub_106__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_106__closure_ce, SL("type"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_106__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_class_entry *_0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval type, *value, value_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&value_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&type);
	zephir_read_property_fast(&type, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "type"), PH_NOISY_CC);
	zephir_fetch_params(1, 1, 0, &value);
	_0 = zephir_fetch_class_no_autoload(&type);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(zephir_instance_of_ev(value, _0));
}

