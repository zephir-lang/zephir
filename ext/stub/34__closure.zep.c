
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


ZEPHIR_INIT_CLASS(stub_34__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 34__closure, stub, 34__closure, stub_34__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_34__closure_ce, SL("value"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_34__closure, __invoke)
{
	zval value;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value);
	ZEND_TLS zend_string *_zephir_interned[1];
	zephir_read_property_fast(&value, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), PH_NOISY_CC | PH_READONLY);

	RETVAL_ZVAL(&value, 1, 0);
	return;
}

