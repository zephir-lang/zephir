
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
#include "kernel/object.h"
#include "kernel/operators.h"
#include "kernel/array.h"
#include "kernel/concat.h"
#include "ext/spl/spl_dllist.h"
#include "kernel/fcall.h"
#include "kernel/iterator.h"
#include "kernel/string.h"
#include "kernel/exception.h"
#include "ext/spl/spl_array.h"
#include "kernel/reference.h"
#include "kernel/generator.h"


/**
 * Static variables. Every method has a twin in Issue941Mirror, the same code
 * in plain PHP.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/941
 */
ZEPHIR_INIT_CLASS(Stub_Issue941)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue941, stub, issue941, stub_issue941_method_entry, 0);

	zend_declare_property_string(stub_issue941_ce, SL("name"), "obj", ZEND_ACC_PUBLIC);
	zephir_declare_class_constant_long(stub_issue941_ce, SL("LIMIT"), 40);

	zephir_init_internal_frame(&zephir_frame_zep_Stub_Issue941_hidden, stub_issue941_ce, SL("hidden"));
	return SUCCESS;
}

zend_internal_function zephir_frame_zep_Stub_Issue941_hidden;

PHP_METHOD(Stub_Issue941, issue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval somevar;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&somevar);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&somevar);
	ZVAL_NULL(&somevar);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&somevar, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			zephir_static_init(&somevar, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_INIT_NVAR(Z_REFVAL_P(&somevar));
	ZVAL_STRING(Z_REFVAL_P(&somevar), "static var");
	RETURN_CCTOR(Z_REFVAL_P(&somevar));
}

PHP_METHOD(Stub_Issue941, counter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval n;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&n);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 0);
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&n));
}

PHP_METHOD(Stub_Issue941, staticCounter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval n;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&n);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 0);
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&n));
}

PHP_METHOD(Stub_Issue941, sameNameElsewhere)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval n;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&n);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 50);
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_decrement(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&n));
}

PHP_METHOD(Stub_Issue941, withoutValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value, value_sub, last, before;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&last);
	ZVAL_UNDEF(&before);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&last);
	ZVAL_NULL(&last);
	zephir_fetch_params(1, 1, 0, &value);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&last, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			zephir_static_init(&last, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_CPY_WRT(&before, Z_REFVAL_P(&last));
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&last), value);
	RETURN_CCTOR(&before);
}

PHP_METHOD(Stub_Issue941, several)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval a, b, c, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&c);
	ZVAL_NULL(&c);
	zephir_memory_observe(&b);
	ZVAL_NULL(&b);
	zephir_memory_observe(&a);
	ZVAL_NULL(&a);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&a, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&a));
			ZVAL_LONG(Z_REFVAL_P(&a), 1);
			zephir_static_init(&a, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&b, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&b));
			ZVAL_STRING(Z_REFVAL_P(&b), "x");
			zephir_static_init(&b, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&c, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			zephir_static_init(&c, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_INIT_VAR(&_0);
	zephir_add_zval_long(&_0, Z_REFVAL_P(&a), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&a), &_0);
	zephir_concat_self_str(Z_REFVAL_P(&b), SL("y"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&c, Z_REFVAL_P(&a), PH_SEPARATE, "stub/issue941.zep", 69);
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

PHP_METHOD(Stub_Issue941, literals)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval i, d, t, s, nothing, list, limit, before, _0$$8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&d);
	ZVAL_UNDEF(&t);
	ZVAL_UNDEF(&s);
	ZVAL_UNDEF(&nothing);
	ZVAL_UNDEF(&list);
	ZVAL_UNDEF(&limit);
	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&_0$$8);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_memory_observe(&limit);
	ZVAL_NULL(&limit);
	zephir_memory_observe(&list);
	ZVAL_NULL(&list);
	zephir_memory_observe(&nothing);
	ZVAL_NULL(&nothing);
	zephir_memory_observe(&s);
	ZVAL_NULL(&s);
	zephir_memory_observe(&t);
	ZVAL_NULL(&t);
	zephir_memory_observe(&d);
	ZVAL_NULL(&d);
	zephir_memory_observe(&i);
	ZVAL_NULL(&i);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&i, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&i));
			ZVAL_LONG(Z_REFVAL_P(&i), 3);
			zephir_static_init(&i, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&d, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&d));
			ZVAL_DOUBLE(Z_REFVAL_P(&d), 1.5);
			zephir_static_init(&d, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&t, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&t));
			ZVAL_BOOL(Z_REFVAL_P(&t), 1);
			zephir_static_init(&t, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&s, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&s));
			ZVAL_STRING(Z_REFVAL_P(&s), "s");
			zephir_static_init(&s, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&nothing, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&nothing));
			ZVAL_NULL(Z_REFVAL_P(&nothing));
			zephir_static_init(&nothing, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&list, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&list));
			zephir_create_array(Z_REFVAL_P(&list), 2, 0);
			ZEPHIR_INIT_VAR(&_0$$8);
			ZVAL_LONG(&_0$$8, 1);
			zephir_array_fast_append(Z_REFVAL_P(&list), &_0$$8);
			zephir_array_add_key_stringl(Z_REFVAL_P(&list), ZEPHIR_INTERNED(_zephir_interned[0], "k"), SL("v"));
			zephir_static_init(&list, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&limit, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&limit));
			ZVAL_LONG(Z_REFVAL_P(&limit), 40);
			zephir_static_init(&limit, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_INIT_VAR(&before);
	zephir_create_array(&before, 7, 0);
	zephir_array_fast_append(&before, Z_REFVAL_P(&i));
	zephir_array_fast_append(&before, Z_REFVAL_P(&d));
	zephir_array_fast_append(&before, Z_REFVAL_P(&t));
	zephir_array_fast_append(&before, Z_REFVAL_P(&s));
	zephir_array_fast_append(&before, Z_REFVAL_P(&nothing));
	zephir_array_fast_append(&before, Z_REFVAL_P(&list));
	zephir_array_fast_append(&before, Z_REFVAL_P(&limit));
	ZEPHIR_INIT_NVAR(Z_REFVAL_P(&i));
	ZVAL_STRING(Z_REFVAL_P(&i), "changed");
	ZEPHIR_INIT_NVAR(Z_REFVAL_P(&d));
	ZVAL_NULL(Z_REFVAL_P(&d));
	ZEPHIR_INIT_NVAR(Z_REFVAL_P(&t));
	array_init(Z_REFVAL_P(&t));
	ZEPHIR_INIT_NVAR(Z_REFVAL_P(&s));
	ZVAL_DOUBLE(Z_REFVAL_P(&s), 4.5);
	ZEPHIR_INIT_NVAR(Z_REFVAL_P(&nothing));
	ZVAL_LONG(Z_REFVAL_P(&nothing), 1);
	ZEPHIR_INIT_NVAR(Z_REFVAL_P(&list));
	ZVAL_STRING(Z_REFVAL_P(&list), "list");
	ZEPHIR_INIT_NVAR(Z_REFVAL_P(&limit));
	ZVAL_BOOL(Z_REFVAL_P(&limit), 0);
	RETURN_CCTOR(&before);
}

