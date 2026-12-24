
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
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/reference.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_71__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 71__closure, stub, 71__closure, stub_71__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_71__closure_ce, SL("rest"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_71__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval rest, _0, _1, _3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&rest);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_read_property_fast(&rest, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "rest"), PH_NOISY_CC | PH_READONLY);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, Z_REFVAL_P(&rest));
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 1, 0);
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "x");
	zephir_array_fast_append(&_2, &_3);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_fast_array_merge(&_0, &_1, &_2);
	zephir_reference_assign(&rest, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_LONG(zephir_fast_count_int(Z_REFVAL_P(&rest)));
}

