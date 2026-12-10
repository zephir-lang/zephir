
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
#include "kernel/string.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/object.h"
#include "kernel/array.h"
#include "kernel/fcall.h"


/**
 * A char, a literal or a `char` variable, compares with a string, such as a
 * string offset, as that 1-character string, and with any other value as
 * its byte. A string literal compares with any value as PHP does.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2773
 */
ZEPHIR_INIT_CLASS(Stub_Issue2773)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2773, stub, issue2773, stub_issue2773_method_entry, 0);

	zend_declare_property_bool(stub_issue2773_ce, SL("reached"), 0, ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue2773, isAbsolutePath)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	unsigned char _1;
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval path_zv, _2;
	zend_string *path = NULL;

	ZVAL_UNDEF(&path_zv);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(path)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&path_zv);
	ZVAL_STR_COPY(&path_zv, path);
	_0 = zephir_fast_strlen_ev(&path_zv) >= 1;
	if (_0) {
		ZEPHIR_INIT_VAR(&_2);
		zephir_string_offset_read(&_2, &path_zv, 0, PH_NOISY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_0 = ZEPHIR_IS_CHAR(&_2, '/');
	}
	RETURN_MM_BOOL(_0);
}

PHP_METHOD(Stub_Issue2773, isRelativePath)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	unsigned char _1;
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval path_zv, _2;
	zend_string *path = NULL;

	ZVAL_UNDEF(&path_zv);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(path)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&path_zv);
	ZVAL_STR_COPY(&path_zv, path);
	_0 = zephir_fast_strlen_ev(&path_zv) >= 1;
	if (_0) {
		ZEPHIR_INIT_VAR(&_2);
		zephir_string_offset_read(&_2, &path_zv, 0, PH_NOISY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_0 = !ZEPHIR_IS_CHAR(&_2, '/');
	}
	RETURN_MM_BOOL(_0);
}

PHP_METHOD(Stub_Issue2773, startsWithSlash)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *s, s_sub, _0;

	ZVAL_UNDEF(&s_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &s);
	zephir_memory_observe(&_0);
	zephir_array_fetch_long(&_0, s, 0, PH_NOISY, "stub/issue2773.zep", 26);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(ZEPHIR_IS_CHAR(&_0, '/'));
}

PHP_METHOD(Stub_Issue2773, startsWithLowercase)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *s, s_sub, _0, _2;

	ZVAL_UNDEF(&s_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &s);
	zephir_memory_observe(&_0);
	zephir_array_fetch_long(&_0, s, 0, PH_NOISY, "stub/issue2773.zep", 31);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = ZEPHIR_GE_CHAR(&_0, 'a');
	if (_1) {
		zephir_memory_observe(&_2);
		zephir_array_fetch_long(&_2, s, 0, PH_NOISY, "stub/issue2773.zep", 31);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_1 = ZEPHIR_LE_CHAR(&_2, 'z');
	}
	RETURN_MM_BOOL(_1);
}

PHP_METHOD(Stub_Issue2773, startsWithSlashIdentical)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *s, s_sub, _0;

	ZVAL_UNDEF(&s_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &s);
	zephir_memory_observe(&_0);
	zephir_array_fetch_long(&_0, s, 0, PH_NOISY, "stub/issue2773.zep", 36);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(ZEPHIR_IS_CHAR_IDENTICAL(&_0, '/'));
}

PHP_METHOD(Stub_Issue2773, firstKind)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *s, s_sub, _0;

	ZVAL_UNDEF(&s_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &s);
	zephir_memory_observe(&_0);
	zephir_array_fetch_long(&_0, s, 0, PH_NOISY, "stub/issue2773.zep", 41);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_CHAR(&_0, '/')) { goto zephir_switch_0_clause_0; }
	if (ZEPHIR_IS_CHAR(&_0, '.')) { goto zephir_switch_0_clause_1; }
	goto zephir_switch_0_end;
	zephir_switch_0_clause_0: ;
		RETURN_MM_STRING("slash");
	zephir_switch_0_clause_1: ;
		RETURN_MM_STRING("dot");
	zephir_switch_0_end: ;

	RETURN_MM_STRING("other");
}

