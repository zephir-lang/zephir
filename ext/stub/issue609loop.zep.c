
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
#include "kernel/object.h"
#include "kernel/iterator.h"
#include "kernel/reference.h"
#include "kernel/operators.h"
#include "kernel/concat.h"
#include "kernel/array.h"
#include "kernel/fcall.h"
#include "kernel/exception.h"
#include "kernel/generator.h"


/**
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
ZEPHIR_INIT_CLASS(Stub_Issue609Loop)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue609Loop, stub, issue609loop, stub_issue609loop_method_entry, 0);

	{
		zval _zc0;
		array_init_size(&_zc0, 4);
		add_next_index_long(&_zc0, 1);
		add_next_index_long(&_zc0, 2);
		add_next_index_long(&_zc0, 3);
		zephir_declare_property_array(stub_issue609loop_ce, SL("items"), &_zc0, ZEND_ACC_PUBLIC);
	}

	zend_declare_property_long(stub_issue609loop_ce, SL("a"), 1, ZEND_ACC_PUBLIC);
	zend_declare_property_string(stub_issue609loop_ce, SL("b"), "x", ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_issue609loop_ce, SL("list"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue609Loop, values)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, a, v, _0, *_1, _3, _2$$3;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_2$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZEPHIR_INIT_NVAR(&_2$$3);
			zephir_mul_zval_long(&_2$$3, Z_REFVAL_P(&v), 2);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_assign(&v, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "last");
	zephir_reference_assign(&v, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Loop, keys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, a, k, v, _0, *_1, _2, _3$$3;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_INIT_VAR(&k);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, &_2);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			zval_ptr_dtor(&_2);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&k);
		ZVAL_COPY_VALUE(&k, &_2);
			ZEPHIR_INIT_NVAR(&_3$$3);
			ZEPHIR_INIT_NVAR(&_3$$3);
			ZEPHIR_CONCAT_VSV(&_3$$3, &k, "=", Z_REFVAL_P(&v));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_assign(&v, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, &k);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&v));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Loop, noKey)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, a, v, _0, *_1, _2$$3;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZVAL_LONG(&_2$$3, 0);
			zephir_reference_assign(&v, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Loop, boundKey)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, a, bound, k, v, _0, _1, *_2, _3, _4$$3, _5$$3;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&bound);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&k);
	zephir_make_local_reference(&k);
	zephir_memory_observe(&bound);
	zephir_make_local_reference(&bound);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	zephir_reference_bind(&bound, &k);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_foreach_init_reference(&_1, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_2 = zephir_foreach_next_reference(&_1, &_3);
		if (!_2) {
			break;
		}
		zephir_reference_bind(&v, _2);
		if (UNEXPECTED(EG(exception))) {
			zval_ptr_dtor(&_3);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_COPY_VALUE(&_0, &_3);
			ZEPHIR_INIT_NVAR(&_4$$3);
			ZEPHIR_CPY_WRT(&_4$$3, &_0);
			zephir_reference_assign(&k, &_4$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_4$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_5$$3);
			ZEPHIR_CPY_WRT(&_5$$3, Z_REFVAL_P(&bound));
			zephir_reference_assign(&v, &_5$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_5$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&bound));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Loop, parameter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, *v_byref, v_byref_sub, a, v, _0, *_1;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&v_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a_byref)
		Z_PARAM_ZVAL(v_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 2, 0, &a_byref, &v_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&v), v_byref);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			zephir_reference_increment(&v);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&v));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Loop, byReference)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, *v_byref, v_byref_sub, a, v, _0, *_1;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&v_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a_byref)
		Z_PARAM_ZVAL(v_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 2, 0, &a_byref, &v_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	zephir_reference_bind(&v, v_byref);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			zephir_reference_increment(&v);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Loop, captured)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a_byref, a_byref_sub, a, v, read, _0, _1, *_2, _3$$3, _4$$3;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&read);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_103__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "v"), &v);
	ZEPHIR_INIT_VAR(&read);
	zephir_create_closure_bound(&read, &_0, NULL, stub_103__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_foreach_init_reference(&_1, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_2 = zephir_foreach_next_reference(&_1, NULL);
		if (!_2) {
			break;
		}
		zephir_reference_bind(&v, _2);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_3$$3);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$3, &read, "__invoke", &_zephir_call_cache[0]);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_3$$3);
			zephir_mul_zval_long(&_3$$3, &_4$$3, 2);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_assign(&v, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(2, &_3$$3, &_4$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Loop, property)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval v, _0, _1, *_2, _3, *_4, _5$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);

	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 157);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_foreach_init_reference(&_1, &_0);
	zephir_reference_release(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_2 = zephir_foreach_next_reference(&_1, NULL);
		if (!_2) {
			break;
		}
		zephir_reference_bind(&v, _2);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			zephir_reference_increment(&v);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_static_property_reference(&_0, stub_issue609loop_ce, stub_issue609loop_ce, SL("list"), &_zephir_sprop_cache[0]);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_3);
	zephir_foreach_init_reference(&_3, &_0);
	zephir_reference_release(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_4 = zephir_foreach_next_reference(&_3, NULL);
		if (!_4) {
			break;
		}
		zephir_reference_bind(&v, _4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_5$$4);
			ZEPHIR_INIT_NVAR(&_5$$4);
			zephir_mul_zval_long(&_5$$4, Z_REFVAL_P(&v), 5);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_assign(&v, &_5$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_5$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 157, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_static_property_cached(&_0, stub_issue609loop_ce, stub_issue609loop_ce, SL("list"), &_zephir_sprop_cache[1], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Loop, propertyOf)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *name = NULL;
	zval *o, o_sub, name_zv, v, _0, _1, *_2;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(o)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	o = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	zephir_memory_observe(&_0);
	zephir_property_reference_zval(&_0, o, &name_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_foreach_init_reference(&_1, &_0);
	zephir_reference_release(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_2 = zephir_foreach_next_reference(&_1, NULL);
		if (!_2) {
			break;
		}
		zephir_reference_bind(&v, _2);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			zephir_reference_increment(&v);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(o, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Loop, element)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *k, k_sub, v, _0, _1, *_2, _3$$3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3$$3);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(k)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_fetch_params(1, 2, 0, &a, &k);
	zephir_memory_observe(&_0);
	zephir_array_fetch(&_0, a, k, PH_NOISY | PH_WRITE, "stub/issue609loop.zep", 119);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_foreach_init_reference(&_1, &_0);
	zephir_reference_release(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_2 = zephir_foreach_next_reference(&_1, NULL);
		if (!_2) {
			break;
		}
		zephir_reference_bind(&v, _2);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_3$$3);
			ZEPHIR_INIT_NVAR(&_3$$3);
			ZEPHIR_CONCAT_VS(&_3$$3, Z_REFVAL_P(&v), "!");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_assign(&v, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Loop, own)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval v, _0, *_1, _2$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$3);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);

	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, this_ptr);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZVAL_STRING(&_2$$3, "own");
			zephir_reference_assign(&v, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

PHP_METHOD(Stub_Issue609Loop, literal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval seen, _0;
	zval v, _1, *_2, _3$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&seen);
	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);

	ZEPHIR_INIT_VAR(&seen);
	array_init(&seen);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	zephir_foreach_init_reference(&_1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_2 = zephir_foreach_next_reference(&_1, NULL);
		if (!_2) {
			break;
		}
		zephir_reference_bind(&v, _2);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_3$$3);
			ZEPHIR_INIT_NVAR(&_3$$3);
			zephir_mul_zval_long(&_3$$3, Z_REFVAL_P(&v), 3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_assign(&v, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&seen, Z_REFVAL_P(&v), PH_SEPARATE, "stub/issue609loop.zep", 144);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&seen);
}

PHP_METHOD(Stub_Issue609Loop, result)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval seen;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a, a_sub, v, _0, _1, *_2, _3$$3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&seen);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&seen);
	array_init(&seen);
	{
		enum { zephir_call_flags = ZEPHIR_KEEP_REFERENCE };
		ZEPHIR_CALL_FUNCTION(&_0, "array_reverse", NULL, 10, a);
	}
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	zephir_foreach_init_reference(&_1, &_0);
	zephir_reference_release(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_2 = zephir_foreach_next_reference(&_1, NULL);
		if (!_2) {
			break;
		}
		zephir_reference_bind(&v, _2);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_3$$3);
			ZEPHIR_INIT_NVAR(&_3$$3);
			zephir_mul_zval_long(&_3$$3, Z_REFVAL_P(&v), 3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_assign(&v, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&seen, Z_REFVAL_P(&v), PH_SEPARATE, "stub/issue609loop.zep", 157);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, a);
	zephir_array_fast_append(return_value, &seen);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Loop, parentheses)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, a, v, _0, *_1, _2$$3;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZVAL_LONG(&_2$$3, 1);
			zephir_reference_assign(&v, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Loop, jumps)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, a, v, _0, *_1, _4, _2$$4, _3$$3;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			if (ZEPHIR_IS_LONG(Z_REFVAL_P(&v), 1)) {
				ZEPHIR_INIT_NVAR(&_2$$4);
				ZEPHIR_INIT_NVAR(&_2$$4);
				ZVAL_LONG(&_2$$4, 10);
				zephir_reference_assign(&v, &_2$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_release_temporaries(1, &_2$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				continue;
			}
			if (ZEPHIR_IS_LONG(Z_REFVAL_P(&v), 3)) {
				break;
			}
			ZEPHIR_INIT_NVAR(&_3$$3);
			ZEPHIR_INIT_NVAR(&_3$$3);
			ZVAL_LONG(&_3$$3, 5);
			zephir_reference_assign(&v, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "after");
	zephir_reference_assign(&v, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Loop, leaves)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, a, v, _0, *_1, _2$$3;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZVAL_LONG(&_2$$3, 9);
			zephir_reference_assign(&v, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_CCTOR(Z_REFVAL_P(&a));
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_NULL();
}

PHP_METHOD(Stub_Issue609Loop, caught)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a_byref, a_byref_sub, a, v, _5, _6, _0$$3, *_1$$3, _2$$4, _3$$4, _4$$4;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_4$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	/* try_start_1: */

		ZEPHIR_INIT_NVAR(&_0$$3);
		zephir_foreach_init_reference(&_0$$3, &a);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		while (1) {
			_1$$3 = zephir_foreach_next_reference(&_0$$3, NULL);
			if (!_1$$3) {
				break;
			}
			zephir_reference_bind(&v, _1$$3);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
				ZEPHIR_INIT_NVAR(&_2$$4);
				ZEPHIR_INIT_NVAR(&_2$$4);
				ZVAL_STRING(&_2$$4, "caught");
				zephir_reference_assign(&v, &_2$$4);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				zephir_release_temporaries(1, &_2$$4);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				ZEPHIR_INIT_NVAR(&_3$$4);
				object_init_ex(&_3$$4, zend_ce_exception);
				zephir_constructor_start(&_3$$4);
				ZEPHIR_INIT_NVAR(&_4$$4);
				ZVAL_STRING(&_4$$4, "stop");
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$4, "__construct", &_zephir_call_cache[0], &_4$$4);
				zephir_release_temporaries(1, &_4$$4);
				zephir_check_call_status_or_jump(try_end_1);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				zephir_constructor_finish(&_3$$4);
				zephir_throw_exception_debug(&_3$$4, "stub/issue609loop.zep", 213);
				goto try_end_1;

		}
		ZEPHIR_INIT_NVAR(&_0$$3);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		zephir_release_temporaries(2, &_0$$3, &_3$$4);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}

	try_end_1:

	if (EG(exception)) {
		zephir_release_temporaries(4, &_0$$3, &_2$$4, &_3$$4, &_4$$4);
		ZEPHIR_INIT_VAR(&_5);
		ZVAL_OBJ(&_5, EG(exception));
		Z_ADDREF_P(&_5);
		ZEPHIR_INIT_VAR(&_6);
		if (zephir_is_instance_of(&_5, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&_6, &_5);
			RETURN_CCTOR(Z_REFVAL_P(&a));
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_release_temporaries(2, &_5, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_NULL();
}

PHP_METHOD(Stub_Issue609Loop, grows)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_long n;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, a, v, _0, *_1, _2$$3;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	n = 0;
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			n++;
			if (n < 12) {
				zephir_array_append(&a, Z_REFVAL_P(&v), PH_SEPARATE, "stub/issue609loop.zep", 230);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZVAL_LONG(&_2$$3, n);
			zephir_reference_assign(&v, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Loop, shrinks)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval seen;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, *k, k_sub, a, v, _0, *_1;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&seen);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a_byref)
		Z_PARAM_ZVAL(k)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 2, 0, &a_byref, &k);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_INIT_VAR(&seen);
	array_init(&seen);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			zephir_array_append(&seen, Z_REFVAL_P(&v), PH_SEPARATE, "stub/issue609loop.zep", 244);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_unset(Z_REFVAL_P(&a), k, PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, &seen);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Loop, replaces)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval seen;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, *other, other_sub, a, v, _0, *_1, _2$$4;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&other_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&seen);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a_byref)
		Z_PARAM_ZVAL(other)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 2, 0, &a_byref, &other);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_INIT_VAR(&seen);
	array_init(&seen);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			if (zephir_fast_count_int(&seen) == 0) {
				ZEPHIR_INIT_NVAR(&_2$$4);
				ZEPHIR_CPY_WRT(&_2$$4, other);
				zephir_reference_assign(&a, &_2$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_release_temporaries(1, &_2$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_append(&seen, Z_REFVAL_P(&v), PH_SEPARATE, "stub/issue609loop.zep", 260);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, &seen);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Loop, addsProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zend_bool _3$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o_byref, o_byref_sub, o, k, v, _0, *_1, _2, _5$$3, _4$$4;

	ZVAL_UNDEF(&o_byref_sub);
	ZVAL_UNDEF(&o);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_4$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&o);
	zephir_make_local_reference(&o);
	zephir_fetch_params(1, 1, 0, &o_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&o), o_byref);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &o);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, &_2);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			zval_ptr_dtor(&_2);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&k);
		ZVAL_COPY_VALUE(&k, &_2);
			_3$$3 = ZEPHIR_IS_STRING(&k, "a");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_3$$3) {
				ZVAL_UNDEF(&_4$$4);
				ZVAL_LONG(&_4$$4, 5);
				zephir_update_property_zval_cached(Z_REFVAL_P(&o), ZEPHIR_INTERNED(_zephir_interned[0], "late"), 0, &_4$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_INIT_NVAR(&_5$$3);
			ZEPHIR_CPY_WRT(&_5$$3, &k);
			zephir_reference_assign(&v, &_5$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_5$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&o));
}

