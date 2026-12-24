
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
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/array.h"
#include "kernel/operators.h"
#include "kernel/concat.h"
#include "kernel/iterator.h"
#include "kernel/string.h"


/**
 * What `??` shares with `isset`, `empty`, `fetch`, `?:` and `? :`. Every
 * method has a twin in Issue1824RelatedMirror, the same code in plain PHP.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
ZEPHIR_INIT_CLASS(Stub_Issue1824Related)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue1824Related, stub, issue1824related, stub_issue1824related_method_entry, 0);

	zend_declare_property_null(stub_issue1824related_ce, SL("value"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_issue1824related_ce, SL("arr"), ZEND_ACC_PROTECTED|ZEND_ACC_STATIC);
	{
		zval _zc0;
		array_init_size(&_zc0, 4);
		add_assoc_long_ex(&_zc0, SL("a"), 1);
		add_assoc_null_ex(&_zc0, SL("n"));
		zval _zc1;
		array_init_size(&_zc1, 2);
		add_assoc_long_ex(&_zc1, SL("e"), 2);
		add_assoc_zval_ex(&_zc0, SL("d"), &_zc1);
		zephir_declare_class_constant_array(stub_issue1824related_ce, SL("ARR"), &_zc0);
	}

	return SUCCESS;
}

PHP_METHOD(Stub_Issue1824Related, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "ab");
	ZVAL_LONG(&_1, 20);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", NULL, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 64, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue1824Related, issetNested)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824related.zep", 24);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_value_key(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "y"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_1);
}

PHP_METHOD(Stub_Issue1824Related, issetParenthesized)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824related.zep", 29);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_value_key(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "y"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_1);
}

PHP_METHOD(Stub_Issue1824Related, issetVariable)
{
	zend_bool _0;
	zval *a, a_sub, *k, k_sub;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&k_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(k)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &a, &k);
	_0 = zephir_array_isset_value(a, k);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue1824Related, emptyNested)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824related.zep", 39);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_isempty_dim_key(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "y"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_1);
}

PHP_METHOD(Stub_Issue1824Related, emptyVariable)
{
	zend_bool _0;
	zval *a, a_sub, *k, k_sub;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&k_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(k)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &a, &k);
	_0 = zephir_isempty_dim(a, k);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue1824Related, fetchNested)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, value, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	zephir_memory_observe(&value);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824related.zep", 51);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_key_fetch(&value, &_0, ZEPHIR_INTERNED(_zephir_interned[1], "y"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		RETURN_CCTOR(&value);
	}
	RETURN_MM_STRING("none");
}

PHP_METHOD(Stub_Issue1824Related, issetUndefinedStatic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zend_bool _1;
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_NULL(&_0);
	_1 = zephir_array_isset_value_key(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "x"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_1);
}

PHP_METHOD(Stub_Issue1824Related, issetStatic)
{
	zend_bool _1;
	zval *k, k_sub, _0;

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(k)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &k);
	zephir_read_static_property_cached(&_0, stub_issue1824related_ce, stub_issue1824related_ce, SL("arr"), &_zephir_sprop_cache[0], PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	_1 = zephir_array_isset_value(&_0, k);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_1);
}

PHP_METHOD(Stub_Issue1824Related, issetLateStatic)
{
	zend_bool _0;

	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	_0 = zephir_isset_static_property_cached(zephir_get_called_scope(execute_data), stub_issue1824related_ce, SL("late"), &_zephir_sprop_cache[0]);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue1824Related, issetLateStaticOffset)
{
	zend_bool _1;
	zval *k, k_sub, _0;

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(k)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &k);
	zephir_read_static_property_cached(&_0, zephir_get_called_scope(execute_data), stub_issue1824related_ce, SL("late"), &_zephir_sprop_cache[0], PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	_1 = zephir_array_isset_value(&_0, k);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_1);
}

PHP_METHOD(Stub_Issue1824Related, emptyLateStatic)
{
	zval _0;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	zephir_read_static_property_cached(&_0, zephir_get_called_scope(execute_data), stub_issue1824related_ce, SL("late"), &_zephir_sprop_cache[0], PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(ZEPHIR_IS_EMPTY(&_0));
}

PHP_METHOD(Stub_Issue1824Related, constantOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *k, k_sub, __$null, _2;

	ZVAL_UNDEF(&k_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(k)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &k);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 3, 0);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "a"), 1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "n"), &__$null, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	zephir_array_add_key_long(&_1, ZEPHIR_INTERNED(_zephir_interned[2], "e"), 2);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[3], "d"), &_1, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&_2);
	zephir_array_fetch(&_2, &_0, k, PH_NOISY, "stub/issue1824related.zep", 85);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_2);
}

PHP_METHOD(Stub_Issue1824Related, twoShortTernaries)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a, a_sub, *b, b_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, a);
	if (!(zephir_is_true(&_0))) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 1);
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, b);
	if (!(zephir_is_true(&_1))) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_LONG(&_1, 2);
	}
	ZEPHIR_RETURN_CALL_FUNCTION("max", NULL, 43, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, twoTernaries)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a, a_sub, *b, b_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_INIT_VAR(&_0);
	if (zephir_is_true(a)) {
		ZEPHIR_CPY_WRT(&_0, a);
	} else {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 1);
	}
	ZEPHIR_INIT_VAR(&_1);
	if (zephir_is_true(b)) {
		ZEPHIR_CPY_WRT(&_1, b);
	} else {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_LONG(&_1, 2);
	}
	ZEPHIR_RETURN_CALL_FUNCTION("max", NULL, 43, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, ternariesInAnArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, *c, c_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
		Z_PARAM_ZVAL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 3, 0, &a, &b, &c);
	zephir_create_array(return_value, 5, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, b, "z");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, a);
	if (!(zephir_is_true(&_1))) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_LONG(&_1, 1);
	}
	zephir_array_fast_append(return_value, &_1);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, c, "w");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	if (zephir_is_true(b)) {
		ZEPHIR_CPY_WRT(&_0, b);
	} else {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 5);
	}
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_CPY_WRT(&_1, c);
	if (!(zephir_is_true(&_1))) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_LONG(&_1, 6);
	}
	zephir_array_fast_append(return_value, &_1);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, ternariesInACall)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a, a_sub, *b, b_sub, *c, c_sub, _0, _1, _2, _3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
		Z_PARAM_ZVAL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 3, 0, &a, &b, &c);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, b, "z");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, a);
	if (!(zephir_is_true(&_1))) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_LONG(&_1, 1);
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_CONCAT_VS(&_2, c, "w");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "%s-%s-%s");
	ZEPHIR_RETURN_CALL_FUNCTION("sprintf", NULL, 20, &_3, &_0, &_1, &_2);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, ternariesConcatenated)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, *c, c_sub, _0, _1, _2;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
		Z_PARAM_ZVAL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 3, 0, &a, &b, &c);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, a, "x");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, b);
	if (!(zephir_is_true(&_1))) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_STRING(&_1, "y");
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_CONCAT_VS(&_2, c, "z");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CONCAT_VVV(return_value, &_0, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, shortTernaryLoop)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_foreach_cursor _6;
	HashPosition _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, x, n, _0, _3, *_5, _1$$3, _2$$3, _7$$4;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&n);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_7$$4);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&n);
	ZVAL_LONG(&n, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, a);
	if (!(zephir_is_true(&_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		zephir_create_array(&_1$$3, 2, 0);
		ZEPHIR_INIT_VAR(&_2$$3);
		ZVAL_LONG(&_2$$3, 1);
		zephir_array_fast_append(&_1$$3, &_2$$3);
		ZEPHIR_INIT_NVAR(&_2$$3);
		ZVAL_LONG(&_2$$3, 2);
		zephir_array_fast_append(&_1$$3, &_2$$3);
		ZEPHIR_CPY_WRT(&_0, &_1$$3);
	}
	ZEPHIR_INIT_NVAR(&_3);
	_4 = zephir_foreach_init(&_3, &_0, 0);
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
		ZEPHIR_INIT_NVAR(&x);
		ZVAL_COPY_DEREF(&x, _5);
			ZEPHIR_INIT_NVAR(&_7$$4);
			zephir_add_function(&_7$$4, &n, &x);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&n, &_7$$4);
	}
	ZEPHIR_INIT_NVAR(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&n);
}

PHP_METHOD(Stub_Issue1824Related, ternaryLoop)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_foreach_cursor _5;
	HashPosition _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, x, n, _0, _1, _2, *_4, _6$$3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&n);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_6$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&n);
	ZVAL_LONG(&n, 0);
	ZEPHIR_INIT_VAR(&_0);
	if (zephir_is_true(a)) {
		ZEPHIR_CPY_WRT(&_0, a);
	} else {
		ZEPHIR_INIT_VAR(&_1);
		zephir_create_array(&_1, 2, 0);
		ZEPHIR_INIT_VAR(&_2);
		ZVAL_LONG(&_2, 1);
		zephir_array_fast_append(&_1, &_2);
		ZEPHIR_INIT_NVAR(&_2);
		ZVAL_LONG(&_2, 2);
		zephir_array_fast_append(&_1, &_2);
		ZEPHIR_CPY_WRT(&_0, &_1);
	}
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &_0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_foreach_cursor_at(&_2, _3, 0);
	while (1) {
		_4 = zephir_foreach_next(&_2, &_5, 0, NULL);
		if (!_4) {
			break;
		}
		ZEPHIR_INIT_NVAR(&x);
		ZVAL_COPY_DEREF(&x, _4);
			ZEPHIR_INIT_NVAR(&_6$$3);
			zephir_add_function(&_6$$3, &n, &x);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&n, &_6$$3);
	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&n);
}

PHP_METHOD(Stub_Issue1824Related, callInATernary)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *c, c_sub, *a, a_sub, *b, b_sub, _0, _1, _2;

	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(c)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 3, 0, &c, &a, &b);
	ZEPHIR_INIT_VAR(&_0);
	if (zephir_is_true(c)) {
		ZEPHIR_INIT_VAR(&_1);
		ZEPHIR_CONCAT_VS(&_1, a, "x");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_2);
		ZEPHIR_CONCAT_VS(&_2, b, "y");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_FUNCTION(&_0, "max", NULL, 43, &_1, &_2);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 1);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824Related, drop)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "gone");
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 64, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "zz");
	ZVAL_LONG(&_1, 20);
	ZEPHIR_RETURN_CALL_FUNCTION("str_repeat", NULL, 25, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, keepsValueAcrossTernary)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *c, c_sub, x, y, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&y);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &c);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "k");
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "issetStatic", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	zephir_memory_observe(&x);
	zephir_read_property_cached(&x, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 64, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(c)) {
		ZEPHIR_CALL_METHOD_CACHED(&y, this_ptr, "drop", &_zephir_call_cache[1]);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&y);
		ZVAL_LONG(&y, 1);
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, &x);
	zephir_array_fast_append(return_value, &y);
	zephir_memory_observe(&_1);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 64, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_1);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, keepsValueAcrossShortTernary)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *c, c_sub, x, y, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&y);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &c);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "k");
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "issetStatic", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	zephir_memory_observe(&x);
	zephir_read_property_cached(&x, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 64, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CPY_WRT(&_0, c);
	if (!(zephir_is_true(&_0))) {
		ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "drop", &_zephir_call_cache[1]);
		zephir_check_call_status();
	}
	ZEPHIR_CPY_WRT(&y, &_0);
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, &x);
	zephir_array_fast_append(return_value, &y);
	zephir_memory_observe(&_1);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 64, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_1);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, readsItselfInBranches)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c, c_sub, *x = NULL, x_sub, _0$$3, _1$$4;

	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$4);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(c)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &c, &x);
	ZEPHIR_SEPARATE_PARAM(x);
	if (zephir_is_true(c)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		ZEPHIR_CONCAT_VS(&_0$$3, x, "a");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(x, &_0$$3);
	} else {
		ZEPHIR_INIT_VAR(&_1$$4);
		ZEPHIR_CONCAT_VS(&_1$$4, x, "b");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(x, &_1$$4);
	}
	RETVAL_ZVAL(x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, arrayOfItselfInBranches)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c, c_sub, *x = NULL, x_sub, _0$$3, _1$$4, _2$$4;

	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$4);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(c)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 0, &c, &x);
	ZEPHIR_SEPARATE_PARAM(x);
	if (zephir_is_true(c)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		zephir_create_array(&_0$$3, 1, 0);
		zephir_array_fast_append(&_0$$3, x);
		ZEPHIR_CPY_WRT(x, &_0$$3);
	} else {
		ZEPHIR_INIT_VAR(&_1$$4);
		zephir_create_array(&_1$$4, 2, 0);
		zephir_array_fast_append(&_1$$4, x);
		ZEPHIR_INIT_VAR(&_2$$4);
		ZVAL_LONG(&_2$$4, 1);
		zephir_array_fast_append(&_1$$4, &_2$$4);
		ZEPHIR_CPY_WRT(x, &_1$$4);
	}
	RETVAL_ZVAL(x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, ternaryOfItselfInBranches)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c, c_sub, *x = NULL, x_sub, _0$$3, _1$$5;

	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$5);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(c)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &c, &x);
	ZEPHIR_SEPARATE_PARAM(x);
	if (zephir_is_true(c)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		ZEPHIR_CPY_WRT(&_0$$3, x);
		if (!(zephir_is_true(&_0$$3))) {
			ZEPHIR_INIT_NVAR(&_0$$3);
			ZVAL_LONG(&_0$$3, 1);
		}
		ZEPHIR_CPY_WRT(x, &_0$$3);
	} else {
		ZEPHIR_INIT_VAR(&_1$$5);
		if (zephir_is_true(x)) {
			ZEPHIR_CPY_WRT(&_1$$5, x);
		} else {
			ZEPHIR_INIT_NVAR(&_1$$5);
			ZVAL_LONG(&_1$$5, 2);
		}
		ZEPHIR_CPY_WRT(x, &_1$$5);
	}
	RETVAL_ZVAL(x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, coalesceOfItselfInBranches)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c, c_sub, *x = NULL, x_sub, _0$$3, _1$$5;

	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$5);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(c)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &c, &x);
	ZEPHIR_SEPARATE_PARAM(x);
	if (zephir_is_true(c)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		ZEPHIR_CPY_WRT(&_0$$3, x);
		if (Z_TYPE_P(&_0$$3) == IS_NULL) {
			ZEPHIR_INIT_NVAR(&_0$$3);
			ZVAL_LONG(&_0$$3, 1);
		}
		ZEPHIR_CPY_WRT(x, &_0$$3);
		ZEPHIR_INIT_NVAR(&_0$$3);
	} else {
		ZEPHIR_INIT_VAR(&_1$$5);
		ZEPHIR_CPY_WRT(&_1$$5, x);
		if (Z_TYPE_P(&_1$$5) == IS_NULL) {
			ZEPHIR_INIT_NVAR(&_1$$5);
			ZVAL_LONG(&_1$$5, 2);
		}
		ZEPHIR_CPY_WRT(x, &_1$$5);
		ZEPHIR_INIT_NVAR(&_1$$5);
	}
	RETVAL_ZVAL(x, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, readBeforeItIsAssigned)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c, c_sub, *x = NULL, x_sub, y, _0$$4;

	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&y);
	ZVAL_UNDEF(&_0$$4);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(c)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &c, &x);
	ZEPHIR_SEPARATE_PARAM(x);
	if (zephir_is_true(c)) {
		ZEPHIR_CPY_WRT(&y, x);
		ZEPHIR_INIT_NVAR(x);
		ZVAL_LONG(x, 1);
	} else {
		ZEPHIR_INIT_VAR(&_0$$4);
		zephir_create_array(&_0$$4, 1, 0);
		zephir_array_fast_append(&_0$$4, x);
		ZEPHIR_CPY_WRT(&y, &_0$$4);
		ZEPHIR_INIT_NVAR(x);
		ZVAL_LONG(x, 2);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, x);
	zephir_array_fast_append(return_value, &y);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, readInACondition)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c, c_sub, *x = NULL, x_sub, y;

	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&y);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(c)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &c, &x);
	ZEPHIR_SEPARATE_PARAM(x);
	ZEPHIR_INIT_VAR(&y);
	ZVAL_NULL(&y);
	if (zephir_is_true(c)) {
		ZEPHIR_INIT_NVAR(x);
		ZVAL_LONG(x, 1);
	} else if (zephir_is_true(x)) {
		ZEPHIR_CPY_WRT(&y, x);
		ZEPHIR_INIT_NVAR(x);
		ZVAL_LONG(x, 2);
	} else {
		ZEPHIR_INIT_NVAR(x);
		ZVAL_LONG(x, 3);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, x);
	zephir_array_fast_append(return_value, &y);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, readInACall)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c, c_sub, *x = NULL, x_sub, y;

	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&y);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(c)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &c, &x);
	ZEPHIR_SEPARATE_PARAM(x);
	ZEPHIR_INIT_VAR(&y);
	ZVAL_LONG(&y, 0);
	if (zephir_is_true(c)) {
		ZEPHIR_INIT_NVAR(&y);
		zephir_fast_strtoupper(&y, x);
		ZEPHIR_INIT_NVAR(x);
		ZVAL_LONG(x, 1);
	} else {
		ZEPHIR_INIT_NVAR(x);
		ZVAL_LONG(x, 3);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, x);
	zephir_array_fast_append(return_value, &y);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Related, assignedBeforeTheBranches)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c, c_sub, x, _0$$3, _1$$4;

	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$4);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &c);
	ZEPHIR_INIT_VAR(&x);
	ZVAL_STRING(&x, "local");
	if (zephir_is_true(c)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		ZEPHIR_CONCAT_VS(&_0$$3, &x, "a");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&x, &_0$$3);
	} else {
		ZEPHIR_INIT_VAR(&_1$$4);
		ZEPHIR_CONCAT_VS(&_1$$4, &x, "b");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&x, &_1$$4);
	}
	RETURN_CCTOR(&x);
}

PHP_METHOD(Stub_Issue1824Related, nullWhenUnassigned)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c_param = NULL, x;
	zend_bool c;

	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &c_param);
	ZEPHIR_INIT_VAR(&x);
	if (c) {
		ZEPHIR_INIT_NVAR(&x);
		ZVAL_LONG(&x, 1);
	}
	RETURN_CCTOR(&x);
}

PHP_METHOD(Stub_Issue1824Related, identicalToNullWhenUnassigned)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c_param = NULL, x;
	zend_bool c;

	ZVAL_UNDEF(&x);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &c_param);
	ZEPHIR_INIT_VAR(&x);
	if (c) {
		ZEPHIR_INIT_NVAR(&x);
		ZVAL_LONG(&x, 1);
	}
	RETURN_MM_BOOL(Z_TYPE_P(&x) == IS_NULL);
}

PHP_METHOD(Stub_Issue1824Related, passedWhenUnassigned)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c_param = NULL, x, _0;
	zend_bool c;

	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &c_param);
	ZEPHIR_INIT_VAR(&x);
	if (c) {
		ZEPHIR_INIT_NVAR(&x);
		ZVAL_LONG(&x, 1);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &x);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_BOOL(&_0, (Z_TYPE_P(&x) == IS_NULL));
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

void zephir_init_static_properties_Stub_Issue1824Related()
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
		ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "k"), 1);
	zephir_update_static_property_cached(stub_issue1824related_ce, stub_issue1824related_ce, SL("arr"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

