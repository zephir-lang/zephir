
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
#include "kernel/reference.h"
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/fcall.h"


/**
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
ZEPHIR_INIT_CLASS(Stub_Issue609ReturnTrait)
{
	ZEPHIR_REGISTER_TRAIT(Stub, Issue609ReturnTrait, stub, issue609returntrait, stub_issue609returntrait_method_entry);

	zend_declare_property_long(stub_issue609returntrait_ce, SL("kept"), 1, ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue609ReturnTrait, fromTrait)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "kept"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_return_reference(return_value, &_0);
	zephir_reference_release(&_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609ReturnTrait, writesTraitValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *x_byref, x_byref_sub, x, a, _0, _1, _2;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_byref_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 1, 0, &x_byref);
	zephir_reference_bind(&x, x_byref);
	{
		enum { zephir_call_flags = ZEPHIR_KEEP_REFERENCE };
		ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "fromTrait", &_zephir_call_cache[0]);
	}
	zephir_check_call_status();
	zephir_reference_bind_result(&a, &_0);
	zephir_reference_release(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, Z_REFVAL_P(&x));
	zephir_reference_assign(&a, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "written");
	zephir_reference_assign(&x, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER(getThis(), "kept");
}

