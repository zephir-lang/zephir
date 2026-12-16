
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
#include "kernel/iterator.h"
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
	zval *ZEPHIR_METHOD_SLOTS[10];
	zephir_foreach_cursor _4;
	HashPosition _1;
	zend_bool x = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *properties_param = NULL, ret, k, v, _0, *_2, _3, _5$$3, _6$$5, _7$$5, _8$$6;
	zval properties;

	ZVAL_UNDEF(&properties);
	ZVAL_UNDEF(&ret);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_8$$6);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(properties, properties_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_fetch_params(1, 1, 0, &properties_param);
	zephir_get_arrval(&properties, properties_param);
	x = 0;
	ZEPHIR_INIT_VAR(&ret);
	ZVAL_STRING(&ret, "{");
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &properties, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_4, 0, &_3);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&v);
		ZVAL_COPY_DEREF(&v, _2);
		ZEPHIR_INIT_NVAR(&k);
		ZVAL_COPY_VALUE(&k, &_3);
			if (x) {
				zephir_concat_self_str(&ret, SL(", "));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			x = 1;
			ZEPHIR_INIT_NVAR(&_5$$3);
			ZEPHIR_CONCAT_VS(&_5$$3, &k, ": ");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_concat_self(&ret, &_5$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if ((Z_TYPE_P(&v) == IS_ARRAY)) {
				ZEPHIR_INIT_NVAR(&_6$$5);
				zephir_fast_join_str(&_6$$5, SL("\", \""), &v);
				ZEPHIR_INIT_NVAR(&_7$$5);
				ZEPHIR_CONCAT_SVS(&_7$$5, "[\"", &_6$$5, "\"]");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&ret, &_7$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_NVAR(&_8$$6);
				ZEPHIR_CONCAT_SVS(&_8$$6, "\"", &v, "\"");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&ret, &_8$$6);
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
	ZEPHIR_CONCAT_VS(return_value, &ret, "}");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

