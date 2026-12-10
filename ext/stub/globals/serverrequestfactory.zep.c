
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
#include "kernel/operators.h"
#include "kernel/main.h"
#include "kernel/fcall.h"
#include "kernel/array.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(Stub_Globals_ServerRequestFactory)
{
	ZEPHIR_REGISTER_CLASS(Stub\\Globals, ServerRequestFactory, stub, globals_serverrequestfactory, stub_globals_serverrequestfactory_method_entry, 0);

	return SUCCESS;
}

/**
 * @link https://github.com/zephir-lang/zephir/issues/1934
 */
PHP_METHOD(Stub_Globals_ServerRequestFactory, load)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[20];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *server_param = NULL, *get_param = NULL, *post_param = NULL, *cookies_param = NULL, *files_param = NULL, _COOKIE, _FILES, _GET, _POST, _SERVER, _0, _1, _2, _3, _4;
	zval server, get, post, cookies, files, globalCookies, globalFiles, globalGet, globalPost, globalServer;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&server);
	ZVAL_UNDEF(&get);
	ZVAL_UNDEF(&post);
	ZVAL_UNDEF(&cookies);
	ZVAL_UNDEF(&files);
	ZVAL_UNDEF(&globalCookies);
	ZVAL_UNDEF(&globalFiles);
	ZVAL_UNDEF(&globalGet);
	ZVAL_UNDEF(&globalPost);
	ZVAL_UNDEF(&globalServer);
	ZVAL_UNDEF(&_COOKIE);
	ZVAL_UNDEF(&_FILES);
	ZVAL_UNDEF(&_GET);
	ZVAL_UNDEF(&_POST);
	ZVAL_UNDEF(&_SERVER);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 5)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY_OR_NULL(server, server_param)
		ZEPHIR_Z_PARAM_ARRAY_OR_NULL(get, get_param)
		ZEPHIR_Z_PARAM_ARRAY_OR_NULL(post, post_param)
		ZEPHIR_Z_PARAM_ARRAY_OR_NULL(cookies, cookies_param)
		ZEPHIR_Z_PARAM_ARRAY_OR_NULL(files, files_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 20, __func__);
	zephir_get_global_fast(&_SERVER, ZEPHIR_INTERNED(_zephir_interned[9], "_SERVER"));
	zephir_get_global_fast(&_POST, ZEPHIR_INTERNED(_zephir_interned[8], "_POST"));
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[7], "_GET"));
	zephir_get_global_fast(&_FILES, ZEPHIR_INTERNED(_zephir_interned[6], "_FILES"));
	zephir_get_global_fast(&_COOKIE, ZEPHIR_INTERNED(_zephir_interned[5], "_COOKIE"));
	zephir_fetch_params(1, 0, 5, &server_param, &get_param, &post_param, &cookies_param, &files_param);
	if (!server_param || Z_TYPE_P(server_param) == IS_NULL) {
		ZEPHIR_INIT_VAR(&server);
	} else {
		zephir_get_arrval(&server, server_param);
	}
	if (!get_param || Z_TYPE_P(get_param) == IS_NULL) {
		ZEPHIR_INIT_VAR(&get);
	} else {
		zephir_get_arrval(&get, get_param);
	}
	if (!post_param || Z_TYPE_P(post_param) == IS_NULL) {
		ZEPHIR_INIT_VAR(&post);
	} else {
		zephir_get_arrval(&post, post_param);
	}
	if (!cookies_param || Z_TYPE_P(cookies_param) == IS_NULL) {
		ZEPHIR_INIT_VAR(&cookies);
	} else {
		zephir_get_arrval(&cookies, cookies_param);
	}
	if (!files_param || Z_TYPE_P(files_param) == IS_NULL) {
		ZEPHIR_INIT_VAR(&files);
	} else {
		zephir_get_arrval(&files, files_param);
	}
	ZEPHIR_INIT_VAR(&globalCookies);
	array_init(&globalCookies);
	ZEPHIR_INIT_VAR(&globalFiles);
	array_init(&globalFiles);
	ZEPHIR_INIT_VAR(&globalGet);
	array_init(&globalGet);
	ZEPHIR_INIT_VAR(&globalPost);
	array_init(&globalPost);
	ZEPHIR_INIT_VAR(&globalServer);
	array_init(&globalServer);
	if (!(ZEPHIR_IS_EMPTY(&_COOKIE))) {
		if (UNEXPECTED(Z_TYPE_P(&_COOKIE) != IS_ARRAY)) {
			zephir_throw_variable_type_error(&_COOKIE, "globalCookies", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&globalCookies, &_COOKIE);
	}
	if (!(ZEPHIR_IS_EMPTY(&_FILES))) {
		if (UNEXPECTED(Z_TYPE_P(&_FILES) != IS_ARRAY)) {
			zephir_throw_variable_type_error(&_FILES, "globalFiles", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&globalFiles, &_FILES);
	}
	if (!(ZEPHIR_IS_EMPTY(&_GET))) {
		if (UNEXPECTED(Z_TYPE_P(&_GET) != IS_ARRAY)) {
			zephir_throw_variable_type_error(&_GET, "globalGet", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&globalGet, &_GET);
	}
	if (!(ZEPHIR_IS_EMPTY(&_POST))) {
		if (UNEXPECTED(Z_TYPE_P(&_POST) != IS_ARRAY)) {
			zephir_throw_variable_type_error(&_POST, "globalPost", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&globalPost, &_POST);
	}
	if (!(ZEPHIR_IS_EMPTY(&_SERVER))) {
		if (UNEXPECTED(Z_TYPE_P(&_SERVER) != IS_ARRAY)) {
			zephir_throw_variable_type_error(&_SERVER, "globalServer", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&globalServer, &_SERVER);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "checkNullArray", &_zephir_call_cache[0], &server, &globalServer);
	zephir_check_call_status();
	if (UNEXPECTED(Z_TYPE_P(&_0) != IS_ARRAY)) {
		zephir_throw_variable_type_error(&_0, "server", "array");
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&server, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "checkNullArray", &_zephir_call_cache[1], &files, &globalFiles);
	zephir_check_call_status();
	if (UNEXPECTED(Z_TYPE_P(&_1) != IS_ARRAY)) {
		zephir_throw_variable_type_error(&_1, "files", "array");
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&files, &_1);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "checkNullArray", &_zephir_call_cache[2], &cookies, &globalCookies);
	zephir_check_call_status();
	if (UNEXPECTED(Z_TYPE_P(&_2) != IS_ARRAY)) {
		zephir_throw_variable_type_error(&_2, "cookies", "array");
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&cookies, &_2);
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "checkNullArray", &_zephir_call_cache[3], &get, &globalGet);
	zephir_check_call_status();
	if (UNEXPECTED(Z_TYPE_P(&_3) != IS_ARRAY)) {
		zephir_throw_variable_type_error(&_3, "get", "array");
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&get, &_3);
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "checkNullArray", &_zephir_call_cache[4], &post, &globalPost);
	zephir_check_call_status();
	if (UNEXPECTED(Z_TYPE_P(&_4) != IS_ARRAY)) {
		zephir_throw_variable_type_error(&_4, "post", "array");
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&post, &_4);
	zephir_create_array(return_value, 5, 0);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "server"), &server, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "files"), &files, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "cookies"), &cookies, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "get"), &get, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[4], "post"), &post, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * Checks the source if it null and returns the super, otherwise the source
 * array
 */
PHP_METHOD(Stub_Globals_ServerRequestFactory, checkNullArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval super;
	zval *source, source_sub, *super_param = NULL;

	ZVAL_UNDEF(&source_sub);
	ZVAL_UNDEF(&super);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(source)
		ZEPHIR_Z_PARAM_ARRAY(super, super_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &source, &super_param);
	zephir_get_arrval(&super, super_param);
	if (UNEXPECTED(Z_TYPE_P(source) == IS_NULL)) {
		RETURN_CTOR(&super);
	}
	RETVAL_ZVAL(source, 1, 0);
	RETURN_MM();
}

