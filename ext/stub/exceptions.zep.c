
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
#include "kernel/exception.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/concat.h"
#include "ext/spl/spl_exceptions.h"


ZEPHIR_INIT_CLASS(Stub_Exceptions)
{
	ZEPHIR_REGISTER_CLASS(Stub, Exceptions, stub, exceptions, stub_exceptions_method_entry, 0);

	zend_declare_property_null(stub_exceptions_ce, SL("internalExceptionCallable"), ZEND_ACC_PUBLIC);
	zend_declare_property_null(stub_exceptions_ce, SL("exceptionCallable"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(Stub_Exceptions, testException1)
{

	ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(stub_exception_ce, "hello1", "stub/exceptions.zep", 11);
	return;
}

PHP_METHOD(Stub_Exceptions, testExceptionStringEscape)
{

	ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(stub_exception_ce, "hello \"simple code\" test", "stub/exceptions.zep", 16);
	return;
}

PHP_METHOD(Stub_Exceptions, testException2)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval msg, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&msg);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&msg);
	ZVAL_STRING(&msg, "hello2");
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_exception_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &msg);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	zephir_throw_exception_debug(&_0, "stub/exceptions.zep", 23);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Exceptions, testException3)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval ex, msg, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&ex);
	ZVAL_UNDEF(&msg);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&msg);
	ZVAL_STRING(&msg, "hello3");
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_exception_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &msg);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CPY_WRT(&ex, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_throw_exception_debug(&ex, "stub/exceptions.zep", 31);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Exceptions, getException)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	object_init_ex(return_value, stub_exception_ce);
	zephir_constructor_start(return_value);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "hello4");
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

PHP_METHOD(Stub_Exceptions, testException4)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getException", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_throw_exception_debug(&_0, "stub/exceptions.zep", 41);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Exceptions, testException5)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval exception, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&exception);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_exception_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "hello5");
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CPY_WRT(&exception, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_throw_exception_debug(&exception, "stub/exceptions.zep", 49);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Exceptions, testExceptionLiteral)
{
	zval type_zv;
	zend_string *type = NULL;

	ZVAL_UNDEF(&type_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(type)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&type_zv, type);
	if (ZEPHIR_IS_STRING(&type_zv, "string")) { goto zephir_switch_0_clause_0; }
	if (ZEPHIR_IS_STRING(&type_zv, "char")) { goto zephir_switch_0_clause_1; }
	if (ZEPHIR_IS_STRING(&type_zv, "int")) { goto zephir_switch_0_clause_2; }
	if (ZEPHIR_IS_STRING(&type_zv, "double")) { goto zephir_switch_0_clause_3; }
	goto zephir_switch_0_end;
	zephir_switch_0_clause_0: ;
		ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(stub_exception_ce, "Test", "stub/exceptions.zep", 56);
		return;
	zephir_switch_0_clause_1: ;
		ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(stub_exception_ce, "t", "stub/exceptions.zep", 58);
		return;
	zephir_switch_0_clause_2: ;
		ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(stub_exception_ce, "123", "stub/exceptions.zep", 60);
		return;
	zephir_switch_0_clause_3: ;
		ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(stub_exception_ce, "123.123", "stub/exceptions.zep", 62);
		return;
	zephir_switch_0_end: ;

}