PHP_METHOD(Stub_Issue941, arithmetic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval x, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&x);
	ZVAL_NULL(&x);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&x, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&x));
			ZVAL_LONG(Z_REFVAL_P(&x), 10);
			zephir_static_init(&x, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_INIT_VAR(&_0);
	zephir_sub_zval_long(&_0, Z_REFVAL_P(&x), 3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&x), &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_mul_zval_long(&_0, Z_REFVAL_P(&x), 2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&x), &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_div_zval_long(&_0, Z_REFVAL_P(&x), 4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&x), &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_zval_long(&_0, Z_REFVAL_P(&x), 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&x), &_0);
	RETURN_CCTOR(Z_REFVAL_P(&x));
}

PHP_METHOD(Stub_Issue941, concat)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval part_zv, text, _0;
	zend_string *part = NULL;

	ZVAL_UNDEF(&part_zv);
	ZVAL_UNDEF(&text);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(part)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&text);
	ZVAL_NULL(&text);
	zephir_memory_observe(&part_zv);
	ZVAL_STR_COPY(&part_zv, part);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&text, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&text));
			ZVAL_STRING(Z_REFVAL_P(&text), "");
			zephir_static_init(&text, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	zephir_concat_self(Z_REFVAL_P(&text), &part_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, Z_REFVAL_P(&text), "|");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&text), &_0);
	RETURN_CCTOR(Z_REFVAL_P(&text));
}

PHP_METHOD(Stub_Issue941, appendTo)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *key, key_sub, *value, value_sub, items;

	ZVAL_UNDEF(&key_sub);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&items);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(key)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&items);
	ZVAL_NULL(&items);
	zephir_fetch_params(1, 2, 0, &key, &value);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&items, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&items));
			array_init(Z_REFVAL_P(&items));
			zephir_static_init(&items, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	zephir_array_update_zval(&items, key, value, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&items, value, PH_SEPARATE, "stub/issue941.zep", 112);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&items));
}

