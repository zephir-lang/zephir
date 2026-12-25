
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


ZEPHIR_INIT_CLASS(stub_100__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 100__closure, stub, 100__closure, stub_100__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_100__closure_ce, SL("target"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_100__closure, __invoke)
{
	zval target, *value, value_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&target);
	ZVAL_UNDEF(&value_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_read_property_fast(&target, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "target"), PH_NOISY_CC | PH_READONLY);
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	zephir_array_append(&target, value, PH_SEPARATE, "stub/issue609holder.zep", 13);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

