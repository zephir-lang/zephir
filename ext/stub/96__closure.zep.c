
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
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/reference.h"


ZEPHIR_INIT_CLASS(stub_96__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 96__closure, stub, 96__closure, stub_96__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_96__closure_ce, SL("e"), ZEND_ACC_PUBLIC);
	zend_declare_property_null(stub_96__closure_ce, SL("v"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(stub_96__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval e, v, *self, self_sub, *fails, fails_sub, _0, _1, _3, _2$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&self_sub);
	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_2$$4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(self)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_memory_observe(&v);
	zephir_read_property_fast(&v, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "v"), PH_NOISY_CC);
	zephir_read_property_fast(&e, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "e"), PH_NOISY_CC | PH_READONLY);
	zephir_fetch_params(1, 2, 0, &self, &fails);
	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, self, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&_1, &_0);
			ZEPHIR_INIT_VAR(&_2$$4);
			ZEPHIR_CPY_WRT(&_2$$4, &_1);
			zephir_reference_assign(&e, &_2$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}

	/* try_start_2: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, self, "fail", &_zephir_call_cache[1], fails);
		zephir_check_call_status_or_jump(try_end_2);

	try_end_2:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_3);
		ZVAL_OBJ(&_3, EG(exception));
		Z_ADDREF_P(&_3);
		if (zephir_is_instance_of(&_3, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&v, &_3);
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(self, "text", &_zephir_call_cache[2], &v);
	zephir_check_call_status();
	RETURN_MM();
}

