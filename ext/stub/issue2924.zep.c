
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
#include "kernel/operators.h"
#include "kernel/exception.h"
#include "kernel/memory.h"
#include "ext/spl/spl_exceptions.h"
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/array.h"
#include "kernel/concat.h"
#include "ext/spl/spl_array.h"
#include "kernel/iterator.h"
#include "kernel/main.h"
#include "kernel/static.h"
#include "kernel/reference.h"
#include "kernel/generator.h"


/**
 * Assignments to a catch variable that nothing has assigned before the `try`,
 * and catch variables that are something else than a plain local.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2924
 */
ZEPHIR_INIT_CLASS(Stub_Issue2924)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2924, stub, issue2924, stub_issue2924_method_entry, 0);

	zend_declare_property_null(stub_issue2924_ce, SL("str"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue2924, fail)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_4 = NULL;
	zval *fails, fails_sub, _0$$3, _1$$3, _2$$3, _3$$3, _5, _6;

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 1, 0, &fails);
	if (zephir_is_true(fails)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, spl_ce_RuntimeException);
		zephir_constructor_start(&_0$$3);
		ZEPHIR_INIT_VAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "m");
		ZVAL_LONG(&_2$$3, 40);
		ZEPHIR_CALL_FUNCTION(&_3$$3, "str_repeat", &_4, 25, &_1$$3, &_2$$3);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[0], &_3$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$3);
		zephir_throw_exception_debug(&_0$$3, "stub/issue2924.zep", 16);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_STRING(&_5, "v");
	ZVAL_LONG(&_6, 40);
	ZEPHIR_RETURN_CALL_FUNCTION("str_repeat", &_4, 25, &_5, &_6);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2924, nothing)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, e, r, _1, _0$$3, _2$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_2$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &fails);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(&_0$$3, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);
		zephir_array_append(&r, &_0$$3, PH_SEPARATE, "stub/issue2924.zep", 27);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_1);
		ZVAL_OBJ(&_1, EG(exception));
		Z_ADDREF_P(&_1);
		if (zephir_is_instance_of(&_1, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_1);
			ZEPHIR_CALL_METHOD_CACHED(&_2$$4, &e, "getMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			zephir_array_append(&r, &_2$$4, PH_SEPARATE, "stub/issue2924.zep", 29);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&e);
	ZVAL_NULL(&e);
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &r);
	zephir_array_fast_append(return_value, &e);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2924, values)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[29];
	zval _16;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_3 = NULL;
	zval *fails, fails_sub, a, b, c, d, f, g, h, r, _0, _1, _2, _5, _6, _7, _9, _11, _13, _15, _17, _18, _4$$4, _8$$7, _10$$10, _12$$13, _14$$16, _19$$19, _20$$22;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&d);
	ZVAL_UNDEF(&f);
	ZVAL_UNDEF(&g);
	ZVAL_UNDEF(&h);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_10$$10);
	ZVAL_UNDEF(&_12$$13);
	ZVAL_UNDEF(&_14$$16);
	ZVAL_UNDEF(&_19$$19);
	ZVAL_UNDEF(&_20$$22);
	ZVAL_UNDEF(&_16);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[17];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 29, __func__);
	zephir_fetch_params(1, 1, 0, &fails);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "p");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", &_3, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 146, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&a, &_0);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$4, &a, "getMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			zephir_array_append(&r, &_4$$4, PH_SEPARATE, "stub/issue2924.zep", 44);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_5);
	zephir_create_array(&_5, 1, 0);
	ZEPHIR_INIT_VAR(&_6);
	ZVAL_STRING(&_6, "a");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_7, "str_repeat", &_3, 25, &_6, &_1);
	zephir_check_call_status();
	zephir_array_fast_append(&_5, &_7);
	ZEPHIR_CPY_WRT(&a, &_5);

	/* try_start_2: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[2], fails);
		zephir_check_call_status_or_jump(try_end_2);

	try_end_2:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_6);
		ZVAL_OBJ(&_6, EG(exception));
		Z_ADDREF_P(&_6);
		if (zephir_is_instance_of(&_6, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&b, &_6);
			ZEPHIR_CALL_METHOD_CACHED(&_8$$7, &b, "getMessage", &_zephir_call_cache[3]);
			zephir_check_call_status();
			zephir_array_append(&r, &_8$$7, PH_SEPARATE, "stub/issue2924.zep", 50);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 146, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&b);
	ZEPHIR_CONCAT_VS(&b, &_1, "b");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_3: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[4], fails);
		zephir_check_call_status_or_jump(try_end_3);

	try_end_3:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_9);
		ZVAL_OBJ(&_9, EG(exception));
		Z_ADDREF_P(&_9);
		if (zephir_is_instance_of(&_9, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&c, &_9);
			ZEPHIR_CALL_METHOD_CACHED(&_10$$10, &c, "getMessage", &_zephir_call_cache[5]);
			zephir_check_call_status();
			zephir_array_append(&r, &_10$$10, PH_SEPARATE, "stub/issue2924.zep", 56);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_OBS_NVAR(&c);
	zephir_array_fetch_long(&c, &a, 0, PH_NOISY, "stub/issue2924.zep", 58);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_4: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[6], fails);
		zephir_check_call_status_or_jump(try_end_4);

	try_end_4:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_11);
		ZVAL_OBJ(&_11, EG(exception));
		Z_ADDREF_P(&_11);
		if (zephir_is_instance_of(&_11, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&d, &_11);
			ZEPHIR_CALL_METHOD_CACHED(&_12$$13, &d, "getMessage", &_zephir_call_cache[7]);
			zephir_check_call_status();
			zephir_array_append(&r, &_12$$13, PH_SEPARATE, "stub/issue2924.zep", 62);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_OBS_NVAR(&d);
	zephir_read_property_cached(&d, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 146, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_5: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[8], fails);
		zephir_check_call_status_or_jump(try_end_5);

	try_end_5:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_13);
		ZVAL_OBJ(&_13, EG(exception));
		Z_ADDREF_P(&_13);
		if (zephir_is_instance_of(&_13, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&f, &_13);
			ZEPHIR_CALL_METHOD_CACHED(&_14$$16, &f, "getMessage", &_zephir_call_cache[9]);
			zephir_check_call_status();
			zephir_array_append(&r, &_14$$16, PH_SEPARATE, "stub/issue2924.zep", 68);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_15);
	object_init_ex(&_15, spl_ce_ArrayObject);
	zephir_constructor_start(&_15);
	ZEPHIR_INIT_VAR(&_16);
	zephir_create_array(&_16, 1, 0);
	ZEPHIR_INIT_VAR(&_17);
	ZVAL_STRING(&_17, "f");
	ZVAL_LONG(&_18, 40);
	ZEPHIR_CALL_FUNCTION(&_7, "str_repeat", &_3, 25, &_17, &_18);
	zephir_check_call_status();
	zephir_array_fast_append(&_16, &_7);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_15, "__construct", &_zephir_call_cache[10], &_16);
	zephir_check_call_status();
	zephir_constructor_finish(&_15);
	ZEPHIR_CPY_WRT(&f, &_15);
	ZEPHIR_INIT_NVAR(&_15);

	/* try_start_6: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[11], fails);
		zephir_check_call_status_or_jump(try_end_6);

	try_end_6:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_15);
		ZVAL_OBJ(&_15, EG(exception));
		Z_ADDREF_P(&_15);
		if (zephir_is_instance_of(&_15, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&g, &_15);
			ZEPHIR_CALL_METHOD_CACHED(&_19$$19, &g, "getMessage", &_zephir_call_cache[12]);
			zephir_check_call_status();
			zephir_array_append(&r, &_19$$19, PH_SEPARATE, "stub/issue2924.zep", 74);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZVAL_BOOL(&_18, 0);
	ZEPHIR_CALL_METHOD_CACHED(&g, this_ptr, "fail", &_zephir_call_cache[13], &_18);
	zephir_check_call_status();

	/* try_start_7: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[14], fails);
		zephir_check_call_status_or_jump(try_end_7);

	try_end_7:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_17);
		ZVAL_OBJ(&_17, EG(exception));
		Z_ADDREF_P(&_17);
		if (zephir_is_instance_of(&_17, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&h, &_17);
			ZEPHIR_CALL_METHOD_CACHED(&_20$$22, &h, "getMessage", &_zephir_call_cache[15]);
			zephir_check_call_status();
			zephir_array_append(&r, &_20$$22, PH_SEPARATE, "stub/issue2924.zep", 80);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&h);
	ZVAL_STRING(&h, "literal");
	zephir_create_array(return_value, 8, 0);
	zephir_array_fast_append(return_value, &r);
	zephir_array_fast_append(return_value, &a);
	zephir_array_fast_append(return_value, &b);
	zephir_array_fast_append(return_value, &c);
	zephir_array_fast_append(return_value, &d);
	ZEPHIR_CALL_METHOD_CACHED(&_7, &f, "count", &_zephir_call_cache[16]);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_7);
	zephir_array_fast_append(return_value, &g);
	zephir_array_fast_append(return_value, &h);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2924, fetched)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zephir_foreach_cursor _10;
	HashPosition _8;
	zend_bool _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, e, i, r, a, _0, _1, _2, _5, _7, *_9, _3$$4, _6$$8;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_6$$8);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	zephir_fetch_params(1, 1, 0, &fails);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&a);
	zephir_create_array(&a, 1, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "k");
	ZVAL_LONG(&_1, 40);
	ZEPHIR_CALL_FUNCTION(&_2, "str_repeat", NULL, 25, &_0, &_1);
	zephir_check_call_status();
	zephir_array_update_key(&a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_2, PH_COPY | PH_SEPARATE);

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_0);
			ZEPHIR_CALL_METHOD_CACHED(&_3$$4, &e, "getMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			zephir_array_append(&r, &_3$$4, PH_SEPARATE, "stub/issue2924.zep", 95);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_OBS_NVAR(&e);
	_4 = zephir_array_isset_key_fetch(&e, &a, ZEPHIR_INTERNED(_zephir_interned[0], "k"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) {
		zephir_array_append(&r, &e, PH_SEPARATE, "stub/issue2924.zep", 98);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}

	/* try_start_2: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[2], fails);
		zephir_check_call_status_or_jump(try_end_2);

	try_end_2:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_5);
		ZVAL_OBJ(&_5, EG(exception));
		Z_ADDREF_P(&_5);
		if (zephir_is_instance_of(&_5, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&i, &_5);
			ZEPHIR_CALL_METHOD_CACHED(&_6$$8, &i, "getMessage", &_zephir_call_cache[3]);
			zephir_check_call_status();
			zephir_array_append(&r, &_6$$8, PH_SEPARATE, "stub/issue2924.zep", 103);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&_7);
	_8 = zephir_foreach_init(&_7, &a, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_10 = zephir_foreach_cursor_at(&_7, _8, 0);
	while (1) {
		_9 = zephir_foreach_next(&_7, &_10, 0, NULL);
		if (!_9) {
			break;
		}
		ZEPHIR_INIT_NVAR(&i);
		ZVAL_COPY_DEREF(&i, _9);
			zephir_array_append(&r, &i, PH_SEPARATE, "stub/issue2924.zep", 106);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &r);
	zephir_array_fast_append(return_value, &e);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2924, insideCatch)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, e, f, g, r, _0, _3, _5, _1$$4, _2$$4, _4$$7;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&f);
	ZVAL_UNDEF(&g);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_4$$7);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	zephir_fetch_params(1, 1, 0, &fails);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_0);
			ZEPHIR_INIT_VAR(&_1$$4);
			zephir_create_array(&_1$$4, 1, 0);
			ZEPHIR_CALL_METHOD_CACHED(&_2$$4, &e, "getMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			zephir_array_fast_append(&_1$$4, &_2$$4);
			ZEPHIR_CPY_WRT(&e, &_1$$4);
			zephir_array_append(&r, &e, PH_SEPARATE, "stub/issue2924.zep", 120);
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

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[2], fails);
		zephir_check_call_status_or_jump(try_end_2);

	try_end_2:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_3);
		ZVAL_OBJ(&_3, EG(exception));
		Z_ADDREF_P(&_3);
		if (zephir_is_instance_of(&_3, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&f, &_3);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$7, &f, "getMessage", &_zephir_call_cache[3]);
			zephir_check_call_status();
			ZEPHIR_CPY_WRT(&f, &_4$$7);
			zephir_array_append(&r, &f, PH_SEPARATE, "stub/issue2924.zep", 126);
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

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[4], fails);
		zephir_check_call_status_or_jump(try_end_3);

	try_end_3:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_5);
		ZVAL_OBJ(&_5, EG(exception));
		Z_ADDREF_P(&_5);
		if (zephir_is_instance_of(&_5, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&g, &_5);
			ZEPHIR_INIT_NVAR(&g);
			ZVAL_NULL(&g);
			zephir_array_append(&r, &g, PH_SEPARATE, "stub/issue2924.zep", 132);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2924, twice)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_7 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, e, r, _0, _3, _4, _5, _6, _10, _11, _13, _1$$4, _2$$6, _8$$9, _9$$11, _12$$14;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$6);
	ZVAL_UNDEF(&_8$$9);
	ZVAL_UNDEF(&_9$$11);
	ZVAL_UNDEF(&_12$$14);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	zephir_fetch_params(1, 1, 0, &fails);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("LogicException"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_0);
			ZEPHIR_INIT_VAR(&_1$$4);
			ZVAL_STRING(&_1$$4, "logic");
			zephir_array_append(&r, &_1$$4, PH_SEPARATE, "stub/issue2924.zep", 145);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			if (zephir_is_instance_of(&_0, SL("RuntimeException"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(&e, &_0);
				ZEPHIR_CALL_METHOD_CACHED(&_2$$6, &e, "getMessage", &_zephir_call_cache[1]);
				zephir_check_call_status();
				zephir_array_append(&r, &_2$$6, PH_SEPARATE, "stub/issue2924.zep", 147);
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
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_STRING(&_4, "e");
	ZVAL_LONG(&_5, 40);
	ZEPHIR_CALL_FUNCTION(&_6, "str_repeat", &_7, 25, &_4, &_5);
	zephir_check_call_status();
	zephir_array_fast_append(&_3, &_6);
	ZEPHIR_CPY_WRT(&e, &_3);
	zephir_array_append(&r, &e, PH_SEPARATE, "stub/issue2924.zep", 150);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_2: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[2], fails);
		zephir_check_call_status_or_jump(try_end_2);

	try_end_2:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_4);
		ZVAL_OBJ(&_4, EG(exception));
		Z_ADDREF_P(&_4);
		if (zephir_is_instance_of(&_4, SL("LogicException"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_4);
			ZEPHIR_CALL_METHOD_CACHED(&_8$$9, &e, "getMessage", &_zephir_call_cache[3]);
			zephir_check_call_status();
			zephir_array_append(&r, &_8$$9, PH_SEPARATE, "stub/issue2924.zep", 154);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			if (zephir_is_instance_of(&_4, SL("RuntimeException"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(&e, &_4);
				ZEPHIR_CALL_METHOD_CACHED(&_9$$11, &e, "getMessage", &_zephir_call_cache[4]);
				zephir_check_call_status();
				zephir_array_append(&r, &_9$$11, PH_SEPARATE, "stub/issue2924.zep", 154);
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
	ZEPHIR_OBS_NVAR(&e);
	zephir_read_property_cached(&e, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 146, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &e, PH_SEPARATE, "stub/issue2924.zep", 157);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_3: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[5], fails);
		zephir_check_call_status_or_jump(try_end_3);

	try_end_3:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_10);
		ZVAL_OBJ(&_10, EG(exception));
		Z_ADDREF_P(&_10);
		ZEPHIR_INIT_VAR(&_11);
		if (zephir_is_instance_of(&_10, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&_11, &_10);
			ZEPHIR_INIT_VAR(&_12$$14);
			ZVAL_STRING(&_12$$14, "unnamed");
			zephir_array_append(&r, &_12$$14, PH_SEPARATE, "stub/issue2924.zep", 161);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &r);
	ZEPHIR_INIT_VAR(&_13);
	ZVAL_STRING(&_13, "z");
	ZVAL_LONG(&_5, 40);
	ZEPHIR_CALL_FUNCTION(&_6, "str_repeat", &_7, 25, &_13, &_5);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_6);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2924, parameter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, *e = NULL, e_sub, r, _0, _2, _3, _8, _9, _1$$4, _4$$7, _5$$7, _6$$9, _7$$9;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e_sub);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_4$$7);
	ZVAL_UNDEF(&_5$$7);
	ZVAL_UNDEF(&_6$$9);
	ZVAL_UNDEF(&_7$$9);
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(fails)
		Z_PARAM_ZVAL(e)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_fetch_params(1, 2, 0, &fails, &e);
	ZEPHIR_SEPARATE_PARAM(e);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(e, &_0);
			ZEPHIR_CALL_METHOD_CACHED(&_1$$4, e, "getMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			zephir_array_append(&r, &_1$$4, PH_SEPARATE, "stub/issue2924.zep", 174);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "text", &_zephir_call_cache[2], e);
	zephir_check_call_status();
	zephir_array_append(&r, &_2, PH_SEPARATE, "stub/issue2924.zep", 176);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_2: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[3], fails);
		zephir_check_call_status_or_jump(try_end_2);

	try_end_2:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_3);
		ZVAL_OBJ(&_3, EG(exception));
		Z_ADDREF_P(&_3);
		if (zephir_is_instance_of(&_3, SL("LogicException"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(e, &_3);
			ZEPHIR_INIT_VAR(&_4$$7);
			zephir_create_array(&_4$$7, 1, 0);
			ZEPHIR_CALL_METHOD_CACHED(&_5$$7, e, "getMessage", &_zephir_call_cache[4]);
			zephir_check_call_status();
			zephir_array_fast_append(&_4$$7, &_5$$7);
			ZEPHIR_CPY_WRT(e, &_4$$7);
		} else {
			if (zephir_is_instance_of(&_3, SL("RuntimeException"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(e, &_3);
				ZEPHIR_INIT_VAR(&_6$$9);
				zephir_create_array(&_6$$9, 1, 0);
				ZEPHIR_CALL_METHOD_CACHED(&_7$$9, e, "getMessage", &_zephir_call_cache[5]);
				zephir_check_call_status();
				zephir_array_fast_append(&_6$$9, &_7$$9);
				ZEPHIR_CPY_WRT(e, &_6$$9);
			} else {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	zephir_array_append(&r, e, PH_SEPARATE, "stub/issue2924.zep", 182);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_8);
	ZVAL_STRING(&_8, "e");
	ZVAL_LONG(&_9, 40);
	ZEPHIR_CALL_FUNCTION(e, "str_repeat", NULL, 25, &_8, &_9);
	zephir_check_call_status();
	zephir_array_append(&r, e, PH_SEPARATE, "stub/issue2924.zep", 184);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2924, byDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, *e = NULL, e_sub, *f = NULL, f_sub, __$null, _3, _4, _0, _1, _2;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e_sub);
	ZVAL_UNDEF(&f_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_ZVAL(fails)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(e)
		Z_PARAM_ZVAL(f)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 1, 2, &fails, &e, &f);
	if (!e) {
		e = &e_sub;
		ZEPHIR_CPY_WRT(e, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(e);
	}
	if (!f) {
		f = &f_sub;
		ZEPHIR_INIT_VAR(&_3);
		zephir_create_array(&_3, 2, 0);
		ZEPHIR_INIT_VAR(&_4);
		ZVAL_LONG(&_4, 1);
		zephir_array_fast_append(&_3, &_4);
		ZEPHIR_INIT_NVAR(&_4);
		ZVAL_LONG(&_4, 2);
		zephir_array_fast_append(&_3, &_4);
		ZEPHIR_CPY_WRT(f, &_3);
	} else {
		ZEPHIR_SEPARATE_PARAM(f);
	}
	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(e, &_0);
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}

	/* try_start_2: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[1], fails);
		zephir_check_call_status_or_jump(try_end_2);

	try_end_2:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_1);
		ZVAL_OBJ(&_1, EG(exception));
		Z_ADDREF_P(&_1);
		if (zephir_is_instance_of(&_1, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(f, &_1);
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "text", &_zephir_call_cache[2], e);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_2);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "text", &_zephir_call_cache[3], f);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_2);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2924, nested)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[14];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, *e = NULL, e_sub, r, _2, _10, _0$$3, _1$$5, _3$$7, _8$$7, _4$$8, _5$$8, _6$$8, _7$$8, _9$$9;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e_sub);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$5);
	ZVAL_UNDEF(&_3$$7);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_4$$8);
	ZVAL_UNDEF(&_5$$8);
	ZVAL_UNDEF(&_6$$8);
	ZVAL_UNDEF(&_7$$8);
	ZVAL_UNDEF(&_9$$9);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(fails)
		Z_PARAM_ZVAL(e)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 14, __func__);
	zephir_fetch_params(1, 2, 0, &fails, &e);
	ZEPHIR_SEPARATE_PARAM(e);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);

	/* try_start_1: */
		/* try_start_2: */

			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
			zephir_check_call_status_or_jump(try_end_2);

		try_end_2:

		if (EG(exception)) {
			ZEPHIR_INIT_VAR(&_0$$3);
			ZVAL_OBJ(&_0$$3, EG(exception));
			Z_ADDREF_P(&_0$$3);
			if (zephir_is_instance_of(&_0$$3, SL("LogicException"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(e, &_0$$3);
				ZEPHIR_INIT_VAR(&_1$$5);
				ZVAL_STRING(&_1$$5, "logic");
				zephir_array_append(&r, &_1$$5, PH_SEPARATE, "stub/issue2924.zep", 211);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
			} else {
				goto try_end_1;
			}
		}

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_2);
		ZVAL_OBJ(&_2, EG(exception));
		Z_ADDREF_P(&_2);
		if (zephir_is_instance_of(&_2, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(e, &_2);
			ZEPHIR_CALL_METHOD_CACHED(&_3$$7, e, "getMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			zephir_array_append(&r, &_3$$7, PH_SEPARATE, "stub/issue2924.zep", 214);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}

			/* try_start_3: */

				ZEPHIR_INIT_VAR(&_4$$8);
				object_init_ex(&_4$$8, spl_ce_LogicException);
				zephir_constructor_start(&_4$$8);
				ZEPHIR_INIT_VAR(&_5$$8);
				ZVAL_STRING(&_5$$8, "i");
				ZVAL_LONG(&_6$$8, 40);
				ZEPHIR_CALL_FUNCTION(&_7$$8, "str_repeat", NULL, 25, &_5$$8, &_6$$8);
				zephir_check_call_status_or_jump(try_end_3);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$8, "__construct", &_zephir_call_cache[2], &_7$$8);
				zephir_check_call_status_or_jump(try_end_3);
				zephir_constructor_finish(&_4$$8);
				zephir_throw_exception_debug(&_4$$8, "stub/issue2924.zep", 216);
				goto try_end_3;
			try_end_3:

			if (EG(exception)) {
				ZEPHIR_INIT_VAR(&_8$$7);
				ZVAL_OBJ(&_8$$7, EG(exception));
				Z_ADDREF_P(&_8$$7);
				if (zephir_is_instance_of(&_8$$7, SL("Exception"))) {
					zend_clear_exception();
					ZEPHIR_CPY_WRT(e, &_8$$7);
					ZEPHIR_CALL_METHOD_CACHED(&_9$$9, e, "getMessage", &_zephir_call_cache[3]);
					zephir_check_call_status();
					zephir_array_append(&r, &_9$$9, PH_SEPARATE, "stub/issue2924.zep", 218);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "text", &_zephir_call_cache[4], e);
	zephir_check_call_status();
	zephir_array_append(&r, &_10, PH_SEPARATE, "stub/issue2924.zep", 221);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2924, looped)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _4;
	HashPosition _2;
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, *e = NULL, e_sub, __$false, i, r, _1, *_3, _5$$4, _6$$3, _7$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e_sub);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(fails)
		Z_PARAM_ZVAL(e)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 2, 0, &fails, &e);
	ZEPHIR_SEPARATE_PARAM(e);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 4, 0);
	zephir_array_fast_append(&_0, &__$false);
	zephir_array_fast_append(&_0, fails);
	zephir_array_fast_append(&_0, &__$false);
	zephir_array_fast_append(&_0, fails);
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

			/* try_start_1: */

				ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], &i);
				zephir_check_call_status_or_jump(try_end_1);
				ZEPHIR_CALL_METHOD_CACHED(&_5$$4, this_ptr, "text", &_zephir_call_cache[1], e);
				zephir_check_call_status_or_jump(try_end_1);
				zephir_array_append(&r, &_5$$4, PH_SEPARATE, "stub/issue2924.zep", 233);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}

			try_end_1:

			if (EG(exception)) {
				ZEPHIR_INIT_NVAR(&_6$$3);
				ZVAL_OBJ(&_6$$3, EG(exception));
				Z_ADDREF_P(&_6$$3);
				if (zephir_is_instance_of(&_6$$3, SL("Exception"))) {
					zend_clear_exception();
					ZEPHIR_CPY_WRT(e, &_6$$3);
					ZEPHIR_CALL_METHOD_CACHED(&_7$$5, e, "getMessage", &_zephir_call_cache[2]);
					zephir_check_call_status();
					zephir_array_append(&r, &_7$$5, PH_SEPARATE, "stub/issue2924.zep", 235);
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
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2924, variadic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, e, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, -1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params_variadic(1, 1, 0, &fails);
	ZEPHIR_INIT_VAR(&e);
	zephir_get_args_from(&e, 1);
	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_0);
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_create_array(return_value, 1, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "text", &_zephir_call_cache[1], &e);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_1);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2924, typed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[17];
	zval _8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, *e = NULL, e_sub, *o = NULL, o_sub, *m = NULL, m_sub, *a = NULL, a_sub, r, _0, _2, _4, _6, _9, _10, _1$$4, _3$$7, _5$$10, _7$$13;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e_sub);
	ZVAL_UNDEF(&o_sub);
	ZVAL_UNDEF(&m_sub);
	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_3$$7);
	ZVAL_UNDEF(&_5$$10);
	ZVAL_UNDEF(&_7$$13);
	ZVAL_UNDEF(&_8);
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_ZVAL(fails)
		Z_PARAM_OBJECT_OF_CLASS(e, stub_issue2924_ce)
		Z_PARAM_OBJECT(o)
		Z_PARAM_ZVAL(m)
		Z_PARAM_OBJECT_OF_CLASS(a, spl_ce_ArrayObject)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 17, __func__);
	zephir_fetch_params(1, 5, 0, &fails, &e, &o, &m, &a);
	ZEPHIR_SEPARATE_PARAM(e);
	ZEPHIR_SEPARATE_PARAM(o);
	ZEPHIR_SEPARATE_PARAM(a);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(e, &_0);
			ZEPHIR_CALL_METHOD_CACHED(&_1$$4, e, "getMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			zephir_array_append(&r, &_1$$4, PH_SEPARATE, "stub/issue2924.zep", 259);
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

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[2], fails);
		zephir_check_call_status_or_jump(try_end_2);

	try_end_2:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_2);
		ZVAL_OBJ(&_2, EG(exception));
		Z_ADDREF_P(&_2);
		if (zephir_is_instance_of(&_2, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(o, &_2);
			ZEPHIR_CALL_METHOD_CACHED(&_3$$7, o, "getMessage", &_zephir_call_cache[3]);
			zephir_check_call_status();
			zephir_array_append(&r, &_3$$7, PH_SEPARATE, "stub/issue2924.zep", 264);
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

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[4], fails);
		zephir_check_call_status_or_jump(try_end_3);

	try_end_3:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_4);
		ZVAL_OBJ(&_4, EG(exception));
		Z_ADDREF_P(&_4);
		if (zephir_is_instance_of(&_4, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(m, &_4);
			ZEPHIR_CALL_METHOD_CACHED(&_5$$10, m, "getMessage", &_zephir_call_cache[5]);
			zephir_check_call_status();
			zephir_array_append(&r, &_5$$10, PH_SEPARATE, "stub/issue2924.zep", 269);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}

	/* try_start_4: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[6], fails);
		zephir_check_call_status_or_jump(try_end_4);

	try_end_4:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_6);
		ZVAL_OBJ(&_6, EG(exception));
		Z_ADDREF_P(&_6);
		if (zephir_is_instance_of(&_6, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(a, &_6);
			ZEPHIR_CALL_METHOD_CACHED(&_7$$13, a, "getMessage", &_zephir_call_cache[7]);
			zephir_check_call_status();
			zephir_array_append(&r, &_7$$13, PH_SEPARATE, "stub/issue2924.zep", 274);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_8);
	zephir_create_array(&_8, 4, 0);
	ZEPHIR_INIT_VAR(&_9);
	zephir_get_class(&_9, e, 0);
	zephir_array_fast_append(&_8, &_9);
	ZEPHIR_INIT_NVAR(&_9);
	zephir_get_class(&_9, o, 0);
	zephir_array_fast_append(&_8, &_9);
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "text", &_zephir_call_cache[8], m);
	zephir_check_call_status();
	zephir_array_fast_append(&_8, &_10);
	ZEPHIR_INIT_NVAR(&_9);
	zephir_get_class(&_9, a, 0);
	zephir_array_fast_append(&_8, &_9);
	zephir_array_append(&r, &_8, PH_SEPARATE, "stub/issue2924.zep", 276);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2924, known)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, a, b, c, x, r, _0, _1, _3, _5, _2$$8, _4$$11;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&x);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_2$$8);
	ZVAL_UNDEF(&_4$$11);
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	zephir_fetch_params(1, 1, 0, &fails);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&a);
	ZVAL_NULL(&a);

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&a, &_0);
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (zephir_is_true(&a)) {
		ZEPHIR_CALL_METHOD_CACHED(&x, &a, "getMessage", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_array_append(&r, &x, PH_SEPARATE, "stub/issue2924.zep", 292);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_issue2924_ce);
	if (zephir_has_constructor(&_1)) {
		zephir_constructor_start(&_1);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[2]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1);
	}

	ZEPHIR_CPY_WRT(&b, &_1);
	ZEPHIR_INIT_NVAR(&_1);

	/* try_start_2: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[3], fails);
		zephir_check_call_status_or_jump(try_end_2);

	try_end_2:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_OBJ(&_1, EG(exception));
		Z_ADDREF_P(&_1);
		if (zephir_is_instance_of(&_1, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&b, &_1);
			ZEPHIR_CALL_METHOD_CACHED(&_2$$8, &b, "getMessage", &_zephir_call_cache[4]);
			zephir_check_call_status();
			zephir_array_append(&r, &_2$$8, PH_SEPARATE, "stub/issue2924.zep", 298);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&c);
	zephir_create_array(&c, 2, 0);
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_LONG(&_3, 1);
	zephir_array_fast_append(&c, &_3);
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_LONG(&_3, 2);
	zephir_array_fast_append(&c, &_3);

	/* try_start_3: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[5], fails);
		zephir_check_call_status_or_jump(try_end_3);

	try_end_3:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_3);
		ZVAL_OBJ(&_3, EG(exception));
		Z_ADDREF_P(&_3);
		if (zephir_is_instance_of(&_3, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&c, &_3);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$11, &c, "getMessage", &_zephir_call_cache[6]);
			zephir_check_call_status();
			zephir_array_append(&r, &_4$$11, PH_SEPARATE, "stub/issue2924.zep", 304);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "text", &_zephir_call_cache[7], &c);
	zephir_check_call_status();
	zephir_array_append(&r, &_5, PH_SEPARATE, "stub/issue2924.zep", 306);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

/**
 * Locals the compiler would keep as C numbers but for what a catch does.
 */
PHP_METHOD(Stub_Issue2924, numbers)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, a, b, c, d, e, f, _0, _1, _2, _3, _5, _4$$10;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&d);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&f);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_4$$10);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_fetch_params(1, 1, 0, &fails);
	ZEPHIR_INIT_VAR(&a);
	ZVAL_LONG(&a, 1);
	ZEPHIR_INIT_VAR(&b);
	ZVAL_BOOL(&b, 1);
	ZEPHIR_INIT_VAR(&c);
	ZVAL_LONG(&c, 1);
	ZEPHIR_INIT_VAR(&d);
	ZVAL_LONG(&d, 5);
	ZEPHIR_INIT_VAR(&e);
	ZVAL_BOOL(&e, 0);
	ZEPHIR_INIT_VAR(&f);
	ZVAL_LONG(&f, 3);

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		ZEPHIR_INIT_VAR(&_1);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&_1, &_0);
			ZEPHIR_INIT_NVAR(&a);
			ZVAL_DOUBLE(&a, 2.5);
			ZEPHIR_INIT_NVAR(&b);
			ZVAL_LONG(&b, 7);
			ZEPHIR_INIT_NVAR(&c);
			ZVAL_STRING(&c, "failed");
			ZEPHIR_INIT_NVAR(&d);
			ZVAL_NULL(&d);
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}

	/* try_start_2: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[1], fails);
		zephir_check_call_status_or_jump(try_end_2);

	try_end_2:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_2);
		ZVAL_OBJ(&_2, EG(exception));
		Z_ADDREF_P(&_2);
		if (zephir_is_instance_of(&_2, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_2);
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}

	/* try_start_3: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[2], fails);
		zephir_check_call_status_or_jump(try_end_3);

	try_end_3:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_3);
		ZVAL_OBJ(&_3, EG(exception));
		Z_ADDREF_P(&_3);
		if (zephir_is_instance_of(&_3, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&f, &_3);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$10, &f, "getMessage", &_zephir_call_cache[3]);
			zephir_check_call_status();
			ZEPHIR_CPY_WRT(&f, &_4$$10);
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_create_array(return_value, 6, 0);
	zephir_array_fast_append(return_value, &a);
	zephir_array_fast_append(return_value, &b);
	zephir_array_fast_append(return_value, &c);
	zephir_array_fast_append(return_value, &d);
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "text", &_zephir_call_cache[4], &e);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_5);
	zephir_array_fast_append(return_value, &f);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2924, staticVariable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, last, before, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&last);
	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&last);
	ZVAL_NULL(&last);
	zephir_fetch_params(1, 1, 0, &fails);
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&last, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			zephir_static_init(&last, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&before, this_ptr, "text", &_zephir_call_cache[0], Z_REFVAL_P(&last));
	zephir_check_call_status();

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[1], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(Z_REFVAL_P(&last), &_0);
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&before);
}

PHP_METHOD(Stub_Issue2924, captured)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_5 = NULL;
	zval *fails, fails_sub, e, v, f, r, _0, _1, _2, _3, _4, _6, _7;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&f);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	zephir_memory_observe(&e);
	zephir_make_local_reference(&e);
	zephir_fetch_params(1, 1, 0, &fails);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "e");
	ZVAL_LONG(&_3, 40);
	ZEPHIR_CALL_FUNCTION(&_4, "str_repeat", &_5, 25, &_2, &_3);
	zephir_release_temporaries(1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_1, &_4);
	ZEPHIR_CPY_WRT(&_0, &_1);
	zephir_reference_assign(&e, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(3, &_0, &_1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&v);
	zephir_create_array(&v, 1, 0);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "v");
	ZVAL_LONG(&_3, 40);
	ZEPHIR_CALL_FUNCTION(&_4, "str_repeat", &_5, 25, &_2, &_3);
	zephir_release_temporaries(1, &_2);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&v, &_4);
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	object_init_ex(&_2, stub_96__closure_ce);
	zephir_update_property_reference_fast(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "e"), &e);
	zephir_update_property_zval_cached(&_2, ZEPHIR_INTERNED(_zephir_interned[1], "v"), 0, &v);
	ZEPHIR_INIT_VAR(&f);
	zephir_create_closure_bound(&f, &_2, NULL, stub_96__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_ZVAL_FUNCTION(&_4, &f, NULL, 0, this_ptr, fails);
	zephir_check_call_status();
	zephir_array_append(&r, &_4, PH_SEPARATE, "stub/issue2924.zep", 369);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "text", &_zephir_call_cache[0], Z_REFVAL_P(&e));
	zephir_check_call_status();
	zephir_array_append(&r, &_6, PH_SEPARATE, "stub/issue2924.zep", 370);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &v, PH_SEPARATE, "stub/issue2924.zep", 371);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_BOOL(&_3, 0);
	ZEPHIR_CALL_ZVAL_FUNCTION(&_7, &f, NULL, 0, this_ptr, &_3);
	zephir_check_call_status();
	zephir_array_append(&r, &_7, PH_SEPARATE, "stub/issue2924.zep", 372);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2924, generated)
{
	zval *fails, fails_sub, *e, e_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(fails)
		Z_PARAM_ZVAL(e)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &fails, &e);
	zephir_generator_create(return_value, this_ptr, stub_issue2924_ce, zep_Stub_Issue2924_zephir_gen_step_generated, 2);
	zephir_generator_slot_set(return_value, 0, fails);
	zephir_generator_slot_set(return_value, 1, e);
	return;
}

PHP_METHOD(Stub_Issue2924, byReference)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, *e_byref, e_byref_sub, e, _0, _1, _2$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e_byref_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(fails)
		Z_PARAM_ZVAL(e_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&e);
	zephir_make_local_reference(&e);
	zephir_fetch_params(1, 2, 0, &fails, &e_byref);
	zephir_reference_bind(&e, e_byref);
	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&_1, &_0);
			ZEPHIR_INIT_VAR(&_2$$4);
			ZEPHIR_CPY_WRT(&_2$$4, &_1);
			zephir_reference_assign(&e, &_2$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_RETURN_CALL_METHOD_CACHED(Z_REFVAL_P(&e), "getMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			RETURN_MM();
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_MM_STRING("none");
}

PHP_METHOD(Stub_Issue2924, byReferenceLater)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fails, fails_sub, *e_byref, e_byref_sub, e, _0, _1, _4, _5, _6, _7, _8, _2$$4, _3$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&e_byref_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(fails)
		Z_PARAM_ZVAL(e_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	zephir_memory_observe(&e);
	zephir_make_local_reference(&e);
	zephir_fetch_params(1, 2, 0, &fails, &e_byref);
	zephir_reference_bind(&e, e_byref);
	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&_1, &_0);
			ZEPHIR_INIT_VAR(&_2$$4);
			ZEPHIR_CPY_WRT(&_2$$4, &_1);
			zephir_reference_assign(&e, &_2$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_3$$4);
			ZEPHIR_CALL_METHOD_CACHED(&_3$$4, Z_REFVAL_P(&e), "getMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			zephir_reference_assign(&e, &_3$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_4);
	ZEPHIR_INIT_VAR(&_5);
	zephir_create_array(&_5, 2, 0);
	zephir_array_fast_append(&_5, Z_REFVAL_P(&e));
	ZEPHIR_INIT_VAR(&_6);
	ZVAL_STRING(&_6, "z");
	ZVAL_LONG(&_7, 40);
	ZEPHIR_CALL_FUNCTION(&_8, "str_repeat", NULL, 25, &_6, &_7);
	zephir_check_call_status();
	zephir_array_fast_append(&_5, &_8);
	ZEPHIR_CPY_WRT(&_4, &_5);
	zephir_reference_assign(&e, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2924, references)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[25];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_3 = NULL;
	zval *fails, fails_sub, a, b, e, y, r, _0, _1, _2, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _15, _16, _17, _18, _19, _14$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fails_sub);
	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&y);
	ZVAL_UNDEF(&r);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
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
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_14$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fails)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 25, __func__);
	zephir_memory_observe(&y);
	zephir_make_local_reference(&y);
	zephir_memory_observe(&e);
	zephir_make_local_reference(&e);
	zephir_memory_observe(&b);
	zephir_make_local_reference(&b);
	zephir_memory_observe(&a);
	zephir_make_local_reference(&a);
	zephir_fetch_params(1, 1, 0, &fails);
	ZEPHIR_INIT_VAR(&r);
	array_init(&r);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "a");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_0, "str_repeat", &_3, 25, &_1, &_2);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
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
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "byReference", &_zephir_call_cache[0], fails, &a);
	zephir_check_call_status();
	zephir_array_append(&r, &_4, PH_SEPARATE, "stub/issue2924.zep", 416);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "text", &_zephir_call_cache[1], Z_REFVAL_P(&a));
	zephir_check_call_status();
	zephir_array_append(&r, &_5, PH_SEPARATE, "stub/issue2924.zep", 417);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "p");
	ZVAL_LONG(&_2, 40);
	ZEPHIR_CALL_FUNCTION(&_6, "str_repeat", &_3, 25, &_1, &_2);
	zephir_release_temporaries(1, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 146, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_8);
	zephir_property_reference_cached(&_8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 146);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_8);
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "byReference", &_zephir_call_cache[2], fails, &_8);
	zephir_release_temporaries(1, &_8);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, &_7, PH_SEPARATE, "stub/issue2924.zep", 419);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "str"), 146, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_9, this_ptr, "text", &_zephir_call_cache[3], &_2);
	zephir_check_call_status();
	zephir_array_append(&r, &_9, PH_SEPARATE, "stub/issue2924.zep", 420);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_9);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_INIT_VAR(&_10);
	ZVAL_STRING(&_10, "b");
	ZVAL_LONG(&_11, 40);
	ZEPHIR_CALL_FUNCTION(&_1, "str_repeat", &_3, 25, &_10, &_11);
	zephir_release_temporaries(1, &_10);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_assign(&b, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "byReferenceLater", &_zephir_call_cache[4], fails, &b);
	zephir_check_call_status();
	zephir_array_append(&r, Z_REFVAL_P(&b), PH_SEPARATE, "stub/issue2924.zep", 423);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_10);
	ZEPHIR_INIT_VAR(&_12);
	ZVAL_STRING(&_12, "e");
	ZVAL_LONG(&_11, 40);
	ZEPHIR_CALL_FUNCTION(&_10, "str_repeat", &_3, 25, &_12, &_11);
	zephir_release_temporaries(1, &_12);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_assign(&e, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_reference_bind(&y, &e);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[5], fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_12);
		ZVAL_OBJ(&_12, EG(exception));
		Z_ADDREF_P(&_12);
		if (zephir_is_instance_of(&_12, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&_13, &_12);
			ZEPHIR_INIT_VAR(&_14$$4);
			ZEPHIR_CPY_WRT(&_14$$4, &_13);
			zephir_reference_assign(&e, &_14$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_release_temporaries(1, &_14$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_release_temporaries(1, &_12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_15, this_ptr, "text", &_zephir_call_cache[6], Z_REFVAL_P(&y));
	zephir_check_call_status();
	zephir_array_append(&r, &_15, PH_SEPARATE, "stub/issue2924.zep", 430);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_15);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_16);
	ZEPHIR_INIT_VAR(&_17);
	zephir_create_array(&_17, 1, 0);
	ZEPHIR_INIT_VAR(&_18);
	ZVAL_STRING(&_18, "f");
	ZVAL_LONG(&_11, 40);
	ZEPHIR_CALL_FUNCTION(&_19, "str_repeat", &_3, 25, &_18, &_11);
	zephir_release_temporaries(1, &_18);
	zephir_check_call_status();
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_17, &_19);
	ZEPHIR_CPY_WRT(&_16, &_17);
	zephir_reference_assign(&e, &_16);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(3, &_16, &_17, &_19);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_append(&r, Z_REFVAL_P(&y), PH_SEPARATE, "stub/issue2924.zep", 432);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&r);
}

PHP_METHOD(Stub_Issue2924, text)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *e, e_sub, _0, _2, _3;

	ZVAL_UNDEF(&e_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(e)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &e);
	ZEPHIR_INIT_VAR(&_0);
	_1 = (Z_TYPE_P(e) == IS_OBJECT);
	if (_1) {
		_1 = zephir_is_instance_of(e, SL("Exception"));
	}
	if (_1) {
		ZEPHIR_INIT_VAR(&_2);
		zephir_get_class(&_2, e, 0);
		ZEPHIR_CALL_METHOD_CACHED(&_3, e, "getMessage", &_zephir_call_cache[0]);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_0);
		ZEPHIR_CONCAT_VSV(&_0, &_2, ": ", &_3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_CPY_WRT(&_0, e);
	}
	RETURN_CCTOR(&_0);
}

void zep_Stub_Issue2924_zephir_gen_step_generated(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval fails, e, *zephir_gen, zephir_gen_sub, _0, _1, _4, _2$$4, _3$$4;
		ZVAL_UNDEF(&fails);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 7);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 0, &fails);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &e);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 2, &_0);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 3, &_1);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 4, &_2$$4);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 5, &_3$$4);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 6, &_4);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		case 3: goto zephir_yield_resume_3;
		case 4: goto zephir_yield_resume_4;
		default: break;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_generator_yield(zephir_gen, NULL, &_0, 1);
	zephir_generator_slot_set(zephir_gen, 0, &fails);
		zephir_generator_slot_set(zephir_gen, 1, &e);
		zephir_generator_slot_set(zephir_gen, 2, &_0);
		zephir_generator_slot_set(zephir_gen, 3, &_1);
		zephir_generator_slot_set(zephir_gen, 4, &_2$$4);
		zephir_generator_slot_set(zephir_gen, 5, &_3$$4);
		zephir_generator_slot_set(zephir_gen, 6, &_4);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fail", &_zephir_call_cache[0], &fails);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_OBJ(&_1, EG(exception));
		Z_ADDREF_P(&_1);
		if (zephir_is_instance_of(&_1, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_1);
			ZEPHIR_INIT_NVAR(&_2$$4);
			zephir_create_array(&_2$$4, 1, 0);
			ZEPHIR_CALL_METHOD_CACHED(&_3$$4, &e, "getMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			zephir_array_fast_append(&_2$$4, &_3$$4);
			ZEPHIR_CPY_WRT(&e, &_2$$4);
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_generator_yield(zephir_gen, NULL, &e, 2);
	zephir_generator_slot_set(zephir_gen, 0, &fails);
		zephir_generator_slot_set(zephir_gen, 1, &e);
		zephir_generator_slot_set(zephir_gen, 2, &_0);
		zephir_generator_slot_set(zephir_gen, 3, &_1);
		zephir_generator_slot_set(zephir_gen, 4, &_2$$4);
		zephir_generator_slot_set(zephir_gen, 5, &_3$$4);
		zephir_generator_slot_set(zephir_gen, 6, &_4);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_LONG(&_4, 2);
	zephir_generator_yield(zephir_gen, NULL, &_4, 3);
	zephir_generator_slot_set(zephir_gen, 0, &fails);
		zephir_generator_slot_set(zephir_gen, 1, &e);
		zephir_generator_slot_set(zephir_gen, 2, &_0);
		zephir_generator_slot_set(zephir_gen, 3, &_1);
		zephir_generator_slot_set(zephir_gen, 4, &_2$$4);
		zephir_generator_slot_set(zephir_gen, 5, &_3$$4);
		zephir_generator_slot_set(zephir_gen, 6, &_4);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_3:;
	zephir_generator_yield(zephir_gen, NULL, &e, 4);
	zephir_generator_slot_set(zephir_gen, 0, &fails);
		zephir_generator_slot_set(zephir_gen, 1, &e);
		zephir_generator_slot_set(zephir_gen, 2, &_0);
		zephir_generator_slot_set(zephir_gen, 3, &_1);
		zephir_generator_slot_set(zephir_gen, 4, &_2$$4);
		zephir_generator_slot_set(zephir_gen, 5, &_3$$4);
		zephir_generator_slot_set(zephir_gen, 6, &_4);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_4:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