PHP_METHOD(Stub_Issue941, nested)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _0$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval key_zv, items, _1;
	zend_string *key = NULL;

	ZVAL_UNDEF(&key_zv);
	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(key)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&items);
	ZVAL_NULL(&items);
	zephir_memory_observe(&key_zv);
	ZVAL_STR_COPY(&key_zv, key);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&items, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&items));
			zephir_create_array(Z_REFVAL_P(&items), 1, 0);
			ZEPHIR_INIT_VAR(&_0$$3);
			zephir_create_array(&_0$$3, 1, 0);
			zephir_array_add_key_long(&_0$$3, ZEPHIR_INTERNED(_zephir_interned[0], "b"), 1);
			zephir_array_update_key(&items, ZEPHIR_INTERNED(_zephir_interned[1], "a"), &_0$$3, PH_COPY | PH_SEPARATE);
			zephir_static_init(&items, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_assign_op(&items, &_1, add_function, SL("kk"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "a"), ZEPHIR_INTERNED(_zephir_interned[0], "b"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_multi(&items, &key_zv, SL("kz"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "a"), &key_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&items));
}

PHP_METHOD(Stub_Issue941, unsetOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _0$$3;
	zval items, before, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&items);
	ZVAL_NULL(&items);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&items, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&items));
			zephir_create_array(Z_REFVAL_P(&items), 2, 0);
			zephir_array_add_key_long(Z_REFVAL_P(&items), ZEPHIR_INTERNED(_zephir_interned[0], "a"), 1);
			ZEPHIR_INIT_VAR(&_0$$3);
			zephir_create_array(&_0$$3, 2, 0);
			zephir_array_add_key_long(&_0$$3, ZEPHIR_INTERNED(_zephir_interned[1], "c"), 2);
			zephir_array_add_key_long(&_0$$3, ZEPHIR_INTERNED(_zephir_interned[2], "d"), 3);
			zephir_array_update_key(&items, ZEPHIR_INTERNED(_zephir_interned[3], "b"), &_0$$3, PH_COPY | PH_SEPARATE);
			zephir_static_init(&items, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_CPY_WRT(&before, Z_REFVAL_P(&items));
	zephir_array_unset_key(Z_REFVAL_P(&items), ZEPHIR_INTERNED(_zephir_interned[0], "a"), PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_INTERNED_STR(&_1, ZEPHIR_INTERNED(_zephir_interned[3], "b"));
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_INTERNED_STR(&_2, ZEPHIR_INTERNED(_zephir_interned[1], "c"));
	{ zval *zephir_unset_offsets[] = { &_1, &_2 }; zephir_array_unset_path(Z_REFVAL_P(&items), 2, zephir_unset_offsets); }
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&before);
}

PHP_METHOD(Stub_Issue941, shareThenWrite)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval items, copy, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&copy);
	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&items);
	ZVAL_NULL(&items);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&items, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&items));
			array_init(Z_REFVAL_P(&items));
			zephir_static_init(&items, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, zephir_fast_count_int(Z_REFVAL_P(&items)));
	zephir_array_append(&items, &_0, PH_SEPARATE, "stub/issue941.zep", 144);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&copy, Z_REFVAL_P(&items));
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "copy");
	zephir_array_append(&copy, &_0, PH_SEPARATE, "stub/issue941.zep", 146);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&items));
	zephir_array_fast_append(return_value, &copy);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, sameObject)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval o, _2, _3, _0$$4, _1$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&o);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0$$4);
	ZVAL_UNDEF(&_1$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&o);
	ZVAL_NULL(&o);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&o, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&o));
			ZVAL_NULL(Z_REFVAL_P(&o));
			zephir_static_init(&o, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	if (Z_TYPE_P(Z_REFVAL_P(&o)) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_0$$4);
		object_init(&_0$$4);
		ZEPHIR_CPY_WRT(Z_REFVAL_P(&o), &_0$$4);
		ZEPHIR_INIT_NVAR(&_0$$4);
		ZVAL_UNDEF(&_1$$4);
		ZVAL_LONG(&_1$$4, 0);
		zephir_update_property_zval_cached(Z_REFVAL_P(&o), ZEPHIR_INTERNED(_zephir_interned[0], "hits"), 0, &_1$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&_2);
	zephir_read_property_cached(&_2, Z_REFVAL_P(&o), ZEPHIR_INTERNED(_zephir_interned[0], "hits"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	zephir_add_zval_long(&_3, &_2, 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(Z_REFVAL_P(&o), ZEPHIR_INTERNED(_zephir_interned[0], "hits"), 0, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&o));
}

PHP_METHOD(Stub_Issue941, objectOfAnotherClass)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *next, next_sub, o, result, _0$$4;

	ZVAL_UNDEF(&next_sub);
	ZVAL_UNDEF(&o);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&_0$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(next)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&o);
	ZVAL_NULL(&o);
	zephir_fetch_params(1, 1, 0, &next);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&o, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&o));
			ZVAL_NULL(Z_REFVAL_P(&o));
			zephir_static_init(&o, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_INIT_VAR(&result);
	ZVAL_NULL(&result);
	if (Z_TYPE_P(Z_REFVAL_P(&o)) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_0$$4);
		object_init_ex(&_0$$4, spl_ce_SplStack);
		if (zephir_has_constructor(&_0$$4)) {
			zephir_constructor_start(&_0$$4);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$4, "__construct", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_constructor_finish(&_0$$4);
		}

		ZEPHIR_CPY_WRT(Z_REFVAL_P(&o), &_0$$4);
		ZEPHIR_INIT_NVAR(&_0$$4);
	} else {
		ZEPHIR_CALL_METHOD_CACHED(&result, Z_REFVAL_P(&o), "getArrayCopy", &_zephir_call_cache[1]);
		zephir_check_call_status();
	}
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&o), next);
	RETURN_CCTOR(&result);
}

