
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
#include "kernel/array.h"
#include "kernel/operators.h"
#include "kernel/object.h"
#include "kernel/string.h"
#include "kernel/fcall.h"
#include "kernel/concat.h"
#include "kernel/iterator.h"
#include "kernel/main.h"
#include "ext/spl/spl_array.h"
#include "kernel/exception.h"
#include "ext/spl/spl_exceptions.h"
#include "kernel/generator.h"


/**
 * The null coalescing operator `??`. Every method has a twin in
 * Issue1824Mirror, the same code in plain PHP.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
ZEPHIR_INIT_CLASS(Stub_Issue1824)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue1824, stub, issue1824, stub_issue1824_method_entry, 0);

	zend_declare_property_null(stub_issue1824_ce, SL("a"), ZEND_ACC_PUBLIC);
	zend_declare_property_long(stub_issue1824_ce, SL("dflt"), 5, ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_issue1824_ce, SL("arr"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	zend_declare_property_null(stub_issue1824_ce, SL("s"), ZEND_ACC_PROTECTED|ZEND_ACC_STATIC);
	{
		zval _zc0;
		array_init_size(&_zc0, 4);
		add_assoc_long_ex(&_zc0, SL("a"), 1);
		add_assoc_null_ex(&_zc0, SL("n"));
		zval _zc1;
		array_init_size(&_zc1, 2);
		add_assoc_long_ex(&_zc1, SL("e"), 2);
		add_assoc_zval_ex(&_zc0, SL("d"), &_zc1);
		zephir_declare_class_constant_array(stub_issue1824_ce, SL("ARR"), &_zc0);
	}

	zephir_declare_class_constant_null(stub_issue1824_ce, SL("NOTHING"));

	zephir_declare_class_constant_string(stub_issue1824_ce, SL("FOLDED"), "folded");

	{
		zval _zc0;
		array_init_size(&_zc0, 4);
		add_assoc_long_ex(&_zc0, SL("a"), 1);
		add_assoc_null_ex(&_zc0, SL("n"));
		zval _zc1;
		array_init_size(&_zc1, 2);
		add_assoc_long_ex(&_zc1, SL("e"), 2);
		add_assoc_zval_ex(&_zc0, SL("d"), &_zc1);
		zephir_declare_class_constant_array(stub_issue1824_ce, SL("FOLDED_ARRAY"), &_zc0);
	}

	zephir_declare_class_constant_long(stub_issue1824_ce, SL("FOLDED_OFFSET"), 2);

	zephir_declare_class_constant_string(stub_issue1824_ce, SL("FOLDED_MISSING_OFFSET"), "missing");

	zephir_declare_class_constant_long(stub_issue1824_ce, SL("FOLDED_FALSY"), 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue1824, offset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 30);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, offsetVariable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *k, k_sub, *b, b_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 3, 0, &a, &k, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch(&_0, a, k, 0, "stub/issue1824.zep", 35);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, nestedOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_INIT_VAR(&_0);
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 40);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, &_1, ZEPHIR_INTERNED(_zephir_interned[1], "y"), 0, "stub/issue1824.zep", 40);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, deepOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, _0, _1, _2;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_INIT_VAR(&_0);
	zephir_memory_observe(&_1);
	zephir_array_fetch_long(&_1, a, 0, 0, "stub/issue1824.zep", 45);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	zephir_array_fetch_long(&_2, &_1, 1, 0, "stub/issue1824.zep", 45);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_long(&_0, &_2, 2, 0, "stub/issue1824.zep", 45);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, parenthesized)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_INIT_VAR(&_0);
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 50);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, &_1, ZEPHIR_INTERNED(_zephir_interned[1], "y"), 0, "stub/issue1824.zep", 50);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, property)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, *b, b_sub, _0;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(o)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &o, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, o, ZEPHIR_INTERNED(_zephir_interned[0], "p"), 0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, propertyChain)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, *b, b_sub, _0, _1, _2;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(o)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 0, &o, &b);
	ZEPHIR_INIT_VAR(&_0);
	zephir_memory_observe(&_1);
	zephir_read_property_cached(&_1, o, ZEPHIR_INTERNED(_zephir_interned[0], "p"), 0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	zephir_array_fetch_key(&_2, &_1, ZEPHIR_INTERNED(_zephir_interned[1], "k"), 0, "stub/issue1824.zep", 60);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, &_2, ZEPHIR_INTERNED(_zephir_interned[2], "q"), 0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, dynamicProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, *n, n_sub, *b, b_sub, _0;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&n_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(o)
		Z_PARAM_ZVAL(n)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 3, 0, &o, &n, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_zval(&_0, o, n, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, staticProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *b, b_sub, _0;

	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_static_property_cached(&_0, stub_issue1824_ce, stub_issue1824_ce, SL("s"), &_zephir_sprop_cache[0], 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, staticPropertyOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *k, k_sub, *b, b_sub, _0, _1, _2;

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 0, &k, &b);
	ZEPHIR_INIT_VAR(&_0);
	zephir_read_static_property_cached(&_1, stub_issue1824_ce, stub_issue1824_ce, SL("arr"), &_zephir_sprop_cache[0], PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	zephir_array_fetch_key(&_2, &_1, ZEPHIR_INTERNED(_zephir_interned[0], "k"), 0, "stub/issue1824.zep", 75);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch(&_0, &_2, k, 0, "stub/issue1824.zep", 75);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, undefinedStaticProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *b, b_sub, _0, _1;

	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_NULL(&_1);
	ZEPHIR_CPY_WRT(&_0, &_1);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, undefinedStaticPropertyOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *b, b_sub, _0, _1;

	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_NULL(&_1);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, &_1, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 85);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, constantOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *k, k_sub, *b, b_sub, __$null, _0;

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 0, &k, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 3, 0);
	zephir_array_add_key_long(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "a"), 1);
	zephir_array_update_key(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "n"), &__$null, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 1, 0);
	zephir_array_add_key_long(&_2, ZEPHIR_INTERNED(_zephir_interned[2], "e"), 2);
	zephir_array_update_key(&_1, ZEPHIR_INTERNED(_zephir_interned[3], "d"), &_2, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch(&_0, &_1, k, 0, "stub/issue1824.zep", 90);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, nestedConstantOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *k, k_sub, *b, b_sub, __$null, _0, _3;

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 2, 0, &k, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 3, 0);
	zephir_array_add_key_long(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "a"), 1);
	zephir_array_update_key(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "n"), &__$null, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 1, 0);
	zephir_array_add_key_long(&_2, ZEPHIR_INTERNED(_zephir_interned[2], "e"), 2);
	zephir_array_update_key(&_1, ZEPHIR_INTERNED(_zephir_interned[3], "d"), &_2, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&_3);
	zephir_array_fetch_key(&_3, &_1, ZEPHIR_INTERNED(_zephir_interned[3], "d"), 0, "stub/issue1824.zep", 95);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch(&_0, &_3, k, 0, "stub/issue1824.zep", 95);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, literalOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *k, k_sub, *b, b_sub, _0, _2;

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 0, &k, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 3, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 2);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 3);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch(&_0, &_1, k, 0, "stub/issue1824.zep", 100);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, stringLiteralOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	unsigned char _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *k, k_sub, *b, b_sub, _0, _1, _3;

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 0, &k, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "abc");
	ZEPHIR_INIT_VAR(&_3);
	zephir_string_offset_read_zval(&_3, &_1, k, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&_0, &_3);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, callResult)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *f, f_sub, *b, b_sub, _0;

	ZVAL_UNDEF(&f_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(f)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &f, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CALL_ZVAL_FUNCTION(&_0, f, NULL, 0);
	zephir_check_call_status();
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, callResultOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *f, f_sub, *b, b_sub, _0, _1;

	ZVAL_UNDEF(&f_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(f)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &f, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CALL_ZVAL_FUNCTION(&_1, f, NULL, 0);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, &_1, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 115);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, chain)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, *c, c_sub, _0, _1$$3, _2$$4;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
		Z_PARAM_ZVAL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 3, 0, &a, &b, &c);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 120);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_1$$3);
		ZEPHIR_OBS_NVAR(&_1$$3);
		zephir_array_fetch_key(&_1$$3, b, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 120);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&_1$$3) == IS_NULL) {
			ZEPHIR_INIT_VAR(&_2$$4);
			ZEPHIR_OBS_NVAR(&_2$$4);
			zephir_array_fetch_key(&_2$$4, c, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 120);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&_2$$4) == IS_NULL) {
				ZEPHIR_INIT_NVAR(&_2$$4);
				ZVAL_STRING(&_2$$4, "end");
			}
			ZEPHIR_CPY_WRT(&_1$$3, &_2$$4);
			ZEPHIR_INIT_NVAR(&_2$$4);
		}
		ZEPHIR_CPY_WRT(&_0, &_1$$3);
		ZEPHIR_INIT_NVAR(&_1$$3);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, lazy)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a, a_sub, *o, o_sub, _0, _1$$3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &a, &o);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 125);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "lazy");
		ZEPHIR_CALL_METHOD_CACHED(&_0, o, "hit", &_zephir_call_cache[0], &_1$$3);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, callInIndex)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a, a_sub, *o, o_sub, *b, b_sub, _0, _1, _2;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(o)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 3, 0, &a, &o, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "x");
	ZEPHIR_CALL_METHOD_CACHED(&_1, o, "hit", &_zephir_call_cache[0], &_2);
	zephir_check_call_status();
	zephir_array_fetch(&_0, a, &_1, 0, "stub/issue1824.zep", 130);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, undefinedIndex)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *k, k_sub, *b, b_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 3, 0, &a, &k, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, k, ZEPHIR_INTERNED(_zephir_interned[0], "none"), PH_NOISY, "stub/issue1824.zep", 135);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fetch(&_0, a, &_1, 0, "stub/issue1824.zep", 135);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, twoArguments)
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
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 1);
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, b);
	if (Z_TYPE_P(&_1) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_LONG(&_1, 2);
	}
	ZEPHIR_RETURN_CALL_FUNCTION("max", NULL, 43, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824, operands)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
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
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 1);
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, b);
	if (Z_TYPE_P(&_1) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_LONG(&_1, 2);
	}
	zephir_add_function(return_value, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824, concatOnBothSides)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, a, "x");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZEPHIR_CONCAT_VS(&_0, b, "y");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, concatOnTheRight)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, a);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZEPHIR_CONCAT_VS(&_0, b, "y");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, beforeTernary)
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
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, a);
	if (Z_TYPE_P(&_1) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_1, b);
	}
	if (zephir_is_true(&_1)) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "t");
	} else {
		ZEPHIR_CPY_WRT(&_0, c);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, rightOfOr)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, *c, c_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
		Z_PARAM_ZVAL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 3, 0, &a, &b, &c);
	ZEPHIR_INIT_VAR(&_0);
	_1 = zephir_is_true(a);
	if (!(_1)) {
		_1 = zephir_is_true(b);
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, _1);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, c);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, leftOfOr)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, *c, c_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
		Z_PARAM_ZVAL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 3, 0, &a, &b, &c);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, a);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		_1$$3 = zephir_is_true(b);
		if (!(_1$$3)) {
			_1$$3 = zephir_is_true(c);
		}
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_BOOL(&_0, _1$$3);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, negated)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, !zephir_is_true(a));
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, beforeShortTernary)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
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
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, a);
	if (Z_TYPE_P(&_1) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_1, b);
	}
	ZEPHIR_CPY_WRT(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	if (!(zephir_is_true(&_0))) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "z");
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, loopSource)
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
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&n);
	ZVAL_LONG(&n, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), 0, "stub/issue1824.zep", 187);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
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

PHP_METHOD(Stub_Issue1824, loopSourceWithKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _6;
	HashPosition _3;
	zval n;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, k, x, _0, _2, *_4, _5, _1$$3, _7$$4;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&n);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&n);
	array_init(&n);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), 0, "stub/issue1824.zep", 199);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_1$$3);
		zephir_create_array(&_1$$3, 1, 0);
		zephir_array_add_key_long(&_1$$3, ZEPHIR_INTERNED(_zephir_interned[1], "q"), 2);
		ZEPHIR_CPY_WRT(&_0, &_1$$3);
	}
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &_0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_foreach_cursor_at(&_2, _3, 0);
	while (1) {
		_4 = zephir_foreach_next(&_2, &_6, 0, &_5);
		if (!_4) {
			break;
		}
		ZEPHIR_INIT_NVAR(&x);
		ZVAL_COPY_DEREF(&x, _4);
		ZEPHIR_INIT_NVAR(&k);
		ZVAL_COPY_VALUE(&k, &_5);
			ZEPHIR_INIT_NVAR(&_7$$4);
			ZEPHIR_CONCAT_VV(&_7$$4, &k, &x);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&n, &_7$$4, PH_SEPARATE, "stub/issue1824.zep", 200);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&n);
}

PHP_METHOD(Stub_Issue1824, condition)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 208);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_BOOL(&_0, 0);
	}
	if (zephir_is_true(&_0)) {
		RETURN_MM_LONG(1);
	}
	RETURN_MM_LONG(2);
}

PHP_METHOD(Stub_Issue1824, conditionWithAnd)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a, a_sub, *o, o_sub, _1, _2$$3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &a, &o);
	_0 = zephir_is_true(a);
	if (_0) {
		ZEPHIR_INIT_VAR(&_1);
		ZEPHIR_OBS_NVAR(&_1);
		zephir_array_fetch_key(&_1, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 217);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&_1) == IS_NULL) {
			ZVAL_BOOL(&_2$$3, 1);
			ZEPHIR_CALL_METHOD_CACHED(&_1, o, "hit", &_zephir_call_cache[0], &_2$$3);
			zephir_check_call_status();
		}
		_0 = zephir_is_true(&_1);
	}
	if (_0) {
		RETURN_MM_LONG(1);
	}
	RETURN_MM_LONG(2);
}

PHP_METHOD(Stub_Issue1824, elseIfCondition)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	if (ZEPHIR_IS_LONG_IDENTICAL(a, 5)) {
		RETURN_MM_LONG(5);
	} else {
		ZEPHIR_INIT_VAR(&_0);
		ZEPHIR_OBS_NVAR(&_0);
		zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 228);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&_0) == IS_NULL) {
			ZEPHIR_INIT_NVAR(&_0);
			ZVAL_BOOL(&_0, 0);
		}
		if (zephir_is_true(&_0)) {
			RETURN_MM_LONG(1);
		}
	}
	RETURN_MM_LONG(2);
}

PHP_METHOD(Stub_Issue1824, whileCondition)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_long i;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	i = 0;
	while (1) {
		ZEPHIR_INIT_NVAR(&_0);
		ZEPHIR_OBS_NVAR(&_0);
		zephir_array_fetch_long(&_0, a, i, 0, "stub/issue1824.zep", 239);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&_0) == IS_NULL) {
			ZEPHIR_INIT_NVAR(&_0);
			ZVAL_BOOL(&_0, 0);
		}
		if (!(zephir_is_true(&_0))) {
			break;
		}
		i++;
	}
	RETURN_MM_LONG(i);
}

PHP_METHOD(Stub_Issue1824, likelyCondition)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 248);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_BOOL(&_0, 0);
	}
	if (UNEXPECTED(zephir_is_true(&_0))) {
		RETURN_MM_LONG(1);
	}
	RETURN_MM_LONG(2);
}

PHP_METHOD(Stub_Issue1824, switchSubject)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 257);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "d");
	}
	_1 = ZEPHIR_IS_STRING(&_0, "d");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) { goto zephir_switch_0_clause_0; }
	if (ZEPHIR_IS_LONG(&_0, 1)) { goto zephir_switch_0_clause_1; }
	goto zephir_switch_0_clause_2;
	zephir_switch_0_clause_0: ;
		RETURN_MM_STRING("default");
	zephir_switch_0_clause_1: ;
		RETURN_MM_STRING("one");
	zephir_switch_0_clause_2: ;
		RETURN_MM_STRING("other");

}

PHP_METHOD(Stub_Issue1824, ownOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a = NULL, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_SEPARATE_PARAM(a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 269);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, a);
	}
	ZEPHIR_CPY_WRT(a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824, ownDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a = NULL, a_sub, *b, b_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	ZEPHIR_SEPARATE_PARAM(a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, b);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, a);
	}
	ZEPHIR_CPY_WRT(a, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824, keptWhenTheRightThrows)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *o, o_sub, a, _1, _2, _0$$3;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &o);
	ZEPHIR_INIT_VAR(&a);
	ZVAL_STRING(&a, "old");

	/* try_start_1: */

		ZEPHIR_INIT_VAR(&_0$$3);
		ZEPHIR_OBS_NVAR(&_0$$3);
		zephir_read_property_cached(&_0$$3, o, ZEPHIR_INTERNED(_zephir_interned[0], "none"), 0, 0);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		if (Z_TYPE_P(&_0$$3) == IS_NULL) {
			ZEPHIR_CALL_METHOD_CACHED(&_0$$3, o, "boom", &_zephir_call_cache[0]);
			zephir_check_call_status_or_jump(try_end_1);
		}
		ZEPHIR_CPY_WRT(&a, &_0$$3);
		ZEPHIR_INIT_NVAR(&_0$$3);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_1);
		ZVAL_OBJ(&_1, EG(exception));
		Z_ADDREF_P(&_1);
		ZEPHIR_INIT_VAR(&_2);
		if (zephir_is_instance_of(&_1, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&_2, &_1);
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&a);
}

