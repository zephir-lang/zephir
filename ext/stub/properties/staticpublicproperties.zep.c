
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


ZEPHIR_INIT_CLASS(Stub_Properties_StaticPublicProperties)
{
	ZEPHIR_REGISTER_CLASS(Stub\\Properties, StaticPublicProperties, stub, properties_staticpublicproperties, stub_properties_staticpublicproperties_method_entry, 0);

	/**
	 * This is a public property with no initial value
	 */
	zend_declare_property_null(stub_properties_staticpublicproperties_ce, SL("someNull"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	/**
	 * This is a public property with initial null value
	 */
	zend_declare_property_null(stub_properties_staticpublicproperties_ce, SL("someNullInitial"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	/**
	 * This is a public property with initial boolean false
	 */
	zend_declare_property_bool(stub_properties_staticpublicproperties_ce, SL("someFalse"), 0, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	/**
	 * This is a public property with initial boolean true
	 */
	zend_declare_property_bool(stub_properties_staticpublicproperties_ce, SL("someTrue"), 1, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	/**
	 * This is a public property with an initial integer value
	 */
	zend_declare_property_long(stub_properties_staticpublicproperties_ce, SL("someInteger"), 10, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	/**
	 * This is a public property with an initial double value
	 */
	zend_declare_property_double(stub_properties_staticpublicproperties_ce, SL("someDouble"), 10.25, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	/**
	 * This is a public property with an initial string value
	 */
	zend_declare_property_string(stub_properties_staticpublicproperties_ce, SL("someString"), "test", ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	zend_declare_property_long(stub_properties_staticpublicproperties_ce, SL("someAdd"), 0, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	zend_declare_property_long(stub_properties_staticpublicproperties_ce, SL("someSub"), 0, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	return SUCCESS;
}

PHP_METHOD(Stub_Properties_StaticPublicProperties, setSomeString)
{
	zval *val, val_sub;

	ZVAL_UNDEF(&val_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(val)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &val);
	zephir_update_static_property_cached(stub_properties_staticpublicproperties_ce, stub_properties_staticpublicproperties_ce, SL("someString"), &_zephir_sprop_cache[0], val);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Properties_StaticPublicProperties, testAddAndSub)
{
	zval _0;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_static_property_assign_op(stub_properties_staticpublicproperties_ce, stub_properties_staticpublicproperties_ce, SL("someAdd"), &_zephir_sprop_cache[0], &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_static_property_assign_op(stub_properties_staticpublicproperties_ce, stub_properties_staticpublicproperties_ce, SL("someSub"), &_zephir_sprop_cache[1], &_0, sub_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Properties_StaticPublicProperties, testAddAndSub2)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "2string");
	zephir_static_property_assign_op(stub_properties_staticpublicproperties_ce, stub_properties_staticpublicproperties_ce, SL("someAdd"), &_zephir_sprop_cache[0], &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "2string");
	zephir_static_property_assign_op(stub_properties_staticpublicproperties_ce, stub_properties_staticpublicproperties_ce, SL("someSub"), &_zephir_sprop_cache[1], &_0, sub_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Properties_StaticPublicProperties, testAddAndSub3)
{
	zval _0;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZVAL_UNDEF(&_0);
	ZVAL_DOUBLE(&_0, 1.0);
	zephir_static_property_assign_op(stub_properties_staticpublicproperties_ce, stub_properties_staticpublicproperties_ce, SL("someAdd"), &_zephir_sprop_cache[0], &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_DOUBLE(&_0, 1.0);
	zephir_static_property_assign_op(stub_properties_staticpublicproperties_ce, stub_properties_staticpublicproperties_ce, SL("someSub"), &_zephir_sprop_cache[1], &_0, sub_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Properties_StaticPublicProperties, testAddAndSub4)
{
	zval _0;
	zend_long v = 0;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	v = 1;
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, v);
	zephir_static_property_assign_op(stub_properties_staticpublicproperties_ce, stub_properties_staticpublicproperties_ce, SL("someAdd"), &_zephir_sprop_cache[0], &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, v);
	zephir_static_property_assign_op(stub_properties_staticpublicproperties_ce, stub_properties_staticpublicproperties_ce, SL("someSub"), &_zephir_sprop_cache[1], &_0, sub_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Properties_StaticPublicProperties, testAddAndSub5)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval v;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&v);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&v);
	ZVAL_STRING(&v, "1");
	zephir_static_property_assign_op(stub_properties_staticpublicproperties_ce, stub_properties_staticpublicproperties_ce, SL("someAdd"), &_zephir_sprop_cache[0], &v, add_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_static_property_assign_op(stub_properties_staticpublicproperties_ce, stub_properties_staticpublicproperties_ce, SL("someSub"), &_zephir_sprop_cache[1], &v, sub_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