PHP_METHOD(Stub_Issue2773, countA)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, count;
	zval *s, s_sub, c, *_0, _1, _2, *_3, _4;

	ZVAL_UNDEF(&s_sub);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &s);
	count = 0;
	if (Z_TYPE_P(s) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_1);
		zephir_string_to_char_array(&_1, s);
		_0 = &_1;
	} else {
		_0 = s;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_COPY(&_2, _0);
	zephir_is_iterable(&_2, 0, "stub/issue2773.zep", 63);
	if (Z_TYPE_P(&_2) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(&_2), _3)
		{
			ZEPHIR_INIT_NVAR(&c);
			ZVAL_COPY(&c, _3);
			if (ZEPHIR_IS_CHAR(&c, 'a')) {
				count++;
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
			ZEPHIR_CALL_METHOD_CACHED(&c, &_2, "current", &_zephir_call_cache[3]);
			zephir_check_call_status();
				if (ZEPHIR_IS_CHAR(&c, 'a')) {
					count++;
				}
		}
	}
	ZEPHIR_INIT_NVAR(&_2);
	RETURN_MM_LONG(count);
}

PHP_METHOD(Stub_Issue2773, countAInString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, count;
	zval s_zv, c, *_0, _1, _2, *_3, _4;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	count = 0;
	if (Z_TYPE_P(&s_zv) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_1);
		zephir_string_to_char_array(&_1, &s_zv);
		_0 = &_1;
	} else {
		_0 = &s_zv;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_COPY(&_2, _0);
	zephir_is_iterable(&_2, 0, "stub/issue2773.zep", 77);
	if (Z_TYPE_P(&_2) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(&_2), _3)
		{
			ZEPHIR_INIT_NVAR(&c);
			ZVAL_COPY(&c, _3);
			if (ZEPHIR_IS_CHAR(&c, 'a')) {
				count++;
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
			ZEPHIR_CALL_METHOD_CACHED(&c, &_2, "current", &_zephir_call_cache[3]);
			zephir_check_call_status();
				if (ZEPHIR_IS_CHAR(&c, 'a')) {
					count++;
				}
		}
	}
	ZEPHIR_INIT_NVAR(&_2);
	RETURN_MM_LONG(count);
}

