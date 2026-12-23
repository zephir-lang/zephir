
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


ZEPHIR_INIT_CLASS(stub_4__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 4__closure, stub, 4__closure, stub_4__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_4__closure_ce, SL("step"), ZEND_ACC_PUBLIC);
	zend_declare_property_null(stub_4__closure_ce, SL("n"), ZEND_ACC_PRIVATE);
	zend_declare_property_null(stub_4__closure_ce, SL("seen"), ZEND_ACC_PRIVATE);
	return SUCCESS;
}

PHP_METHOD(stub_4__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval step, n, seen, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&step);
	ZVAL_UNDEF(&n);
	ZVAL_UNDEF(&seen);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&step);
	zephir_read_property_fast(&step, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "step"), PH_NOISY_CC);
	zephir_memory_observe(&seen);
	ZVAL_NULL(&seen);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);

	{
		if (!zephir_static_bind(&n, ZEPHIR_CLOSURE_STATIC_SLOT(1))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 0);
			zephir_static_init(&n, ZEPHIR_CLOSURE_STATIC_SLOT(1));
		}
	}
	{
		if (!zephir_static_bind(&seen, ZEPHIR_CLOSURE_STATIC_SLOT(2))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&seen));
			array_init(Z_REFVAL_P(&seen));
			zephir_static_init(&seen, ZEPHIR_CLOSURE_STATIC_SLOT(2));
		}
	}
	ZEPHIR_INIT_VAR(&_0);
	zephir_add_function(&_0, Z_REFVAL_P(&n), &step);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&n), &_0);
	zephir_array_append(Z_REFVAL_P(&seen), Z_REFVAL_P(&n), PH_SEPARATE, "stub/issue941.zep", 425);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&seen));
}

