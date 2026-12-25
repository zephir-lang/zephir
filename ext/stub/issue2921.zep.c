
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
#include "kernel/concat.h"
#include "kernel/array.h"
#include "kernel/operators.h"
#include "kernel/string.h"
#include "kernel/iterator.h"
#include "kernel/reference.h"
#include "kernel/exception.h"
#include "ext/spl/spl_array.h"


/**
 * Expressions that run code after they have read a property or an element.
 * Every method has a twin in Issue2921Mirror, the same code in plain PHP.
 *
 * `change()` replaces what `fill()` stored with strings of the same size, so
 * the memory of a freed value is reused at once and shows in the result. Every
 * method gets an object whose magic methods call `change()`.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2921
 */
ZEPHIR_INIT_CLASS(Stub_Issue2921)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2921, stub, issue2921, stub_issue2921_method_entry, 0);

	zend_declare_property_string(stub_issue2921_ce, SL("str"), "", ZEND_ACC_PUBLIC);
	zend_declare_property_string(stub_issue2921_ce, SL("num"), "", ZEND_ACC_PUBLIC);
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(stub_issue2921_ce, SL("arr"), &_zc0, ZEND_ACC_PUBLIC);
	}

	zend_declare_property_null(stub_issue2921_ce, SL("obj"), ZEND_ACC_PUBLIC);
	zend_declare_property_string(stub_issue2921_ce, SL("st"), "", ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	zend_declare_property_null(stub_issue2921_ce, SL("sarr"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	zend_declare_property_null(stub_issue2921_ce, SL("sobj"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	zend_declare_property_string(stub_issue2921_ce, SL("prot"), "", ZEND_ACC_PROTECTED);
	zend_declare_property_string(stub_issue2921_ce, SL("priv"), "", ZEND_ACC_PRIVATE);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue2921, fill)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zval _8, _10, _14, _15;
	zval other, _0, _1, _2, _4, _5, _6, _7, _9, _11, _12, _13;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_3 = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&other);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_15);
	ZEND_TLS zend_string *_zephir_interned[9];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "a");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "0");
	ZVAL_LONG(&_1, 39);
	ZEPHIR_CALL_FUNCTION(&_4, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_5);
	ZEPHIR_CONCAT_VS(&_5, &_4, "7");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "num"), 137, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "b");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_6, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "prot"), 138, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "c");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_7, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "priv"), 139, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_8);
	zephir_create_array(&_8, 3, 0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "d");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_9, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_array_update_key(&_8, ZEPHIR_INTERNED(_zephir_interned[4], "k"), &_9, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_10);
	zephir_create_array(&_10, 2, 0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "e");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_9, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_array_fast_append(&_10, &_9);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "f");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_9, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_array_fast_append(&_10, &_9);
	zephir_array_update_key(&_8, ZEPHIR_INTERNED(_zephir_interned[5], "l"), &_10, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_long(&_8, ZEPHIR_INTERNED(_zephir_interned[6], "m"), 1);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "arr"), 140, &_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	object_init_ex(&_0, stub_issue2921_ce);
	if (zephir_has_constructor(&_0)) {
		zephir_constructor_start(&_0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0);
	}

	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "obj"), 141, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_9);
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "obj"), 141, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_11);
	ZVAL_STRING(&_11, "g");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_12, "str_repeat", &_3, 25, &_11, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(&_9, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 0, &_12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_9);
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "obj"), 141, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_10);
	zephir_create_array(&_10, 2, 0);
	ZEPHIR_INIT_NVAR(&_11);
	ZVAL_STRING(&_11, "h");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_13, "str_repeat", &_3, 25, &_11, &_1);
	zephir_check_call_status();
	zephir_array_update_key(&_10, ZEPHIR_INTERNED(_zephir_interned[4], "k"), &_13, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_14);
	zephir_create_array(&_14, 1, 0);
	ZEPHIR_INIT_NVAR(&_11);
	ZVAL_STRING(&_11, "i");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_13, "str_repeat", &_3, 25, &_11, &_1);
	zephir_check_call_status();
	zephir_array_fast_append(&_14, &_13);
	zephir_array_update_key(&_10, ZEPHIR_INTERNED(_zephir_interned[5], "l"), &_14, PH_COPY | PH_SEPARATE);
	zephir_update_property_zval_cached(&_9, ZEPHIR_INTERNED(_zephir_interned[7], "arr"), 0, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_11);
	ZVAL_STRING(&_11, "j");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_13, "str_repeat", &_3, 25, &_11, &_1);
	zephir_check_call_status();
	zephir_update_static_property_cached(stub_issue2921_ce, stub_issue2921_ce, SL("st"), &_zephir_sprop_cache[0], &_13);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_14);
	zephir_create_array(&_14, 2, 0);
	ZEPHIR_INIT_NVAR(&_11);
	ZVAL_STRING(&_11, "k");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_13, "str_repeat", &_3, 25, &_11, &_1);
	zephir_check_call_status();
	zephir_array_update_key(&_14, ZEPHIR_INTERNED(_zephir_interned[4], "k"), &_13, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_15);
	zephir_create_array(&_15, 1, 0);
	ZEPHIR_INIT_NVAR(&_11);
	ZVAL_STRING(&_11, "l");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_13, "str_repeat", &_3, 25, &_11, &_1);
	zephir_check_call_status();
	zephir_array_fast_append(&_15, &_13);
	zephir_array_update_key(&_14, ZEPHIR_INTERNED(_zephir_interned[5], "l"), &_15, PH_COPY | PH_SEPARATE);
	zephir_update_static_property_cached(stub_issue2921_ce, stub_issue2921_ce, SL("sarr"), &_zephir_sprop_cache[1], &_14);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_11);
	object_init_ex(&_11, stub_issue2921_ce);
	if (zephir_has_constructor(&_11)) {
		zephir_constructor_start(&_11);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_11, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_11);
	}

	ZEPHIR_CPY_WRT(&other, &_11);
	ZEPHIR_INIT_NVAR(&_11);
	ZEPHIR_INIT_NVAR(&_11);
	ZVAL_STRING(&_11, "m");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_13, "str_repeat", &_3, 25, &_11, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(&other, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 0, &_13);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_static_property_cached(stub_issue2921_ce, stub_issue2921_ce, SL("sobj"), &_zephir_sprop_cache[2], &other);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2921, change)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zval _8, _10, _11;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_3 = NULL;
	zval *result = NULL, result_sub, __$null, _0, _1, _2, _4, _5, _6, _7, _9;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&result_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZEND_TLS zend_string *_zephir_interned[8];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[3];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(result)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	zephir_fetch_params(1, 0, 1, &result);
	if (!result) {
		result = &result_sub;
		ZEPHIR_INIT_VAR(result);
		ZVAL_STRING(result, "z");
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "1");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "0");
	ZVAL_LONG(&_1, 39);
	ZEPHIR_CALL_FUNCTION(&_4, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_5);
	ZEPHIR_CONCAT_VS(&_5, &_4, "2");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "num"), 137, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "3");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_6, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "prot"), 138, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "4");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_7, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "priv"), 139, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_8);
	zephir_create_array(&_8, 2, 0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "5");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_9, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_array_update_key(&_8, ZEPHIR_INTERNED(_zephir_interned[4], "k"), &_9, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_10);
	zephir_create_array(&_10, 1, 0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "6");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_9, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_array_fast_append(&_10, &_9);
	zephir_array_update_key(&_8, ZEPHIR_INTERNED(_zephir_interned[5], "l"), &_10, PH_COPY | PH_SEPARATE);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "arr"), 140, &_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "obj"), 141, &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "7");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_9, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_update_static_property_cached(stub_issue2921_ce, stub_issue2921_ce, SL("st"), &_zephir_sprop_cache[0], &_9);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_10);
	zephir_create_array(&_10, 2, 0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "8");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_9, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_array_update_key(&_10, ZEPHIR_INTERNED(_zephir_interned[4], "k"), &_9, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_11);
	zephir_create_array(&_11, 1, 0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "9");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_9, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_array_fast_append(&_11, &_9);
	zephir_array_update_key(&_10, ZEPHIR_INTERNED(_zephir_interned[5], "l"), &_11, PH_COPY | PH_SEPARATE);
	zephir_update_static_property_cached(stub_issue2921_ce, stub_issue2921_ce, SL("sarr"), &_zephir_sprop_cache[1], &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_static_property_cached(stub_issue2921_ce, stub_issue2921_ce, SL("sobj"), &_zephir_sprop_cache[2], &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(result, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2921, two)
{
	zval *a, a_sub, *b, b_sub;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &a, &b);
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, a);
	zephir_array_fast_append(return_value, b);
	return;
}

PHP_METHOD(Stub_Issue2921, text)
{
	zval *a = NULL, a_sub, __$null;

	ZVAL_UNDEF(&a_sub);
	ZVAL_NULL(&__$null);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(0, 1, &a);
	if (!a) {
		a = &a_sub;
		a = &__$null;
	}
	RETURN_MEMBER_TYPED(getThis(), "str", IS_STRING);
}

