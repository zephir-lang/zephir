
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
#include "kernel/reference.h"
#include "kernel/array.h"
#include "kernel/operators.h"
#include "kernel/object.h"
#include "kernel/concat.h"
#include "kernel/iterator.h"
#include "kernel/fcall.h"
#include "kernel/static.h"
#include "kernel/main.h"


/**
 * `let x = &y` and the other places a reference is bound: elements,
 * properties and array literals.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
ZEPHIR_INIT_CLASS(Stub_Issue609Binding)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue609Binding, stub, issue609binding, stub_issue609binding_method_entry, 0);

	{
		zval _zc0;
		array_init_size(&_zc0, 2);
		add_next_index_long(&_zc0, 1);
		zephir_declare_property_array(stub_issue609binding_ce, SL("items"), &_zc0, ZEND_ACC_PUBLIC);
	}

	zend_declare_property_long(stub_issue609binding_ce, SL("value"), 1, ZEND_ACC_PUBLIC);
	{
		zval _zc0;
		ZVAL_LONG(&_zc0, 1);
		zephir_declare_typed_property(stub_issue609binding_ce, SL("total"), &_zc0, ZEND_ACC_PUBLIC, MAY_BE_LONG, NULL, 0);
	}

	zend_declare_property_null(stub_issue609binding_ce, SL("shared"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	{
		zval _zc0;
		ZVAL_LONG(&_zc0, 1);
		zephir_declare_typed_property(stub_issue609binding_ce, SL("count"), &_zc0, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC, MAY_BE_LONG|MAY_BE_NULL, NULL, 0);
	}

	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(stub_issue609binding_ce, SL("log"), &_zc0, ZEND_ACC_PRIVATE);
	}

	return SUCCESS;
}

PHP_METHOD(Stub_Issue609Binding, locals)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval a, b, _0, c, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&c);
	zephir_make_local_reference(&c);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&b, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 5);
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
	zephir_reference_bind(&c, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "x");
	zephir_array_apply_op(&c, &_2, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&c));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, rebinds)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval a, b, _0, c, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&c);
	zephir_make_local_reference(&c);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&b, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_reference_assign(&c, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &c);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 9);
	zephir_reference_assign(&a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&c));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, toItself)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval a, _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 1);
	zephir_array_fast_append(&_1, &_2);
	ZEPHIR_CPY_WRT(&_0, &_1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(3, &_0, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 2);
	zephir_array_append(&a, &_2, PH_SEPARATE, "stub/issue609binding.zep", 51);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Binding, undefined)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval a, b, first, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&first);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	zephir_reference_bind(&a, &b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&first, Z_REFVAL_P(&b));
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_0, PH_COPY | PH_SEPARATE);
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
	zephir_array_fast_append(return_value, &first);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, operators)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval a, b, _0, seen, _1, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&seen);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&b, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&seen);
	array_init(&seen);
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_apply_op(&a, &_1, add_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&seen, Z_REFVAL_P(&b), PH_SEPARATE, "stub/issue609binding.zep", 73);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_increment(&a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&seen, Z_REFVAL_P(&b), PH_SEPARATE, "stub/issue609binding.zep", 75);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "x");
	zephir_array_apply_op(&a, &_1, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&seen, Z_REFVAL_P(&b), PH_SEPARATE, "stub/issue609binding.zep", 77);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 1, 0);
	zephir_array_fast_append(&_2, Z_REFVAL_P(&b));
	ZEPHIR_CPY_WRT(&_1, &_2);
	zephir_reference_assign(&a, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&seen, Z_REFVAL_P(&b), PH_SEPARATE, "stub/issue609binding.zep", 79);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "last");
	zephir_array_append(&a, &_3, PH_SEPARATE, "stub/issue609binding.zep", 80);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, &seen);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, typedLocals)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval a, b, i, _0, s, _1, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&s);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_memory_observe(&s);
	zephir_make_local_reference(&s);
	zephir_memory_observe(&i);
	zephir_make_local_reference(&i);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&i, &_0);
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
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "s");
	zephir_reference_assign(&s, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &i);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&b, &s);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 5);
	zephir_reference_assign(&a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "x");
	zephir_array_apply_op(&b, &_3, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_4);
	zephir_add_zval_long(&_4, Z_REFVAL_P(&i), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_4);
	ZEPHIR_INIT_NVAR(&_4);
	ZEPHIR_CONCAT_VS(&_4, Z_REFVAL_P(&s), "y");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_4);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, parameters)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *text_byref = NULL;
	zval *list_byref_param = NULL, text_byref_zv, *value_byref, value_byref_sub, list, text, value, a, b, c, _0;
	zval list_byref;

	ZVAL_UNDEF(&list_byref);
	ZVAL_UNDEF(&text_byref_zv);
	ZVAL_UNDEF(&value_byref_sub);
	ZVAL_UNDEF(&list);
	ZVAL_UNDEF(&text);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		ZEPHIR_Z_PARAM_ARRAY(list_byref, list_byref_param)
		Z_PARAM_STR(text_byref)
		Z_PARAM_ZVAL(value_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_memory_observe(&c);
	zephir_make_local_reference(&c);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_memory_observe(&value);
	zephir_make_local_reference(&value);
	zephir_memory_observe(&text);
	zephir_make_local_reference(&text);
	zephir_memory_observe(&list);
	zephir_make_local_reference(&list);
	list_byref_param = ZEND_CALL_ARG(execute_data, 1);
	value_byref = ZEND_CALL_ARG(execute_data, 3);
	zephir_get_arrval(&list_byref, list_byref_param);
	zephir_memory_observe(&text_byref_zv);
	ZVAL_STR_COPY(&text_byref_zv, text_byref);
	ZVAL_COPY(Z_REFVAL_P(&list), &list_byref);
	ZVAL_COPY(Z_REFVAL_P(&text), &text_byref_zv);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&value), value_byref);
	zephir_reference_bind(&a, &list);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&b, &text);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&c, &value);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, 2);
	zephir_array_append(&a, &_0, PH_SEPARATE, "stub/issue609binding.zep", 106);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "x");
	zephir_array_apply_op(&b, &_0, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 3);
	zephir_reference_assign(&c, &_0);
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
	zephir_array_fast_append(return_value, Z_REFVAL_P(&list));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&text));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&value));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, inBranch)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *flag_param = NULL, a, _0, b, _1, _2;
	zend_bool flag;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(flag)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &flag_param);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 0);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_reference_assign(&b, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (flag) {
		zephir_reference_bind(&a, &b);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 3);
	zephir_reference_assign(&a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, unsets)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval a, b, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&b, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_unset(&a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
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
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, elements)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *list_param = NULL, a, copy, _0, _1, _2, _3;
	zval list;

	ZVAL_UNDEF(&list);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&copy);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(list, list_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &list_param);
	zephir_get_arrval(&list, list_param);
	zephir_memory_observe(&_0);
	ZEPHIR_OBSERVE_IF_UNDEF(&list);
	zephir_array_fetch_long(&_0, &list, 0, PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 140);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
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
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 5);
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
	ZEPHIR_CPY_WRT(&copy, &list);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 6);
	zephir_array_update_long(&copy, 0, &_2, PH_COPY | PH_SEPARATE ZEPHIR_DEBUG_PARAMS_DUMMY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_LONG(&_3, 7);
	zephir_array_update_long(&copy, 1, &_3, PH_COPY | PH_SEPARATE ZEPHIR_DEBUG_PARAMS_DUMMY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, &list);
	zephir_array_fast_append(return_value, &copy);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, createsElements)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval a, b, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&b);
	array_init(&b);
	zephir_memory_observe(&_0);
	ZEPHIR_OBSERVE_IF_UNDEF(&b);
	zephir_array_fetch_reference(&_0, &b, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "x"), ZEPHIR_INTERNED(_zephir_interned[1], "y"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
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
	ZVAL_LONG(&_1, 1);
	zephir_array_append(&a, &_1, PH_SEPARATE, "stub/issue609binding.zep", 154);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&b);
}

PHP_METHOD(Stub_Issue609Binding, path)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _4;
	HashPosition _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *keys_param = NULL, *value, value_sub, node, root, _0, key, _1, *_3, _6, _5$$3;
	zval keys;

	ZVAL_UNDEF(&keys);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&node);
	ZVAL_UNDEF(&root);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_5$$3);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(keys, keys_param)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_memory_observe(&root);
	zephir_make_local_reference(&root);
	zephir_memory_observe(&node);
	zephir_make_local_reference(&node);
	zephir_fetch_params(1, 2, 0, &keys_param, &value);
	zephir_get_arrval(&keys, keys_param);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	array_init(&_0);
	zephir_reference_assign(&root, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&node, &root);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &keys, 0);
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
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_DEREF(&key, _3);
			ZEPHIR_OBS_NVAR(&_5$$3);
			zephir_array_fetch(&_5$$3, &node, &key, PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 165);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_MAKE_WRITE_REF(&_5$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_bind(&node, &_5$$3);
			zephir_reference_release(&_5$$3);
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
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_6);
	ZEPHIR_CPY_WRT(&_6, value);
	zephir_reference_assign(&node, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_unset(&node);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&root));
}

PHP_METHOD(Stub_Issue609Binding, tree)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zend_bool _5$$3;
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *rows_param = NULL, row, id, nodes, roots, _0, *_2, _4$$3, _6$$4, _7$$4, _8$$5;
	zval rows;

	ZVAL_UNDEF(&rows);
	ZVAL_UNDEF(&row);
	ZVAL_UNDEF(&id);
	ZVAL_UNDEF(&nodes);
	ZVAL_UNDEF(&roots);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$5);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(rows, rows_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_fetch_params(1, 1, 0, &rows_param);
	zephir_get_arrval(&rows, rows_param);
	ZEPHIR_INIT_VAR(&nodes);
	array_init(&nodes);
	ZEPHIR_INIT_VAR(&roots);
	array_init(&roots);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &rows, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_3, 0, NULL);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&row);
		ZVAL_COPY_DEREF(&row, _2);
			ZEPHIR_OBS_NVAR(&id);
			zephir_array_fetch_key(&id, &row, ZEPHIR_INTERNED(_zephir_interned[0], "id"), PH_NOISY, "stub/issue609binding.zep", 178);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_4$$3);
			zephir_array_fetch_key(&_4$$3, &row, ZEPHIR_INTERNED(_zephir_interned[1], "name"), PH_NOISY, "stub/issue609binding.zep", 179);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_multi(&nodes, &_4$$3, SL("zk"), 2, &id, ZEPHIR_INTERNED(_zephir_interned[1], "name"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_4$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_4$$3);
			zephir_array_fetch_key(&_4$$3, &row, ZEPHIR_INTERNED(_zephir_interned[2], "parent"), PH_NOISY, "stub/issue609binding.zep", 180);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_5$$3 = zephir_is_true(&_4$$3);
			zephir_release_temporaries(1, &_4$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_5$$3) {
				ZEPHIR_OBS_NVAR(&_6$$4);
				zephir_array_fetch_key(&_6$$4, &row, ZEPHIR_INTERNED(_zephir_interned[2], "parent"), PH_NOISY, "stub/issue609binding.zep", 181);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_7$$4);
				ZEPHIR_OBSERVE_IF_UNDEF(&nodes);
				zephir_array_fetch(&_7$$4, &nodes, &id, PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 181);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_MAKE_WRITE_REF(&_7$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_bind(&nodes, &_7$$4, SL("zka"), 3, &_6$$4, ZEPHIR_INTERNED(_zephir_interned[3], "children"));
				zephir_reference_release(&_7$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_release_temporaries(2, &_6$$4, &_7$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_OBS_NVAR(&_8$$5);
				ZEPHIR_OBSERVE_IF_UNDEF(&nodes);
				zephir_array_fetch(&_8$$5, &nodes, &id, PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 183);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_MAKE_WRITE_REF(&_8$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_bind(&roots, &_8$$5, SL("a"), 1);
				zephir_reference_release(&_8$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_release_temporaries(1, &_8$$5);
				if (UNEXPECTED(EG(exception))) {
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
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&roots);
}

PHP_METHOD(Stub_Issue609Binding, inLoop)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_long _1, _2;
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *list_param = NULL, a, i, _3$$3, _4$$3;
	zval list;

	ZVAL_UNDEF(&list);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(list, list_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &list_param);
	zephir_get_arrval(&list, list_param);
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
			ZEPHIR_OBS_NVAR(&_3$$3);
			ZEPHIR_OBSERVE_IF_UNDEF(&list);
			zephir_array_fetch(&_3$$3, &list, &i, PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 195);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_MAKE_WRITE_REF(&_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_bind(&a, &_3$$3);
			zephir_reference_release(&_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_3$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_4$$3);
			ZEPHIR_INIT_NVAR(&_4$$3);
			zephir_mul_zval_long(&_4$$3, Z_REFVAL_P(&a), 2);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_assign(&a, &_4$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_4$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	zephir_reference_unset(&a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&list);
}

PHP_METHOD(Stub_Issue609Binding, toElements)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval a, _0, b, k, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&b);
	array_init(&b);
	ZEPHIR_INIT_VAR(&k);
	ZVAL_STRING(&k, "k");
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&b, &a, SL("z"), 1, &k);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&b, &a, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "n"), ZEPHIR_INTERNED(_zephir_interned[1], "m"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&b, &a, SL("a"), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&b, &a, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "n"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&b, &a, SL("l"), 1, (zend_long) 7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 5);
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
	RETURN_CCTOR(&b);
}

PHP_METHOD(Stub_Issue609Binding, replacesElement)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *list_param = NULL, a, _0, old, _1, _2;
	zval list;

	ZVAL_UNDEF(&list);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&old);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(list, list_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&old);
	zephir_make_local_reference(&old);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &list_param);
	zephir_get_arrval(&list, list_param);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	ZEPHIR_OBSERVE_IF_UNDEF(&list);
	zephir_array_fetch_key(&_1, &list, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 221);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&old, &_1);
	zephir_reference_release(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&list, &a, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[0], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 5);
	zephir_reference_assign(&a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&old));
	zephir_array_fast_append(return_value, &list);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, literal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zval _4;
	zval a, _0, b, _1, k, c, _2, list, _3, _5, _6, _7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&list);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_reference_assign(&b, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&k);
	ZVAL_STRING(&k, "k");
	ZEPHIR_INIT_VAR(&c);
	zephir_create_array(&c, 1, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_LONG(&_2, 3);
	zephir_array_fast_append(&c, &_2);
	zephir_release_temporaries(3, &_0, &_1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&list);
	zephir_create_array(&list, 6, 0);
	zephir_array_bind(&list, &a, SL("a"), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&list, &b, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[0], "b"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&c);
	zephir_array_fetch_long(&_3, &c, 0, PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 232);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&list, &_3, SL("z"), 1, &k);
	zephir_reference_release(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_3);
	zephir_property_reference_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "value"), 148);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&list, &_3, SL("l"), 1, (zend_long) 7);
	zephir_reference_release(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 1, 0);
	zephir_array_bind(&_4, &a, SL("a"), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&list, ZEPHIR_INTERNED(_zephir_interned[2], "in"), &_4, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&c);
	zephir_array_fetch_key(&_3, &c, ZEPHIR_INTERNED(_zephir_interned[3], "new"), PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 232);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&list, &_3, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[3], "new"));
	zephir_reference_release(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_3, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "a");
	zephir_reference_assign(&a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "b");
	zephir_reference_assign(&b, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_6);
	ZVAL_STRING(&_6, "c");
	zephir_array_update_long(&c, 0, &_6, PH_COPY | PH_SEPARATE ZEPHIR_DEBUG_PARAMS_DUMMY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_7);
	ZEPHIR_INIT_NVAR(&_7);
	ZVAL_STRING(&_7, "v");
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "value"), 148, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_7);
	ZVAL_STRING(&_7, "n");
	zephir_array_update_key(&list, ZEPHIR_INTERNED(_zephir_interned[3], "new"), &_7, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &list);
	zephir_array_fast_append(return_value, &c);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, callsWithLiteral)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *f, f_sub, a, _0, b, _1, _3;

	ZVAL_UNDEF(&f_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(f)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &f);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&b);
	zephir_create_array(&b, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&b, &_1);
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 2, 0);
	zephir_array_bind(&_2, &a, SL("a"), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	ZEPHIR_OBSERVE_IF_UNDEF(&b);
	zephir_array_fetch_long(&_3, &b, 0, PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 246);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&_2, &_3, SL("a"), 1);
	zephir_reference_release(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_USER_FUNC_ARRAY(&_1, f, &_2);
	zephir_release_temporaries(2, &_2, &_3);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, &b);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, property)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval a, copy, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&copy);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 149);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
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
	ZVAL_LONG(&_1, 2);
	zephir_array_append(&a, &_1, PH_SEPARATE, "stub/issue609binding.zep", 256);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&copy);
	zephir_read_property_cached(&copy, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 149, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 3);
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
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &copy);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 149, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, toProperties)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x_byref, x_byref_sub, x, _0, *_1, _2, *_3, _4, *_5, _6, *_7, _8, _9;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_byref_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 1, 0, &x_byref);
	zephir_reference_bind(&x, x_byref);
	zephir_property_bind_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 148, &x);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_0);
	_1 = zephir_fetch_property_dim_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 149, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(_1, &x, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[2], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	_3 = zephir_fetch_property_dim_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 149, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(_3, &x, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[3], "n"), ZEPHIR_INTERNED(_zephir_interned[4], "m"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	_5 = zephir_fetch_property_dim_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 149, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(_5, &x, SL("a"), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	_7 = zephir_fetch_property_dim_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 149, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(_7, &x, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[3], "n"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_8);
	ZEPHIR_INIT_NVAR(&_8);
	ZVAL_LONG(&_8, 5);
	zephir_reference_assign(&x, &_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_memory_observe(&_9);
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 148, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_9);
	ZEPHIR_OBS_NVAR(&_9);
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 149, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_9);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, propertyByName)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval name_zv, *value, value_sub, a, b, _0, _1, _2, _3, _4;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	value = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	zephir_memory_observe(&_0);
	zephir_property_reference_zval(&_0, this_ptr, &name_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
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
	ZEPHIR_CPY_WRT(&_1, value);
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
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_zval(&_0, this_ptr, &name_zv, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_3, &_0);
	ZEPHIR_CPY_WRT(&_2, &_3);
	zephir_reference_assign(&b, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(3, &_2, &_3, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_bind_zval(this_ptr, &name_zv, &b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_LONG(&_4, 1);
	zephir_array_append(&b, &_4, PH_SEPARATE, "stub/issue609binding.zep", 283);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_zval(&_0, this_ptr, &name_zv, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, propertyByLiteralName)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval a, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 2);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_bind_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 148, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 3);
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
	RETURN_MM_MEMBER(getThis(), "value");
}

PHP_METHOD(Stub_Issue609Binding, staticProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zval a, b, _0, seen, _1, _2, *_3, _4, *_5, _6, *_7, _8, _9, _10;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&seen);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[8];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 2);
	zephir_reference_assign(&b, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	zephir_static_property_reference(&_1, stub_issue609binding_ce, stub_issue609binding_ce, SL("shared"), &_zephir_sprop_cache[0]);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_1);
	zephir_reference_release(&_1);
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
	ZVAL_LONG(&_2, 2);
	zephir_array_append(&a, &_2, PH_SEPARATE, "stub/issue609binding.zep", 303);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&seen);
	zephir_read_static_property_cached(&seen, stub_issue609binding_ce, stub_issue609binding_ce, SL("shared"), &_zephir_sprop_cache[1], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_1);
	_3 = zephir_fetch_static_property_write_cached(stub_issue609binding_ce, stub_issue609binding_ce, SL("shared"), &_zephir_sprop_cache[2], &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(_3, &b, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[0], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	_5 = zephir_fetch_static_property_write_cached(stub_issue609binding_ce, stub_issue609binding_ce, SL("shared"), &_zephir_sprop_cache[3], &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(_5, &b, SL("a"), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	_7 = zephir_fetch_static_property_write_cached(stub_issue609binding_ce, stub_issue609binding_ce, SL("shared"), &_zephir_sprop_cache[4], &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(_7, &b, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "n"), ZEPHIR_INTERNED(_zephir_interned[2], "m"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 3);
	zephir_reference_assign(&b, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_8);
	zephir_create_array(&_8, 2, 0);
	zephir_array_fast_append(&_8, &seen);
	zephir_memory_observe(&_9);
	zephir_read_static_property_cached(&_9, stub_issue609binding_ce, stub_issue609binding_ce, SL("shared"), &_zephir_sprop_cache[5], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_8, &_9);
	ZEPHIR_CPY_WRT(&seen, &_8);
	zephir_release_temporaries(2, &_8, &_9);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_static_property_bind(stub_issue609binding_ce, stub_issue609binding_ce, SL("shared"), &_zephir_sprop_cache[6], &b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_10);
	ZEPHIR_INIT_NVAR(&_10);
	ZVAL_LONG(&_10, 4);
	zephir_reference_assign(&b, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, &seen);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	ZEPHIR_OBS_NVAR(&_9);
	zephir_read_static_property_cached(&_9, stub_issue609binding_ce, stub_issue609binding_ce, SL("shared"), &_zephir_sprop_cache[7], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_9);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, objectProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, *value, value_sub, a, _0, _1, _2;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(o)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 2, 0, &o, &value);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, o, ZEPHIR_INTERNED(_zephir_interned[0], "child"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	zephir_property_reference_cached(&_1, &_0, ZEPHIR_INTERNED(_zephir_interned[1], "value"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_1);
	zephir_reference_release(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_CPY_WRT(&_2, value);
	zephir_reference_assign(&a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(o, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, toObjectProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, a, _0, _1, _2;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &o);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_1);
	zephir_read_property_cached(&_1, o, ZEPHIR_INTERNED(_zephir_interned[0], "child"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_bind_cached(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "value"), 0, &a);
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
	ZVAL_LONG(&_2, 2);
	zephir_reference_assign(&a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(o, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, betweenProperties)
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

	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 149);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_bind_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "value"), 148, &_0);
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
	ZVAL_UNDEF(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "value"), 148, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER(getThis(), "items");
}

PHP_METHOD(Stub_Issue609Binding, typedProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value, value_sub, a, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &value);
	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "total"), 150);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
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
	ZEPHIR_CPY_WRT(&_1, value);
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
	RETURN_MM_MEMBER(getThis(), "total");
}

PHP_METHOD(Stub_Issue609Binding, toTypedProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value, value_sub, *next, next_sub, a, _0, _1, _2;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&next_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(next)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 2, 0, &value, &next);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, value);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_bind_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "total"), 150, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, next);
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
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_memory_observe(&_2);
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "total"), 150, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_2);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, typedStaticProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value, value_sub, a, _0, _1, _2;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &value);
	zephir_memory_observe(&_0);
	zephir_static_property_reference(&_0, stub_issue609binding_ce, stub_issue609binding_ce, SL("count"), &_zephir_sprop_cache[0]);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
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
	ZEPHIR_CPY_WRT(&_1, value);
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
	zephir_read_static_property_cached(&_2, stub_issue609binding_ce, stub_issue609binding_ce, SL("count"), &_zephir_sprop_cache[1], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&_2);
}

PHP_METHOD(Stub_Issue609Binding, toTypedStaticProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value, value_sub, *next, next_sub, a, _0, _1, _2;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&next_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(next)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 2, 0, &value, &next);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, value);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_static_property_bind(stub_issue609binding_ce, stub_issue609binding_ce, SL("count"), &_zephir_sprop_cache[0], &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, next);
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
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_memory_observe(&_2);
	zephir_read_static_property_cached(&_2, stub_issue609binding_ce, stub_issue609binding_ce, SL("count"), &_zephir_sprop_cache[1], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_2);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, take)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *name = NULL;
	zval *o, o_sub, name_zv, *value, value_sub, a, _0, _1;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(o)
		Z_PARAM_STR(name)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	o = ZEND_CALL_ARG(execute_data, 1);
	value = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	zephir_memory_observe(&_0);
	zephir_property_reference_zval(&_0, o, &name_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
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
	ZEPHIR_CPY_WRT(&_1, value);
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
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Binding, takeInt)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, *value, value_sub, a, _0, _1;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(o)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 2, 0, &o, &value);
	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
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
	ZEPHIR_CPY_WRT(&_1, value);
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
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Binding, takesOffsetOfProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, a, _0, *_1, _2, _3;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &o);
	zephir_memory_observe(&_0);
	_1 = zephir_fetch_property_dim_cached(o, ZEPHIR_INTERNED(_zephir_interned[0], "nullable"), 0, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	zephir_array_fetch_key(&_2, _1, ZEPHIR_INTERNED(_zephir_interned[1], "k"), PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 410);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_2);
	zephir_reference_release(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_0, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_LONG(&_3, 1);
	zephir_reference_assign(&a, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(o, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, bind)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *name = NULL;
	zval *o, o_sub, name_zv, *value, value_sub, *next, next_sub, a, _0, _1;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&next_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_ZVAL(o)
		Z_PARAM_STR(name)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(next)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	o = ZEND_CALL_ARG(execute_data, 1);
	value = ZEND_CALL_ARG(execute_data, 3);
	next = ZEND_CALL_ARG(execute_data, 4);
	ZEPHIR_SEPARATE_PARAM(o);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, value);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_bind_zval(o, &name_zv, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CPY_WRT(&_1, next);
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
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Binding, bindsToBoth)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, *value, value_sub, a, _0;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(o)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 2, 0, &o, &value);
	ZEPHIR_SEPARATE_PARAM(o);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, value);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_bind_cached(o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_bind_cached(o, ZEPHIR_INTERNED(_zephir_interned[1], "text"), 0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Binding, bindsOffsetOfProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o, o_sub, a, _0, _1, *_2;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &o);
	ZEPHIR_SEPARATE_PARAM(o);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	_2 = zephir_fetch_property_dim_cached(o, ZEPHIR_INTERNED(_zephir_interned[0], "nullable"), 0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(_2, &a, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[1], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(o, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, survivesTheObject)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *o = NULL, o_sub, a, _0, _1;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &o);
	ZEPHIR_SEPARATE_PARAM(o);
	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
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
	ZEPHIR_INIT_NVAR(o);
	ZVAL_NULL(o);
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "abc");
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
	RETURN_CCTOR(Z_REFVAL_P(&a));
}

PHP_METHOD(Stub_Issue609Binding, takeElement)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *container, container_sub, *key, key_sub, *value, value_sub, a, _0, _1;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&key_sub);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(container)
		Z_PARAM_ZVAL(key)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 3, 0, &container, &key, &value);
	zephir_memory_observe(&_0);
	zephir_array_fetch(&_0, container, key, PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 462);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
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
	ZEPHIR_CPY_WRT(&_1, value);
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
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, container);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, bindElement)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *container, container_sub, *key, key_sub, a, _0, _1;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&key_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(container)
		Z_PARAM_ZVAL(key)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 2, 0, &container, &key);
	ZEPHIR_SEPARATE_PARAM(container);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(container, &a, SL("z"), 1, key);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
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
	RETVAL_ZVAL(container, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, appendElement)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *container, container_sub, a, _0, _1;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(container)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &container);
	ZEPHIR_SEPARATE_PARAM(container);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(container, &a, SL("a"), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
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
	RETVAL_ZVAL(container, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, order)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval a, b, _0, _1, _2, _3, _4, _5, _6, *_7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);

	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	zephir_array_add_key_long(&a, ZEPHIR_INTERNED(_zephir_interned[0], "x"), 1);
	ZEPHIR_INIT_VAR(&b);
	array_init(&b);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "target");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "logged", &_zephir_call_cache[0], &_1);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "source");
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "logged", &_zephir_call_cache[1], &_1);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBSERVE_IF_UNDEF(&a);
	zephir_array_fetch(&_2, &a, &_3, PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 492);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(&b, &_2, SL("z"), 1, &_0);
	zephir_reference_release(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(3, &_0, &_2, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "property");
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "logged", &_zephir_call_cache[2], &_1);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_2);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "element");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "logged", &_zephir_call_cache[3], &_1);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBSERVE_IF_UNDEF(&b);
	zephir_array_fetch(&_2, &b, &_5, PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 493);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	_7 = zephir_fetch_property_dim_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 149, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_bind(_7, &_2, SL("z"), 1, &_4);
	zephir_reference_release(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(4, &_4, &_2, &_5, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER(getThis(), "log");
}

PHP_METHOD(Stub_Issue609Binding, logged)
{
	zval what_zv;
	zend_string *what = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&what_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(what)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&what_zv, what);
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "log"), 151, &what_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_STR(zend_string_copy(what));
}

PHP_METHOD(Stub_Issue609Binding, destroysOldValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *old = NULL, old_sub, *f, f_sub, a, b, _0, _1, _2;

	ZVAL_UNDEF(&old_sub);
	ZVAL_UNDEF(&f_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT(old)
		Z_PARAM_ZVAL(f)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 2, 0, &old, &f);
	ZEPHIR_SEPARATE_PARAM(old);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&b, &_0);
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
	ZEPHIR_CPY_WRT(&_1, old);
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
	ZEPHIR_INIT_NVAR(old);
	ZVAL_NULL(old);
	zephir_reference_bind(&a, &b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "bound");
	ZEPHIR_CALL_ZVAL_FUNCTION(NULL, f, NULL, 0, &_2);
	zephir_release_temporaries(1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 2);
	zephir_reference_assign(&a, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&b));
}

PHP_METHOD(Stub_Issue609Binding, captured)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval a, b, _0, f, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&f);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&b, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_98__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "a"), &a);
	ZEPHIR_INIT_VAR(&f);
	zephir_create_closure_bound(&f, &_1, NULL, stub_98__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_ZVAL_FUNCTION(NULL, &f, NULL, 0);
	zephir_check_call_status();
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, staticVariable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval calls, a, _0$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&calls);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0$$3);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_memory_observe(&calls);
	ZVAL_NULL(&calls);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&calls, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_VAR(&_0$$3);
			ZEPHIR_INIT_NVAR(&_0$$3);
			ZVAL_LONG(&_0$$3, 0);
			zephir_reference_assign(&calls, &_0$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_0$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_static_init(&calls, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	zephir_reference_bind(&a, &calls);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_increment(&a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&calls));
}

PHP_METHOD(Stub_Issue609Binding, caught)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *o, o_sub, a, message, e, _2, _3, _0$$3, _1$$3;

	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &o);
	ZEPHIR_INIT_VAR(&message);
	ZVAL_NULL(&message);

	/* try_start_1: */

		zephir_memory_observe(&_0$$3);
		zephir_property_reference_cached(&_0$$3, o, ZEPHIR_INTERNED(_zephir_interned[0], "integer"), 0);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		zephir_reference_bind(&a, &_0$$3);
		zephir_reference_release(&_0$$3);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		zephir_release_temporaries(1, &_0$$3);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_INIT_VAR(&_1$$3);
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "abc");
		zephir_reference_assign(&a, &_1$$3);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		zephir_release_temporaries(1, &_1$$3);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}

	try_end_1:

	if (EG(exception)) {
		zephir_release_temporaries(2, &_0$$3, &_1$$3);
		ZEPHIR_INIT_VAR(&_2);
		ZVAL_OBJ(&_2, EG(exception));
		Z_ADDREF_P(&_2);
		if (zephir_is_instance_of(&_2, SL("TypeError"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_2);
			ZEPHIR_CALL_METHOD_CACHED(&message, &e, "getMessage", &_zephir_call_cache[0]);
			zephir_check_call_status();
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_LONG(&_3, 7);
	zephir_reference_assign(&a, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &message);
	zephir_array_fast_append(return_value, o);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, borrowedRead)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *list_param = NULL, a, b, c, _0, _1, _2;
	zval list;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&list);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(list, list_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&c);
	zephir_make_local_reference(&c);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &list_param);
	zephir_get_arrval(&list, list_param);
	zephir_memory_observe(&_0);
	ZEPHIR_OBSERVE_IF_UNDEF(&list);
	zephir_array_fetch_key(&_0, &list, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 561);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&a, &_0);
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
	zephir_memory_observe(&b);
	zephir_array_fetch_key(&b, &list, ZEPHIR_INTERNED(_zephir_interned[0], "k"), PH_NOISY, "stub/issue609binding.zep", 562);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_property_reference_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 149);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&c, &_0);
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
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_CONCAT_SV(&_1, "new ", Z_REFVAL_P(&a));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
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
	ZEPHIR_CPY_WRT(&_2, &b);
	zephir_reference_assign(&c, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, &b);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "items"), 149, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, superglobals)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *other, other_sub, _GET, _POST, copy, bound, _0, taken, v, _1, _2, _3, _4, _5, _6, *_7, _8$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&other_sub);
	ZVAL_UNDEF(&_GET);
	ZVAL_UNDEF(&_POST);
	ZVAL_UNDEF(&copy);
	ZVAL_UNDEF(&bound);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&taken);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_8$$3);
	ZEND_TLS zend_string *_zephir_interned[8];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(other)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);
	zephir_get_global_fast(&_POST, ZEPHIR_INTERNED(_zephir_interned[4], "_POST"));
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[0], "_GET"));
	zephir_memory_observe(&v);
	zephir_make_local_reference(&v);
	zephir_memory_observe(&taken);
	zephir_make_local_reference(&taken);
	zephir_memory_observe(&bound);
	zephir_make_local_reference(&bound);
	zephir_fetch_params(1, 1, 0, &other);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&bound, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&copy, &_GET);
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[0], "_GET"));
	zephir_array_bind(&_GET, &bound, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[1], "bound"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[0], "_GET"));
	zephir_array_bind(&_GET, &bound, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[2], "deep"), ZEPHIR_INTERNED(_zephir_interned[1], "bound"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[0], "_GET"));
	zephir_array_fetch_key(&_1, &_GET, ZEPHIR_INTERNED(_zephir_interned[3], "taken"), PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 577);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&taken, &_1);
	zephir_reference_release(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_get_global_fast(&_POST, ZEPHIR_INTERNED(_zephir_interned[4], "_POST"));
	zephir_array_bind(&_POST, &taken, SL("k"), 1, ZEPHIR_INTERNED(_zephir_interned[3], "taken"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 2);
	zephir_reference_assign(&bound, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_LONG(&_3, 3);
	zephir_reference_assign(&taken, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_1);
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[0], "_GET"));
	zephir_array_fetch_key(&_1, &_GET, ZEPHIR_INTERNED(_zephir_interned[5], "given"), PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 580);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "give", &_zephir_call_cache[0], &_1, other);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_4);
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[0], "_GET"));
	zephir_array_fetch_key(&_4, &_GET, ZEPHIR_INTERNED(_zephir_interned[6], "int"), PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 581);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_STRING(&_5, "string");
	ZEPHIR_MAKE_WRITE_REF(&_4);
	ZEPHIR_CALL_FUNCTION(NULL, "settype", NULL, 50, &_4, &_5);
	zephir_release_temporaries(2, &_4, &_5);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[0], "_GET"));
	zephir_array_fetch_key(&_6, &_GET, ZEPHIR_INTERNED(_zephir_interned[7], "list"), PH_NOISY | PH_WRITE, "stub/issue609binding.zep", 582);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_5);
	zephir_foreach_init_reference(&_5, &_6);
	zephir_reference_release(&_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_7 = zephir_foreach_next_reference(&_5, NULL);
		if (!_7) {
			break;
		}
		zephir_reference_bind(&v, _7);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
			ZEPHIR_INIT_NVAR(&_8$$3);
			ZEPHIR_INIT_NVAR(&_8$$3);
			zephir_mul_zval_long(&_8$$3, Z_REFVAL_P(&v), 2);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_reference_assign(&v, &_8$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_8$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(2, &_6, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, &copy);
	zephir_array_fast_append(return_value, &_GET);
	zephir_array_fast_append(return_value, &_POST);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue609Binding, give)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x_byref, x_byref_sub, *value, value_sub, x, _0;

	ZVAL_UNDEF(&x_byref_sub);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(x_byref)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&x);
	zephir_make_local_reference(&x);
	zephir_fetch_params(1, 2, 0, &x_byref, &value);
	zephir_reference_bind(&x, x_byref);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CPY_WRT(&_0, value);
	zephir_reference_assign(&x, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

void zephir_init_static_properties_Stub_Issue609Binding()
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
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	zephir_update_static_property_cached(stub_issue609binding_ce, stub_issue609binding_ce, SL("shared"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

