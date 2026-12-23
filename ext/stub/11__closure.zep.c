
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


ZEPHIR_INIT_CLASS(stub_11__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 11__closure, stub, 11__closure, stub_11__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_11__closure_ce, SL("x"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_11__closure, __invoke)
{
	zval x;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x);
	ZEND_TLS zend_string *_zephir_interned[1];
	zephir_read_property_fast(&x, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "x"), PH_NOISY_CC | PH_READONLY);

	SEPARATE_ZVAL(Z_REFVAL_P(&x));
	zephir_increment(Z_REFVAL_P(&x));
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