PHP_METHOD(Stub_Issue2921, concat)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[50];
	zend_bool _46;
	zval _38;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *magic, magic_sub, r, _0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _39, _40, _41, _42, _43, _44, _45, _47, _48;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&magic_sub);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_22);
	ZVAL_UNDEF(&_23);
	ZVAL_UNDEF(&_24);
	ZVAL_UNDEF(&_25);
	ZVAL_UNDEF(&_26);
	ZVAL_UNDEF(&_27);
	ZVAL_UNDEF(&_28);
	ZVAL_UNDEF(&_29);
	ZVAL_UNDEF(&_30);
	ZVAL_UNDEF(&_31);
	ZVAL_UNDEF(&_32);
	ZVAL_UNDEF(&_33);
	ZVAL_UNDEF(&_34);
	ZVAL_UNDEF(&_35);
	ZVAL_UNDEF(&_36);
	ZVAL_UNDEF(&_37);
	ZVAL_UNDEF(&_39);
	ZVAL_UNDEF(&_40);
	ZVAL_UNDEF(&_41);
	ZVAL_UNDEF(&_42);
	ZVAL_UNDEF(&_43);
	ZVAL_UNDEF(&_44);
	ZVAL_UNDEF(&_45);
	ZVAL_UNDEF(&_47);
	ZVAL_UNDEF(&_48);
	ZVAL_UNDEF(&_38);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[21];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(magic)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 50, __func__);
	zephir_fetch_params(1, 1, 0, &magic);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[1], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_CONCAT_VV(&_3, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_3, PH_SEPARATE, "stub/issue2921.zep", 83);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_memory_observe(&_4);
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "change", &_zephir_call_cache[3], &_2);
	zephir_check_call_status();
	zephir_read_property_cached(&_6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_7);
	ZEPHIR_CONCAT_SVVV(&_7, "x", &_4, &_5, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_7, PH_SEPARATE, "stub/issue2921.zep", 85);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[4]);
	zephir_check_call_status();
	zephir_memory_observe(&_8);
	zephir_read_property_cached(&_8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "prot"), 138, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_9);
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "priv"), 139, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "change", &_zephir_call_cache[5], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_11);
	ZEPHIR_CONCAT_VVV(&_11, &_8, &_9, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_11, PH_SEPARATE, "stub/issue2921.zep", 87);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[6]);
	zephir_check_call_status();
	zephir_read_property_cached(&_12, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_13);
	zephir_array_fetch_key(&_13, &_12, ZEPHIR_INTERNED(_zephir_interned[4], "k"), PH_NOISY, "stub/issue2921.zep", 89);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_14, this_ptr, "change", &_zephir_call_cache[7], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_15);
	ZEPHIR_CONCAT_VV(&_15, &_13, &_14);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_15, PH_SEPARATE, "stub/issue2921.zep", 89);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[8]);
	zephir_check_call_status();
	zephir_memory_observe(&_16);
	zephir_read_static_property_cached(&_16, stub_issue2921_ce, stub_issue2921_ce, SL("st"), &_zephir_sprop_cache[0], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_17, this_ptr, "change", &_zephir_call_cache[9], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_18);
	ZEPHIR_CONCAT_VV(&_18, &_16, &_17);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_18, PH_SEPARATE, "stub/issue2921.zep", 91);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[10]);
	zephir_check_call_status();
	zephir_memory_observe(&_19);
	zephir_read_property_cached(&_19, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_20);
	zephir_read_property_cached(&_20, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_21, this_ptr, "change", &_zephir_call_cache[11], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_22);
	ZEPHIR_CONCAT_VV(&_22, &_20, &_21);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_23);
	ZEPHIR_CONCAT_VV(&_23, &_19, &_22);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_23, PH_SEPARATE, "stub/issue2921.zep", 93);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[12]);
	zephir_check_call_status();
	zephir_memory_observe(&_24);
	zephir_read_property_cached(&_24, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_25);
	zephir_read_property_cached(&_26, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "num"), 137, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_26)) {
		ZEPHIR_INIT_NVAR(&_2);
		ZVAL_STRING(&_2, "z");
		ZEPHIR_CALL_METHOD_CACHED(&_25, this_ptr, "change", &_zephir_call_cache[13], &_2);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&_25);
		ZVAL_STRING(&_25, "n");
	}
	ZEPHIR_INIT_VAR(&_27);
	ZEPHIR_CONCAT_VV(&_27, &_24, &_25);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_27, PH_SEPARATE, "stub/issue2921.zep", 95);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[14]);
	zephir_check_call_status();
	zephir_memory_observe(&_28);
	zephir_read_property_cached(&_28, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_29);
	zephir_array_fetch_key(&_29, magic, ZEPHIR_INTERNED(_zephir_interned[4], "k"), PH_NOISY, "stub/issue2921.zep", 97);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_30);
	ZEPHIR_CONCAT_VV(&_30, &_28, &_29);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_30, PH_SEPARATE, "stub/issue2921.zep", 97);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[15]);
	zephir_check_call_status();
	zephir_memory_observe(&_31);
	zephir_read_property_cached(&_31, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_32);
	zephir_read_property_cached(&_32, magic, ZEPHIR_INTERNED(_zephir_interned[6], "name"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_33);
	ZEPHIR_CONCAT_VV(&_33, &_31, &_32);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_33, PH_SEPARATE, "stub/issue2921.zep", 99);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[16]);
	zephir_check_call_status();
	zephir_memory_observe(&_34);
	zephir_read_property_cached(&_34, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_35);
	zephir_read_property_cached(&_35, magic, ZEPHIR_INTERNED(_zephir_interned[6], "name"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_36);
	ZEPHIR_CONCAT_VV(&_36, &_34, &_35);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_36, PH_SEPARATE, "stub/issue2921.zep", 101);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[17]);
	zephir_check_call_status();
	zephir_memory_observe(&_37);
	zephir_read_property_cached(&_37, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_cast_to_string(&_38, magic);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_39);
	ZEPHIR_CONCAT_VV(&_39, &_37, &_38);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_39, PH_SEPARATE, "stub/issue2921.zep", 103);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[18]);
	zephir_check_call_status();
	zephir_memory_observe(&_40);
	zephir_read_property_cached(&_40, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	zephir_fast_trim(&_2, magic, NULL , ZEPHIR_TRIM_BOTH);
	ZEPHIR_INIT_VAR(&_41);
	ZEPHIR_CONCAT_VV(&_41, &_40, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_41, PH_SEPARATE, "stub/issue2921.zep", 105);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[19]);
	zephir_check_call_status();
	zephir_memory_observe(&_42);
	zephir_read_property_cached(&_42, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_43);
	ZVAL_LONG(&_43, zephir_fast_count_int(magic));
	ZEPHIR_INIT_VAR(&_44);
	ZEPHIR_CONCAT_VV(&_44, &_42, &_43);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_44, PH_SEPARATE, "stub/issue2921.zep", 107);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[20]);
	zephir_check_call_status();
	zephir_memory_observe(&_45);
	zephir_read_property_cached(&_45, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_46 = zephir_array_isset_value_key(magic, ZEPHIR_INTERNED(_zephir_interned[4], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_47);
	ZVAL_BOOL(&_47, _46);
	ZEPHIR_INIT_VAR(&_48);
	ZEPHIR_CONCAT_VV(&_48, &_45, &_47);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_48, PH_SEPARATE, "stub/issue2921.zep", 109);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, comparison)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[37];
	zend_bool _5, _8, _15, _18, _21, _24, _28, _32, _37, _41;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_2 = NULL;
	zval *magic, magic_sub, a, r, _0, _1, _3, _4, _6, _7, _9, _10, _11, _12, _13, _14, _16, _17, _19, _20, _22, _23, _25, _26, _27, _29, _30, _31, _33, _34, _35, _36, _38, _39, _40, _42, _43, _44;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&magic_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_22);
	ZVAL_UNDEF(&_23);
	ZVAL_UNDEF(&_25);
	ZVAL_UNDEF(&_26);
	ZVAL_UNDEF(&_27);
	ZVAL_UNDEF(&_29);
	ZVAL_UNDEF(&_30);
	ZVAL_UNDEF(&_31);
	ZVAL_UNDEF(&_33);
	ZVAL_UNDEF(&_34);
	ZVAL_UNDEF(&_35);
	ZVAL_UNDEF(&_36);
	ZVAL_UNDEF(&_38);
	ZVAL_UNDEF(&_39);
	ZVAL_UNDEF(&_40);
	ZVAL_UNDEF(&_42);
	ZVAL_UNDEF(&_43);
	ZVAL_UNDEF(&_44);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[27];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(magic)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 37, __func__);
	zephir_fetch_params(1, 1, 0, &magic);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "a");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&a, "str_repeat", &_2, 25, &_0, &_1);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_memory_observe(&_3);
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "change", &_zephir_call_cache[1], &a);
	zephir_check_call_status();
	_5 = ZEPHIR_IS_EQUAL(&_3, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _5);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 120);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_memory_observe(&_6);
	zephir_read_property_cached(&_6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "change", &_zephir_call_cache[3], &a);
	zephir_check_call_status();
	_8 = !ZEPHIR_IS_EQUAL(&_6, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _8);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 122);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[4]);
	zephir_check_call_status();
	zephir_memory_observe(&_9);
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "change", &_zephir_call_cache[5], &a);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, ZEPHIR_IS_IDENTICAL(&_9, &_10));
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 124);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[6]);
	zephir_check_call_status();
	zephir_memory_observe(&_11);
	zephir_read_property_cached(&_11, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_12, this_ptr, "change", &_zephir_call_cache[7], &a);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, !ZEPHIR_IS_IDENTICAL(&_11, &_12));
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 126);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[8]);
	zephir_check_call_status();
	zephir_memory_observe(&_13);
	zephir_read_property_cached(&_13, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_1, 5);
	ZEPHIR_CALL_METHOD_CACHED(&_14, this_ptr, "change", &_zephir_call_cache[9], &_1);
	zephir_check_call_status();
	_15 = ZEPHIR_LT(&_13, &_14);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _15);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 128);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[10]);
	zephir_check_call_status();
	zephir_memory_observe(&_16);
	zephir_read_property_cached(&_16, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_1, 5);
	ZEPHIR_CALL_METHOD_CACHED(&_17, this_ptr, "change", &_zephir_call_cache[11], &_1);
	zephir_check_call_status();
	_18 = ZEPHIR_LE(&_16, &_17);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _18);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 130);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[12]);
	zephir_check_call_status();
	zephir_memory_observe(&_19);
	zephir_read_property_cached(&_19, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_1, 5);
	ZEPHIR_CALL_METHOD_CACHED(&_20, this_ptr, "change", &_zephir_call_cache[13], &_1);
	zephir_check_call_status();
	_21 = ZEPHIR_GT(&_19, &_20);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _21);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 132);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[14]);
	zephir_check_call_status();
	zephir_memory_observe(&_22);
	zephir_read_property_cached(&_22, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_1, 5);
	ZEPHIR_CALL_METHOD_CACHED(&_23, this_ptr, "change", &_zephir_call_cache[15], &_1);
	zephir_check_call_status();
	_24 = ZEPHIR_GE(&_22, &_23);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _24);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 134);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[16]);
	zephir_check_call_status();
	zephir_memory_observe(&_25);
	zephir_read_static_property_cached(&_25, stub_issue2921_ce, stub_issue2921_ce, SL("st"), &_zephir_sprop_cache[0], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "j");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_27, "str_repeat", &_2, 25, &_0, &_1);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_26, this_ptr, "change", &_zephir_call_cache[17], &_27);
	zephir_check_call_status();
	_28 = ZEPHIR_IS_EQUAL(&_25, &_26);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _28);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 136);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[18]);
	zephir_check_call_status();
	zephir_memory_observe(&_29);
	zephir_read_static_property_cached(&_29, zephir_get_called_scope(execute_data), stub_issue2921_ce, SL("st"), &_zephir_sprop_cache[1], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "j");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_31, "str_repeat", &_2, 25, &_0, &_1);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_30, this_ptr, "change", &_zephir_call_cache[19], &_31);
	zephir_check_call_status();
	_32 = ZEPHIR_IS_EQUAL(&_29, &_30);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _32);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 138);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[20]);
	zephir_check_call_status();
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_33);
	zephir_array_fetch_key(&_33, &_1, ZEPHIR_INTERNED(_zephir_interned[3], "k"), PH_NOISY, "stub/issue2921.zep", 140);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "d");
	ZVAL_LONG(&_35, 40);
	ZEPHIR_CALL_FUNCTION(&_36, "str_repeat", &_2, 25, &_0, &_35);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_34, this_ptr, "change", &_zephir_call_cache[21], &_36);
	zephir_check_call_status();
	_37 = ZEPHIR_IS_EQUAL(&_33, &_34);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _37);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 140);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[22]);
	zephir_check_call_status();
	zephir_memory_observe(&_38);
	zephir_read_property_cached(&_38, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "");
	ZEPHIR_CALL_METHOD_CACHED(&_39, this_ptr, "change", &_zephir_call_cache[23], &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_40);
	ZEPHIR_CONCAT_VV(&_40, &_39, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_41 = ZEPHIR_IS_EQUAL(&_38, &_40);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _41);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 142);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[24]);
	zephir_check_call_status();
	zephir_memory_observe(&_42);
	zephir_read_property_cached(&_42, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_43, this_ptr, "change", &_zephir_call_cache[25], &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, ZEPHIR_IS_BOOL_VALUE(&_42, !zephir_is_true(&_43)));
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 144);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[26]);
	zephir_check_call_status();
	zephir_memory_observe(&_44);
	zephir_read_property_cached(&_44, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, ZEPHIR_IS_LONG(&_44, zephir_fast_count_int(magic)));
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 146);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, arithmetic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[17];
	zval r, _0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_15);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[22];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 17, __func__);

	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_2, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[1], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	zephir_add_function(&_3, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_3, PH_SEPARATE, "stub/issue2921.zep", 156);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_2, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[3], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_4);
	zephir_sub_function(&_4, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_4, PH_SEPARATE, "stub/issue2921.zep", 158);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_2, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[5], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_5);
	mul_function(&_5, &_1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_5, PH_SEPARATE, "stub/issue2921.zep", 160);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_2, 2);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[7], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_6);
	div_function(&_6, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_6, PH_SEPARATE, "stub/issue2921.zep", 162);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[8]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_2, 4);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[9], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_7);
	mod_function(&_7, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_7, PH_SEPARATE, "stub/issue2921.zep", 164);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[10]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_2, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[11], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_8);
	zephir_bitwise_and_function(&_8, &_1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_8, PH_SEPARATE, "stub/issue2921.zep", 166);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[12]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_2, 8);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[13], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_9);
	zephir_bitwise_or_function(&_9, &_1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_9, PH_SEPARATE, "stub/issue2921.zep", 168);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[14]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_2, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[15], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_10);
	zephir_bitwise_xor_function(&_10, &_1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_10, PH_SEPARATE, "stub/issue2921.zep", 170);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[16]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_2, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[17], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_11);
	zephir_shift_left_function(&_11, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_11, PH_SEPARATE, "stub/issue2921.zep", 172);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[18]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_2, 1);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[19], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_12);
	zephir_shift_right_function(&_12, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_12, PH_SEPARATE, "stub/issue2921.zep", 174);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[20]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_2, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[21], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_13);
	zephir_mul_zval_long(&_13, &_1, 2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_14);
	zephir_add_function(&_14, &_0, &_13);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "num"), 137, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_15);
	zephir_sub_function(&_15, &_14, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_15, PH_SEPARATE, "stub/issue2921.zep", 176);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

