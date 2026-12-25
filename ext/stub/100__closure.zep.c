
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


ZEPHIR_INIT_CLASS(stub_100__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 100__closure, stub, 100__closure, stub_100__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_100__closure_ce, SL("r"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_100__closure, __invoke)
{
	zval r;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&r);
	ZEND_TLS zend_string *_zephir_interned[1];
	zephir_read_property_fast(&r, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "r"), PH_NOISY_CC | PH_READONLY);

	RETVAL_ZVAL(Z_REFVAL_P(&r), 1, 0);
	return;
}