PHP_METHOD(Stub_Issue1824, arrayLiteral)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, *b, b_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &a, &b);
	zephir_create_array(return_value, 3, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, a);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 1);
	}
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, b, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 295);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 2);
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "k"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CONCAT_VS(&_1, a, "w");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "c"), &_1, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824, assignedToInt)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_long i = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 302);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 5);
	}
	i = zephir_get_intval(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	RETURN_MM_LONG(i);
}

PHP_METHOD(Stub_Issue1824, castToString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval s, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&s);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 311);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "five");
	}
	zephir_cast_to_string(&_1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&s, &_1);
	RETURN_CTOR(&s);
}

PHP_METHOD(Stub_Issue1824, assignedToArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval r;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&r);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 320);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		array_init(&_0);
	}
	if (UNEXPECTED(Z_TYPE_P(&_0) != IS_ARRAY)) {
		zephir_throw_variable_type_error(&_0, "r", "array");
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&r, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue1824.zep", 321);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&r);
}

PHP_METHOD(Stub_Issue1824, assignedToBool)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool r = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 330);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_BOOL(&_0, 1);
	}
	r = zephir_is_true(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	RETURN_MM_BOOL(r);
}

PHP_METHOD(Stub_Issue1824, assignedToDouble)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	double r = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 339);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_DOUBLE(&_0, 1.5);
	}
	r = zephir_get_numberval(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	RETURN_MM_DOUBLE(r);
}