/**
 * An operand whose value is a C expression, read only where it is used.
 */
PHP_METHOD(Stub_Issue2921, nativeOperands)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[21];
	zend_bool _2, _22;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, _5, _9, _13, _15, _19;
	zval *magic, magic_sub, a, r, _0, _1, _3, _4, _6, _7, _8, _10, _11, _12, _14, _16, _17, _18, _20, _21, _23, _24;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&magic_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_23);
	ZVAL_UNDEF(&_24);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[15];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(magic)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 21, __func__);
	zephir_fetch_params(1, 1, 0, &magic);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "a");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&a, "str_repeat", NULL, 25, &_0, &_1);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_2 = ZEPHIR_IS_EQUAL(&_1, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_BOOL(&_4, 1);
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "change", &_zephir_call_cache[1], &_4);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, ZEPHIR_IS_BOOL_VALUE(&_3, _2));
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 190);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_fast_count_int(&_4);
	ZVAL_LONG(&_7, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "change", &_zephir_call_cache[3], &_7);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, ZEPHIR_IS_LONG(&_6, _5));
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 192);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[4]);
	zephir_check_call_status();
	zephir_read_property_cached(&_7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_8);
	ZEPHIR_CONCAT_VS(&_8, &_7, "x");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_9 = zephir_fast_strlen_ev(&_8);
	ZVAL_LONG(&_11, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "change", &_zephir_call_cache[5], &_11);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_12);
	zephir_add_long_zval(&_12, _9, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_12, PH_SEPARATE, "stub/issue2921.zep", 194);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[6]);
	zephir_check_call_status();
	_13 = zephir_fast_count_int(magic);
	zephir_read_property_cached(&_11, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "num"), 137, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, ZEPHIR_IS_LONG(&_11, _13));
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 196);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[7]);
	zephir_check_call_status();
	zephir_read_property_cached(&_14, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_15 = zephir_fast_count_int(&_14);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_16, this_ptr, "change", &_zephir_call_cache[8], &_0);
	zephir_check_call_status();
	ZVAL_LONG(&_17, _15);
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "two", &_zephir_call_cache[9], &_17, &_16);
	zephir_check_call_status();
	zephir_array_append(&r, &_10, PH_SEPARATE, "stub/issue2921.zep", 198);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[10]);
	zephir_check_call_status();
	_19 = zephir_fast_count_int(magic);
	zephir_read_property_cached(&_17, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_20, _19);
	ZEPHIR_CALL_METHOD_CACHED(&_18, this_ptr, "two", &_zephir_call_cache[11], &_20, &_17);
	zephir_check_call_status();
	zephir_array_append(&r, &_18, PH_SEPARATE, "stub/issue2921.zep", 200);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[12]);
	zephir_check_call_status();
	zephir_read_property_cached(&_20, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_22 = ZEPHIR_IS_EQUAL(&_20, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_23, this_ptr, "change", &_zephir_call_cache[13], &_0);
	zephir_check_call_status();
	ZVAL_BOOL(&_24, _22);
	ZEPHIR_CALL_METHOD_CACHED(&_21, this_ptr, "two", &_zephir_call_cache[14], &_24, &_23);
	zephir_check_call_status();
	zephir_array_append(&r, &_21, PH_SEPARATE, "stub/issue2921.zep", 202);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, conditions)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[17];
	zend_bool _4, _8, _13, _16, _17, _20;
	zval a, r, _0, _1, _2, _3, _6, _7, _10, _11, _12, _14, _15, _18, _19, _5$$3, _9$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_9$$4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 17, __func__);

	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "a");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&a, "str_repeat", NULL, 25, &_0, &_1);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_memory_observe(&_2);
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "change", &_zephir_call_cache[1], &a);
	zephir_check_call_status();
	_4 = ZEPHIR_IS_EQUAL(&_2, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) {
		ZEPHIR_INIT_VAR(&_5$$3);
		ZVAL_STRING(&_5$$3, "if");
		zephir_array_append(&r, &_5$$3, PH_SEPARATE, "stub/issue2921.zep", 214);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	while (1) {
		ZEPHIR_OBS_NVAR(&_6);
		zephir_read_property_cached(&_6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "change", &_zephir_call_cache[3], &a);
		zephir_check_call_status();
		_8 = ZEPHIR_IS_EQUAL(&_6, &_7);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(_8)) {
			break;
		}
		ZEPHIR_INIT_NVAR(&_9$$4);
		ZVAL_STRING(&_9$$4, "while");
		zephir_array_append(&r, &_9$$4, PH_SEPARATE, "stub/issue2921.zep", 218);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_10);
	zephir_memory_observe(&_11);
	zephir_read_property_cached(&_11, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_12, this_ptr, "change", &_zephir_call_cache[5], &a);
	zephir_check_call_status();
	_13 = ZEPHIR_IS_EQUAL(&_11, &_12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_13) {
		ZEPHIR_INIT_NVAR(&_10);
		ZVAL_STRING(&_10, "yes");
	} else {
		ZEPHIR_INIT_NVAR(&_10);
		ZVAL_STRING(&_10, "no");
	}
	zephir_array_append(&r, &_10, PH_SEPARATE, "stub/issue2921.zep", 221);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[6]);
	zephir_check_call_status();
	zephir_memory_observe(&_14);
	zephir_read_property_cached(&_14, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_15, this_ptr, "change", &_zephir_call_cache[7], &a);
	zephir_check_call_status();
	_16 = ZEPHIR_IS_EQUAL(&_14, &_15);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_17 = _16;
	if (_17) {
		zephir_memory_observe(&_18);
		zephir_read_property_cached(&_18, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "num"), 137, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZVAL_LONG(&_1, 2);
		ZEPHIR_CALL_METHOD_CACHED(&_19, this_ptr, "change", &_zephir_call_cache[8], &_1);
		zephir_check_call_status();
		_20 = ZEPHIR_IS_EQUAL(&_18, &_19);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_17 = _20;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _17);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue2921.zep", 223);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, switches)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[20];
	zend_bool _3, _7, _13, _15, _20, _23;
	zval r, _0, _1, _2, _4, _5, _11, _12, _14, _18, _19, _21, _22, _8$$3, _9$$4, _10$$5, _16$$6, _17$$7, _24$$8, _25$$9;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_6 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_22);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&_16$$6);
	ZVAL_UNDEF(&_17$$7);
	ZVAL_UNDEF(&_24$$8);
	ZVAL_UNDEF(&_25$$9);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 20, __func__);

	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[1], &_2);
	zephir_check_call_status();
	_3 = ZEPHIR_IS_EQUAL(&_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) { goto zephir_switch_0_clause_0; }
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "a");
	ZVAL_LONG(&_4, 40);
	ZEPHIR_CALL_FUNCTION(&_5, "str_repeat", &_6, 25, &_2, &_4);
	zephir_check_call_status();
	_7 = ZEPHIR_IS_EQUAL(&_0, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_7) { goto zephir_switch_0_clause_1; }
	goto zephir_switch_0_clause_2;
	zephir_switch_0_clause_0: ;
		ZEPHIR_INIT_VAR(&_8$$3);
		ZVAL_STRING(&_8$$3, "first");
		zephir_array_append(&r, &_8$$3, PH_SEPARATE, "stub/issue2921.zep", 235);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_0_end;
	zephir_switch_0_clause_1: ;
		ZEPHIR_INIT_VAR(&_9$$4);
		ZVAL_STRING(&_9$$4, "second");
		zephir_array_append(&r, &_9$$4, PH_SEPARATE, "stub/issue2921.zep", 238);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_0_end;
	zephir_switch_0_clause_2: ;
		ZEPHIR_INIT_VAR(&_10$$5);
		ZVAL_STRING(&_10$$5, "none");
		zephir_array_append(&r, &_10$$5, PH_SEPARATE, "stub/issue2921.zep", 241);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	zephir_switch_0_end: ;

	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_memory_observe(&_11);
	zephir_read_static_property_cached(&_11, stub_issue2921_ce, stub_issue2921_ce, SL("st"), &_zephir_sprop_cache[0], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_12, this_ptr, "change", &_zephir_call_cache[3], &_2);
	zephir_check_call_status();
	_13 = ZEPHIR_IS_EQUAL(&_11, &_12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_13) { goto zephir_switch_1_clause_0; }
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "j");
	ZVAL_LONG(&_4, 40);
	ZEPHIR_CALL_FUNCTION(&_14, "str_repeat", &_6, 25, &_2, &_4);
	zephir_check_call_status();
	_15 = ZEPHIR_IS_EQUAL(&_11, &_14);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_15) { goto zephir_switch_1_clause_1; }
	goto zephir_switch_1_end;
	zephir_switch_1_clause_0: ;
		ZEPHIR_INIT_VAR(&_16$$6);
		ZVAL_STRING(&_16$$6, "first");
		zephir_array_append(&r, &_16$$6, PH_SEPARATE, "stub/issue2921.zep", 247);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_1_end;
	zephir_switch_1_clause_1: ;
		ZEPHIR_INIT_VAR(&_17$$7);
		ZVAL_STRING(&_17$$7, "second");
		zephir_array_append(&r, &_17$$7, PH_SEPARATE, "stub/issue2921.zep", 250);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	zephir_switch_1_end: ;

	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[4]);
	zephir_check_call_status();
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_18);
	zephir_array_fetch_key(&_18, &_4, ZEPHIR_INTERNED(_zephir_interned[2], "k"), PH_NOISY, "stub/issue2921.zep", 254);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_19, this_ptr, "change", &_zephir_call_cache[5], &_2);
	zephir_check_call_status();
	_20 = ZEPHIR_IS_EQUAL(&_18, &_19);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_20) { goto zephir_switch_2_clause_0; }
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "d");
	ZVAL_LONG(&_21, 40);
	ZEPHIR_CALL_FUNCTION(&_22, "str_repeat", &_6, 25, &_2, &_21);
	zephir_check_call_status();
	_23 = ZEPHIR_IS_EQUAL(&_18, &_22);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_23) { goto zephir_switch_2_clause_1; }
	goto zephir_switch_2_end;
	zephir_switch_2_clause_0: ;
		ZEPHIR_INIT_VAR(&_24$$8);
		ZVAL_STRING(&_24$$8, "first");
		zephir_array_append(&r, &_24$$8, PH_SEPARATE, "stub/issue2921.zep", 256);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_2_end;
	zephir_switch_2_clause_1: ;
		ZEPHIR_INIT_VAR(&_25$$9);
		ZVAL_STRING(&_25$$9, "second");
		zephir_array_append(&r, &_25$$9, PH_SEPARATE, "stub/issue2921.zep", 259);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	zephir_switch_2_end: ;

	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, output)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[14];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *magic, magic_sub, _0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&magic_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(magic)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 14, __func__);
	zephir_fetch_params(1, 1, 0, &magic);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "change", &_zephir_call_cache[1], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_CONCAT_VV(&_3, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zend_print_zval(&_3, 0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zend_print_zval(&_4, 0);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "change", &_zephir_call_cache[3], &_2);
	zephir_check_call_status();
	zend_print_zval(&_5, 0);
	zephir_read_property_cached(&_6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zend_print_zval(&_6, 0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "k");
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "change", &_zephir_call_cache[5], &_2);
	zephir_check_call_status();
	zephir_read_property_cached(&_8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_9);
	zephir_array_fetch(&_9, &_8, &_7, PH_NOISY, "stub/issue2921.zep", 272);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zend_print_zval(&_9, 0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[6]);
	zephir_check_call_status();
	zephir_memory_observe(&_10);
	zephir_read_property_cached(&_10, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_11);
	zephir_array_fetch_key(&_11, magic, ZEPHIR_INTERNED(_zephir_interned[2], "k"), PH_NOISY, "stub/issue2921.zep", 274);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_12);
	ZEPHIR_CONCAT_VV(&_12, &_10, &_11);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zend_print_zval(&_12, 0);
	ZEPHIR_MM_RESTORE();
}