PHP_METHOD(Stub_Issue609Loop, nested)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, a, row, v, _0, *_1, _2$$3, *_3$$3, _4$$4;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&row);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$4);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&row);
	zephir_make_local_reference(&row);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&row, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_2$$3);
			zephir_foreach_init_reference(&_2$$3, &row);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			while (1) {
				_3$$3 = zephir_foreach_next_reference(&_2$$3, NULL);
				if (!_3$$3) {
					break;
				}
				zephir_reference_bind(&v, _3$$3);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
					ZEPHIR_INIT_NVAR(&_4$$4);
					ZEPHIR_INIT_NVAR(&_4$$4);
					zephir_mul_zval_long(&_4$$4, Z_REFVAL_P(&v), 2);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_reference_assign(&v, &_4$$4);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_release_temporaries(1, &_4$$4);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Loop, twice)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_foreach_cursor _6;
	HashPosition _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, a, v, _0, *_1, _2, _3, *_5, _7$$3;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_7$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_3);
	_4 = zephir_foreach_init(&_3, Z_REFVAL_P(&a), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_foreach_cursor_at(&_3, _4, 0);
	while (1) {
		_5 = zephir_foreach_next(&_3, &_6, 0, NULL);
		if (!_5) {
			break;
		}
		ZEPHIR_INIT_NVAR(&_2);
		ZVAL_COPY_DEREF(&_2, _5);
			ZEPHIR_INIT_NVAR(&_7$$3);
			ZEPHIR_CPY_WRT(&_7$$3, &_2);
			zephir_reference_assign(&v, &_7$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_7$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_3, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Loop, keepsCopy)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a_byref, a_byref_sub, a, copy, v, _0, *_1, _2$$3;

	ZVAL_UNDEF(&a_byref_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&copy);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &a_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&a), a_byref);
	ZEPHIR_CPY_WRT(&copy, Z_REFVAL_P(&a));
	ZEPHIR_INIT_NVAR(&_0);
	zephir_foreach_init_reference(&_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_1 = zephir_foreach_next_reference(&_0, NULL);
		if (!_1) {
			break;
		}
		zephir_reference_bind(&v, _1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZVAL_LONG(&_2$$3, 0);
			zephir_reference_assign(&v, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_2$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, &copy);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Loop, generate)
{
	zval *a, a_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	zephir_generator_create(return_value, this_ptr, stub_issue609loop_ce, zep_Stub_Issue609Loop_zephir_gen_step_generate, 1);
	zephir_generator_slot_set(return_value, 0, a);
	return;
}

void zep_Stub_Issue609Loop_zephir_gen_step_generate(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a, *zephir_gen, zephir_gen_sub, copy, v, _0, _1, *_2, _3$$3;
		ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&copy);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3$$3);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	ZEPHIR_OBS_NVAR(&v);
	zephir_make_local_reference(&v);
	ZEPHIR_OBS_NVAR(&copy);
	zephir_make_local_reference(&copy);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 6);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 0, &a);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &_0);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 2, &_1);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 3, &_3$$3);
	zephir_generator_restore_reference(zephir_gen, 4, &copy);
	zephir_generator_restore_reference(zephir_gen, 5, &v);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		default: break;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CPY_WRT(&_0, &a);
	zephir_reference_assign(&copy, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_foreach_init_reference(&_1, &copy);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_2 = zephir_foreach_next_reference(&_1, NULL);
		if (!_2) {
			break;
		}
		zephir_reference_bind(&v, _2);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_3$$3);
			ZEPHIR_INIT_NVAR(&_3$$3);
			zephir_mul_zval_long(&_3$$3, Z_REFVAL_P(&v), 2);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_assign(&v, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_generator_yield(zephir_gen, NULL, Z_REFVAL_P(&v), 1);
			zephir_generator_slot_set(zephir_gen, 0, &a);
		zephir_generator_slot_set(zephir_gen, 1, &_0);
		zephir_generator_slot_set(zephir_gen, 2, &_1);
		zephir_generator_slot_set(zephir_gen, 3, &_3$$3);
		zephir_generator_slot_set(zephir_gen, 4, &copy);
		zephir_generator_slot_set(zephir_gen, 5, &v);
			ZEPHIR_MM_RESTORE();
			return;
			zephir_yield_resume_1:;
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_generator_yield(zephir_gen, NULL, Z_REFVAL_P(&copy), 2);
	zephir_generator_slot_set(zephir_gen, 0, &a);
		zephir_generator_slot_set(zephir_gen, 1, &_0);
		zephir_generator_slot_set(zephir_gen, 2, &_1);
		zephir_generator_slot_set(zephir_gen, 3, &_3$$3);
		zephir_generator_slot_set(zephir_gen, 4, &copy);
		zephir_generator_slot_set(zephir_gen, 5, &v);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

void zephir_init_static_properties_Stub_Issue609Loop()
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _1;
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
		ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	zephir_update_static_property_cached(stub_issue609loop_ce, stub_issue609loop_ce, SL("list"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