PHP_METHOD(Stub_Issue1824, stringOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	unsigned char _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long i;
	zval s_zv, *i_param = NULL, *b, b_sub, _0, _2;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(s)
		Z_PARAM_LONG(i)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	i_param = ZEND_CALL_ARG(execute_data, 2);
	b = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_2);
	zephir_string_offset_read(&_2, &s_zv, i, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&_0, &_2);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, nativeTypes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *s = NULL;
	double d;
	zend_bool f;
	zval *i_param = NULL, *f_param = NULL, *d_param = NULL, s_zv, _0;
	zend_long i;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_LONG(i)
		Z_PARAM_BOOL(f)
		Z_PARAM_DOUBLE(d)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	i_param = ZEND_CALL_ARG(execute_data, 1);
	f_param = ZEND_CALL_ARG(execute_data, 2);
	d_param = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	zephir_create_array(return_value, 4, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, i);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 9);
	}
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, f);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 9);
	}
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_DOUBLE(&_0, d);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 9);
	}
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CPY_WRT(&_0, &s_zv);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 9);
	}
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824, unassignedVariable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval a, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_NULL(&a);
	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, &a);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "un");
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, unassignedVariableOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval a, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_NULL(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, &a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 365);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, &_1, ZEPHIR_INTERNED(_zephir_interned[1], "y"), 0, "stub/issue1824.zep", 365);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "un");
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, nullableString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval s_zv, _0;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&_0);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	if (!s) {
		ZVAL_NULL(&s_zv);
	} else {
		zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	}
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, &s_zv);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "nul");
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, inClosure)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_78__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "a"), 0, a);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_78__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824, callOnResult)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a, a_sub, _0, _2$$3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, a);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		object_init_ex(&_0, spl_ce_ArrayObject);
		zephir_constructor_start(&_0);
		ZEPHIR_INIT_VAR(&_1$$3);
		zephir_create_array(&_1$$3, 2, 0);
		ZEPHIR_INIT_VAR(&_2$$3);
		ZVAL_LONG(&_2$$3, 1);
		zephir_array_fast_append(&_1$$3, &_2$$3);
		ZEPHIR_INIT_NVAR(&_2$$3);
		ZVAL_LONG(&_2$$3, 2);
		zephir_array_fast_append(&_1$$3, &_2$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &_1$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_0);
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "count", &_zephir_call_cache[1]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824, thrown)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *a, a_sub, _0, _1$$3;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, a);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		object_init_ex(&_0, spl_ce_LogicException);
		zephir_constructor_start(&_0);
		ZEPHIR_INIT_VAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "dflt");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &_1$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_0);
	}
	zephir_throw_exception_debug(&_0, "stub/issue1824.zep", 389);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Issue1824, ownProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *b, b_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "a"), 60, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, undefinedOwnProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *b, b_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "zzz"), 61, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, propertyDefault)
{

	RETURN_MEMBER(getThis(), "dflt");
}

