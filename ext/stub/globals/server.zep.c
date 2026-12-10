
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
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/fcall.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(Stub_Globals_Server)
{
	ZEPHIR_REGISTER_CLASS(Stub\\Globals, Server, stub, globals_server, stub_globals_server_method_entry, 0);

	return SUCCESS;
}

/**
 * @see https://github.com/zephir-lang/zephir/issues/1961
 */
PHP_METHOD(Stub_Globals_Server, f1)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval _SERVER, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_SERVER);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_get_global_fast(&_SERVER, ZEPHIR_INTERNED(_zephir_interned[1], "_SERVER"));

	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &_SERVER, ZEPHIR_INTERNED(_zephir_interned[0], "PHP_SELF"), PH_NOISY, "stub/globals/server.zep", 10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zend_print_zval(&_0, 0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "f2", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, &_SERVER, ZEPHIR_INTERNED(_zephir_interned[0], "PHP_SELF"), PH_NOISY, "stub/globals/server.zep", 12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zend_print_zval(&_1, 0);
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Globals_Server, f2)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval _SERVER, _0;

	ZVAL_UNDEF(&_SERVER);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_get_global_fast(&_SERVER, ZEPHIR_INTERNED(_zephir_interned[1], "_SERVER"));

	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &_SERVER, ZEPHIR_INTERNED(_zephir_interned[0], "SCRIPT_NAME"), PH_NOISY, "stub/globals/server.zep", 17);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zend_print_zval(&_0, 0);
	ZEPHIR_MM_RESTORE();
}

/**
 * @see https://github.com/zephir-lang/zephir/issues/1970
 */
PHP_METHOD(Stub_Globals_Server, check)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval _SERVER, _0;

	ZVAL_UNDEF(&_SERVER);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_get_global_fast(&_SERVER, ZEPHIR_INTERNED(_zephir_interned[1], "_SERVER"));

	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &_SERVER, ZEPHIR_INTERNED(_zephir_interned[0], "HTTP_USER_AGENT"), PH_NOISY, "stub/globals/server.zep", 25);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_0);
}