/**
 * The offsets run before the container is fetched.
 */
PHP_METHOD(Stub_Issue2921, offsets)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[59];
	zval _39;
	zend_bool _17;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, _49;
	zval *magic, magic_sub, r, x, _0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _40, _41, _42, _43, _44, _45, _46, _47, _48, _50, _51, _52, _53, _54, _55, _56, _57;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&magic_sub);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_22);
	ZVAL_UNDEF(&_23);
	ZVAL_UNDEF(&_24);
	ZVAL_UNDEF(&_25);
	ZVAL_UNDEF(&_26);
	ZVAL_UNDEF(&_27);
	ZVAL_UNDEF(&_28);
	ZVAL_UNDEF(&_29);
	ZVAL_UNDEF(&_30);
	ZVAL_UNDEF(&_31);
	ZVAL_UNDEF(&_32);
	ZVAL_UNDEF(&_33);
	ZVAL_UNDEF(&_34);
	ZVAL_UNDEF(&_35);
	ZVAL_UNDEF(&_36);
	ZVAL_UNDEF(&_37);
	ZVAL_UNDEF(&_38);
	ZVAL_UNDEF(&_40);
	ZVAL_UNDEF(&_41);
	ZVAL_UNDEF(&_42);
	ZVAL_UNDEF(&_43);
	ZVAL_UNDEF(&_44);
	ZVAL_UNDEF(&_45);
	ZVAL_UNDEF(&_46);
	ZVAL_UNDEF(&_47);
	ZVAL_UNDEF(&_48);
	ZVAL_UNDEF(&_50);
	ZVAL_UNDEF(&_51);
	ZVAL_UNDEF(&_52);
	ZVAL_UNDEF(&_53);
	ZVAL_UNDEF(&_54);
	ZVAL_UNDEF(&_55);
	ZVAL_UNDEF(&_56);
	ZVAL_UNDEF(&_57);
	ZVAL_UNDEF(&_39);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[28];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(magic)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 59, __func__);
	zephir_fetch_params(1, 1, 0, &magic);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "change", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	zephir_array_fetch(&_3, &_2, &_0, PH_NOISY, "stub/issue2921.zep", 285);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_3, PH_SEPARATE, "stub/issue2921.zep", 285);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "change", &_zephir_call_cache[3], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&x);
	zephir_array_fetch(&x, &_5, &_4, PH_NOISY, "stub/issue2921.zep", 287);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &x, PH_SEPARATE, "stub/issue2921.zep", 288);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZVAL_LONG(&_7, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "change", &_zephir_call_cache[5], &_7);
	zephir_check_call_status();
	zephir_read_property_cached(&_7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_8);
	zephir_array_fetch_key(&_8, &_7, ZEPHIR_INTERNED(_zephir_interned[1], "l"), PH_NOISY, "stub/issue2921.zep", 290);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_9);
	zephir_array_fetch(&_9, &_8, &_6, PH_NOISY, "stub/issue2921.zep", 290);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_9, PH_SEPARATE, "stub/issue2921.zep", 290);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "l");
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "change", &_zephir_call_cache[7], &_1);
	zephir_check_call_status();
	ZVAL_LONG(&_12, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_11, this_ptr, "change", &_zephir_call_cache[8], &_12);
	zephir_check_call_status();
	zephir_read_property_cached(&_12, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_13);
	zephir_array_fetch(&_13, &_12, &_10, PH_NOISY, "stub/issue2921.zep", 292);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_14);
	zephir_array_fetch(&_14, &_13, &_11, PH_NOISY, "stub/issue2921.zep", 292);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_14, PH_SEPARATE, "stub/issue2921.zep", 292);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[9]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_15);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_16, this_ptr, "change", &_zephir_call_cache[10], &_1);
	zephir_check_call_status();
	_17 = ZEPHIR_IS_STRING(&_16, "z");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_17) {
		ZEPHIR_INIT_NVAR(&_15);
		ZVAL_LONG(&_15, 0);
	} else {
		ZEPHIR_INIT_NVAR(&_15);
		ZVAL_LONG(&_15, 1);
	}
	zephir_read_property_cached(&_18, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_19);
	zephir_array_fetch_key(&_19, &_18, ZEPHIR_INTERNED(_zephir_interned[1], "l"), PH_NOISY, "stub/issue2921.zep", 294);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_20);
	zephir_array_fetch(&_20, &_19, &_15, PH_NOISY, "stub/issue2921.zep", 294);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_20, PH_SEPARATE, "stub/issue2921.zep", 294);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[11]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZEPHIR_CALL_METHOD_CACHED(&_21, this_ptr, "change", &_zephir_call_cache[12], &_1);
	zephir_check_call_status();
	zephir_read_static_property_cached(&_22, stub_issue2921_ce, stub_issue2921_ce, SL("sarr"), &_zephir_sprop_cache[0], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_23);
	zephir_array_fetch(&_23, &_22, &_21, PH_NOISY, "stub/issue2921.zep", 296);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_23, PH_SEPARATE, "stub/issue2921.zep", 296);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[13]);
	zephir_check_call_status();
	ZVAL_LONG(&_25, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_24, this_ptr, "change", &_zephir_call_cache[14], &_25);
	zephir_check_call_status();
	zephir_read_static_property_cached(&_25, stub_issue2921_ce, stub_issue2921_ce, SL("sarr"), &_zephir_sprop_cache[1], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_26);
	zephir_array_fetch_key(&_26, &_25, ZEPHIR_INTERNED(_zephir_interned[1], "l"), PH_NOISY, "stub/issue2921.zep", 298);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_27);
	zephir_array_fetch(&_27, &_26, &_24, PH_NOISY, "stub/issue2921.zep", 298);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_27, PH_SEPARATE, "stub/issue2921.zep", 298);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[15]);
	zephir_check_call_status();
	ZVAL_LONG(&_29, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_28, this_ptr, "change", &_zephir_call_cache[16], &_29);
	zephir_check_call_status();
	zephir_read_property_cached(&_29, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "str"), 136, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_30);
	zephir_array_fetch(&_30, &_29, &_28, PH_NOISY, "stub/issue2921.zep", 300);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_30, PH_SEPARATE, "stub/issue2921.zep", 300);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[17]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZEPHIR_CALL_METHOD_CACHED(&_32, this_ptr, "change", &_zephir_call_cache[18], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_33, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_34);
	zephir_array_fetch(&_34, &_33, &_32, PH_NOISY, "stub/issue2921.zep", 302);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_36, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_35, this_ptr, "change", &_zephir_call_cache[19], &_36);
	zephir_check_call_status();
	zephir_read_property_cached(&_36, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_37);
	zephir_array_fetch_key(&_37, &_36, ZEPHIR_INTERNED(_zephir_interned[1], "l"), PH_NOISY, "stub/issue2921.zep", 302);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_38);
	zephir_array_fetch(&_38, &_37, &_35, PH_NOISY, "stub/issue2921.zep", 302);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_31, this_ptr, "two", &_zephir_call_cache[20], &_34, &_38);
	zephir_check_call_status();
	zephir_array_append(&r, &_31, PH_SEPARATE, "stub/issue2921.zep", 302);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[21]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_39);
	zephir_create_array(&_39, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZEPHIR_CALL_METHOD_CACHED(&_40, this_ptr, "change", &_zephir_call_cache[22], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_41, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_42);
	zephir_array_fetch(&_42, &_41, &_40, PH_NOISY, "stub/issue2921.zep", 304);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_44, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_43, this_ptr, "change", &_zephir_call_cache[23], &_44);
	zephir_check_call_status();
	zephir_read_property_cached(&_44, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_45);
	zephir_array_fetch_key(&_45, &_44, ZEPHIR_INTERNED(_zephir_interned[1], "l"), PH_NOISY, "stub/issue2921.zep", 304);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_46);
	zephir_array_fetch(&_46, &_45, &_43, PH_NOISY, "stub/issue2921.zep", 304);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_zval(&_39, &_42, &_46, PH_COPY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_39, PH_SEPARATE, "stub/issue2921.zep", 304);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[24]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_46);
	zephir_array_fetch_key(&_46, magic, ZEPHIR_INTERNED(_zephir_interned[3], "k"), PH_NOISY, "stub/issue2921.zep", 306);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_47, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_48);
	zephir_array_fetch(&_48, &_47, &_46, PH_NOISY, "stub/issue2921.zep", 306);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_48, PH_SEPARATE, "stub/issue2921.zep", 306);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[25]);
	zephir_check_call_status();
	_49 = zephir_fast_count_int(magic);
	zephir_read_property_cached(&_50, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_51);
	zephir_array_fetch_key(&_51, &_50, ZEPHIR_INTERNED(_zephir_interned[1], "l"), PH_NOISY, "stub/issue2921.zep", 308);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_52);
	zephir_array_fetch_long(&_52, &_51, _49, PH_NOISY, "stub/issue2921.zep", 308);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_52, PH_SEPARATE, "stub/issue2921.zep", 308);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[26]);
	zephir_check_call_status();
	zephir_memory_observe(&_53);
	zephir_read_property_cached(&_53, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZEPHIR_CALL_METHOD_CACHED(&_54, this_ptr, "change", &_zephir_call_cache[27], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_55, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_56);
	zephir_array_fetch(&_56, &_55, &_54, PH_NOISY, "stub/issue2921.zep", 310);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_57);
	ZEPHIR_CONCAT_VV(&_57, &_53, &_56);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_57, PH_SEPARATE, "stub/issue2921.zep", 310);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, silentOffsets)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[29];
	zend_bool _3, _7, _11, _14, _17, _21, _30, _34;
	zval r, x, _0, _1, _2, _4, _5, _6, _8, _9, _10, _12, _13, _15, _16, _18, _19, _20, _22, _23, _24, _25, _26, _27, _28, _29, _31, _32, _33;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_22);
	ZVAL_UNDEF(&_23);
	ZVAL_UNDEF(&_24);
	ZVAL_UNDEF(&_25);
	ZVAL_UNDEF(&_26);
	ZVAL_UNDEF(&_27);
	ZVAL_UNDEF(&_28);
	ZVAL_UNDEF(&_29);
	ZVAL_UNDEF(&_31);
	ZVAL_UNDEF(&_32);
	ZVAL_UNDEF(&_33);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[20];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 29, __func__);

	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "m");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "change", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_array_isset_value(&_2, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _3);
	zephir_array_append(&r, &_1, PH_SEPARATE, "stub/issue2921.zep", 320);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZVAL_LONG(&_5, 1);
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "change", &_zephir_call_cache[3], &_5);
	zephir_check_call_status();
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	zephir_array_fetch_key(&_6, &_5, ZEPHIR_INTERNED(_zephir_interned[1], "l"), 0, "stub/issue2921.zep", 322);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_7 = zephir_array_isset_value(&_6, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _7);
	zephir_array_append(&r, &_1, PH_SEPARATE, "stub/issue2921.zep", 322);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZVAL_LONG(&_9, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_8, this_ptr, "change", &_zephir_call_cache[5], &_9);
	zephir_check_call_status();
	zephir_read_static_property_cached(&_9, stub_issue2921_ce, stub_issue2921_ce, SL("sarr"), &_zephir_sprop_cache[0], PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_10);
	zephir_array_fetch_key(&_10, &_9, ZEPHIR_INTERNED(_zephir_interned[1], "l"), 0, "stub/issue2921.zep", 324);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_11 = zephir_array_isset_value(&_10, &_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _11);
	zephir_array_append(&r, &_1, PH_SEPARATE, "stub/issue2921.zep", 324);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZVAL_LONG(&_13, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_12, this_ptr, "change", &_zephir_call_cache[7], &_13);
	zephir_check_call_status();
	zephir_read_property_cached(&_13, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "str"), 136, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_14 = zephir_array_isset_value(&_13, &_12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _14);
	zephir_array_append(&r, &_1, PH_SEPARATE, "stub/issue2921.zep", 326);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[8]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "m");
	ZEPHIR_CALL_METHOD_CACHED(&_15, this_ptr, "change", &_zephir_call_cache[9], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_16, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_17 = zephir_isempty_dim(&_16, &_15);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _17);
	zephir_array_append(&r, &_1, PH_SEPARATE, "stub/issue2921.zep", 328);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[10]);
	zephir_check_call_status();
	ZVAL_LONG(&_19, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_18, this_ptr, "change", &_zephir_call_cache[11], &_19);
	zephir_check_call_status();
	zephir_read_property_cached(&_19, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_20);
	zephir_array_fetch_key(&_20, &_19, ZEPHIR_INTERNED(_zephir_interned[1], "l"), 0, "stub/issue2921.zep", 330);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_21 = zephir_isempty_dim(&_20, &_18);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _21);
	zephir_array_append(&r, &_1, PH_SEPARATE, "stub/issue2921.zep", 330);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[12]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_INIT_VAR(&_23);
	ZVAL_STRING(&_23, "m");
	ZEPHIR_CALL_METHOD_CACHED(&_22, this_ptr, "change", &_zephir_call_cache[13], &_23);
	zephir_check_call_status();
	zephir_read_property_cached(&_24, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_1);
	zephir_array_fetch(&_1, &_24, &_22, 0, "stub/issue2921.zep", 332);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_1) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_STRING(&_1, "none");
	}
	zephir_array_append(&r, &_1, PH_SEPARATE, "stub/issue2921.zep", 332);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[14]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_26, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_25, this_ptr, "change", &_zephir_call_cache[15], &_26);
	zephir_check_call_status();
	zephir_read_property_cached(&_26, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_27);
	zephir_array_fetch_key(&_27, &_26, ZEPHIR_INTERNED(_zephir_interned[1], "l"), 0, "stub/issue2921.zep", 334);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_1);
	zephir_array_fetch(&_1, &_27, &_25, 0, "stub/issue2921.zep", 334);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_1) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_STRING(&_1, "none");
	}
	zephir_array_append(&r, &_1, PH_SEPARATE, "stub/issue2921.zep", 334);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[16]);
	zephir_check_call_status();
	zephir_memory_observe(&x);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZEPHIR_CALL_METHOD_CACHED(&_28, this_ptr, "change", &_zephir_call_cache[17], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_29, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_30 = zephir_array_isset_fetch(&x, &_29, &_28, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_30) {
		zephir_array_append(&r, &x, PH_SEPARATE, "stub/issue2921.zep", 337);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[18]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&x);
	ZVAL_LONG(&_32, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_31, this_ptr, "change", &_zephir_call_cache[19], &_32);
	zephir_check_call_status();
	zephir_read_property_cached(&_32, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_33);
	zephir_array_fetch_key(&_33, &_32, ZEPHIR_INTERNED(_zephir_interned[1], "l"), 0, "stub/issue2921.zep", 340);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_34 = zephir_array_isset_fetch(&x, &_33, &_31, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_34) {
		zephir_array_append(&r, &x, PH_SEPARATE, "stub/issue2921.zep", 341);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, loops)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zephir_foreach_cursor _6, _13;
	HashPosition _4, _11;
	zval r, v, _0, _1, _2, _3, *_5, _7, _8, _9, _10, *_12;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);

	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "l");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "change", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	zephir_array_fetch(&_3, &_2, &_0, PH_NOISY, "stub/issue2921.zep", 352);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	_4 = zephir_foreach_init(&_1, &_3, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_foreach_cursor_at(&_1, _4, 0);
	while (1) {
		_5 = zephir_foreach_next(&_1, &_6, 0, NULL);
		if (!_5) {
			break;
		}
		ZEPHIR_INIT_NVAR(&v);
		ZVAL_COPY_DEREF(&v, _5);
			zephir_array_append(&r, &v, PH_SEPARATE, "stub/issue2921.zep", 353);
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
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_8);
	ZVAL_STRING(&_8, "l");
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "change", &_zephir_call_cache[3], &_8);
	zephir_check_call_status();
	zephir_read_static_property_cached(&_9, stub_issue2921_ce, stub_issue2921_ce, SL("sarr"), &_zephir_sprop_cache[0], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_10);
	zephir_array_fetch(&_10, &_9, &_7, PH_NOISY, "stub/issue2921.zep", 356);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_8);
	_11 = zephir_foreach_init(&_8, &_10, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_13 = zephir_foreach_cursor_at(&_8, _11, 0);
	while (1) {
		_12 = zephir_foreach_next(&_8, &_13, 0, NULL);
		if (!_12) {
			break;
		}
		ZEPHIR_INIT_NVAR(&v);
		ZVAL_COPY_DEREF(&v, _12);
			zephir_array_append(&r, &v, PH_SEPARATE, "stub/issue2921.zep", 357);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, otherObject)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zend_bool _14;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *o, o_sub, r, _0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	zephir_fetch_params(1, 1, 0, &o);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_CALL_METHOD_CACHED(NULL, o, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "k");
	ZEPHIR_CALL_METHOD_CACHED(&_0, o, "change", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	zephir_memory_observe(&_2);
	zephir_read_property_cached(&_2, o, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	zephir_array_fetch(&_3, &_2, &_0, PH_NOISY, "stub/issue2921.zep", 368);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_3, PH_SEPARATE, "stub/issue2921.zep", 368);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, o, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZVAL_LONG(&_5, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_4, o, "change", &_zephir_call_cache[3], &_5);
	zephir_check_call_status();
	zephir_memory_observe(&_6);
	zephir_read_property_cached(&_6, o, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_7);
	zephir_array_fetch_key(&_7, &_6, ZEPHIR_INTERNED(_zephir_interned[1], "l"), PH_NOISY, "stub/issue2921.zep", 370);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_8);
	zephir_array_fetch(&_8, &_7, &_4, PH_NOISY, "stub/issue2921.zep", 370);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_8, PH_SEPARATE, "stub/issue2921.zep", 370);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, o, "fill", &_zephir_call_cache[4]);
	zephir_check_call_status();
	zephir_memory_observe(&_9);
	zephir_read_property_cached(&_9, o, ZEPHIR_INTERNED(_zephir_interned[2], "str"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_10, o, "change", &_zephir_call_cache[5], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_11);
	ZEPHIR_CONCAT_VV(&_11, &_9, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_11, PH_SEPARATE, "stub/issue2921.zep", 372);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, o, "fill", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "m");
	ZEPHIR_CALL_METHOD_CACHED(&_12, o, "change", &_zephir_call_cache[7], &_1);
	zephir_check_call_status();
	zephir_memory_observe(&_13);
	zephir_read_property_cached(&_13, o, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_14 = zephir_array_isset_value(&_13, &_12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, _14);
	zephir_array_append(&r, &_1, PH_SEPARATE, "stub/issue2921.zep", 374);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, localElement)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zval _0;
	zval a, r, _1, _2, _3, _5, _6, _7, _8, _9, _10, _11, _12, _13;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_4 = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);

	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "l");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_3, "str_repeat", &_4, 25, &_1, &_2);
	zephir_check_call_status();
	zephir_array_fast_append(&_0, &_3);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_5);
	zephir_memory_observe(&_6);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_6, &a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), PH_NOISY | PH_WRITE, "stub/issue2921.zep", 384);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "int");
	ZEPHIR_MAKE_WRITE_REF(&_6);
	ZEPHIR_CALL_FUNCTION(&_3, "settype", NULL, 50, &_6, &_1);
	zephir_reference_release(&_6);
	zephir_check_call_status();
	if (zephir_is_true(&_3)) {
		ZEPHIR_INIT_NVAR(&_5);
		ZVAL_LONG(&_5, 0);
	} else {
		ZEPHIR_INIT_NVAR(&_5);
		ZVAL_LONG(&_5, 1);
	}
	zephir_memory_observe(&_7);
	zephir_array_fetch_key(&_7, &a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), PH_NOISY, "stub/issue2921.zep", 384);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_8);
	zephir_array_fetch(&_8, &_7, &_5, PH_NOISY, "stub/issue2921.zep", 384);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_8, PH_SEPARATE, "stub/issue2921.zep", 384);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_9);
	zephir_create_array(&_9, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "l");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_10, "str_repeat", &_4, 25, &_1, &_2);
	zephir_check_call_status();
	zephir_array_update_key(&_9, ZEPHIR_INTERNED(_zephir_interned[0], "l"), &_10, PH_COPY | PH_SEPARATE);
	ZEPHIR_CPY_WRT(&a, &_9);
	zephir_memory_observe(&_11);
	zephir_array_fetch_key(&_11, &a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), PH_NOISY, "stub/issue2921.zep", 386);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_12);
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch_key(&_12, &a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), PH_NOISY | PH_WRITE, "stub/issue2921.zep", 386);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "int");
	ZEPHIR_MAKE_WRITE_REF(&_12);
	ZEPHIR_CALL_FUNCTION(&_10, "settype", NULL, 50, &_12, &_1);
	zephir_reference_release(&_12);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_13);
	ZEPHIR_CONCAT_VV(&_13, &_11, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_13, PH_SEPARATE, "stub/issue2921.zep", 386);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &a, PH_SEPARATE, "stub/issue2921.zep", 387);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