PHP_METHOD(Stub_Issue941, neverUsed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval unused, alsoUnused;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&unused);
	ZVAL_UNDEF(&alsoUnused);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&alsoUnused);
	ZVAL_NULL(&alsoUnused);
	zephir_memory_observe(&unused);
	ZVAL_NULL(&unused);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&unused, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			zephir_static_init(&unused, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&alsoUnused, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&alsoUnused));
			ZVAL_LONG(Z_REFVAL_P(&alsoUnused), 1);
			zephir_static_init(&alsoUnused, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	RETURN_MM_STRING("ok");
}

PHP_METHOD(Stub_Issue941, fetchInto)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *source_param = NULL, __$true, __$false, found, before;
	zval source;

	ZVAL_UNDEF(&source);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&found);
	ZVAL_UNDEF(&before);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(source, source_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&found);
	ZVAL_NULL(&found);
	zephir_fetch_params(1, 1, 0, &source_param);
	zephir_get_arrval(&source, source_param);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&found, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&found));
			ZVAL_STRING(Z_REFVAL_P(&found), "none");
			zephir_static_init(&found, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_CPY_WRT(&before, Z_REFVAL_P(&found));
	ZEPHIR_OBS_NVAR(Z_REFVAL_P(&found));
	_0 = zephir_array_isset_key_fetch(Z_REFVAL_P(&found), &source, ZEPHIR_INTERNED(_zephir_interned[0], "key"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		zephir_create_array(return_value, 2, 0);
		zephir_array_fast_append(return_value, &before);
		zephir_array_fast_append(return_value, &__$true);
		RETURN_MM();
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &before);
	zephir_array_fast_append(return_value, &__$false);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, loopVariable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *source_param = NULL, last, before, _0, *_2;
	zval source;

	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&last);
	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(source, source_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&last);
	ZVAL_NULL(&last);
	zephir_fetch_params(1, 1, 0, &source_param);
	zephir_get_arrval(&source, source_param);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&last, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&last));
			ZVAL_STRING(Z_REFVAL_P(&last), "none");
			zephir_static_init(&last, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_CPY_WRT(&before, Z_REFVAL_P(&last));
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &source, 0);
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
		ZEPHIR_INIT_NVAR(Z_REFVAL_P(&last));
		ZVAL_COPY_DEREF(Z_REFVAL_P(&last), _2);
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&before);
}

PHP_METHOD(Stub_Issue941, destructure)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *pair_param = NULL, x, y, before;
	zval pair;

	ZVAL_UNDEF(&pair);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&y);
	ZVAL_UNDEF(&before);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(pair, pair_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&y);
	ZVAL_NULL(&y);
	zephir_memory_observe(&x);
	ZVAL_NULL(&x);
	zephir_fetch_params(1, 1, 0, &pair_param);
	zephir_get_arrval(&pair, pair_param);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&x, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&x));
			ZVAL_LONG(Z_REFVAL_P(&x), 0);
			zephir_static_init(&x, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&y, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&y));
			ZVAL_LONG(Z_REFVAL_P(&y), 0);
			zephir_static_init(&y, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_INIT_VAR(&before);
	zephir_create_array(&before, 2, 0);
	zephir_array_fast_append(&before, Z_REFVAL_P(&x));
	zephir_array_fast_append(&before, Z_REFVAL_P(&y));
	ZEPHIR_OBS_NVAR(Z_REFVAL_P(&x));
	zephir_array_fetch_long(Z_REFVAL_P(&x), &pair, 0, PH_NOISY, "stub/issue941.zep", 221);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(Z_REFVAL_P(&y));
	zephir_array_fetch_long(Z_REFVAL_P(&y), &pair, 1, PH_NOISY, "stub/issue941.zep", 221);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&before);
}

PHP_METHOD(Stub_Issue941, referenceArgument)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval subject_zv, matches, before, _0, _1;
	zend_string *subject = NULL;

	ZVAL_UNDEF(&subject_zv);
	ZVAL_UNDEF(&matches);
	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(subject)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&matches);
	ZVAL_NULL(&matches);
	zephir_memory_observe(&subject_zv);
	ZVAL_STR_COPY(&subject_zv, subject);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&matches, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&matches));
			array_init(Z_REFVAL_P(&matches));
			zephir_static_init(&matches, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_CPY_WRT(&before, Z_REFVAL_P(&matches));
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_INTERNED_STR(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "/[a-z]+/"));
	zephir_preg_match(&_0, &_1, &subject_zv, Z_REFVAL_P(&matches), 0, NULL, NULL);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&before);
}

PHP_METHOD(Stub_Issue941, sorted)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *value, value_sub, list;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&list);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&list);
	ZVAL_NULL(&list);
	zephir_fetch_params(1, 1, 0, &value);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&list, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&list));
			array_init(Z_REFVAL_P(&list));
			zephir_static_init(&list, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	zephir_array_append(&list, value, PH_SEPARATE, "stub/issue941.zep", 241);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_FUNCTION(NULL, "sort", NULL, 4, &list);
	zephir_check_call_status();
	RETURN_CCTOR(Z_REFVAL_P(&list));
}

