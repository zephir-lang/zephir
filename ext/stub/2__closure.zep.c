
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


ZEPHIR_INIT_CLASS(stub_2__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 2__closure, stub, 2__closure, stub_2__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_2__closure_ce, SL("n"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_2__closure, __invoke)
{
	zval n;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&n);
	ZEND_TLS zend_string *_zephir_interned[1];
	zephir_read_property_fast(&n, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "n"), PH_NOISY_CC | PH_READONLY);

	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETVAL_ZVAL(Z_REFVAL_P(&n), 1, 0);
	return;
}

