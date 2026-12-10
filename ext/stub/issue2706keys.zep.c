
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
#include "kernel/memory.h"
#include "kernel/array.h"


/**
 * Array keys in declarations: class constants and property defaults. PHP
 * converts a float, bool or null key and a canonical numeric string key once,
 * when the declaration is evaluated, so these are folded at compile time.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2706
 */
ZEPHIR_INIT_CLASS(Stub_Issue2706Keys)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2706Keys, stub, issue2706keys, stub_issue2706keys_method_entry, 0);

	{
		zval _zc0;
		array_init_size(&_zc0, 9);
		add_index_stringl(&_zc0, 1, SL("a"));
		add_index_stringl(&_zc0, 1, SL("b"));
		add_index_stringl(&_zc0, 0, SL("c"));
		add_assoc_stringl_ex(&_zc0, SL(""), SL("d"));
		add_index_stringl(&_zc0, 2, SL("e"));
		add_index_stringl(&_zc0, 3, SL("f"));
		add_assoc_stringl_ex(&_zc0, SL("03"), SL("g"));
		add_index_stringl(&_zc0, -1, SL("h"));
		zephir_declare_property_array(stub_issue2706keys_ce, SL("keys"), &_zc0, ZEND_ACC_PUBLIC);
	}

	zend_declare_property_null(stub_issue2706keys_ce, SL("staticKeys"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	{
		zval _zc0;
		array_init_size(&_zc0, 9);
		add_index_stringl(&_zc0, 1, SL("a"));
		add_index_stringl(&_zc0, 1, SL("b"));
		add_index_stringl(&_zc0, 0, SL("c"));
		add_assoc_stringl_ex(&_zc0, SL(""), SL("d"));
		add_index_stringl(&_zc0, 2, SL("e"));
		add_index_stringl(&_zc0, 3, SL("f"));
		add_assoc_stringl_ex(&_zc0, SL("03"), SL("g"));
		add_index_stringl(&_zc0, -1, SL("h"));
		zephir_declare_typed_property(stub_issue2706keys_ce, SL("typedKeys"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		array_init_size(&_zc0, 9);
		add_index_stringl(&_zc0, 1, SL("a"));
		add_index_stringl(&_zc0, 1, SL("b"));
		add_index_stringl(&_zc0, 0, SL("c"));
		add_assoc_stringl_ex(&_zc0, SL(""), SL("d"));
		add_index_stringl(&_zc0, 2, SL("e"));
		add_index_stringl(&_zc0, 3, SL("f"));
		add_assoc_stringl_ex(&_zc0, SL("03"), SL("g"));
		add_index_stringl(&_zc0, -1, SL("h"));
		zephir_declare_class_constant_array(stub_issue2706keys_ce, SL("KEYS"), &_zc0);
	}

	{
		zval _zc0;
		array_init_size(&_zc0, 2);
		zval _zc1;
		array_init_size(&_zc1, 4);
		add_index_stringl(&_zc1, 1, SL("a"));
		add_index_stringl(&_zc1, 1, SL("b"));
		add_index_stringl(&_zc1, 4, SL("c"));
		add_assoc_zval_ex(&_zc0, SL("x"), &_zc1);
		zephir_declare_class_constant_array(stub_issue2706keys_ce, SL("NESTED"), &_zc0);
	}

	return SUCCESS;
}

PHP_METHOD(Stub_Issue2706Keys, getTypedKeys)
{

	RETURN_MEMBER_TYPED(getThis(), "typedKeys", IS_ARRAY);
}

PHP_METHOD(Stub_Issue2706Keys, getStaticKeys)
{
	zval _0;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	zephir_read_static_property_cached(&_0, stub_issue2706keys_ce, stub_issue2706keys_ce, SL("staticKeys"), &_zephir_sprop_cache[0], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_CTORW(&_0);
}

void zephir_init_static_properties_Stub_Issue2706Keys()
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
		ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 8, 0);
	add_index_stringl(&_0, 1, SL("a"));
	add_index_stringl(&_0, 1, SL("b"));
	add_index_stringl(&_0, 0, SL("c"));
	zephir_array_add_key_stringl(&_0, ZEPHIR_INTERNED(_zephir_interned[0], ""), SL("d"));
	add_index_stringl(&_0, 2, SL("e"));
	zephir_array_add_key_stringl(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "3"), SL("f"));
	zephir_array_add_key_stringl(&_0, ZEPHIR_INTERNED(_zephir_interned[2], "03"), SL("g"));
	add_index_stringl(&_0, -1, SL("h"));
	zephir_update_static_property_cached(stub_issue2706keys_ce, stub_issue2706keys_ce, SL("staticKeys"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

