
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
#include "kernel/concat.h"
#include "kernel/reference.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_68__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 68__closure, stub, 68__closure, stub_68__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_68__closure_ce, SL("s"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_68__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval s, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&s);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_read_property_fast(&s, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "s"), PH_NOISY_CC | PH_READONLY);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, Z_REFVAL_P(&s), "!");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_assign(&s, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(Z_REFVAL_P(&s), 1, 0);
	RETURN_MM();
}