PHP_METHOD(Stub_Issue941, checks)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _0;
	zval items, n, result, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&n);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);
	zephir_memory_observe(&items);
	ZVAL_NULL(&items);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&items, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&items));
			array_init(Z_REFVAL_P(&items));
			zephir_static_init(&items, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_INIT_VAR(&result);
	zephir_create_array(&result, 5, 0);
	_0 = zephir_array_isset_value_key(Z_REFVAL_P(&items), ZEPHIR_INTERNED(_zephir_interned[0], "k"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_BOOL(&_1, _0);
	zephir_array_fast_append(&result, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, ZEPHIR_IS_EMPTY(Z_REFVAL_P(&items)));
	zephir_array_fast_append(&result, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	zephir_gettype(&_1, Z_REFVAL_P(&n));
	zephir_array_fast_append(&result, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, Z_TYPE_P(Z_REFVAL_P(&n)) == IS_NULL);
	zephir_array_fast_append(&result, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, (Z_TYPE_P(Z_REFVAL_P(&items)) == IS_ARRAY));
	zephir_array_fast_append(&result, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_update_key(&items, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_1, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	object_init_ex(&_2, stub_issue941_ce);
	if (zephir_has_constructor(&_2)) {
		zephir_constructor_start(&_2);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2);
	}

	ZEPHIR_CPY_WRT(Z_REFVAL_P(&n), &_2);
	ZEPHIR_INIT_NVAR(&_2);
	RETURN_CCTOR(&result);
}

PHP_METHOD(Stub_Issue941, recursive)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *depth_param = NULL, n, _0$$4;
	zend_long depth, ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&n);
	ZVAL_UNDEF(&_0$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(depth)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);
	zephir_fetch_params(1, 1, 0, &depth_param);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 0);
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (depth > 0) {
		ZVAL_LONG(&_0$$4, (depth - 1));
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "recursive", &_zephir_call_cache[0], &_0$$4);
		zephir_check_call_status();
	}
	RETURN_CCTOR(Z_REFVAL_P(&n));
}

PHP_METHOD(Stub_Issue941, inLoop)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_long _1, _2;
	zend_bool _0;
	zval i, seen, n$$3, _3$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&seen);
	ZVAL_UNDEF(&n$$3);
	ZVAL_UNDEF(&_3$$3);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&n$$3);
	ZVAL_NULL(&n$$3);

	ZEPHIR_INIT_VAR(&seen);
	array_init(&seen);
	_2 = 3;
	_1 = 1;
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
			{
				static char zephir_static_site;
				if (!zephir_static_bind(&n$$3, zephir_static_slot(execute_data->func, &zephir_static_site))) {
					ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n$$3));
					ZVAL_LONG(Z_REFVAL_P(&n$$3), 10);
					zephir_static_init(&n$$3, zephir_static_slot(execute_data->func, &zephir_static_site));
				}
			}
			ZEPHIR_INIT_NVAR(&_3$$3);
			zephir_add_function(&_3$$3, Z_REFVAL_P(&n$$3), &i);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(Z_REFVAL_P(&n$$3), &_3$$3);
			zephir_array_append(&seen, Z_REFVAL_P(&n$$3), PH_SEPARATE, "stub/issue941.zep", 280);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	RETURN_CCTOR(&seen);
}

PHP_METHOD(Stub_Issue941, inIf)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *flag_param = NULL, n$$3, n$$5;
	zend_bool flag;

	ZVAL_UNDEF(&n$$3);
	ZVAL_UNDEF(&n$$5);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(flag)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&n$$3);
	ZVAL_NULL(&n$$3);
	zephir_fetch_params(1, 1, 0, &flag_param);
	if (flag) {
		{
			static char zephir_static_site;
			if (!zephir_static_bind(&n$$3, zephir_static_slot(execute_data->func, &zephir_static_site))) {
				ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n$$3));
				ZVAL_LONG(Z_REFVAL_P(&n$$3), 1);
				zephir_static_init(&n$$3, zephir_static_slot(execute_data->func, &zephir_static_site));
			}
		}
		SEPARATE_ZVAL(Z_REFVAL_P(&n$$3));
		zephir_increment(Z_REFVAL_P(&n$$3));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(Z_REFVAL_P(&n$$3));
	} else {
		ZEPHIR_INIT_VAR(&n$$5);
		ZVAL_STRING(&n$$5, "plain");
		RETURN_CCTOR(&n$$5);
	}
}

