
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


ZEPHIR_INIT_CLASS(Stub_Issue2564)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2564, stub, issue2564, stub_issue2564_method_entry, 0);

	zend_declare_property_null(stub_issue2564_ce, SL("cipher"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_issue2564_ce, SL("useSigning"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_issue2564_ce, SL("padFactory"), ZEND_ACC_PROTECTED);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue2564, __construct)
{
	zend_bool useSigning = 1;
	zval cipher_zv, *useSigning_param = NULL, *padFactory = NULL, padFactory_sub, __$true, __$false, __$null;
	zend_string *cipher = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&cipher_zv);
	ZVAL_UNDEF(&padFactory_sub);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_NULL(&__$null);
	ZEND_TLS zend_string *_zephir_interned[4];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 3)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(cipher)
		Z_PARAM_BOOL(useSigning)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(padFactory, stub_issue2564padfactory_ce)
	ZEND_PARSE_PARAMETERS_END();
	if (ZEND_NUM_ARGS() > 1) {
		useSigning_param = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		padFactory = ZEND_CALL_ARG(execute_data, 3);
	}
	if (!cipher) {
		cipher = ZEPHIR_INTERNED(_zephir_interned[3], "aes-256-cfb");
		ZVAL_STR(&cipher_zv, cipher);
	} else {
		ZVAL_STR(&cipher_zv, cipher);
	}
	if (!padFactory) {
		padFactory = &padFactory_sub;
		padFactory = &__$null;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "cipher"), 70, &cipher_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	if (useSigning) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "useSigning"), 71, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "useSigning"), 71, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "padFactory"), 72, padFactory);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2564, getCipher)
{

	RETURN_MEMBER_TYPED(getThis(), "cipher", IS_STRING);
}

