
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
#include "kernel/object.h"
#include "kernel/concat.h"
#include "kernel/memory.h"
#include "kernel/generator.h"
#include "kernel/string.h"
#include "kernel/fcall.h"
#include "kernel/array.h"
#include "kernel/main.h"
#include "kernel/operators.h"


/**
 * A generator body runs in the class it was called on, as PHP runs it:
 * `static`, get_called_class(), `$this` and the arguments are those of the
 * call that created the generator, never those of the code that iterates it.
 *
 * Exercised by tests/Extension/Issue2785Test.php.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2785
 */
ZEPHIR_INIT_CLASS(Stub_Issue2785)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2785, stub, issue2785, stub_issue2785_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue2785, name)
{

	RETURN_STRING("Issue2785");
}

PHP_METHOD(Stub_Issue2785, label)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_get_class(&_0, this_ptr, 0);
	ZEPHIR_CONCAT_SV(return_value, "label:", &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2785, names)
{

	zephir_generator_create(return_value, NULL, stub_issue2785_ce, zep_Stub_Issue2785_zephir_gen_step_names, 0);
	return;
}

PHP_METHOD(Stub_Issue2785, labels)
{
	zval *this_ptr = getThis();
	zephir_generator_create(return_value, this_ptr, stub_issue2785_ce, zep_Stub_Issue2785_zephir_gen_step_labels, 0);
	return;
}

PHP_METHOD(Stub_Issue2785, arguments)
{
	zval *a, a_sub, *b = NULL, b_sub, __$null;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&b_sub);
	ZVAL_NULL(&__$null);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(a)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(b)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 1, &a, &b);
	if (!b) {
		b = &b_sub;
		b = &__$null;
	}
	zephir_generator_create(return_value, NULL, stub_issue2785_ce, zep_Stub_Issue2785_zephir_gen_step_arguments, 2);
	zephir_generator_slot_set(return_value, 0, a);
	zephir_generator_slot_set(return_value, 1, b);
	return;
}

PHP_METHOD(Stub_Issue2785, failing)
{
	zval *callback, callback_sub;

	ZVAL_UNDEF(&callback_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(callback)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &callback);
	zephir_generator_create(return_value, NULL, stub_issue2785_ce, zep_Stub_Issue2785_zephir_gen_step_failing, 1);
	zephir_generator_slot_set(return_value, 0, callback);
	return;
}

PHP_METHOD(Stub_Issue2785, collect)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *gen, gen_sub, value, values, *_0, _1, _2, *_3, _4;

	ZVAL_UNDEF(&gen_sub);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(gen)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &gen);
	ZEPHIR_INIT_VAR(&values);
	array_init(&values);
	if (Z_TYPE_P(gen) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_1);
		zephir_string_to_char_array(&_1, gen);
		_0 = &_1;
	} else {
		_0 = gen;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_COPY(&_2, _0);
	zephir_is_iterable(&_2, 0, "stub/issue2785.zep", 61);
	if (Z_TYPE_P(&_2) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(&_2), _3)
		{
			ZEPHIR_INIT_NVAR(&value);
			ZVAL_COPY(&value, _3);
			zephir_array_append(&values, &value, PH_SEPARATE, "stub/issue2785.zep", 58);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "rewind", &_zephir_call_cache[0]);
		zephir_check_call_status();
		_5 = 1;
		while (1) {
			if (_5) {
				_5 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "next", &_zephir_call_cache[1]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_4, &_2, "valid", &_zephir_call_cache[2]);
			zephir_check_call_status();
			if (!zend_is_true(&_4)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&value, &_2, "current", &_zephir_call_cache[3]);
			zephir_check_call_status();
				zephir_array_append(&values, &value, PH_SEPARATE, "stub/issue2785.zep", 58);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
	}
	ZEPHIR_INIT_NVAR(&_2);
	RETURN_CCTOR(&values);
}