PHP_METHOD(Stub_Issue941, inSwitch)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *which_param = NULL, a$$3, b$$5;
	zend_long which;

	ZVAL_UNDEF(&a$$3);
	ZVAL_UNDEF(&b$$5);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(which)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&b$$5);
	ZVAL_NULL(&b$$5);
	zephir_memory_observe(&a$$3);
	ZVAL_NULL(&a$$3);
	zephir_fetch_params(1, 1, 0, &which_param);
	if (which == 1) { goto zephir_switch_0_clause_0; }
	if (which == 2) { goto zephir_switch_0_clause_1; }
	goto zephir_switch_0_end;
	zephir_switch_0_clause_0: ;
		{
			static char zephir_static_site;
			if (!zephir_static_bind(&a$$3, zephir_static_slot(execute_data->func, &zephir_static_site))) {
				ZEPHIR_INIT_NVAR(Z_REFVAL_P(&a$$3));
				ZVAL_STRING(Z_REFVAL_P(&a$$3), "a");
				zephir_static_init(&a$$3, zephir_static_slot(execute_data->func, &zephir_static_site));
			}
		}
		zephir_concat_self_str(Z_REFVAL_P(&a$$3), SL("1"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(Z_REFVAL_P(&a$$3));
	zephir_switch_0_clause_1: ;
		{
			static char zephir_static_site;
			if (!zephir_static_bind(&b$$5, zephir_static_slot(execute_data->func, &zephir_static_site))) {
				ZEPHIR_INIT_NVAR(Z_REFVAL_P(&b$$5));
				ZVAL_STRING(Z_REFVAL_P(&b$$5), "b");
				zephir_static_init(&b$$5, zephir_static_slot(execute_data->func, &zephir_static_site));
			}
		}
		zephir_concat_self_str(Z_REFVAL_P(&b$$5), SL("2"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(Z_REFVAL_P(&b$$5));
	zephir_switch_0_end: ;

	RETURN_MM_STRING("none");
}

PHP_METHOD(Stub_Issue941, inTry)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fail_param = NULL, e, _2, n$$3, _0$$5, _1$$5;
	zend_bool fail;

	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&n$$3);
	ZVAL_UNDEF(&_0$$5);
	ZVAL_UNDEF(&_1$$5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(fail)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&n$$3);
	ZVAL_NULL(&n$$3);
	zephir_fetch_params(1, 1, 0, &fail_param);
	/* try_start_1: */

		{
			static char zephir_static_site;
			if (!zephir_static_bind(&n$$3, zephir_static_slot(execute_data->func, &zephir_static_site))) {
				ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n$$3));
				ZVAL_LONG(Z_REFVAL_P(&n$$3), 0);
				zephir_static_init(&n$$3, zephir_static_slot(execute_data->func, &zephir_static_site));
			}
		}
		SEPARATE_ZVAL(Z_REFVAL_P(&n$$3));
		zephir_increment(Z_REFVAL_P(&n$$3));
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		if (fail) {
			ZEPHIR_INIT_VAR(&_0$$5);
			object_init_ex(&_0$$5, zend_ce_exception);
			zephir_constructor_start(&_0$$5);
			ZEPHIR_INIT_VAR(&_1$$5);
			ZEPHIR_CONCAT_SV(&_1$$5, "failed at ", Z_REFVAL_P(&n$$3));
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$5, "__construct", &_zephir_call_cache[0], &_1$$5);
			zephir_check_call_status_or_jump(try_end_1);
			zephir_constructor_finish(&_0$$5);
			zephir_throw_exception_debug(&_0$$5, "stub/issue941.zep", 327);
			goto try_end_1;

		}
		RETURN_CCTOR(Z_REFVAL_P(&n$$3));

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_2);
		ZVAL_OBJ(&_2, EG(exception));
		Z_ADDREF_P(&_2);
		if (zephir_is_instance_of(&_2, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_2);
			ZEPHIR_RETURN_CALL_METHOD_CACHED(&e, "getMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			RETURN_MM();
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
}

PHP_METHOD(Stub_Issue941, runTimeValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval text_zv, length;
	zend_string *text = NULL;

	ZVAL_UNDEF(&text_zv);
	ZVAL_UNDEF(&length);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(text)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&length);
	ZVAL_NULL(&length);
	zephir_memory_observe(&text_zv);
	ZVAL_STR_COPY(&text_zv, text);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&length, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&length));
			ZVAL_LONG(Z_REFVAL_P(&length), zephir_fast_strlen_ev(&text_zv));
			zephir_static_init(&length, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	RETURN_CCTOR(Z_REFVAL_P(&length));
}