PHP_METHOD(Stub_Exceptions, testExceptionSprintf)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, _0, _1;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "Hello, %s");
	ZEPHIR_CALL_FUNCTION(&_1, "sprintf", NULL, 20, &_0, &name_zv);
	zephir_check_call_status();
	zephir_throw_exception_debug(&_1, "stub/exceptions.zep", 68);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Exceptions, testExceptionConcat)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval framework_zv, language_zv;
	zend_string *framework = NULL, *language = NULL;

	ZVAL_UNDEF(&framework_zv);
	ZVAL_UNDEF(&language_zv);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(framework)
		Z_PARAM_STR(language)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&framework_zv);
	ZVAL_STR_COPY(&framework_zv, framework);
	zephir_memory_observe(&language_zv);
	ZVAL_STR_COPY(&language_zv, language);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_SVSV(&_0, "Framework ", &framework_zv, " written using ", &language_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_throw_exception_debug(&_0, "stub/exceptions.zep", 73);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Exceptions, testExceptionRethrow)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval e, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "testException1", &_zephir_call_cache[0]);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_0);
			zephir_throw_exception_debug(&e, "stub/exceptions.zep", 83);
			ZEPHIR_MM_RESTORE();
			return;
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Exceptions, testMultiException)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zend_bool _1$$4, _3$$7, _5$$10, _7$$13;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *returnValue, returnValue_sub, *exception, exception_sub, e, f, iexc, exc, _0, _2$$4, _4$$7, _6$$10, _8$$13;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&returnValue_sub);
	ZVAL_UNDEF(&exception_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&f);
	ZVAL_UNDEF(&iexc);
	ZVAL_UNDEF(&exc);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_4$$7);
	ZVAL_UNDEF(&_6$$10);
	ZVAL_UNDEF(&_8$$13);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(returnValue)
		Z_PARAM_ZVAL(exception)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	zephir_fetch_params(1, 2, 0, &returnValue, &exception);
	zephir_memory_observe(&iexc);
	zephir_read_property_cached(&iexc, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "internalExceptionCallable"), 45, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&exc);
	zephir_read_property_cached(&exc, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "exceptionCallable"), 46, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_1: */

		zephir_throw_exception_debug(exception, "stub/exceptions.zep", 95);
		goto try_end_1;
	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_instance_of_ev(&_0, stub_exception_ce)) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_0);
			_1$$4 = zephir_is_callable(&iexc);
			if (_1$$4) {
				ZEPHIR_CALL_ZVAL_FUNCTION(&_2$$4, &iexc, NULL, 0);
				zephir_check_call_status();
				_1$$4 = ZEPHIR_IS_FALSE_IDENTICAL(&_2$$4);
			}
			if (_1$$4) {
			} else {
				zephir_throw_exception_debug(&e, "stub/exceptions.zep", 101);
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			if (zephir_is_instance_of(&_0, SL("Exception"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(&e, &_0);
				_3$$7 = zephir_is_callable(&exc);
				if (_3$$7) {
					ZEPHIR_CALL_ZVAL_FUNCTION(&_4$$7, &exc, NULL, 0);
					zephir_check_call_status();
					_3$$7 = ZEPHIR_IS_FALSE_IDENTICAL(&_4$$7);
				}
				if (_3$$7) {
				} else {
					zephir_throw_exception_debug(&e, "stub/exceptions.zep", 108);
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				if (zephir_is_instance_of(&_0, SL("RuntimeError"))) {
					zend_clear_exception();
					ZEPHIR_CPY_WRT(&f, &_0);
					_5$$10 = zephir_is_callable(&exc);
					if (_5$$10) {
						ZEPHIR_CALL_ZVAL_FUNCTION(&_6$$10, &exc, NULL, 0);
						zephir_check_call_status();
						_5$$10 = ZEPHIR_IS_FALSE_IDENTICAL(&_6$$10);
					}
					if (_5$$10) {
					} else {
						zephir_throw_exception_debug(&f, "stub/exceptions.zep", 115);
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					if (zephir_is_instance_of(&_0, SL("LogicError"))) {
						zend_clear_exception();
						ZEPHIR_CPY_WRT(&f, &_0);
						_7$$13 = zephir_is_callable(&exc);
						if (_7$$13) {
							ZEPHIR_CALL_ZVAL_FUNCTION(&_8$$13, &exc, NULL, 0);
							zephir_check_call_status();
							_7$$13 = ZEPHIR_IS_FALSE_IDENTICAL(&_8$$13);
						}
						if (_7$$13) {
						} else {
							zephir_throw_exception_debug(&f, "stub/exceptions.zep", 115);
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
		}
	}
	RETVAL_ZVAL(returnValue, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Exceptions, issue1325)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval e, status, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&status);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(&status, this_ptr, "doNoopException", &_zephir_call_cache[0]);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Exception"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_0);
			ZEPHIR_INIT_NVAR(&status);
			ZVAL_STRING(&status, "woop");
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_MM_LONG(1);
}

PHP_METHOD(Stub_Exceptions, doNoopException)
{

	ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(zend_ce_exception, "I am exception", "stub/exceptions.zep", 140);
	return;
}

PHP_METHOD(Stub_Exceptions, throwTypeError)
{

	ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(zend_ce_type_error, "a type error", "stub/exceptions.zep", 145);
	return;
}

PHP_METHOD(Stub_Exceptions, throwTypeErrorOfVariable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval message_zv, _0;
	zend_string *message = NULL;

	ZVAL_UNDEF(&message_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(message)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&message_zv);
	ZVAL_STR_COPY(&message_zv, message);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, zend_ce_type_error);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &message_zv);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	zephir_throw_exception_debug(&_0, "stub/exceptions.zep", 150);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Exceptions, throwValueErrorWithCode)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, zend_ce_value_error);
	zephir_constructor_start(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "a value error");
	ZVAL_LONG(&_2, 5);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &_1, &_2);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	zephir_throw_exception_debug(&_0, "stub/exceptions.zep", 155);
	ZEPHIR_MM_RESTORE();
	return;
}

PHP_METHOD(Stub_Exceptions, throwRuntimeException)
{

	ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(spl_ce_RuntimeException, "a runtime exception", "stub/exceptions.zep", 160);
	return;
}

