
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
#include "kernel/concat.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(stub_5__closure)
{
	ZEPHIR_REGISTER_CLASS(stub, 5__closure, stub, 5__closure, stub_5__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(stub_5__closure_ce, SL("__$zephir_this"), ZEND_ACC_PUBLIC);
	zend_declare_property_null(stub_5__closure_ce, SL("text"), ZEND_ACC_PRIVATE);
	return SUCCESS;
}

PHP_METHOD(stub_5__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval part;
	zval __$zephir_this, *part_param = NULL, text, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&__$zephir_this);
	ZVAL_UNDEF(&text);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&part);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_STR(part_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_read_property_fast(&__$zephir_this, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "__$zephir_this"), PH_NOISY_CC | PH_READONLY);
	this_ptr = &__$zephir_this;
	zephir_memory_observe(&text);
	ZVAL_NULL(&text);
	zephir_fetch_params(1, 1, 0, &part_param);
	zephir_get_strval(&part, part_param);
	{
		if (!zephir_static_bind(&text, ZEPHIR_CLOSURE_STATIC_SLOT(1))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&text));
			ZVAL_STRING(Z_REFVAL_P(&text), "");
			zephir_static_init(&text, ZEPHIR_CLOSURE_STATIC_SLOT(1));
		}
	}
	zephir_concat_self(Z_REFVAL_P(&text), &part);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 213, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CONCAT_VV(return_value, &_0, Z_REFVAL_P(&text));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

