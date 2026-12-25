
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
#include "kernel/static.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/array.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_8__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 8__closure, stub, 8__closure, stub_8__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_8__closure_ce, SL("outer"), ZEND_ACC_PRIVATE);
	return SUCCESS;
}

PHP_METHOD(stub_8__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval outer, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&outer);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&outer);
	ZVAL_NULL(&outer);

	{
		if (!zephir_static_bind(&outer, ZEPHIR_CLOSURE_STATIC_SLOT(0))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&outer));
			ZVAL_LONG(Z_REFVAL_P(&outer), 0);
			zephir_static_init(&outer, ZEPHIR_CLOSURE_STATIC_SLOT(0));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&outer));
	zephir_increment(Z_REFVAL_P(&outer));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&outer));
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_106__closure_ce);
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	zephir_create_closure_bound(&_1, &_0, NULL, stub_106__closure_ce, SL("__invoke"));
	zephir_array_fast_append(return_value, &_1);
	RETURN_MM();
}

