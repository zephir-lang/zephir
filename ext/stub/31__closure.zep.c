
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
#include "kernel/concat.h"
#include "kernel/memory.h"


ZEPHIR_INIT_CLASS(stub_31__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 31__closure, stub, 31__closure, stub_31__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_31__closure_ce, SL("suffix"), ZEND_ACC_PUBLIC);
	zend_declare_property_null(stub_31__closure_ce, SL("__$zephir_this"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_31__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval suffix, __$zephir_this, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&suffix);
	ZVAL_UNDEF(&__$zephir_this);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_read_property_fast(&__$zephir_this, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "__$zephir_this"), PH_NOISY_CC | PH_READONLY);
	zephir_memory_observe(&suffix);
	zephir_read_property_fast(&suffix, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "suffix"), PH_NOISY_CC);
	this_ptr = &__$zephir_this;

	if (ZEPHIR_IS_STRING_IDENTICAL(&suffix, "")) {
		RETURN_MM_MEMBER(this_ptr, "_name");
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_name"), 207, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CONCAT_VV(return_value, &_0, &suffix);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