PHP_METHOD(Stub_Issue1824, superglobalOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *b, b_sub, _SERVER, _0;

	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_SERVER);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_get_global_fast(&_SERVER, ZEPHIR_INTERNED(_zephir_interned[1], "_SERVER"));
	zephir_fetch_params(1, 1, 0, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, &_SERVER, ZEPHIR_INTERNED(_zephir_interned[0], "NOPE_X"), 0, "stub/issue1824.zep", 409);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, nestedSuperglobalOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *b, b_sub, _GET, _0, _1;

	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_GET);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[2], "_GET"));
	zephir_fetch_params(1, 1, 0, &b);
	ZEPHIR_INIT_VAR(&_0);
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, &_GET, ZEPHIR_INTERNED(_zephir_interned[0], "a"), 0, "stub/issue1824.zep", 414);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, &_1, ZEPHIR_INTERNED(_zephir_interned[1], "b"), 0, "stub/issue1824.zep", 414);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CPY_WRT(&_0, b);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, yielded)
{
	zval *a, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	zephir_generator_create(return_value, NULL, stub_issue1824_ce, zep_Stub_Issue1824_zephir_gen_step_yielded, 1);
	zephir_generator_slot_set(return_value, 0, a);
	return;
}

PHP_METHOD(Stub_Issue1824, echoed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 426);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "e");
	}
	zend_print_zval(&_0, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_OBS_NVAR(&_1);
	zephir_array_fetch_key(&_1, a, ZEPHIR_INTERNED(_zephir_interned[1], "y"), 0, "stub/issue1824.zep", 426);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_1) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_STRING(&_1, "f");
	}
	zend_print_zval(&_1, 0);
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue1824, writtenToOffsets)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval r;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&r);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 433);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 1);
	}
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue1824.zep", 433);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[1], "y"), 0, "stub/issue1824.zep", 434);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 2);
	}
	zephir_array_update_key(&r, ZEPHIR_INTERNED(_zephir_interned[2], "k"), &_0, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[3], "z"), 0, "stub/issue1824.zep", 435);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "zz");
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 3);
	zephir_array_update_zval(&r, &_0, &_1, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&r);
}

