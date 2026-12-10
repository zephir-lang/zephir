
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
#include "kernel/operators.h"
#include "kernel/memory.h"
#include "kernel/object.h"


/**
 * Calls an internal function from Zephir, for the tests that look at the
 * frames such a call leaves to debuggers and profilers.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2792
 */
ZEPHIR_INIT_CLASS(Stub_Issue2792)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2792, stub, issue2792, stub_issue2792_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue2792, map)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval items;
	zval *callback, callback_sub, *items_param = NULL;

	ZVAL_UNDEF(&callback_sub);
	ZVAL_UNDEF(&items);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(callback)
		ZEPHIR_Z_PARAM_ARRAY(items, items_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &callback, &items_param);
	zephir_get_arrval(&items, items_param);
	ZEPHIR_RETURN_CALL_FUNCTION("array_map", NULL, 9, callback, &items);
	zephir_check_call_status();
	RETURN_MM();
}

