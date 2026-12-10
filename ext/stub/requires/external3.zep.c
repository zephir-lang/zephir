
#ifdef HAVE_CONFIG_H
#include "../../ext_config.h"
#endif

#include <php.h>
#include "../../php_ext.h"
#include "../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/require.h"
#include "kernel/object.h"


/**
 * External3 operations
 */
ZEPHIR_INIT_CLASS(Stub_Requires_External3)
{
	ZEPHIR_REGISTER_CLASS(Stub\\Requires, External3, stub, requires_external3, stub_requires_external3_method_entry, 0);

	zend_declare_property_null(stub_requires_external3_ce, SL("someVariable"), ZEND_ACC_PROTECTED);
	return SUCCESS;
}

PHP_METHOD(Stub_Requires_External3, req)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *path, path_sub, *requires, requires_sub, _0;

	ZVAL_UNDEF(&path_sub);
	ZVAL_UNDEF(&requires_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(path)
		Z_PARAM_ZVAL(requires)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &path, &requires);
	ZEPHIR_CALL_FUNCTION(NULL, "ob_clean", NULL, 73);
	zephir_check_call_status();
	if (zephir_require_zval(path) == FAILURE) {
		RETURN_MM_NULL();
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(requires, "setContent", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&_0, "ob_get_contents", NULL, 74);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, requires, "setContent", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

