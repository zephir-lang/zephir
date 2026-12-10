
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
#include "kernel/operators.h"
#include "kernel/concat.h"
#include "kernel/string.h"
#include "kernel/object.h"


/**
 * @issue https://github.com/zephir-lang/zephir/issues/1170
 */
ZEPHIR_INIT_CLASS(Stub_UnreachableLoop)
{
	ZEPHIR_REGISTER_CLASS(Stub, UnreachableLoop, stub, unreachableloop, stub_unreachableloop_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_UnreachableLoop, toPropertyString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[14];
	zend_string *_3;
	zend_ulong _2;
	zend_bool x = 0, _9;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *properties_param = NULL, ret, k, v, _0, *_1, _8, _4$$3, _5$$5, _6$$5, _7$$6, _10$$7, _11$$9, _12$$9, _13$$10;
	zval properties;

	ZVAL_UNDEF(&properties);
	ZVAL_UNDEF(&ret);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_10$$7);
	ZVAL_UNDEF(&_11$$9);
	ZVAL_UNDEF(&_12$$9);
	ZVAL_UNDEF(&_13$$10);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(properties, properties_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 14, __func__);
	zephir_fetch_params(1, 1, 0, &properties_param);
	zephir_get_arrval(&properties, properties_param);
	x = 0;
	ZEPHIR_INIT_VAR(&ret);
	ZVAL_STRING(&ret, "{");
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_COPY(&_0, &properties);
	zephir_is_iterable(&_0, 0, "stub/unreachableloop.zep", 26);
	if (Z_TYPE_P(&_0) == IS_ARRAY) {
		ZEND_HASH_FOREACH_KEY_VAL(Z_ARRVAL_P(&_0), _2, _3, _1)
		{
			ZEPHIR_INIT_NVAR(&k);
			if (_3 != NULL) { 
				ZVAL_STR_COPY(&k, _3);
			} else {
				ZVAL_LONG(&k, _2);
			}
			ZEPHIR_INIT_NVAR(&v);
			ZVAL_COPY(&v, _1);
			if (x) {
				zephir_concat_self_str(&ret, SL(", "));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			x = 1;
			ZEPHIR_INIT_NVAR(&_4$$3);
			ZEPHIR_CONCAT_VS(&_4$$3, &k, ": ");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_concat_self(&ret, &_4$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if ((Z_TYPE_P(&v) == IS_ARRAY)) {
				ZEPHIR_INIT_NVAR(&_5$$5);
				zephir_fast_join_str(&_5$$5, SL("\", \""), &v);
				ZEPHIR_INIT_NVAR(&_6$$5);
				ZEPHIR_CONCAT_SVS(&_6$$5, "[\"", &_5$$5, "\"]");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&ret, &_6$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_NVAR(&_7$$6);
				ZEPHIR_CONCAT_SVS(&_7$$6, "\"", &v, "\"");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&ret, &_7$$6);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "rewind", &_zephir_call_cache[0]);
		zephir_check_call_status();
		_9 = 1;
		while (1) {
			if (_9) {
				_9 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "next", &_zephir_call_cache[1]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_8, &_0, "valid", &_zephir_call_cache[2]);
			zephir_check_call_status();
			if (!zend_is_true(&_8)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&k, &_0, "key", &_zephir_call_cache[3]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&v, &_0, "current", &_zephir_call_cache[4]);
			zephir_check_call_status();
				if (x) {
					zephir_concat_self_str(&ret, SL(", "));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				x = 1;
				ZEPHIR_INIT_NVAR(&_10$$7);
				ZEPHIR_CONCAT_VS(&_10$$7, &k, ": ");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&ret, &_10$$7);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if ((Z_TYPE_P(&v) == IS_ARRAY)) {
					ZEPHIR_INIT_NVAR(&_11$$9);
					zephir_fast_join_str(&_11$$9, SL("\", \""), &v);
					ZEPHIR_INIT_NVAR(&_12$$9);
					ZEPHIR_CONCAT_SVS(&_12$$9, "[\"", &_11$$9, "\"]");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_concat_self(&ret, &_12$$9);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_INIT_NVAR(&_13$$10);
					ZEPHIR_CONCAT_SVS(&_13$$10, "\"", &v, "\"");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_concat_self(&ret, &_13$$10);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
		}
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CONCAT_VS(return_value, &ret, "}");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

