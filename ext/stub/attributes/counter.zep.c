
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
 * Attributes on trait members. Zephir merges traits at compile time, so the
 * using class re-instantiates these members from the same raw AST nodes and
 * therefore carries their attributes too, which is what PHP does natively
 * (#2466).
 */
ZEPHIR_INIT_CLASS(Stub_Attributes_Counter)
{
	ZEPHIR_REGISTER_TRAIT(Stub\\Attributes, Counter, stub, attributes_counter, stub_attributes_counter_method_entry);

	{
		zend_attribute *_za = zephir_add_class_attribute(stub_attributes_counter_ce, SL("Stub\\Attributes\\Marker"), 1);
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "on-a-trait", sizeof("on-a-trait") - 1);
		zephir_attribute_set_arg(_za, 0, NULL, 0, &_zc0);
	}
	{
		zend_attribute *_za = zephir_add_method_attribute(stub_attributes_counter_ce, SL("bump"), SL("Stub\\Attributes\\Marker"), 1);
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "trait-method", sizeof("trait-method") - 1);
		zephir_attribute_set_arg(_za, 0, NULL, 0, &_zc0);
	}

	{
		zval _zc0;
		ZVAL_LONG(&_zc0, 0);
		zephir_declare_typed_property(stub_attributes_counter_ce, SL("hits"), &_zc0, ZEND_ACC_PUBLIC, MAY_BE_LONG, NULL, 0);
	}

	{
		zend_attribute *_za = zephir_add_property_attribute(stub_attributes_counter_ce, SL("hits"), SL("Stub\\Attributes\\Marker"), 1);
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "trait-property", sizeof("trait-property") - 1);
		zephir_attribute_set_arg(_za, 0, NULL, 0, &_zc0);
	}

	return SUCCESS;
}

PHP_METHOD(Stub_Attributes_Counter, bump)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "hits"), 0, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	ZEPHIR_INIT_VAR(&_2);
	zephir_add_function(&_2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "hits"), 0, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER_TYPED(getThis(), "hits", IS_LONG);
}