/**
 * An element of `p` may be a reference the caller holds as well, and
 * `callback` writes through it.
 */
PHP_METHOD(Stub_Issue2921, referenceInConcat)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *p_param = NULL, *callback, callback_sub, _0, _1;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&callback_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(callback)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &p_param, &callback);
	zephir_get_arrval(&p, p_param);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &p, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 398);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_ZVAL_FUNCTION(&_1, callback, NULL, 0);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VV(return_value, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2921, referenceInComparison)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *p_param = NULL, *callback, callback_sub, _0, _1;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&callback_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(callback)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &p_param, &callback);
	zephir_get_arrval(&p, p_param);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &p, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 403);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_ZVAL_FUNCTION(&_1, callback, NULL, 0);
	zephir_check_call_status();
	_2 = ZEPHIR_IS_EQUAL(&_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_2);
}

PHP_METHOD(Stub_Issue2921, referenceInSwitch)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _2, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *p_param = NULL, *callback, callback_sub, _0, _1, _3, _4, _5;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&callback_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(callback)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 2, 0, &p_param, &callback);
	zephir_get_arrval(&p, p_param);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &p, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 408);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_ZVAL_FUNCTION(&_1, callback, NULL, 0);
	zephir_check_call_status();
	_2 = ZEPHIR_IS_EQUAL(&_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) { goto zephir_switch_0_clause_0; }
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "v");
	ZVAL_LONG(&_4, 40);
	ZEPHIR_CALL_FUNCTION(&_5, "str_repeat", NULL, 25, &_3, &_4);
	zephir_check_call_status();
	_6 = ZEPHIR_IS_EQUAL(&_0, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) { goto zephir_switch_0_clause_1; }
	goto zephir_switch_0_end;
	zephir_switch_0_clause_0: ;
		RETURN_MM_LONG(1);
	zephir_switch_0_clause_1: ;
		RETURN_MM_LONG(2);
	zephir_switch_0_end: ;

	RETURN_MM_LONG(3);
}

