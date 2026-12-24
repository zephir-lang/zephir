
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


ZEPHIR_INIT_CLASS(stub_73__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 73__closure, stub, 73__closure, stub_73__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_73__closure_ce, SL("items"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_73__closure, __invoke)
{
	zval items;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&items);
	ZEND_TLS zend_string *_zephir_interned[1];
	zephir_read_property_fast(&items, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), PH_NOISY_CC | PH_READONLY);

	RETURN_LONG(zephir_fast_count_int(Z_REFVAL_P(&items)));
}

