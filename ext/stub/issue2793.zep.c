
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
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/array.h"
#include "kernel/operators.h"


/**
 * Call sites whose method name is kept for the life of the process: the
 * names must outlive every request that made or used them.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2793
 */
ZEPHIR_INIT_CLASS(Stub_Issue2793)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2793, stub, issue2793, stub_issue2793_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue2793, callDoThing)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *o, o_sub;

	ZVAL_UNDEF(&o_sub);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &o);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(o, "doThing", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2793, callGetValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *objects_param = NULL, o, out, _0, *_1, _3, _2$$3, _5$$4;
	zval objects;

	ZVAL_UNDEF(&objects);
	ZVAL_UNDEF(&o);
	ZVAL_UNDEF(&out);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_5$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(objects, objects_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 1, 0, &objects_param);
	zephir_get_arrval(&objects, objects_param);
	ZEPHIR_INIT_VAR(&out);
	array_init(&out);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_COPY(&_0, &objects);
	zephir_is_iterable(&_0, 0, "stub/issue2793.zep", 24);
	if (Z_TYPE_P(&_0) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(&_0), _1)
		{
			ZEPHIR_INIT_NVAR(&o);
			ZVAL_COPY(&o, _1);
			ZEPHIR_CALL_METHOD_CACHED(&_2$$3, &o, "getValue", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_array_append(&out, &_2$$3, PH_SEPARATE, "stub/issue2793.zep", 21);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "rewind", &_zephir_call_cache[1]);
		zephir_check_call_status();
		_4 = 1;
		while (1) {
			if (_4) {
				_4 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "next", &_zephir_call_cache[2]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_3, &_0, "valid", &_zephir_call_cache[3]);
			zephir_check_call_status();
			if (!zend_is_true(&_3)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&o, &_0, "current", &_zephir_call_cache[4]);
			zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_5$$4, &o, "getValue", &_zephir_call_cache[5]);
				zephir_check_call_status();
				zephir_array_append(&out, &_5$$4, PH_SEPARATE, "stub/issue2793.zep", 21);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
	}
	ZEPHIR_INIT_NVAR(&_0);
	RETURN_CCTOR(&out);
}

