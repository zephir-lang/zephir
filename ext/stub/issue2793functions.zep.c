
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
#include "kernel/array.h"
#include "kernel/object.h"
#include "kernel/concat.h"
#include "kernel/operators.h"


/**
 * Calls of a function known when the extension is compiled: from a loop, a
 * site with its own cache variable and the function's slot; outside one, a
 * site with the slot only.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2793
 */
ZEPHIR_INIT_CLASS(Stub_Issue2793Functions)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2793Functions, stub, issue2793functions, stub_issue2793functions_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue2793Functions, inLoop)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_1 = NULL;
	zend_long n, i;
	zval s_zv, *n_param = NULL, e, out, _0$$4, _2$$3, _3$$5, _4$$5, _5$$5;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&out);
	ZVAL_UNDEF(&_0$$4);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_5$$5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(s)
		Z_PARAM_LONG(n)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	n_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	ZEPHIR_INIT_VAR(&out);
	array_init(&out);
	i = 0;
	while (1) {
		if (!(i < n)) {
			break;
		}

		/* try_start_1: */

			ZEPHIR_CALL_FUNCTION(&_0$$4, "strrev", &_1, 28, &s_zv);
			zephir_check_call_status_or_jump(try_end_1);
			zephir_array_append(&out, &_0$$4, PH_SEPARATE, "stub/issue2793functions.zep", 19);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}

		try_end_1:

		if (EG(exception)) {
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZVAL_OBJ(&_2$$3, EG(exception));
			Z_ADDREF_P(&_2$$3);
			if (zephir_is_instance_of(&_2$$3, SL("Throwable"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(&e, &_2$$3);
				ZEPHIR_INIT_NVAR(&_3$$5);
				zephir_get_class(&_3$$5, &e, 0);
				ZEPHIR_CALL_METHOD_CACHED(&_4$$5, &e, "getMessage", &_zephir_call_cache[0]);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_5$$5);
				ZEPHIR_CONCAT_VSV(&_5$$5, &_3$$5, ": ", &_4$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&out, &_5$$5, PH_SEPARATE, "stub/issue2793functions.zep", 21);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		i++;
	}
	RETURN_CCTOR(&out);
}

PHP_METHOD(Stub_Issue2793Functions, once)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval s_zv;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	ZEPHIR_RETURN_CALL_FUNCTION("strrev", NULL, 28, &s_zv);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2793Functions, onceMore)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval s_zv;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	ZEPHIR_RETURN_CALL_FUNCTION("strrev", NULL, 28, &s_zv);
	zephir_check_call_status();
	RETURN_MM();
}