PHP_METHOD(Stub_Issue2773, charactersOfString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _7;
	zend_ulong _4;
	zval characters;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval s_zv, k, c, *_0, _1, _2, *_3, _6;
	zend_string *s = NULL, *_5;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&c);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&characters);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	ZEPHIR_INIT_VAR(&characters);
	array_init(&characters);
	if (Z_TYPE_P(&s_zv) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_1);
		zephir_string_to_char_array(&_1, &s_zv);
		_0 = &_1;
	} else {
		_0 = &s_zv;
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_COPY(&_2, _0);
	zephir_is_iterable(&_2, 0, "stub/issue2773.zep", 89);
	if (Z_TYPE_P(&_2) == IS_ARRAY) {
		ZEND_HASH_FOREACH_KEY_VAL(Z_ARRVAL_P(&_2), _4, _5, _3)
		{
			ZEPHIR_INIT_NVAR(&k);
			if (_5 != NULL) { 
				ZVAL_STR_COPY(&k, _5);
			} else {
				ZVAL_LONG(&k, _4);
			}
			ZEPHIR_INIT_NVAR(&c);
			ZVAL_COPY(&c, _3);
			zephir_array_update_zval(&characters, &k, &c, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "rewind", &_zephir_call_cache[0]);
		zephir_check_call_status();
		_7 = 1;
		while (1) {
			if (_7) {
				_7 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "next", &_zephir_call_cache[1]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_6, &_2, "valid", &_zephir_call_cache[2]);
			zephir_check_call_status();
			if (!zend_is_true(&_6)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&k, &_2, "key", &_zephir_call_cache[3]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&c, &_2, "current", &_zephir_call_cache[4]);
			zephir_check_call_status();
				zephir_array_update_zval(&characters, &k, &c, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
	}
	ZEPHIR_INIT_NVAR(&_2);
	RETURN_CTOR(&characters);
}

PHP_METHOD(Stub_Issue2773, reversedBytes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_long _0;
	zval bytes;
	char ch = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval s_zv, _1$$3;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&bytes);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	ZEPHIR_INIT_VAR(&bytes);
	array_init(&bytes);
	for (_0 = (zend_long) Z_STRLEN_P(&s_zv) - 1; _0 >= 0; _0--) {
		ch = ZEPHIR_STRING_OFFSET(&s_zv, _0);
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZVAL_LONG(&_1$$3, ch);
		zephir_array_append(&bytes, &_1$$3, PH_SEPARATE, "stub/issue2773.zep", 98);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CTOR(&bytes);
}

PHP_METHOD(Stub_Issue2773, reversedKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_long _0;
	zval keys;
	char ch = 0;
	zend_long k = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval s_zv, _1$$3;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&keys);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	ZEPHIR_INIT_VAR(&keys);
	array_init(&keys);
	for (_0 = (zend_long) Z_STRLEN_P(&s_zv) - 1; _0 >= 0; _0--) {
		k = _0; 
		ch = ZEPHIR_STRING_OFFSET(&s_zv, _0);
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZVAL_LONG(&_1$$3, k);
		zephir_array_append(&keys, &_1$$3, PH_SEPARATE, "stub/issue2773.zep", 111);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CTOR(&keys);
}

PHP_METHOD(Stub_Issue2773, firstEqualsCharVariables)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	unsigned char uch;
	char ch;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *s, s_sub, _0, _1, _2, _3, _4;

	ZVAL_UNDEF(&s_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &s);
	ch = '/';
	uch = '/';
	zephir_create_array(return_value, 4, 0);
	zephir_memory_observe(&_0);
	zephir_array_fetch_long(&_0, s, 0, PH_NOISY, "stub/issue2773.zep", 122);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_BOOL(&_1, ZEPHIR_IS_CHAR(&_0, ch));
	zephir_array_fast_append(return_value, &_1);
	zephir_memory_observe(&_2);
	zephir_array_fetch_long(&_2, s, 0, PH_NOISY, "stub/issue2773.zep", 122);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, ZEPHIR_IS_CHAR(&_2, ch));
	zephir_array_fast_append(return_value, &_1);
	zephir_memory_observe(&_3);
	zephir_array_fetch_long(&_3, s, 0, PH_NOISY, "stub/issue2773.zep", 122);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, ZEPHIR_IS_CHAR(&_3, uch));
	zephir_array_fast_append(return_value, &_1);
	zephir_memory_observe(&_4);
	zephir_array_fetch_long(&_4, s, 0, PH_NOISY, "stub/issue2773.zep", 122);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, ZEPHIR_IS_CHAR(&_4, uch));
	zephir_array_fast_append(return_value, &_1);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2773, stringComparedWithChar)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval s_zv, _0;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	zephir_create_array(return_value, 4, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_BOOL(&_0, ZEPHIR_IS_CHAR(&s_zv, 'a'));
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, ZEPHIR_IS_CHAR(&s_zv, 'a'));
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, ZEPHIR_LT_CHAR(&s_zv, 'b'));
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, ZEPHIR_LT_CHAR(&s_zv, 'b'));
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2773, charComparedWithNumbers)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	double d;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *ch_param = NULL, _0;
	char ch;

	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(ch_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &ch_param);
	ch = zephir_get_charval(ch_param);
	d =  (97.0);
	zephir_create_array(return_value, 4, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_BOOL(&_0, 'a' == ch);
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 97 == ch);
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, d == ch);
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, ch == d);
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2773, isPlus)
{
	zval *type, type_sub;

	ZVAL_UNDEF(&type_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &type);
	RETURN_BOOL(ZEPHIR_IS_CHAR(type, '+'));
}

PHP_METHOD(Stub_Issue2773, equalsTen)
{
	zend_bool _0;
	zval *x, x_sub;

	ZVAL_UNDEF(&x_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &x);
	_0 = ZEPHIR_IS_STRING(x, "10");
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue2773, notEqualsTen)
{
	zend_bool _0;
	zval *x, x_sub;

	ZVAL_UNDEF(&x_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &x);
	_0 = !ZEPHIR_IS_STRING(x, "10");
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue2773, equalsTenThenContinue)
{
	zend_bool equal = 0, _0;
	zval *x, x_sub, __$true, __$false;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&x_sub);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &x);
	_0 = ZEPHIR_IS_STRING(x, "10");
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	equal = _0;
	if (1) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "reached"), 112, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "reached"), 112, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
	RETURN_BOOL(equal);
}

PHP_METHOD(Stub_Issue2773, lessThanB)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *x, x_sub, _0;

	ZVAL_UNDEF(&x_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(x)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &x);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "b");
	_1 = ZEPHIR_LT(x, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_1);
}

PHP_METHOD(Stub_Issue2773, stringLessThanB)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval s_zv, _0;
	zend_string *s = NULL;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "b");
	_1 = ZEPHIR_LT(&s_zv, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_1);
}