PHP_METHOD(Stub_Issue2921, referenceInLocal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *p_param = NULL, *callback, callback_sub, v;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&callback_sub);
	ZVAL_UNDEF(&v);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(callback)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &p_param, &callback);
	zephir_get_arrval(&p, p_param);
	zephir_memory_observe(&v);
	zephir_array_fetch_key(&v, &p, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 422);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_ZVAL_FUNCTION(NULL, callback, NULL, 0);
	zephir_check_call_status();
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &v);
	zephir_array_fast_append(return_value, &p);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2921, referenceInCast)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *p, p_sub, *callback, callback_sub, a, _0, _2, _3;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&callback_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(callback)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 2, 0, &p, &callback);
	ZEPHIR_CPY_WRT(&_0, p);
	zephir_get_arrval(&_1, &_0);
	ZEPHIR_CPY_WRT(&a, &_1);
	zephir_memory_observe(&_2);
	zephir_array_fetch_key(&_2, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 434);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_ZVAL_FUNCTION(&_3, callback, NULL, 0);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VV(return_value, &_2, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2921, referenceInOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *p_param = NULL, *callback, callback_sub, _0, _1, _3, _4;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&callback_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(callback)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 2, 0, &p_param, &callback);
	zephir_get_arrval(&p, p_param);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CALL_ZVAL_FUNCTION(&_1, callback, NULL, 0);
	zephir_check_call_status();
	_2 = ZEPHIR_IS_STRING(&_1, "");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 0);
	} else {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 1);
	}
	zephir_memory_observe(&_3);
	zephir_array_fetch_key(&_3, &p, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 439);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_array_fetch(&_4, &_3, &_0, PH_NOISY, "stub/issue2921.zep", 439);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_4);
}

PHP_METHOD(Stub_Issue2921, referenceInLoop)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_foreach_cursor _4;
	HashPosition _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *p_param = NULL, *callback, callback_sub, v, r, _0, _1, *_3, _5$$3, _6$$3;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&callback_sub);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(callback)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 2, 0, &p_param, &callback);
	zephir_get_arrval(&p, p_param);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &p, ZEPHIR_INTERNED(_zephir_interned[0], "l"), PH_NOISY, "stub/issue2921.zep", 446);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &_0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_1, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_1, &_4, 0, NULL);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&v);
		ZVAL_COPY_DEREF(&v, _3);
			ZEPHIR_CALL_ZVAL_FUNCTION(&_5$$3, callback, NULL, 0);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_6$$3);
			ZEPHIR_CONCAT_VV(&_6$$3, &v, &_5$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&r, &_6$$3, PH_SEPARATE, "stub/issue2921.zep", 447);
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
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, hinted)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zend_bool _10;
	zval r, _0, _1, _2, _3, _4, _5, _6, _7, _8, _9;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);

	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "obj"), 141, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, &_0);
	ZEPHIR_RESOLVE_METHOD_CACHED(&_1, "text", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_STRING(&_4, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "change", &_zephir_call_cache[2], &_4);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_2, &_1, "text", &_zephir_call_cache[1], &_3);
	ZEPHIR_INIT_NVAR(&_1);
	zephir_check_call_status();
	zephir_array_append(&r, &_2, PH_SEPARATE, "stub/issue2921.zep", 458);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[3]);
	zephir_check_call_status();
	zephir_read_static_property_cached(&_5, stub_issue2921_ce, stub_issue2921_ce, SL("sobj"), &_zephir_sprop_cache[0], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_CPY_WRT(&_1, &_5);
	ZEPHIR_RESOLVE_METHOD_CACHED(&_1, "text", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "change", &_zephir_call_cache[5], &_4);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_6, &_1, "text", &_zephir_call_cache[4], &_7);
	ZEPHIR_INIT_NVAR(&_1);
	zephir_check_call_status();
	zephir_array_append(&r, &_6, PH_SEPARATE, "stub/issue2921.zep", 460);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[6]);
	zephir_check_call_status();
	zephir_read_property_cached(&_8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "obj"), 141, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_CPY_WRT(&_1, &_8);
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_9, this_ptr, "change", &_zephir_call_cache[7], &_4);
	zephir_check_call_status();
	_10 = ZEPHIR_IS_EQUAL(&_1, &_9);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_BOOL(&_4, _10);
	zephir_array_append(&r, &_4, PH_SEPARATE, "stub/issue2921.zep", 462);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, thrown)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _0, _1, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);

	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, zend_ce_exception);
	zephir_constructor_start(&_0);
	zephir_memory_observe(&_1);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "change", &_zephir_call_cache[1], &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_4);
	ZEPHIR_CONCAT_VV(&_4, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[2], &_4);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	zephir_throw_exception_debug(&_0, "stub/issue2921.zep", 471);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Issue2921, returned)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *magic, magic_sub, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&magic_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(magic)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &magic);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, magic, ZEPHIR_INTERNED(_zephir_interned[1], "k"), PH_NOISY, "stub/issue2921.zep", 478);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CONCAT_VV(return_value, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * A key whose value is a C expression, read before its value runs.
 */
PHP_METHOD(Stub_Issue2921, nativeKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[25];
	zend_bool _15;
	zval _2, _6, _10, _13, _17, _20, _25;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, _4, _8, _12, _19, _22, _26, _29;
	zval *magic, magic_sub, a, r, _0, _1, _3, _5, _7, _9, _11, _14, _16, _18, _21, _23, _24, _27, _28;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&magic_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_23);
	ZVAL_UNDEF(&_24);
	ZVAL_UNDEF(&_27);
	ZVAL_UNDEF(&_28);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_25);
	ZEND_TLS zend_string *_zephir_interned[6];
	ZEND_TLS zephir_method_cache _zephir_call_cache[13];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(magic)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 25, __func__);
	zephir_fetch_params(1, 1, 0, &magic);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "a");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&a, "str_repeat", NULL, 25, &_0, &_1);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 1, 0);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_CONCAT_VS(&_3, &_1, "x");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_fast_strlen_ev(&_3);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "change", &_zephir_call_cache[1], &_0);
	zephir_check_call_status();
	zephir_array_update_long(&_2, _4, &_5, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_append(&r, &_2, PH_SEPARATE, "stub/issue2921.zep", 490);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 2, 0);
	zephir_read_property_cached(&_7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_8 = zephir_fast_count_int(&_7);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "change", &_zephir_call_cache[3], &_0);
	zephir_check_call_status();
	zephir_array_update_long(&_6, _8, &_5, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_memory_observe(&_9);
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_6, ZEPHIR_INTERNED(_zephir_interned[2], "l"), &_9, PH_COPY | PH_SEPARATE);
	zephir_array_append(&r, &_6, PH_SEPARATE, "stub/issue2921.zep", 492);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_10);
	zephir_create_array(&_10, 1, 0);
	zephir_read_property_cached(&_11, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_9);
	zephir_array_fetch_key(&_9, &_11, ZEPHIR_INTERNED(_zephir_interned[2], "l"), PH_NOISY, "stub/issue2921.zep", 494);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_12 = zephir_fast_count_int(&_9);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "change", &_zephir_call_cache[5], &_0);
	zephir_check_call_status();
	zephir_array_update_long(&_10, _12, &_5, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_append(&r, &_10, PH_SEPARATE, "stub/issue2921.zep", 494);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_13);
	zephir_create_array(&_13, 1, 0);
	zephir_read_property_cached(&_14, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 136, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_15 = ZEPHIR_IS_EQUAL(&_14, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _15);
	ZEPHIR_INIT_VAR(&_16);
	ZVAL_STRING(&_16, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "change", &_zephir_call_cache[7], &_16);
	zephir_check_call_status();
	zephir_array_update_zval(&_13, &_0, &_5, PH_COPY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_13, PH_SEPARATE, "stub/issue2921.zep", 496);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[8]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_17);
	zephir_create_array(&_17, 1, 0);
	zephir_memory_observe(&_18);
	zephir_read_property_cached(&_18, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "num"), 137, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_19 = zephir_get_intval(&_18);
	ZEPHIR_INIT_NVAR(&_16);
	ZVAL_STRING(&_16, "z");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "change", &_zephir_call_cache[9], &_16);
	zephir_check_call_status();
	zephir_array_update_long(&_17, _19, &_5, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_append(&r, &_17, PH_SEPARATE, "stub/issue2921.zep", 498);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[10]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_20);
	zephir_create_array(&_20, 1, 0);
	zephir_read_property_cached(&_21, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_22 = zephir_fast_count_int(&_21);
	ZEPHIR_INIT_NVAR(&_16);
	ZVAL_STRING(&_16, "k");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "change", &_zephir_call_cache[11], &_16);
	zephir_check_call_status();
	zephir_read_property_cached(&_23, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_24);
	zephir_array_fetch(&_24, &_23, &_5, PH_NOISY, "stub/issue2921.zep", 500);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_long(&_20, _22, &_24, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_append(&r, &_20, PH_SEPARATE, "stub/issue2921.zep", 500);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[12]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_25);
	zephir_create_array(&_25, 3, 0);
	zephir_array_add_key_long(&_25, ZEPHIR_INTERNED(_zephir_interned[4], "a"), 1);
	_26 = zephir_fast_count_int(magic);
	zephir_read_property_cached(&_27, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	add_index_long(&_25, _26, zephir_fast_count_int(&_27));
	zephir_read_property_cached(&_28, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_29 = zephir_fast_count_int(&_28);
	ZEPHIR_OBS_NVAR(&_24);
	zephir_array_fetch_key(&_24, magic, ZEPHIR_INTERNED(_zephir_interned[5], "k"), PH_NOISY, "stub/issue2921.zep", 502);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_long(&_25, _29, &_24, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_append(&r, &_25, PH_SEPARATE, "stub/issue2921.zep", 502);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, odd)
{
	zval *i_param = NULL;
	zend_long i;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(i)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &i_param);
	if (zephir_safe_mod_long_long(i, 2)) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(zend_ce_exception, "odd", "stub/issue2921.zep", 510);
		return;
	}
	RETURN_LONG(0);
}

