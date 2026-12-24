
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
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_20__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 20__closure, stub, 20__closure, stub_20__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_20__closure_ce, SL("abc"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_20__closure, __invoke)
{
	zval abc;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&abc);
	ZEND_TLS zend_string *_zephir_interned[1];
	zephir_read_property_fast(&abc, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "abc"), PH_NOISY_CC | PH_READONLY);

	zephir_add_zval_long(return_value, &abc, 1);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	return;
}

