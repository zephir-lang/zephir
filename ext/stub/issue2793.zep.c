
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
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *o, o_sub;

	ZVAL_UNDEF(&o_sub);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(o)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_fetch_params(1, 1, 0, &o);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(o, "doThing", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2793, callGetValue)
{
	zend_bool _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *objects_param = NULL, o, out, *_0, _2, _1$$3, _4$$4;
	zval objects;

	ZVAL_UNDEF(&objects);
	ZVAL_UNDEF(&o);
	ZVAL_UNDEF(&out);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_4$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(objects, objects_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_fetch_params(1, 1, 0, &objects_param);
	zephir_get_arrval(&objects, objects_param);
	ZEPHIR_INIT_VAR(&out);
	array_init(&out);
	zephir_is_iterable(&objects, 0, "stub/issue2793.zep", 24);
	if (Z_TYPE_P(&objects) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(&objects), _0)
		{
			ZEPHIR_INIT_NVAR(&o);
			ZVAL_COPY(&o, _0);
			ZEPHIR_CALL_METHOD_CACHED(&_1$$3, &o, "getValue", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_array_append(&out, &_1$$3, PH_SEPARATE, "stub/issue2793.zep", 21);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &objects, "rewind", &_zephir_call_cache[1]);
		zephir_check_call_status();
		_3 = 1;
		while (1) {
			if (_3) {
				_3 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &objects, "next", &_zephir_call_cache[2]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_2, &objects, "valid", &_zephir_call_cache[3]);
			zephir_check_call_status();
			if (!zend_is_true(&_2)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&o, &objects, "current", &_zephir_call_cache[4]);
			zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_4$$4, &o, "getValue", &_zephir_call_cache[5]);
				zephir_check_call_status();
				zephir_array_append(&out, &_4$$4, PH_SEPARATE, "stub/issue2793.zep", 21);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
	}
	RETURN_CCTOR(&out);
}

