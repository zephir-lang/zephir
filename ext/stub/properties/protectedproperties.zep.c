
#ifdef HAVE_CONFIG_H
#include "../../ext_config.h"
#endif

#include <php.h>
#include "../../php_ext.h"
#include "../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/operators.h"


/**
 * Stub\Properties\ProtectedProperties
 */
ZEPHIR_INIT_CLASS(Stub_Properties_ProtectedProperties)
{
	ZEPHIR_REGISTER_CLASS(Stub\\Properties, ProtectedProperties, stub, properties_protectedproperties, stub_properties_protectedproperties_method_entry, 0);

	/**
	 * This is a protected property with no initial value
	 */
	zend_declare_property_null(stub_properties_protectedproperties_ce, SL("someNull"), ZEND_ACC_PROTECTED);
	/**
	 * This is a protected property with initial null value
	 */
	zend_declare_property_null(stub_properties_protectedproperties_ce, SL("someNullInitial"), ZEND_ACC_PROTECTED);
	/**
	 * This is a protected property with initial boolean false
	 */
	zend_declare_property_bool(stub_properties_protectedproperties_ce, SL("someFalse"), 0, ZEND_ACC_PROTECTED);
	/**
	 * This is a protected property with initial boolean true
	 */
	zend_declare_property_bool(stub_properties_protectedproperties_ce, SL("someTrue"), 1, ZEND_ACC_PROTECTED);
	/**
	 * This is a protected property with an initial integer value
	 */
	zend_declare_property_long(stub_properties_protectedproperties_ce, SL("someInteger"), 10, ZEND_ACC_PROTECTED);
	/**
	 * This is a protected property with an initial double value
	 */
	zend_declare_property_double(stub_properties_protectedproperties_ce, SL("someDouble"), 10.25, ZEND_ACC_PROTECTED);
	/**
	 * This is a protected property with an initial string value
	 */
	zend_declare_property_string(stub_properties_protectedproperties_ce, SL("someString"), "test", ZEND_ACC_PROTECTED);
	/**
	 * @var null|mixed
	 */
	zend_declare_property_null(stub_properties_protectedproperties_ce, SL("someVar"), ZEND_ACC_PROTECTED);
	/**
	 * This is a property to test default value on extends
	 * @var array
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(stub_properties_protectedproperties_ce, SL("someArrayVar"), &_zc0, ZEND_ACC_PROTECTED);
	}

	return SUCCESS;
}

/**
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, setSomeVar)
{
	zval *someVar, someVar_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&someVar_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(someVar)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &someVar);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "someVar"), 154, someVar);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, getSomeVar)
{

	RETURN_MEMBER(getThis(), "someVar");
}

/**
 * This is a property to test default value on extends
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, setSomeArrayVar)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *someArrayVar_param = NULL;
	zval someArrayVar;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&someArrayVar);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(someArrayVar, someArrayVar_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &someArrayVar_param);
	zephir_get_arrval(&someArrayVar, someArrayVar_param);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "someArrayVar"), 155, &someArrayVar);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * This is a property to test default value on extends
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, getSomeArrayVar)
{

	RETURN_MEMBER_TYPED(getThis(), "someArrayVar", IS_ARRAY);
}

/**
 * @return null|mixed
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, getSomeNull)
{

	RETURN_MEMBER(getThis(), "someNull");
}

/**
 * @return void
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, setSomeNull)
{
	zval *param, param_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&param_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(param)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &param);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "someNull"), 156, param);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * @return null
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, getSomeNullInitial)
{

	RETURN_MEMBER(getThis(), "someNullInitial");
}

/**
 * @return bool
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, getSomeFalse)
{

	RETURN_MEMBER(getThis(), "someFalse");
}

/**
 * @return bool
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, getSomeTrue)
{

	RETURN_MEMBER(getThis(), "someTrue");
}

/**
 * @return int
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, getSomeInteger)
{

	RETURN_MEMBER(getThis(), "someInteger");
}

/**
 * @return float
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, getSomeDouble)
{

	RETURN_MEMBER(getThis(), "someDouble");
}

/**
 * @return string
 */
PHP_METHOD(Stub_Properties_ProtectedProperties, getSomeString)
{

	RETURN_MEMBER(getThis(), "someString");
}

