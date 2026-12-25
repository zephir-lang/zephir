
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


ZEPHIR_INIT_CLASS(stub_101__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 101__closure, stub, 101__closure, stub_101__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_101__closure_ce, SL("r"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_101__closure, __invoke)
{
	zval r, *x, x_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&x_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	zephir_read_property_fast(&r, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "r"), PH_NOISY_CC | PH_READONLY);
	zephir_fetch_params_without_memory_grow(1, 0, &x);
	zephir_array_append(&r, x, PH_SEPARATE, "stub/issue609lifetime.zep", 234);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