PHP_METHOD(Stub_Issue2921, value)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, &_0, ZEPHIR_INTERNED(_zephir_interned[1], "l"), PH_NOISY, "stub/issue2921.zep", 518);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_1);
}

/**
 * An offset that throws where the loop reuses what the read before it
 * filled, which something else still holds.
 */
PHP_METHOD(Stub_Issue2921, thrownOffsets)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[26];
	zephir_foreach_cursor _7;
	HashPosition _5;
	zval _4, _23;
	zval i, e, a, r, _0, _1, _2, *_6, _24, _25, _8$$4, _9$$4, _10$$4, _11$$3, _17$$3, _21$$3, _12$$5, _13$$7, _14$$7, _15$$7, _16$$7, _18$$8, _19$$10, _20$$10, _22$$11;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_3 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_24);
	ZVAL_UNDEF(&_25);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_10$$4);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_17$$3);
	ZVAL_UNDEF(&_21$$3);
	ZVAL_UNDEF(&_12$$5);
	ZVAL_UNDEF(&_13$$7);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_16$$7);
	ZVAL_UNDEF(&_18$$8);
	ZVAL_UNDEF(&_19$$10);
	ZVAL_UNDEF(&_20$$10);
	ZVAL_UNDEF(&_22$$11);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_23);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 26, __func__);

	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "n");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_array_fast_append(&a, &_2);
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 5, 0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 0);
	zephir_array_fast_append(&_4, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_array_fast_append(&_4, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 2);
	zephir_array_fast_append(&_4, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 3);
	zephir_array_fast_append(&_4, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 4);
	zephir_array_fast_append(&_4, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	_5 = zephir_foreach_init(&_0, &_4, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_7 = zephir_foreach_cursor_at(&_0, _5, 0);
	while (1) {
		_6 = zephir_foreach_next(&_0, &_7, 0, NULL);
		if (!_6) {
			break;
		}
		ZEPHIR_INIT_NVAR(&i);
		ZVAL_COPY_DEREF(&i, _6);

			/* try_start_1: */

				ZEPHIR_CALL_METHOD_CACHED(&_8$$4, this_ptr, "value", &_zephir_call_cache[1]);
				zephir_check_call_status_or_jump(try_end_1);
				ZEPHIR_OBS_NVAR(&_9$$4);
				ZEPHIR_CALL_METHOD_CACHED(&_10$$4, this_ptr, "odd", &_zephir_call_cache[2], &i);
				zephir_check_call_status_or_jump(try_end_1);
				zephir_array_fetch(&_9$$4, &_8$$4, &_10$$4, PH_NOISY, "stub/issue2921.zep", 533);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				zephir_array_append(&r, &_9$$4, PH_SEPARATE, "stub/issue2921.zep", 533);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}

			try_end_1:

			if (EG(exception)) {
				ZEPHIR_INIT_NVAR(&_11$$3);
				ZVAL_OBJ(&_11$$3, EG(exception));
				Z_ADDREF_P(&_11$$3);
				if (zephir_is_instance_of(&_11$$3, SL("Exception"))) {
					zend_clear_exception();
					ZEPHIR_CPY_WRT(&e, &_11$$3);
					ZEPHIR_CALL_METHOD_CACHED(&_12$$5, &e, "getMessage", &_zephir_call_cache[3]);
					zephir_check_call_status();
					zephir_array_append(&r, &_12$$5, PH_SEPARATE, "stub/issue2921.zep", 535);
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

				ZEPHIR_CALL_METHOD_CACHED(&_13$$7, this_ptr, "odd", &_zephir_call_cache[4], &i);
				zephir_check_call_status_or_jump(try_end_2);
				zephir_read_property_cached(&_14$$7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_2;
				}
				ZEPHIR_OBS_NVAR(&_15$$7);
				zephir_array_fetch_key(&_15$$7, &_14$$7, ZEPHIR_INTERNED(_zephir_interned[1], "l"), PH_NOISY, "stub/issue2921.zep", 538);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_2;
				}
				ZEPHIR_OBS_NVAR(&_16$$7);
				zephir_array_fetch(&_16$$7, &_15$$7, &_13$$7, PH_NOISY, "stub/issue2921.zep", 538);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_2;
				}
				zephir_array_append(&r, &_16$$7, PH_SEPARATE, "stub/issue2921.zep", 538);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_2;
				}

			try_end_2:

			if (EG(exception)) {
				ZEPHIR_INIT_NVAR(&_17$$3);
				ZVAL_OBJ(&_17$$3, EG(exception));
				Z_ADDREF_P(&_17$$3);
				if (zephir_is_instance_of(&_17$$3, SL("Exception"))) {
					zend_clear_exception();
					ZEPHIR_CPY_WRT(&e, &_17$$3);
					ZEPHIR_CALL_METHOD_CACHED(&_18$$8, &e, "getMessage", &_zephir_call_cache[5]);
					zephir_check_call_status();
					zephir_array_append(&r, &_18$$8, PH_SEPARATE, "stub/issue2921.zep", 540);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}

			/* try_start_3: */

				ZEPHIR_CALL_METHOD_CACHED(&_20$$10, this_ptr, "odd", &_zephir_call_cache[6], &i);
				zephir_check_call_status_or_jump(try_end_3);
				zephir_array_fetch(&_19$$10, &a, &_20$$10, PH_NOISY | PH_READONLY, "stub/issue2921.zep", 543);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_3;
				}
				zephir_array_append(&r, &_19$$10, PH_SEPARATE, "stub/issue2921.zep", 543);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_3;
				}

			try_end_3:

			if (EG(exception)) {
				ZEPHIR_INIT_NVAR(&_21$$3);
				ZVAL_OBJ(&_21$$3, EG(exception));
				Z_ADDREF_P(&_21$$3);
				if (zephir_is_instance_of(&_21$$3, SL("Exception"))) {
					zend_clear_exception();
					ZEPHIR_CPY_WRT(&e, &_21$$3);
					ZEPHIR_CALL_METHOD_CACHED(&_22$$11, &e, "getMessage", &_zephir_call_cache[7]);
					zephir_check_call_status();
					zephir_array_append(&r, &_22$$11, PH_SEPARATE, "stub/issue2921.zep", 545);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_23);
	zephir_create_array(&_23, 3, 0);
	ZEPHIR_INIT_VAR(&_24);
	ZVAL_STRING(&_24, "y");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", &_3, 25, &_24, &_1);
	zephir_check_call_status();
	zephir_array_fast_append(&_23, &_2);
	zephir_memory_observe(&_25);
	zephir_read_property_cached(&_25, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_23, &_25);
	zephir_array_fast_append(&_23, &a);
	zephir_array_append(&r, &_23, PH_SEPARATE, "stub/issue2921.zep", 548);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, thrownRead)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_foreach_cursor _4;
	HashPosition _2;
	zval _0;
	zval i, r, _1, *_3, _5$$3, _6$$3, _7$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 0);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &_0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_1, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_1, &_4, 0, NULL);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&i);
		ZVAL_COPY_DEREF(&i, _3);
			ZEPHIR_CALL_METHOD_CACHED(&_5$$3, this_ptr, "value", &_zephir_call_cache[0]);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&_6$$3);
			ZEPHIR_CALL_METHOD_CACHED(&_7$$3, this_ptr, "odd", &_zephir_call_cache[1], &i);
			zephir_check_call_status();
			zephir_array_fetch(&_6$$3, &_5$$3, &_7$$3, PH_NOISY, "stub/issue2921.zep", 558);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&r, &_6$$3, PH_SEPARATE, "stub/issue2921.zep", 558);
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
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2921, thrownOut)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval _2;
	zval e, r, _0, _3, _4, _5, _6, _1$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);

	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fill", &_zephir_call_cache[0]);
	zephir_check_call_status();

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(&r, this_ptr, "thrownRead", &_zephir_call_cache[1]);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_0);
			ZEPHIR_CALL_METHOD_CACHED(&_1$$4, &e, "getMessage", &_zephir_call_cache[2]);
			zephir_check_call_status();
			zephir_array_append(&r, &_1$$4, PH_SEPARATE, "stub/issue2921.zep", 572);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 2, 0);
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "y");
	ZVAL_LONG(&_4, 40);
	ZEPHIR_CALL_FUNCTION(&_5, "str_repeat", NULL, 25, &_3, &_4);
	zephir_check_call_status();
	zephir_array_fast_append(&_2, &_5);
	zephir_memory_observe(&_6);
	zephir_read_property_cached(&_6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arr"), 140, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_2, &_6);
	zephir_array_append(&r, &_2, PH_SEPARATE, "stub/issue2921.zep", 574);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

/**
 * A local read into itself, with and without another holder of its value.
 */
PHP_METHOD(Stub_Issue2921, readsOfItself)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[25];
	zval _3$$3, _11$$3, _15$$3, _17$$3;
	zend_bool _0;
	zval i, x, y, o, r, held, _21, _22, _4$$3, _5$$3, _6$$3, _8$$3, _9$$3, _10$$3, _12$$3, _13$$3, _14$$3, _16$$3, _18$$3, _19$$3, _20$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, _1, _2;
	zephir_fcall_cache_entry *_7 = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&y);
	ZVAL_UNDEF(&o);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&held);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_22);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_12$$3);
	ZVAL_UNDEF(&_13$$3);
	ZVAL_UNDEF(&_14$$3);
	ZVAL_UNDEF(&_16$$3);
	ZVAL_UNDEF(&_18$$3);
	ZVAL_UNDEF(&_19$$3);
	ZVAL_UNDEF(&_20$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_15$$3);
	ZVAL_UNDEF(&_17$$3);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 25, __func__);

	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&held);
	array_init(&held);
	_2 = 2;
	_1 = 0;
	_0 = 0;
	if (_1 <= _2) {
		while (1) {
			if (_0) {
				_1++;
				if (!(_1 <= _2)) {
					break;
				}
			} else {
				_0 = 1;
			}
			ZEPHIR_INIT_NVAR(&i);
			ZVAL_LONG(&i, _1);
			ZEPHIR_INIT_NVAR(&x);
			zephir_create_array(&x, 3, 0);
			ZEPHIR_INIT_NVAR(&_3$$3);
			zephir_create_array(&_3$$3, 2, 0);
			ZEPHIR_INIT_NVAR(&_4$$3);
			ZVAL_STRING(&_4$$3, "k");
			ZVAL_LONG(&_5$$3, 40);
			ZEPHIR_CALL_FUNCTION(&_6$$3, "str_repeat", &_7, 25, &_4$$3, &_5$$3);
			zephir_check_call_status();
			zephir_array_update_key(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_6$$3, PH_COPY | PH_SEPARATE);
			zephir_array_add_key_stringl(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[1], "i"), SL("k"));
			zephir_array_update_key(&x, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_3$$3, PH_COPY | PH_SEPARATE);
			zephir_array_add_key_stringl(&x, ZEPHIR_INTERNED(_zephir_interned[1], "i"), SL("k"));
			ZEPHIR_INIT_NVAR(&_4$$3);
			object_init_ex(&_4$$3, spl_ce_ArrayObject);
			zephir_constructor_start(&_4$$3);
			ZEPHIR_INIT_NVAR(&_3$$3);
			zephir_create_array(&_3$$3, 1, 0);
			ZEPHIR_INIT_NVAR(&_8$$3);
			ZVAL_STRING(&_8$$3, "o");
			ZVAL_LONG(&_5$$3, 40);
			ZEPHIR_CALL_FUNCTION(&_6$$3, "str_repeat", &_7, 25, &_8$$3, &_5$$3);
			zephir_check_call_status();
			zephir_array_update_key(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_6$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$3, "__construct", &_zephir_call_cache[0], &_3$$3);
			zephir_check_call_status();
			zephir_constructor_finish(&_4$$3);
			zephir_array_update_key(&x, ZEPHIR_INTERNED(_zephir_interned[2], "o"), &_4$$3, PH_COPY | PH_SEPARATE);
			zephir_array_append(&held, &x, PH_SEPARATE, "stub/issue2921.zep", 588);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_array_fetch_key(&_9$$3, &x, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 589);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_array_fetch_key(&_9$$3, &x, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 590);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			zephir_array_append(&r, &x, PH_SEPARATE, "stub/issue2921.zep", 591);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_10$$3);
			zephir_create_array(&_10$$3, 2, 0);
			ZEPHIR_INIT_NVAR(&_11$$3);
			zephir_create_array(&_11$$3, 2, 0);
			ZEPHIR_INIT_NVAR(&_4$$3);
			ZVAL_STRING(&_4$$3, "m");
			ZVAL_LONG(&_5$$3, 40);
			ZEPHIR_CALL_FUNCTION(&_6$$3, "str_repeat", &_7, 25, &_4$$3, &_5$$3);
			zephir_check_call_status();
			zephir_array_update_key(&_11$$3, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_6$$3, PH_COPY | PH_SEPARATE);
			zephir_array_add_key_stringl(&_11$$3, ZEPHIR_INTERNED(_zephir_interned[1], "i"), SL("k"));
			zephir_array_update_key(&_10$$3, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_11$$3, PH_COPY | PH_SEPARATE);
			zephir_array_add_key_stringl(&_10$$3, ZEPHIR_INTERNED(_zephir_interned[1], "i"), SL("k"));
			ZEPHIR_CPY_WRT(&x, &_10$$3);
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_array_fetch_key(&_9$$3, &x, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 594);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			ZEPHIR_OBS_NVAR(&_9$$3);
			ZEPHIR_OBS_NVAR(&_12$$3);
			zephir_array_fetch_key(&_12$$3, &x, ZEPHIR_INTERNED(_zephir_interned[1], "i"), PH_NOISY, "stub/issue2921.zep", 595);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_fetch(&_9$$3, &x, &_12$$3, PH_NOISY, "stub/issue2921.zep", 595);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			zephir_array_append(&r, &x, PH_SEPARATE, "stub/issue2921.zep", 596);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_13$$3);
			zephir_create_array(&_13$$3, 2, 0);
			ZEPHIR_INIT_NVAR(&_11$$3);
			zephir_create_array(&_11$$3, 2, 0);
			zephir_array_fast_append(&_11$$3, &i);
			ZEPHIR_INIT_NVAR(&_4$$3);
			ZVAL_STRING(&_4$$3, "p");
			ZVAL_LONG(&_5$$3, 40);
			ZEPHIR_CALL_FUNCTION(&_6$$3, "str_repeat", &_7, 25, &_4$$3, &_5$$3);
			zephir_check_call_status();
			zephir_array_fast_append(&_11$$3, &_6$$3);
			zephir_array_update_key(&_13$$3, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_11$$3, PH_COPY | PH_SEPARATE);
			zephir_array_add_key_stringl(&_13$$3, ZEPHIR_INTERNED(_zephir_interned[1], "i"), SL("k"));
			ZEPHIR_CPY_WRT(&x, &_13$$3);
			ZEPHIR_CPY_WRT(&y, &x);
			ZEPHIR_OBS_NVAR(&_9$$3);
			ZEPHIR_OBS_NVAR(&_14$$3);
			zephir_array_fetch_key(&_14$$3, &x, ZEPHIR_INTERNED(_zephir_interned[1], "i"), PH_NOISY, "stub/issue2921.zep", 600);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_fetch(&_9$$3, &x, &_14$$3, PH_NOISY, "stub/issue2921.zep", 600);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_array_fetch_long(&_9$$3, &x, 1, PH_NOISY, "stub/issue2921.zep", 601);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			ZEPHIR_INIT_NVAR(&_11$$3);
			zephir_create_array(&_11$$3, 2, 0);
			zephir_array_fast_append(&_11$$3, &x);
			zephir_array_fast_append(&_11$$3, &y);
			zephir_array_append(&r, &_11$$3, PH_SEPARATE, "stub/issue2921.zep", 602);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_15$$3);
			zephir_create_array(&_15$$3, 1, 0);
			ZEPHIR_INIT_NVAR(&_4$$3);
			ZVAL_STRING(&_4$$3, "q");
			ZVAL_LONG(&_5$$3, 40);
			ZEPHIR_CALL_FUNCTION(&_16$$3, "str_repeat", &_7, 25, &_4$$3, &_5$$3);
			zephir_check_call_status();
			zephir_array_update_key(&_15$$3, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_16$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_6$$3, this_ptr, "pass", &_zephir_call_cache[1], &_15$$3);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&x);
			zephir_array_fetch_key(&x, &_6$$3, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 604);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_17$$3);
			zephir_create_array(&_17$$3, 1, 0);
			zephir_array_update_zval(&_17$$3, &x, &x, PH_COPY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_16$$3, this_ptr, "pass", &_zephir_call_cache[2], &_17$$3);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_array_fetch(&_9$$3, &_16$$3, &x, PH_NOISY, "stub/issue2921.zep", 605);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			zephir_array_append(&r, &x, PH_SEPARATE, "stub/issue2921.zep", 606);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_4$$3);
			object_init(&_4$$3);
			ZEPHIR_CPY_WRT(&o, &_4$$3);
			ZEPHIR_INIT_NVAR(&_4$$3);
			ZEPHIR_INIT_NVAR(&_4$$3);
			object_init(&_4$$3);
			zephir_update_property_zval_cached(&o, ZEPHIR_INTERNED(_zephir_interned[3], "p"), 0, &_4$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_18$$3);
			zephir_read_property_cached(&_18$$3, &o, ZEPHIR_INTERNED(_zephir_interned[3], "p"), 0, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_8$$3);
			ZVAL_STRING(&_8$$3, "r");
			ZVAL_LONG(&_5$$3, 40);
			ZEPHIR_CALL_FUNCTION(&_19$$3, "str_repeat", &_7, 25, &_8$$3, &_5$$3);
			zephir_check_call_status();
			zephir_update_property_zval_cached(&_18$$3, ZEPHIR_INTERNED(_zephir_interned[3], "p"), 0, &_19$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &o);
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_read_property_cached(&_9$$3, &x, ZEPHIR_INTERNED(_zephir_interned[3], "p"), 0, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_read_property_cached(&_9$$3, &x, ZEPHIR_INTERNED(_zephir_interned[3], "p"), 0, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			zephir_array_append(&r, &x, PH_SEPARATE, "stub/issue2921.zep", 614);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &o);
			ZEPHIR_INIT_NVAR(&o);
			ZVAL_NULL(&o);
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_read_property_cached(&_9$$3, &x, ZEPHIR_INTERNED(_zephir_interned[3], "p"), 0, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_read_property_cached(&_9$$3, &x, ZEPHIR_INTERNED(_zephir_interned[3], "p"), 0, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			zephir_array_append(&r, &x, PH_SEPARATE, "stub/issue2921.zep", 619);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_fetch(&_20$$3, &held, &i, PH_NOISY | PH_READONLY, "stub/issue2921.zep", 621);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&x);
			zephir_array_fetch_key(&x, &_20$$3, ZEPHIR_INTERNED(_zephir_interned[2], "o"), PH_NOISY, "stub/issue2921.zep", 621);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_array_fetch_key(&_9$$3, &x, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 622);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&x, &_9$$3);
			zephir_array_append(&r, &x, PH_SEPARATE, "stub/issue2921.zep", 623);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &r);
	zephir_array_fetch_long(&_21, &held, 2, PH_NOISY | PH_READONLY, "stub/issue2921.zep", 626);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_22);
	zephir_array_fetch_key(&_22, &_21, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue2921.zep", 626);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_22);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2921, pass)
{
	zval *a, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	RETVAL_ZVAL(a, 1, 0);
	return;
}

void zephir_init_static_properties_Stub_Issue2921()
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
		ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_static_property_cached(stub_issue2921_ce, stub_issue2921_ce, SL("sarr"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