PHP_METHOD(Stub_Issue1824, resultIsACopy)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a, a_sub, r, _0;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, a, ZEPHIR_INTERNED(_zephir_interned[0], "l"), 0, "stub/issue1824.zep", 444);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		array_init(&_0);
	}
	ZEPHIR_CPY_WRT(&r, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 99);
	zephir_array_append(&r, &_0, PH_SEPARATE, "stub/issue1824.zep", 445);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &r);
	zephir_array_fast_append(return_value, a);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824, repeated)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long n, i;
	zval *a, a_sub, *n_param = NULL, r, _0$$3, _1$$4, _2$$4;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_LONG(n)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 0, &a, &n_param);
	i = 0;
	ZEPHIR_INIT_VAR(&r);
	ZVAL_NULL(&r);
	while (1) {
		if (!(i < n)) {
			break;
		}
		ZEPHIR_INIT_NVAR(&_0$$3);
		ZEPHIR_OBS_NVAR(&_0$$3);
		zephir_array_fetch_key(&_0$$3, a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 456);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&_0$$3) == IS_NULL) {
			ZEPHIR_INIT_NVAR(&_1$$4);
			zephir_create_array(&_1$$4, 2, 0);
			ZEPHIR_INIT_NVAR(&_2$$4);
			ZVAL_STRING(&_2$$4, "a");
			zephir_array_fast_append(&_1$$4, &_2$$4);
			ZEPHIR_INIT_NVAR(&_2$$4);
			ZVAL_LONG(&_2$$4, i);
			zephir_array_fast_append(&_1$$4, &_2$$4);
			ZEPHIR_CPY_WRT(&_0$$3, &_1$$4);
		}
		ZEPHIR_CPY_WRT(&r, &_0$$3);
		ZEPHIR_INIT_NVAR(&_0$$3);
		ZEPHIR_INIT_NVAR(&_0$$3);
		ZEPHIR_OBS_NVAR(&_0$$3);
		zephir_array_fetch_key(&_0$$3, a, ZEPHIR_INTERNED(_zephir_interned[1], "l"), 0, "stub/issue1824.zep", 457);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&_0$$3) == IS_NULL) {
			ZEPHIR_INIT_NVAR(&_0$$3);
			ZVAL_LONG(&_0$$3, 1);
		}
		ZEPHIR_CPY_WRT(&r, &_0$$3);
		ZEPHIR_INIT_NVAR(&_0$$3);
		i++;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue1824, maybeAnInt)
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
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, &x);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 2);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, maybeADouble)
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
		ZVAL_DOUBLE(&x, 1.5);
	}
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, &x);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 2);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, maybeABool)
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
		ZVAL_BOOL(&x, 1);
	}
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, &x);
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 2);
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue1824, maybeAssignedInALoop)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_foreach_cursor _4;
	HashPosition _2;
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *c_param = NULL, x, i, _1, *_3, _5;
	zend_bool c;

	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(c)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &c_param);
	ZEPHIR_INIT_VAR(&x);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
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
			if (c) {
				ZEPHIR_INIT_NVAR(&x);
				ZVAL_LONG(&x, 5);
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZEPHIR_CPY_WRT(&_5, &x);
	if (Z_TYPE_P(&_5) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_5);
		ZVAL_STRING(&_5, "none");
	}
	RETURN_CCTOR(&_5);
}