PHP_METHOD(Stub_Issue941, dependentValues)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval a, b;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&b);
	ZVAL_NULL(&b);
	zephir_memory_observe(&a);
	ZVAL_NULL(&a);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&a, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&a));
			ZVAL_LONG(Z_REFVAL_P(&a), 1);
			zephir_static_init(&a, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&b, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&b));
			zephir_add_zval_long(Z_REFVAL_P(&b), Z_REFVAL_P(&a), 1);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_static_init(&b, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&a));
	zephir_increment(Z_REFVAL_P(&a));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&b));
	zephir_increment(Z_REFVAL_P(&b));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&a));
	zephir_array_fast_append(return_value, Z_REFVAL_P(&b));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, objectValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _1$$3;
	zval list, _3, _0$$3, _2$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&list);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&list);
	ZVAL_NULL(&list);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&list, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_VAR(&_0$$3);
			object_init_ex(&_0$$3, spl_ce_ArrayObject);
			zephir_constructor_start(&_0$$3);
			ZEPHIR_INIT_VAR(&_1$$3);
			zephir_create_array(&_1$$3, 1, 0);
			ZEPHIR_INIT_VAR(&_2$$3);
			ZVAL_LONG(&_2$$3, 1);
			zephir_array_fast_append(&_1$$3, &_2$$3);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[0], &_1$$3);
			zephir_check_call_status();
			zephir_constructor_finish(&_0$$3);
			ZEPHIR_CPY_WRT(Z_REFVAL_P(&list), &_0$$3);
			ZEPHIR_INIT_NVAR(&_0$$3);
			zephir_static_init(&list, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZVAL_LONG(&_3, 2);
	ZEPHIR_CALL_METHOD_CACHED(NULL, Z_REFVAL_P(&list), "append", &_zephir_call_cache[1], &_3);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(Z_REFVAL_P(&list), "count", &_zephir_call_cache[2]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, throwingValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fail_param = NULL, x, _0$$3;
	zend_bool fail;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(fail)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&x);
	ZVAL_NULL(&x);
	zephir_fetch_params(1, 1, 0, &fail_param);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&x, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			if (fail) {
				ZVAL_BOOL(&_0$$3, 1);
			} else {
				ZVAL_BOOL(&_0$$3, 0);
			}
			ZEPHIR_CALL_METHOD_CACHED(Z_REFVAL_P(&x), this_ptr, "failIf", &_zephir_call_cache[0], &_0$$3);
			zephir_check_call_status();
			zephir_static_init(&x, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	RETURN_CCTOR(Z_REFVAL_P(&x));
}

PHP_METHOD(Stub_Issue941, recursiveValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *depth_param = NULL, x, _0$$3, _1$$3;
	zend_long depth, ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(depth)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&x);
	ZVAL_NULL(&x);
	zephir_fetch_params(1, 1, 0, &depth_param);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&x, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			if (depth > 0) {
				ZVAL_LONG(&_1$$3, (depth - 1));
				ZEPHIR_CALL_METHOD_CACHED(&_0$$3, this_ptr, "recursiveValue", &_zephir_call_cache[0], &_1$$3);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(Z_REFVAL_P(&x));
				zephir_add_zval_long(Z_REFVAL_P(&x), &_0$$3, 1);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_NVAR(Z_REFVAL_P(&x));
				ZVAL_LONG(Z_REFVAL_P(&x), 100);
			}
			zephir_static_init(&x, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	RETURN_CCTOR(Z_REFVAL_P(&x));
}

PHP_METHOD(Stub_Issue941, failIf)
{
	zval *fail_param = NULL;
	zend_bool fail;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(fail)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &fail_param);
	if (fail) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(zend_ce_exception, "no value yet", "stub/issue941.zep", 378);
		return;
	}
	RETURN_LONG(7);
}

PHP_METHOD(Stub_Issue941, captureValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval n, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&n);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 1);
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_1__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "n"), 0, Z_REFVAL_P(&n));
	zephir_create_closure_bound(return_value, &_0, NULL, stub_1__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, captureReference)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval n, _1, _0$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&n);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_VAR(&_0$$3);
			ZEPHIR_INIT_NVAR(&_0$$3);
			ZVAL_LONG(&_0$$3, 0);
			zephir_reference_assign(&n, &_0$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_0$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_2__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "n"), &n);
	zephir_create_closure_bound(return_value, &_1, NULL, stub_2__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, closure)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_3__closure_ce);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_3__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, closureWithCapture)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *step, step_sub, _0;

	ZVAL_UNDEF(&step_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(step)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &step);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_4__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "step"), 0, step);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_4__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, closureWithThis)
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

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_5__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "__$zephir_this"), 0, this_ptr);
	zephir_create_closure_bound(return_value, &_0, this_ptr, stub_5__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, closureWithoutValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_6__closure_ce);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_6__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, closureInStatic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_7__closure_ce);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_7__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, nestedClosures)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_8__closure_ce);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_8__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, callback)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *items_param = NULL, _0, _1;
	zval items;

	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(items, items_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &items_param);
	zephir_get_arrval(&items, items_param);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_9__closure_ce);
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_NVAR(&_1);
	zephir_create_closure_bound(&_1, &_0, NULL, stub_9__closure_ce, SL("__invoke"));
	ZEPHIR_RETURN_CALL_FUNCTION("array_map", NULL, 5, &_1, &items);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, ownReference)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval items, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&items);
	zephir_make_local_reference(&items);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	array_init(&_0);
	zephir_reference_assign(&items, &_0);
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
	object_init_ex(&_1, stub_10__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "items"), &items);
	zephir_create_closure_bound(return_value, &_1, NULL, stub_10__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue941, generator)
{
	zval *this_ptr = getThis();
	zephir_generator_create(return_value, this_ptr, stub_issue941_ce, zep_Stub_Issue941_zephir_gen_step_generator, 0);
	return;
}

