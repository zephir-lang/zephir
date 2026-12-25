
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


/**
 * Follow-up to https://github.com/zephir-lang/zephir/pull/2566
 *
 * A class constant used as a parameter default (`self::CONST`) must be folded
 * into the arg_info default value so that it is readable through Reflection,
 * the same way the property declaration and the method body already fold it.
 */
ZEPHIR_INIT_CLASS(Stub_ConstantParameterDefault)
{
	ZEPHIR_REGISTER_CLASS(Stub, ConstantParameterDefault, stub, constantparameterdefault, stub_constantparameterdefault_method_entry, 0);

	zend_declare_property_null(stub_constantparameterdefault_ce, SL("cipher"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_constantparameterdefault_ce, SL("rounds"), ZEND_ACC_PROTECTED);
	zephir_declare_class_constant_string(stub_constantparameterdefault_ce, SL("DEFAULT_CIPHER"), "aes-256-cfb");

	zephir_declare_class_constant_long(stub_constantparameterdefault_ce, SL("DEFAULT_ROUNDS"), 12);

	return SUCCESS;
}

PHP_METHOD(Stub_ConstantParameterDefault, __construct)
{
	zend_long rounds = 12;
	zval cipher_zv, *rounds_param = NULL, _0;
	zend_string *cipher = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&cipher_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(cipher)
		Z_PARAM_LONG(rounds)
	ZEND_PARSE_PARAMETERS_END();
	if (ZEND_NUM_ARGS() > 1) {
		rounds_param = ZEND_CALL_ARG(execute_data, 2);
	}
	if (!cipher) {
		cipher = ZEPHIR_INTERNED(_zephir_interned[2], "aes-256-cfb");
		ZVAL_STR(&cipher_zv, cipher);
	} else {
		ZVAL_STR(&cipher_zv, cipher);
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "cipher"), 39, &cipher_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, rounds);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "rounds"), 40, &_0);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_ConstantParameterDefault, getCipher)
{

	RETURN_MEMBER_TYPED(getThis(), "cipher", IS_STRING);
}

PHP_METHOD(Stub_ConstantParameterDefault, getRounds)
{

	RETURN_MEMBER_TYPED(getThis(), "rounds", IS_LONG);
}