void zep_Stub_Issue1824_zephir_gen_step_yielded(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a, *zephir_gen, zephir_gen_sub, _0, _1;
		ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 3);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 0, &a);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &_0);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 2, &_1);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		default: break;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, &a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 0, "stub/issue1824.zep", 419);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 1);
	}
	zephir_generator_yield(zephir_gen, NULL, &_0, 1);
	zephir_generator_slot_set(zephir_gen, 0, &a);
		zephir_generator_slot_set(zephir_gen, 1, &_0);
		zephir_generator_slot_set(zephir_gen, 2, &_1);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_OBS_NVAR(&_1);
	zephir_array_fetch_key(&_1, &a, ZEPHIR_INTERNED(_zephir_interned[1], "y"), 0, "stub/issue1824.zep", 421);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_1) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_LONG(&_1, 2);
	}
	zephir_generator_yield(zephir_gen, NULL, &_1, 2);
	zephir_generator_slot_set(zephir_gen, 0, &a);
		zephir_generator_slot_set(zephir_gen, 1, &_0);
		zephir_generator_slot_set(zephir_gen, 2, &_1);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

void zephir_init_static_properties_Stub_Issue1824()
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
		ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	zephir_array_add_key_long(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "j"), 7);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "k"), &_1, PH_COPY | PH_SEPARATE);
	zephir_update_static_property_cached(stub_issue1824_ce, stub_issue1824_ce, SL("arr"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