PHP_METHOD(Stub_Issue941, generatorDeclaresLate)
{
	zval *this_ptr = getThis();
	zephir_generator_create(return_value, this_ptr, stub_issue941_ce, zep_Stub_Issue941_zephir_gen_step_generatorDeclaresLate, 0);
	return;
}

PHP_METHOD(Stub_Issue941, generatorReference)
{
	zval *this_ptr = getThis();
	zephir_generator_create(return_value, this_ptr, stub_issue941_ce, zep_Stub_Issue941_zephir_gen_step_generatorReference, 0);
	return;
}

PHP_METHOD(Stub_Issue941, throughInternal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, NULL, 0, __func__);

	ZEPHIR_RETURN_CALL_INTERNAL_METHOD_P0(this_ptr, stub_issue941_ce, zep_Stub_Issue941_hidden);
	zephir_check_call_status();
	RETURN_MM();
}

void zep_Stub_Issue941_hidden(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval n;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
		ZVAL_UNDEF(&n);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(NULL, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 0);
			zephir_static_init(&n, zephir_static_slot(NULL, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&n));
}

PHP_METHOD(Stub_Issue941, __toString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval n;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&n);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 0);
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CONCAT_SV(return_value, "string ", Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

void zep_Stub_Issue941_zephir_gen_step_generator(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *zephir_gen, zephir_gen_sub, n;
		ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&n);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	ZEPHIR_OBS_NVAR(&n);
	ZVAL_NULL(&n);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 1);
	zephir_generator_restore_reference(zephir_gen, 0, &n);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		default: break;
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 0);
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_generator_yield(zephir_gen, NULL, Z_REFVAL_P(&n), 1);
	zephir_generator_slot_set(zephir_gen, 0, &n);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_generator_yield(zephir_gen, NULL, Z_REFVAL_P(&n), 2);
	zephir_generator_slot_set(zephir_gen, 0, &n);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

void zep_Stub_Issue941_zephir_gen_step_generatorDeclaresLate(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *zephir_gen, zephir_gen_sub, _0, n, _1;
		ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&n);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	ZEPHIR_OBS_NVAR(&n);
	ZVAL_NULL(&n);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 3);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 0, &_0);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &_1);
	zephir_generator_restore_reference(zephir_gen, 2, &n);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		default: break;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "first");
	zephir_generator_yield(zephir_gen, NULL, &_0, 1);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &n);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 0);
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_zval_long(&_1, Z_REFVAL_P(&n), 10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(Z_REFVAL_P(&n), &_1);
	zephir_generator_yield(zephir_gen, NULL, Z_REFVAL_P(&n), 2);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &n);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

void zep_Stub_Issue941_zephir_gen_step_generatorReference(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *zephir_gen, zephir_gen_sub, x, _0, bump, _1, _2, _3, _4;
		ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&bump);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	ZEPHIR_OBS_NVAR(&x);
	zephir_make_local_reference(&x);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 7);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 0, &_0);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &_1);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 2, &_2);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 3, &_3);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 4, &_4);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 5, &bump);
	zephir_generator_restore_reference(zephir_gen, 6, &x);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		case 3: goto zephir_yield_resume_3;
		default: break;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 0);
	zephir_reference_assign(&x, &_0);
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
	object_init_ex(&_1, stub_11__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "x"), &x);
	ZEPHIR_INIT_NVAR(&bump);
	zephir_create_closure_bound(&bump, &_1, NULL, stub_11__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_generator_yield(zephir_gen, NULL, Z_REFVAL_P(&x), 1);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &_2);
		zephir_generator_slot_set(zephir_gen, 3, &_3);
		zephir_generator_slot_set(zephir_gen, 4, &_4);
		zephir_generator_slot_set(zephir_gen, 5, &bump);
		zephir_generator_slot_set(zephir_gen, 6, &x);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;
	ZEPHIR_INIT_NVAR(&_2);
	ZEPHIR_CALL_USER_FUNC(&_2, &bump);
	zephir_check_call_status();
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_generator_yield(zephir_gen, NULL, Z_REFVAL_P(&x), 2);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &_2);
		zephir_generator_slot_set(zephir_gen, 3, &_3);
		zephir_generator_slot_set(zephir_gen, 4, &_4);
		zephir_generator_slot_set(zephir_gen, 5, &bump);
		zephir_generator_slot_set(zephir_gen, 6, &x);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	ZEPHIR_INIT_NVAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_LONG(&_3, 10);
	zephir_reference_assign(&x, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_4);
	ZEPHIR_CALL_USER_FUNC(&_4, &bump);
	zephir_check_call_status();
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_generator_yield(zephir_gen, NULL, Z_REFVAL_P(&x), 3);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &_2);
		zephir_generator_slot_set(zephir_gen, 3, &_3);
		zephir_generator_slot_set(zephir_gen, 4, &_4);
		zephir_generator_slot_set(zephir_gen, 5, &bump);
		zephir_generator_slot_set(zephir_gen, 6, &x);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_3:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

