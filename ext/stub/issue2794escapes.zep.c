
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
#include "kernel/array.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/string.h"


/**
 * Literal keys and string values spelled with a PHP escape that C does not
 * have, or reads otherwise: an unknown escape keeps its backslash, `\e` is
 * ESC, `\x` takes at most two hex digits and `\u{...}` is UTF-8. Each must
 * hold the string PHP makes, as a key and as a value.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
ZEPHIR_INIT_CLASS(Stub_Issue2794Escapes)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2794Escapes, stub, issue2794escapes, stub_issue2794escapes_method_entry, 0);

	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(stub_issue2794escapes_ce, SL("items"), &_zc0, ZEND_ACC_PUBLIC);
	}

	zend_declare_property_string(stub_issue2794escapes_ce, SL("text"), "", ZEND_ACC_PUBLIC);
	zend_declare_property_null(stub_issue2794escapes_ce, SL("sitems"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	zend_declare_property_string(stub_issue2794escapes_ce, SL("stext"), "", ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue2794Escapes, escapedKeys)
{

	ZEND_TLS zend_string *_zephir_interned[6];
	zephir_create_array(return_value, 6, 0);
	zephir_array_add_key_long(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "\\z"), 1);
	zephir_array_add_key_long(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "\033"), 2);
	zephir_array_add_key_long(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "x\101BC"), 3);
	zephir_array_add_key_long(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "\101"), 4);
	zephir_array_add_key_long(return_value, ZEPHIR_INTERNED(_zephir_interned[4], "q\"q"), 5);
	zephir_array_add_key_long(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "t\tn\n"), 6);
	return;
}

PHP_METHOD(Stub_Issue2794Escapes, escapedUpdate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval a, _0, _1, _2, _3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[6];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	ZEPHIR_INIT_VAR(&a);
	array_init(&a);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "\\z"), &_0, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[1], "\033"), &_1, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 3);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[2], "x\101BC"), &_2, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_LONG(&_3, 4);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[3], "\101"), &_3, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_LONG(&_4, 5);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[4], "q\"q"), &_4, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_LONG(&_5, 6);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[5], "t\tn\n"), &_5, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&a);
}

PHP_METHOD(Stub_Issue2794Escapes, escapedReads)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _1, _3, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0, _2, _4;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[6];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	zephir_create_array(return_value, 6, 0);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "\\z"), PH_NOISY, "stub/issue2794escapes.zep", 42);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	_1 = zephir_array_isset_value_key(a, ZEPHIR_INTERNED(_zephir_interned[1], "\033"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_BOOL(&_2, _1);
	zephir_array_fast_append(return_value, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_INTERNED_STR(&_2, ZEPHIR_INTERNED(_zephir_interned[2], "x\101BC"));
	_3 = zephir_array_key_exists(a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_BOOL(&_4, _3);
	zephir_array_fast_append(return_value, &_4);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[3], "\101"), PH_NOISY, "stub/issue2794escapes.zep", 42);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[4], "q\"q"), PH_NOISY, "stub/issue2794escapes.zep", 42);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	_5 = zephir_isempty_dim_key(a, ZEPHIR_INTERNED(_zephir_interned[5], "t\tn\n"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_BOOL(&_4, _5);
	zephir_array_fast_append(return_value, &_4);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794Escapes, escapedValues)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zval _9, _10;
	zval a, b, o, _0, _1, _2, _3, _4, _5, _6, _7, _8, _11;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&o);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[5];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);

	ZEPHIR_INIT_VAR(&a);
	array_init(&a);
	ZEPHIR_INIT_VAR(&b);
	array_init(&b);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "\\z|\033|x\101BC|\101|q\"q");
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_0, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "\\z|\033|x\101BC|\101|q\"q");
	zephir_array_append(&a, &_1, PH_SEPARATE, "stub/issue2794escapes.zep", 50);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "\\z|\033|x\101BC|\101|q\"q");
	zephir_array_update_multi(&a, &_1, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "x"), ZEPHIR_INTERNED(_zephir_interned[2], "y"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	object_init(&_1);
	ZEPHIR_CPY_WRT(&o, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "\\z|\033|x\101BC|\101|q\"q");
	zephir_update_property_zval_cached(&o, ZEPHIR_INTERNED(_zephir_interned[3], "p"), 0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "\\z|\033|x\101BC|\101|q\"q");
	zephir_update_property_zval_cached(&o, ZEPHIR_INTERNED(_zephir_interned[4], "q"), 0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "\\z|\033|x\101BC|\101|q\"q");
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "text"), 116, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "\\z|\033");
	zephir_property_assign_op(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "text"), 116, &_2, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	array_init(&_2);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "items"), 117, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_INTERNED_STR(&_3, ZEPHIR_INTERNED(_zephir_interned[0], "k"));
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_STRING(&_4, "\\z|\033|x\101BC|\101|q\"q");
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "items"), 117, &_3, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_5);
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_STRING(&_5, "\\z|\033|x\101BC|\101|q\"q");
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "items"), 117, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_6);
	ZEPHIR_INIT_VAR(&_6);
	ZVAL_STRING(&_6, "\\z|\033|x\101BC|\101|q\"q");
	zephir_update_static_property_cached(stub_issue2794escapes_ce, stub_issue2794escapes_ce, SL("stext"), &_zephir_sprop_cache[0], &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_7);
	array_init(&_7);
	zephir_update_static_property_cached(stub_issue2794escapes_ce, stub_issue2794escapes_ce, SL("sitems"), &_zephir_sprop_cache[1], &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_8);
	ZVAL_STRING(&_8, "\\z|\033|x\101BC|\101|q\"q");
	zephir_update_static_property_array_multi_cached(stub_issue2794escapes_ce, stub_issue2794escapes_ce, SL("sitems"), &_zephir_sprop_cache[2], &_8, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[0], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_9);
	zephir_create_array(&_9, 1, 0);
	ZEPHIR_INIT_NVAR(&_8);
	ZVAL_STRING(&_8, "\\z|\033|x\101BC|\101|q\"q");
	zephir_array_fast_append(&_9, &_8);
	zephir_array_append(&b, &_9, PH_SEPARATE, "stub/issue2794escapes.zep", 67);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_10);
	zephir_create_array(&_10, 1, 0);
	zephir_array_add_key_stringl(&_10, ZEPHIR_INTERNED(_zephir_interned[0], "k"), SL("\\z|\033|x\101BC|\101|q\"q"));
	zephir_array_append(&b, &_10, PH_SEPARATE, "stub/issue2794escapes.zep", 68);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 8, 0);
	zephir_array_fast_append(return_value, &a);
	zephir_memory_observe(&_11);
	zephir_read_property_cached(&_11, &o, ZEPHIR_INTERNED(_zephir_interned[3], "p"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_11);
	ZEPHIR_OBS_NVAR(&_11);
	zephir_read_property_cached(&_11, &o, ZEPHIR_INTERNED(_zephir_interned[4], "q"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_11);
	ZEPHIR_OBS_NVAR(&_11);
	zephir_read_property_cached(&_11, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "text"), 116, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_11);
	ZEPHIR_OBS_NVAR(&_11);
	zephir_read_property_cached(&_11, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "items"), 117, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_11);
	ZEPHIR_OBS_NVAR(&_11);
	zephir_read_static_property_cached(&_11, stub_issue2794escapes_ce, stub_issue2794escapes_ce, SL("stext"), &_zephir_sprop_cache[3], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_11);
	ZEPHIR_OBS_NVAR(&_11);
	zephir_read_static_property_cached(&_11, stub_issue2794escapes_ce, stub_issue2794escapes_ce, SL("sitems"), &_zephir_sprop_cache[4], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_11);
	zephir_array_fast_append(return_value, &b);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2794Escapes, escapedConcat)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval s;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *haystack, haystack_sub, v, _0;

	ZVAL_UNDEF(&haystack_sub);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&s);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(haystack)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &haystack);
	ZEPHIR_INIT_VAR(&s);
	ZVAL_STRING(&s, "a");
	ZEPHIR_INIT_VAR(&v);
	ZVAL_STRING(&v, "b");
	zephir_concat_self_str(&s, "\\z|\033", sizeof("\\z|\033") - 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_concat_self_str(&v, SL("\\z|\033"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 4, 0);
	zephir_array_fast_append(return_value, &s);
	zephir_array_fast_append(return_value, &v);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_BOOL(&_0, zephir_start_with_str(haystack, SL("\\z")));
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, zephir_end_with_str(haystack, SL("\101BC")));
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

void zephir_init_static_properties_Stub_Issue2794Escapes()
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
	zephir_update_static_property_cached(stub_issue2794escapes_ce, stub_issue2794escapes_ce, SL("sitems"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