void zep_Stub_Issue2785_zephir_gen_step_names(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *zephir_gen, zephir_gen_sub, _0, _1, _2, _3, _4;
		ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 5);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 0, &_0);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &_1);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 2, &_2);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 3, &_3);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 4, &_4);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		case 3: goto zephir_yield_resume_3;
		case 4: goto zephir_yield_resume_4;
		default: break;
	}
	ZEPHIR_CALL_STATIC_CACHED(&_0, "name", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_generator_yield(zephir_gen, NULL, &_0, 1);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &_2);
		zephir_generator_slot_set(zephir_gen, 3, &_3);
		zephir_generator_slot_set(zephir_gen, 4, &_4);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;
	ZEPHIR_INIT_NVAR(&_1);
	zephir_get_called_class(&_1);
	zephir_generator_yield(zephir_gen, NULL, &_1, 2);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &_2);
		zephir_generator_slot_set(zephir_gen, 3, &_3);
		zephir_generator_slot_set(zephir_gen, 4, &_4);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	ZEPHIR_INIT_NVAR(&_2);
	zephir_get_called_class(&_2);
	zephir_generator_yield(zephir_gen, NULL, &_2, 3);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &_2);
		zephir_generator_slot_set(zephir_gen, 3, &_3);
		zephir_generator_slot_set(zephir_gen, 4, &_4);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_3:;
	ZEPHIR_INIT_NVAR(&_3);
	ZEPHIR_INIT_NVAR(&_4);
	object_init_ex(&_4, zephir_get_called_scope(execute_data));
	ZEPHIR_LAST_CALL_STATUS = zephir_check_constructor_access(&_4);
	zephir_check_call_status();
	if (zephir_has_constructor(&_4)) {
		zephir_constructor_start(&_4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_4, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_4);
	}

	zephir_get_class(&_3, &_4, 0);
	zephir_generator_yield(zephir_gen, NULL, &_3, 4);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &_2);
		zephir_generator_slot_set(zephir_gen, 3, &_3);
		zephir_generator_slot_set(zephir_gen, 4, &_4);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_4:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

void zep_Stub_Issue2785_zephir_gen_step_labels(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *zephir_gen, zephir_gen_sub, _0, _1, _2;
		ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 3);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 0, &_0);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &_1);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 2, &_2);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		case 3: goto zephir_yield_resume_3;
		default: break;
	}
	ZEPHIR_CALL_STATIC_CACHED(&_0, "name", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_generator_yield(zephir_gen, NULL, &_0, 1);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &_2);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;
	ZEPHIR_CALL_SELF_CACHED(&_1, "label", &_zephir_call_cache[1]);
	zephir_check_call_status();
	zephir_generator_yield(zephir_gen, NULL, &_1, 2);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &_2);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	ZEPHIR_CALL_STATIC_CACHED(&_2, "label", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_generator_yield(zephir_gen, NULL, &_2, 3);
	zephir_generator_slot_set(zephir_gen, 0, &_0);
		zephir_generator_slot_set(zephir_gen, 1, &_1);
		zephir_generator_slot_set(zephir_gen, 2, &_2);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_3:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

void zep_Stub_Issue2785_zephir_gen_step_arguments(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval a, b, *zephir_gen, zephir_gen_sub, _0, _1, _2, _3;
		ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 5);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 0, &a);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &b);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 2, &_0);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 3, &_1);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 4, &_2);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		case 3: goto zephir_yield_resume_3;
		default: break;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, ZEND_NUM_ARGS());
	zephir_generator_yield(zephir_gen, NULL, &_0, 1);
	zephir_generator_slot_set(zephir_gen, 0, &a);
		zephir_generator_slot_set(zephir_gen, 1, &b);
		zephir_generator_slot_set(zephir_gen, 2, &_0);
		zephir_generator_slot_set(zephir_gen, 3, &_1);
		zephir_generator_slot_set(zephir_gen, 4, &_2);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;
	ZEPHIR_INIT_NVAR(&_1);
	zephir_get_args(&_1);
	zephir_generator_yield(zephir_gen, NULL, &_1, 2);
	zephir_generator_slot_set(zephir_gen, 0, &a);
		zephir_generator_slot_set(zephir_gen, 1, &b);
		zephir_generator_slot_set(zephir_gen, 2, &_0);
		zephir_generator_slot_set(zephir_gen, 3, &_1);
		zephir_generator_slot_set(zephir_gen, 4, &_2);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_3, 0);
	zephir_get_arg(&_2, zephir_get_intval(&_3));
	zephir_generator_yield(zephir_gen, NULL, &_2, 3);
	zephir_generator_slot_set(zephir_gen, 0, &a);
		zephir_generator_slot_set(zephir_gen, 1, &b);
		zephir_generator_slot_set(zephir_gen, 2, &_0);
		zephir_generator_slot_set(zephir_gen, 3, &_1);
		zephir_generator_slot_set(zephir_gen, 4, &_2);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_3:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

void zep_Stub_Issue2785_zephir_gen_step_failing(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval callback, *zephir_gen, zephir_gen_sub, _0, _1;
		ZVAL_UNDEF(&callback);
	ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 3);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 0, &callback);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &_0);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 2, &_1);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		default: break;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_generator_yield(zephir_gen, NULL, &_0, 1);
	zephir_generator_slot_set(zephir_gen, 0, &callback);
		zephir_generator_slot_set(zephir_gen, 1, &_0);
		zephir_generator_slot_set(zephir_gen, 2, &_1);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;
	ZEPHIR_CALL_ZVAL_FUNCTION(NULL, &callback, NULL, 0);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_generator_yield(zephir_gen, NULL, &_1, 2);
	zephir_generator_slot_set(zephir_gen, 0, &callback);
		zephir_generator_slot_set(zephir_gen, 1, &_0);
		zephir_generator_slot_set(zephir_gen, 2, &_1);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

