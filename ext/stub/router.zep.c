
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
#include "kernel/array.h"
#include "kernel/object.h"
#include "kernel/operators.h"
#include "kernel/string.h"
#include "kernel/exception.h"
#include "kernel/concat.h"


/**
 * Stub\Router
 *
 * <p>Stub\Router is the standard framework router. Routing is the
 * process of taking a URI endpoint (that part of the URI which comes after the base URL) and
 * decomposing it into parameters to determine which module, controller, and
 * action of that controller should receive the request</p>
 *
 *<code>
 *
 *	$router = new Stub\Router();
 *
 *	$router->add(
 *		"/documentation/{chapter}/{name}.{type:[a-z]+}",
 *		array(
 *			"controller" => "documentation",
 *			"action"     => "show"
 *		)
 *	);
 *
 *	$router->handle();
 *
 *	echo $router->getControllerName();
 *</code>
 *
 */
ZEPHIR_INIT_CLASS(Stub_Router)
{
	ZEPHIR_REGISTER_CLASS(Stub, Router, stub, router, stub_router_method_entry, 0);

	zend_declare_property_null(stub_router_ce, SL("_dependencyInjector"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_uriSource"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_namespace"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_module"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_controller"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_action"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_params"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_routes"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_matchedRoute"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_matches"), ZEND_ACC_PROTECTED);
	zend_declare_property_bool(stub_router_ce, SL("_wasMatched"), 0, ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_defaultNamespace"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_defaultModule"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_defaultController"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_defaultAction"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_defaultParams"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_removeExtraSlashes"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_router_ce, SL("_notFoundPaths"), ZEND_ACC_PROTECTED);
	zephir_declare_class_constant_long(stub_router_ce, SL("URI_SOURCE_GET_URL"), 0);

	zephir_declare_class_constant_long(stub_router_ce, SL("URI_SOURCE_SERVER_REQUEST_URI"), 1);

	return SUCCESS;
}

/**
 * Stub\Router constructor
 *
 * @param boolean defaultRoutes
 */
PHP_METHOD(Stub_Router, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval _1$$3, _3$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *defaultRoutes_param = NULL, routes, _5, _0$$3, _2$$3, _4$$3;
	zend_bool defaultRoutes = 1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routes);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$3);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(defaultRoutes)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 0, 1, &defaultRoutes_param);
	ZEPHIR_INIT_VAR(&routes);
	array_init(&routes);
	if (defaultRoutes == 1) {
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, stub_router_route_ce);
		zephir_constructor_start(&_0$$3);
		ZEPHIR_INIT_VAR(&_1$$3);
		zephir_create_array(&_1$$3, 1, 0);
		zephir_array_add_key_long(&_1$$3, ZEPHIR_INTERNED(_zephir_interned[0], "controller"), 1);
		ZEPHIR_INIT_VAR(&_2$$3);
		ZVAL_STRING(&_2$$3, "#^/([a-zA-Z0-9\\_\\-]+)[/]{0,1}$#");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[0], &_2$$3, &_1$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$3);
		zephir_array_append(&routes, &_0$$3, PH_SEPARATE, "stub/router.zep", 89);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_2$$3);
		object_init_ex(&_2$$3, stub_router_route_ce);
		zephir_constructor_start(&_2$$3);
		ZEPHIR_INIT_VAR(&_3$$3);
		zephir_create_array(&_3$$3, 3, 0);
		zephir_array_add_key_long(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[0], "controller"), 1);
		zephir_array_add_key_long(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[1], "action"), 2);
		zephir_array_add_key_long(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[2], "params"), 3);
		ZEPHIR_INIT_VAR(&_4$$3);
		ZVAL_STRING(&_4$$3, "#^/([a-zA-Z0-9\\_\\-]+)/([a-zA-Z0-9\\.\\_]+)(/.*)*$#");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[1], &_4$$3, &_3$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$3);
		zephir_array_append(&routes, &_2$$3, PH_SEPARATE, "stub/router.zep", 95);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_5);
	array_init(&_5);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "_params"), 166, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "_routes"), 167, &routes);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Sets the dependency injector
 *
 * @param Stub\DiInterface dependencyInjector
 */
PHP_METHOD(Stub_Router, setDI)
{
	zval *dependencyInjector, dependencyInjector_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&dependencyInjector_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dependencyInjector, stub_diinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &dependencyInjector);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_dependencyInjector"), 168, dependencyInjector);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Returns the internal dependency injector
 *
 * @return Stub\DiInterface
 */
PHP_METHOD(Stub_Router, getDI)
{

	RETURN_MEMBER(getThis(), "_dependencyInjector");
}

/**
 * Get rewrite info. This info is read from $_GET['_url']. This returns '/' if the rewrite information cannot be read
 *
 * @return string
 */
PHP_METHOD(Stub_Router, getRewriteUri)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _1$$3, _2$$6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval _GET, _SERVER, url, urlParts, realUri, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_GET);
	ZVAL_UNDEF(&_SERVER);
	ZVAL_UNDEF(&url);
	ZVAL_UNDEF(&urlParts);
	ZVAL_UNDEF(&realUri);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_get_global_fast(&_SERVER, ZEPHIR_INTERNED(_zephir_interned[4], "_SERVER"));
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[3], "_GET"));

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_uriSource"), 169, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(zephir_is_true(&_0))) {
		zephir_memory_observe(&url);
		_1$$3 = zephir_array_isset_key_fetch(&url, &_GET, ZEPHIR_INTERNED(_zephir_interned[1], "_url"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_1$$3) {
			if (!(zephir_is_true(&url))) {
				RETURN_CCTOR(&url);
			}
		}
	} else {
		ZEPHIR_OBS_NVAR(&url);
		_2$$6 = zephir_array_isset_key_fetch(&url, &_SERVER, ZEPHIR_INTERNED(_zephir_interned[2], "REQUEST_URI"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_2$$6) {
			ZEPHIR_INIT_VAR(&urlParts);
			zephir_fast_explode_str(&urlParts, SL("?"), &url, NULL);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&realUri);
			zephir_array_fetch_long(&realUri, &urlParts, 0, PH_NOISY, "stub/router.zep", 142);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(zephir_is_true(&realUri))) {
				RETURN_CCTOR(&realUri);
			}
		}
	}
	RETURN_MM_STRING("/");
}

/**
 * Sets the URI source. One of the URI_SOURCE_* constants
 *
 *<code>
 *	$router->setUriSource(Router::URI_SOURCE_SERVER_REQUEST_URI);
 *</code>
 *
 * @param string uriSource
 * @return Stub\Router
 */
PHP_METHOD(Stub_Router, setUriSource)
{
	zval *uriSource, uriSource_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&uriSource_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(uriSource)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &uriSource);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_uriSource"), 169, uriSource);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Set whether router must remove the extra slashes in the handled routes
 *
 * @param boolean remove
 * @return Stub\Router
 */
PHP_METHOD(Stub_Router, removeExtraSlashes)
{
	zval *remove, remove_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&remove_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(remove)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &remove);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_removeExtraSlashes"), 170, remove);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Sets the name of the default namespace
 *
 * @param string namespaceName
 * @return Stub\Router
 */
PHP_METHOD(Stub_Router, setDefaultNamespace)
{
	zval *namespaceName, namespaceName_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&namespaceName_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(namespaceName)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &namespaceName);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_defaultNamespace"), 171, namespaceName);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Sets the name of the default module
 *
 * @param string moduleName
 * @return Stub\Router
 */
PHP_METHOD(Stub_Router, setDefaultModule)
{
	zval *moduleName, moduleName_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&moduleName_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(moduleName)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &moduleName);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_defaultModule"), 172, moduleName);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Sets the default controller name
 *
 * @param string controllerName
 * @return Stub\Router
 */
PHP_METHOD(Stub_Router, setDefaultController)
{
	zval *controllerName, controllerName_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&controllerName_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(controllerName)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &controllerName);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_defaultController"), 173, controllerName);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Sets the default action name
 *
 * @param string actionName
 * @return Stub\Router
 */
PHP_METHOD(Stub_Router, setDefaultAction)
{
	zval *actionName, actionName_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&actionName_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(actionName)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &actionName);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_defaultAction"), 174, actionName);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Sets an array of default paths. If a route is missing a path the router will use the defined here
 * This method must not be used to set a 404 route
 *
 *<code>
 * $router->setDefaults(array(
 *		'module' => 'common',
 *		'action' => 'index'
 * ));
 *</code>
 *
 * @param array defaults
 * @return Stub\Router
 */
PHP_METHOD(Stub_Router, setDefaults)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _0, _1, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *defaults, defaults_sub, namespaceName, module, controller, action, params;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&defaults_sub);
	ZVAL_UNDEF(&namespaceName);
	ZVAL_UNDEF(&module);
	ZVAL_UNDEF(&controller);
	ZVAL_UNDEF(&action);
	ZVAL_UNDEF(&params);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(defaults)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &defaults);
	if (Z_TYPE_P(defaults) != IS_ARRAY) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(stub_router_exception_ce, "Defaults must be an array", "stub/router.zep", 246);
		return;
	}
	zephir_memory_observe(&namespaceName);
	_0 = zephir_array_isset_key_fetch(&namespaceName, defaults, ZEPHIR_INTERNED(_zephir_interned[0], "namespace"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "_defaultNamespace"), 171, &namespaceName);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&module);
	_1 = zephir_array_isset_key_fetch(&module, defaults, ZEPHIR_INTERNED(_zephir_interned[2], "module"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "_defaultModule"), 172, &module);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&controller);
	_2 = zephir_array_isset_key_fetch(&controller, defaults, ZEPHIR_INTERNED(_zephir_interned[4], "controller"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "_defaultController"), 173, &controller);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&action);
	_3 = zephir_array_isset_key_fetch(&action, defaults, ZEPHIR_INTERNED(_zephir_interned[6], "action"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "_defaultAction"), 174, &action);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&params);
	_4 = zephir_array_isset_key_fetch(&params, defaults, ZEPHIR_INTERNED(_zephir_interned[8], "params"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "_defaultParams"), 175, &params);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_THIS();
}

/**
 * x
 */
PHP_METHOD(Stub_Router, doRemoveExtraSlashes)
{
	zval *route, route_sub;

	ZVAL_UNDEF(&route_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(route)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &route);
	RETVAL_ZVAL(route, 1, 0);
	return;
}

/**
 * Handles routing information received from the rewrite engine
 *
 *<code>
 * //Read the info from the rewrite engine
 * $router->handle();
 *
 * //Manually passing an URL
 * $router->handle('/posts/edit/1');
 *</code>
 *
 * @param string uri
 */
PHP_METHOD(Stub_Router, handle)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[61];
	zend_string *_18$$28, *_41$$62;
	zend_ulong _17$$28, _40$$62;
	zend_bool _28, _11$$20, _12$$23, _23$$28, _19$$29, _20$$31, _21$$34, _24$$35, _25$$37, _26$$40, _34$$54, _35$$57, _46$$62, _42$$63, _43$$65, _44$$68, _47$$69, _48$$71, _49$$74, _50$$79, _52$$79, _54$$79, _56$$79, _58$$79;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *uri = NULL, uri_sub, __$true, __$false, __$null, realUri, request, currentHostName, routeFound, parts, params, matches, notFoundPaths, vnamespace, module, controller, action, paramsStr, strParams, paramsMerge, route, methods, dependencyInjector, hostname, regexHostName, matched, pattern, handledUri, beforeMatch, paths, converters, part, position, matchPosition, _0, _1, *_2, _3, _4, *_5, _27, _6$$9, _7$$9, _8$$8, _9$$13, _10$$17, *_13$$28, _14$$28, _15$$28, *_16$$28, _22$$28, _29$$43, _30$$43, _31$$42, _32$$47, _33$$51, *_36$$62, _37$$62, _38$$62, *_39$$62, _45$$62, _51$$82, _53$$85, _55$$88, _57$$91, _59$$92, _60$$96, _61$$96, _62$$96, _63$$96, _64$$96;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&uri_sub);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&realUri);
	ZVAL_UNDEF(&request);
	ZVAL_UNDEF(&currentHostName);
	ZVAL_UNDEF(&routeFound);
	ZVAL_UNDEF(&parts);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&matches);
	ZVAL_UNDEF(&notFoundPaths);
	ZVAL_UNDEF(&vnamespace);
	ZVAL_UNDEF(&module);
	ZVAL_UNDEF(&controller);
	ZVAL_UNDEF(&action);
	ZVAL_UNDEF(&paramsStr);
	ZVAL_UNDEF(&strParams);
	ZVAL_UNDEF(&paramsMerge);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&methods);
	ZVAL_UNDEF(&dependencyInjector);
	ZVAL_UNDEF(&hostname);
	ZVAL_UNDEF(&regexHostName);
	ZVAL_UNDEF(&matched);
	ZVAL_UNDEF(&pattern);
	ZVAL_UNDEF(&handledUri);
	ZVAL_UNDEF(&beforeMatch);
	ZVAL_UNDEF(&paths);
	ZVAL_UNDEF(&converters);
	ZVAL_UNDEF(&part);
	ZVAL_UNDEF(&position);
	ZVAL_UNDEF(&matchPosition);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_27);
	ZVAL_UNDEF(&_6$$9);
	ZVAL_UNDEF(&_7$$9);
	ZVAL_UNDEF(&_8$$8);
	ZVAL_UNDEF(&_9$$13);
	ZVAL_UNDEF(&_10$$17);
	ZVAL_UNDEF(&_14$$28);
	ZVAL_UNDEF(&_15$$28);
	ZVAL_UNDEF(&_22$$28);
	ZVAL_UNDEF(&_29$$43);
	ZVAL_UNDEF(&_30$$43);
	ZVAL_UNDEF(&_31$$42);
	ZVAL_UNDEF(&_32$$47);
	ZVAL_UNDEF(&_33$$51);
	ZVAL_UNDEF(&_37$$62);
	ZVAL_UNDEF(&_38$$62);
	ZVAL_UNDEF(&_45$$62);
	ZVAL_UNDEF(&_51$$82);
	ZVAL_UNDEF(&_53$$85);
	ZVAL_UNDEF(&_55$$88);
	ZVAL_UNDEF(&_57$$91);
	ZVAL_UNDEF(&_59$$92);
	ZVAL_UNDEF(&_60$$96);
	ZVAL_UNDEF(&_61$$96);
	ZVAL_UNDEF(&_62$$96);
	ZVAL_UNDEF(&_63$$96);
	ZVAL_UNDEF(&_64$$96);
	ZEND_TLS zend_string *_zephir_interned[22];
	ZEND_TLS zephir_method_cache _zephir_call_cache[36];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(uri)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 61, __func__);
	zephir_fetch_params(1, 0, 1, &uri);
	if (!uri) {
		uri = &uri_sub;
		uri = &__$null;
	}
	if (!(zephir_is_true(uri))) {
		ZEPHIR_CALL_METHOD_CACHED(&realUri, this_ptr, "getRewriteUri", &_zephir_call_cache[0]);
		zephir_check_call_status();
	} else {
		ZEPHIR_CPY_WRT(&realUri, uri);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_removeExtraSlashes"), 170, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_0)) {
		ZEPHIR_CALL_METHOD_CACHED(&handledUri, this_ptr, "doRemoveExtraSlashes", &_zephir_call_cache[1], &realUri);
		zephir_check_call_status();
	} else {
		ZEPHIR_CPY_WRT(&handledUri, &realUri);
	}
	ZEPHIR_INIT_VAR(&request);
	ZVAL_NULL(&request);
	ZEPHIR_INIT_VAR(&currentHostName);
	ZVAL_NULL(&currentHostName);
	ZEPHIR_INIT_VAR(&routeFound);
	ZVAL_BOOL(&routeFound, 0);
	ZEPHIR_INIT_VAR(&parts);
	array_init(&parts);
	ZEPHIR_INIT_VAR(&params);
	array_init(&params);
	ZEPHIR_INIT_VAR(&matches);
	ZVAL_NULL(&matches);
	if (0) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "_wasMatched"), 176, &__$true);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "_wasMatched"), 176, &__$false);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "_matchedRoute"), 177, &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "_routes"), 167, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_1) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_3);
		zephir_string_to_char_array(&_3, &_1);
		_2 = &_3;
	} else {
		_2 = &_1;
	}
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_COPY(&_4, _2);
	zephir_is_iterable(&_4, 0, "stub/router.zep", 474);
	if (Z_TYPE_P(&_4) == IS_ARRAY) {
		ZEND_HASH_REVERSE_FOREACH_VAL(Z_ARRVAL_P(&_4), _5)
		{
			ZEPHIR_INIT_NVAR(&route);
			ZVAL_COPY(&route, _5);
			ZEPHIR_CALL_METHOD_CACHED(&methods, &route, "getHttpMethods", &_zephir_call_cache[2]);
			zephir_check_call_status();
			if (Z_TYPE_P(&methods) != IS_NULL) {
				if (Z_TYPE_P(&request) == IS_NULL) {
					zephir_read_property_cached(&_6$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "_dependencyInjector"), 168, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CPY_WRT(&dependencyInjector, &_6$$9);
					if (Z_TYPE_P(&dependencyInjector) != IS_OBJECT) {
						ZEPHIR_THROW_EXCEPTION_DEBUG_STR(stub_router_exception_ce, "A dependency injection container is required to access the 'request' service", "stub/router.zep", 342);
						return;
					}
					ZEPHIR_INIT_NVAR(&_7$$9);
					ZVAL_STRING(&_7$$9, "request");
					ZEPHIR_CALL_METHOD_CACHED(&request, &dependencyInjector, "getShared", &_zephir_call_cache[3], &_7$$9);
					zephir_check_call_status();
				}
				ZEPHIR_CALL_METHOD_CACHED(&_8$$8, &request, "isMethod", &_zephir_call_cache[4], &methods);
				zephir_check_call_status();
				if (ZEPHIR_IS_FALSE_IDENTICAL(&_8$$8)) {
					continue;
				}
			}
			ZEPHIR_CALL_METHOD_CACHED(&hostname, &route, "getHostName", &_zephir_call_cache[5]);
			zephir_check_call_status();
			if (Z_TYPE_P(&hostname) != IS_NULL) {
				if (Z_TYPE_P(&request) == IS_NULL) {
					ZEPHIR_OBS_NVAR(&dependencyInjector);
					zephir_read_property_cached(&dependencyInjector, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "_dependencyInjector"), 168, PH_NOISY_CC);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (Z_TYPE_P(&dependencyInjector) != IS_OBJECT) {
						ZEPHIR_THROW_EXCEPTION_DEBUG_STR(stub_router_exception_ce, "A dependency injection container is required to access the 'request' service", "stub/router.zep", 363);
						return;
					}
					ZEPHIR_INIT_NVAR(&_9$$13);
					ZVAL_STRING(&_9$$13, "request");
					ZEPHIR_CALL_METHOD_CACHED(&request, &dependencyInjector, "getShared", &_zephir_call_cache[6], &_9$$13);
					zephir_check_call_status();
				}
				if (Z_TYPE_P(&currentHostName) != IS_OBJECT) {
					ZEPHIR_CALL_METHOD_CACHED(&currentHostName, &request, "getHttpHost", &_zephir_call_cache[7]);
					zephir_check_call_status();
				}
				if (Z_TYPE_P(&currentHostName) != IS_NULL) {
					continue;
				}
				if (zephir_memnstr_str(&hostname, SL("("), "stub/router.zep", 380)) {
					if (zephir_memnstr_str(&hostname, SL("#"), "stub/router.zep", 381)) {
						ZEPHIR_INIT_NVAR(&regexHostName);
						ZEPHIR_CONCAT_SVS(&regexHostName, "#^", &hostname, "$#");
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_CPY_WRT(&regexHostName, &hostname);
					}
					ZEPHIR_INIT_NVAR(&_10$$17);
					ZEPHIR_INIT_NVAR(&matched);
					zephir_preg_match(&matched, &regexHostName, &currentHostName, &_10$$17, 0, 0 , 0 );
				} else {
					_11$$20 = ZEPHIR_IS_EQUAL(&currentHostName, &hostname);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&matched);
					ZVAL_BOOL(&matched, _11$$20);
				}
				if (!(zephir_is_true(&matched))) {
					continue;
				}
			}
			ZEPHIR_CALL_METHOD_CACHED(&pattern, &route, "getCompiledPattern", &_zephir_call_cache[8]);
			zephir_check_call_status();
			if (zephir_memnstr_str(&pattern, SL("^"), "stub/router.zep", 399)) {
				ZEPHIR_INIT_NVAR(&routeFound);
				zephir_preg_match(&routeFound, &pattern, &handledUri, &matches, 0, 0 , 0 );
			} else {
				_12$$23 = ZEPHIR_IS_EQUAL(&pattern, &handledUri);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&routeFound);
				ZVAL_BOOL(&routeFound, _12$$23);
			}
			if (zephir_is_true(&routeFound)) {
				ZEPHIR_CALL_METHOD_CACHED(&beforeMatch, &route, "getBeforeMatch", &_zephir_call_cache[9]);
				zephir_check_call_status();
				if (Z_TYPE_P(&beforeMatch) != IS_NULL) {
					if (zephir_is_callable(&beforeMatch)) {
						ZEPHIR_THROW_EXCEPTION_DEBUG_STR(stub_router_exception_ce, "Before-Match callback is not callable in matched route", "stub/router.zep", 413);
						return;
					}
				}
			}
			if (zephir_is_true(&routeFound)) {
				ZEPHIR_CALL_METHOD_CACHED(&paths, &route, "getPaths", &_zephir_call_cache[10]);
				zephir_check_call_status();
				ZEPHIR_CPY_WRT(&parts, &paths);
				if (Z_TYPE_P(&matches) == IS_ARRAY) {
					ZEPHIR_CALL_METHOD_CACHED(&converters, &route, "getConverters", &_zephir_call_cache[11]);
					zephir_check_call_status();
					if (Z_TYPE_P(&paths) == IS_STRING) {
						ZEPHIR_INIT_NVAR(&_14$$28);
						zephir_string_to_char_array(&_14$$28, &paths);
						_13$$28 = &_14$$28;
					} else {
						_13$$28 = &paths;
					}
					ZEPHIR_INIT_NVAR(&_15$$28);
					ZVAL_COPY(&_15$$28, _13$$28);
					zephir_is_iterable(&_15$$28, 0, "stub/router.zep", 465);
					if (Z_TYPE_P(&_15$$28) == IS_ARRAY) {
						ZEND_HASH_FOREACH_KEY_VAL(Z_ARRVAL_P(&_15$$28), _17$$28, _18$$28, _16$$28)
						{
							ZEPHIR_INIT_NVAR(&part);
							if (_18$$28 != NULL) { 
								ZVAL_STR_COPY(&part, _18$$28);
							} else {
								ZVAL_LONG(&part, _17$$28);
							}
							ZEPHIR_INIT_NVAR(&position);
							ZVAL_COPY(&position, _16$$28);
							ZEPHIR_OBS_NVAR(&matchPosition);
							_19$$29 = zephir_array_isset_fetch(&matchPosition, &matches, &position, 0);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							if (_19$$29) {
								if (Z_TYPE_P(&converters) == IS_ARRAY) {
									_20$$31 = zephir_array_isset_value(&converters, &part);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									if (_20$$31) {
										continue;
									}
								}
								zephir_array_update_zval(&parts, &part, &matchPosition, PH_COPY | PH_SEPARATE);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							} else {
								if (Z_TYPE_P(&converters) == IS_ARRAY) {
									_21$$34 = zephir_array_isset_value(&converters, &part);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									if (_21$$34) {
									}
								}
							}
						} ZEND_HASH_FOREACH_END();
					} else {
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_15$$28, "rewind", &_zephir_call_cache[12]);
						zephir_check_call_status();
						_23$$28 = 1;
						while (1) {
							if (_23$$28) {
								_23$$28 = 0;
							} else {
								ZEPHIR_CALL_METHOD_CACHED(NULL, &_15$$28, "next", &_zephir_call_cache[13]);
								zephir_check_call_status();
							}
							ZEPHIR_CALL_METHOD_CACHED(&_22$$28, &_15$$28, "valid", &_zephir_call_cache[14]);
							zephir_check_call_status();
							if (!zend_is_true(&_22$$28)) {
								break;
							}
							ZEPHIR_CALL_METHOD_CACHED(&part, &_15$$28, "key", &_zephir_call_cache[15]);
							zephir_check_call_status();
							ZEPHIR_CALL_METHOD_CACHED(&position, &_15$$28, "current", &_zephir_call_cache[16]);
							zephir_check_call_status();
								ZEPHIR_OBS_NVAR(&matchPosition);
								_24$$35 = zephir_array_isset_fetch(&matchPosition, &matches, &position, 0);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								if (_24$$35) {
									if (Z_TYPE_P(&converters) == IS_ARRAY) {
										_25$$37 = zephir_array_isset_value(&converters, &part);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										if (_25$$37) {
											continue;
										}
									}
									zephir_array_update_zval(&parts, &part, &matchPosition, PH_COPY | PH_SEPARATE);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								} else {
									if (Z_TYPE_P(&converters) == IS_ARRAY) {
										_26$$40 = zephir_array_isset_value(&converters, &part);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										if (_26$$40) {
										}
									}
								}
						}
					}
					ZEPHIR_INIT_NVAR(&_15$$28);
					zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "_matches"), 178, &matches);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "_matchedRoute"), 177, &route);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				break;
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_4, "rewind", &_zephir_call_cache[17]);
		zephir_check_call_status();
		_28 = 1;
		while (1) {
			if (_28) {
				_28 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_4, "next", &_zephir_call_cache[18]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_27, &_4, "valid", &_zephir_call_cache[19]);
			zephir_check_call_status();
			if (!zend_is_true(&_27)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&route, &_4, "current", &_zephir_call_cache[20]);
			zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&methods, &route, "getHttpMethods", &_zephir_call_cache[21]);
				zephir_check_call_status();
				if (Z_TYPE_P(&methods) != IS_NULL) {
					if (Z_TYPE_P(&request) == IS_NULL) {
						zephir_read_property_cached(&_29$$43, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "_dependencyInjector"), 168, PH_NOISY_CC | PH_READONLY);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_CPY_WRT(&dependencyInjector, &_29$$43);
						if (Z_TYPE_P(&dependencyInjector) != IS_OBJECT) {
							ZEPHIR_THROW_EXCEPTION_DEBUG_STR(stub_router_exception_ce, "A dependency injection container is required to access the 'request' service", "stub/router.zep", 342);
							return;
						}
						ZEPHIR_INIT_NVAR(&_30$$43);
						ZVAL_STRING(&_30$$43, "request");
						ZEPHIR_CALL_METHOD_CACHED(&request, &dependencyInjector, "getShared", &_zephir_call_cache[22], &_30$$43);
						zephir_check_call_status();
					}
					ZEPHIR_CALL_METHOD_CACHED(&_31$$42, &request, "isMethod", &_zephir_call_cache[23], &methods);
					zephir_check_call_status();
					if (ZEPHIR_IS_FALSE_IDENTICAL(&_31$$42)) {
						continue;
					}
				}
				ZEPHIR_CALL_METHOD_CACHED(&hostname, &route, "getHostName", &_zephir_call_cache[24]);
				zephir_check_call_status();
				if (Z_TYPE_P(&hostname) != IS_NULL) {
					if (Z_TYPE_P(&request) == IS_NULL) {
						ZEPHIR_OBS_NVAR(&dependencyInjector);
						zephir_read_property_cached(&dependencyInjector, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "_dependencyInjector"), 168, PH_NOISY_CC);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (Z_TYPE_P(&dependencyInjector) != IS_OBJECT) {
							ZEPHIR_THROW_EXCEPTION_DEBUG_STR(stub_router_exception_ce, "A dependency injection container is required to access the 'request' service", "stub/router.zep", 363);
							return;
						}
						ZEPHIR_INIT_NVAR(&_32$$47);
						ZVAL_STRING(&_32$$47, "request");
						ZEPHIR_CALL_METHOD_CACHED(&request, &dependencyInjector, "getShared", &_zephir_call_cache[25], &_32$$47);
						zephir_check_call_status();
					}
					if (Z_TYPE_P(&currentHostName) != IS_OBJECT) {
						ZEPHIR_CALL_METHOD_CACHED(&currentHostName, &request, "getHttpHost", &_zephir_call_cache[26]);
						zephir_check_call_status();
					}
					if (Z_TYPE_P(&currentHostName) != IS_NULL) {
						continue;
					}
					if (zephir_memnstr_str(&hostname, SL("("), "stub/router.zep", 380)) {
						if (zephir_memnstr_str(&hostname, SL("#"), "stub/router.zep", 381)) {
							ZEPHIR_INIT_NVAR(&regexHostName);
							ZEPHIR_CONCAT_SVS(&regexHostName, "#^", &hostname, "$#");
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						} else {
							ZEPHIR_CPY_WRT(&regexHostName, &hostname);
						}
						ZEPHIR_INIT_NVAR(&_33$$51);
						ZEPHIR_INIT_NVAR(&matched);
						zephir_preg_match(&matched, &regexHostName, &currentHostName, &_33$$51, 0, 0 , 0 );
					} else {
						_34$$54 = ZEPHIR_IS_EQUAL(&currentHostName, &hostname);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&matched);
						ZVAL_BOOL(&matched, _34$$54);
					}
					if (!(zephir_is_true(&matched))) {
						continue;
					}
				}
				ZEPHIR_CALL_METHOD_CACHED(&pattern, &route, "getCompiledPattern", &_zephir_call_cache[27]);
				zephir_check_call_status();
				if (zephir_memnstr_str(&pattern, SL("^"), "stub/router.zep", 399)) {
					ZEPHIR_INIT_NVAR(&routeFound);
					zephir_preg_match(&routeFound, &pattern, &handledUri, &matches, 0, 0 , 0 );
				} else {
					_35$$57 = ZEPHIR_IS_EQUAL(&pattern, &handledUri);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&routeFound);
					ZVAL_BOOL(&routeFound, _35$$57);
				}
				if (zephir_is_true(&routeFound)) {
					ZEPHIR_CALL_METHOD_CACHED(&beforeMatch, &route, "getBeforeMatch", &_zephir_call_cache[28]);
					zephir_check_call_status();
					if (Z_TYPE_P(&beforeMatch) != IS_NULL) {
						if (zephir_is_callable(&beforeMatch)) {
							ZEPHIR_THROW_EXCEPTION_DEBUG_STR(stub_router_exception_ce, "Before-Match callback is not callable in matched route", "stub/router.zep", 413);
							return;
						}
					}
				}
				if (zephir_is_true(&routeFound)) {
					ZEPHIR_CALL_METHOD_CACHED(&paths, &route, "getPaths", &_zephir_call_cache[29]);
					zephir_check_call_status();
					ZEPHIR_CPY_WRT(&parts, &paths);
					if (Z_TYPE_P(&matches) == IS_ARRAY) {
						ZEPHIR_CALL_METHOD_CACHED(&converters, &route, "getConverters", &_zephir_call_cache[30]);
						zephir_check_call_status();
						if (Z_TYPE_P(&paths) == IS_STRING) {
							ZEPHIR_INIT_NVAR(&_37$$62);
							zephir_string_to_char_array(&_37$$62, &paths);
							_36$$62 = &_37$$62;
						} else {
							_36$$62 = &paths;
						}
						ZEPHIR_INIT_NVAR(&_38$$62);
						ZVAL_COPY(&_38$$62, _36$$62);
						zephir_is_iterable(&_38$$62, 0, "stub/router.zep", 465);
						if (Z_TYPE_P(&_38$$62) == IS_ARRAY) {
							ZEND_HASH_FOREACH_KEY_VAL(Z_ARRVAL_P(&_38$$62), _40$$62, _41$$62, _39$$62)
							{
								ZEPHIR_INIT_NVAR(&part);
								if (_41$$62 != NULL) { 
									ZVAL_STR_COPY(&part, _41$$62);
								} else {
									ZVAL_LONG(&part, _40$$62);
								}
								ZEPHIR_INIT_NVAR(&position);
								ZVAL_COPY(&position, _39$$62);
								ZEPHIR_OBS_NVAR(&matchPosition);
								_42$$63 = zephir_array_isset_fetch(&matchPosition, &matches, &position, 0);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								if (_42$$63) {
									if (Z_TYPE_P(&converters) == IS_ARRAY) {
										_43$$65 = zephir_array_isset_value(&converters, &part);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										if (_43$$65) {
											continue;
										}
									}
									zephir_array_update_zval(&parts, &part, &matchPosition, PH_COPY | PH_SEPARATE);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								} else {
									if (Z_TYPE_P(&converters) == IS_ARRAY) {
										_44$$68 = zephir_array_isset_value(&converters, &part);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										if (_44$$68) {
										}
									}
								}
							} ZEND_HASH_FOREACH_END();
						} else {
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_38$$62, "rewind", &_zephir_call_cache[31]);
							zephir_check_call_status();
							_46$$62 = 1;
							while (1) {
								if (_46$$62) {
									_46$$62 = 0;
								} else {
									ZEPHIR_CALL_METHOD_CACHED(NULL, &_38$$62, "next", &_zephir_call_cache[32]);
									zephir_check_call_status();
								}
								ZEPHIR_CALL_METHOD_CACHED(&_45$$62, &_38$$62, "valid", &_zephir_call_cache[33]);
								zephir_check_call_status();
								if (!zend_is_true(&_45$$62)) {
									break;
								}
								ZEPHIR_CALL_METHOD_CACHED(&part, &_38$$62, "key", &_zephir_call_cache[34]);
								zephir_check_call_status();
								ZEPHIR_CALL_METHOD_CACHED(&position, &_38$$62, "current", &_zephir_call_cache[35]);
								zephir_check_call_status();
									ZEPHIR_OBS_NVAR(&matchPosition);
									_47$$69 = zephir_array_isset_fetch(&matchPosition, &matches, &position, 0);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									if (_47$$69) {
										if (Z_TYPE_P(&converters) == IS_ARRAY) {
											_48$$71 = zephir_array_isset_value(&converters, &part);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											if (_48$$71) {
												continue;
											}
										}
										zephir_array_update_zval(&parts, &part, &matchPosition, PH_COPY | PH_SEPARATE);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
									} else {
										if (Z_TYPE_P(&converters) == IS_ARRAY) {
											_49$$74 = zephir_array_isset_value(&converters, &part);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											if (_49$$74) {
											}
										}
									}
							}
						}
						ZEPHIR_INIT_NVAR(&_38$$62);
						zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "_matches"), 178, &matches);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
					zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "_matchedRoute"), 177, &route);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					break;
				}
		}
	}
	ZEPHIR_INIT_NVAR(&_4);
	if (zephir_is_true(&routeFound)) {
		if (1) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "_wasMatched"), 176, &__$true);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "_wasMatched"), 176, &__$false);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		if (0) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "_wasMatched"), 176, &__$true);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "_wasMatched"), 176, &__$false);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	if (!(zephir_is_true(&routeFound))) {
		zephir_memory_observe(&notFoundPaths);
		zephir_read_property_cached(&notFoundPaths, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "_notFoundPaths"), 179, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&notFoundPaths) != IS_NULL) {
			ZEPHIR_CPY_WRT(&parts, &notFoundPaths);
			ZEPHIR_INIT_NVAR(&routeFound);
			ZVAL_BOOL(&routeFound, 1);
		}
	}
	if (zephir_is_true(&routeFound)) {
		zephir_memory_observe(&vnamespace);
		_50$$79 = zephir_array_isset_key_fetch(&vnamespace, &parts, ZEPHIR_INTERNED(_zephir_interned[7], "namespace"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_50$$79) {
			if (!(zephir_is_numeric(&vnamespace))) {
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "_namespace"), 180, &vnamespace);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_unset_key(&parts, ZEPHIR_INTERNED(_zephir_interned[7], "namespace"), PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_read_property_cached(&_51$$82, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "_defaultNamespace"), 171, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "_namespace"), 180, &_51$$82);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		zephir_memory_observe(&module);
		_52$$79 = zephir_array_isset_key_fetch(&module, &parts, ZEPHIR_INTERNED(_zephir_interned[10], "module"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_52$$79) {
			if (!(zephir_is_numeric(&module))) {
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "_module"), 181, &module);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_unset_key(&parts, ZEPHIR_INTERNED(_zephir_interned[10], "module"), PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_read_property_cached(&_53$$85, this_ptr, ZEPHIR_INTERNED(_zephir_interned[12], "_defaultModule"), 172, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "_module"), 181, &_53$$85);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		zephir_memory_observe(&controller);
		_54$$79 = zephir_array_isset_key_fetch(&controller, &parts, ZEPHIR_INTERNED(_zephir_interned[13], "controller"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_54$$79) {
			if (!(zephir_is_numeric(&controller))) {
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[14], "_controller"), 182, &controller);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_unset_key(&parts, ZEPHIR_INTERNED(_zephir_interned[13], "controller"), PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_read_property_cached(&_55$$88, this_ptr, ZEPHIR_INTERNED(_zephir_interned[15], "_defaultController"), 173, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[14], "_controller"), 182, &_55$$88);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		zephir_memory_observe(&action);
		_56$$79 = zephir_array_isset_key_fetch(&action, &parts, ZEPHIR_INTERNED(_zephir_interned[16], "action"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_56$$79) {
			if (!(zephir_is_numeric(&action))) {
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[17], "_action"), 183, &action);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_unset_key(&parts, ZEPHIR_INTERNED(_zephir_interned[16], "action"), PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_read_property_cached(&_57$$91, this_ptr, ZEPHIR_INTERNED(_zephir_interned[18], "_defaultAction"), 174, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[17], "_action"), 183, &_57$$91);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		zephir_memory_observe(&paramsStr);
		_58$$79 = zephir_array_isset_key_fetch(&paramsStr, &parts, ZEPHIR_INTERNED(_zephir_interned[19], "params"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_58$$79) {
			ZVAL_LONG(&_59$$92, 1);
			ZEPHIR_INIT_VAR(&strParams);
			zephir_substr(&strParams, &paramsStr, 1 , 0, ZEPHIR_SUBSTR_NO_LENGTH);
			if (zephir_is_true(&strParams)) {
				ZEPHIR_INIT_NVAR(&params);
				zephir_fast_explode_str(&params, SL("/"), &strParams, NULL);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_unset_key(&parts, ZEPHIR_INTERNED(_zephir_interned[19], "params"), PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		if (zephir_fast_count_int(&params)) {
			ZEPHIR_INIT_VAR(&paramsMerge);
			zephir_fast_array_merge(&paramsMerge, &params, &parts);
		} else {
			ZEPHIR_CPY_WRT(&paramsMerge, &parts);
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[20], "_params"), 166, &paramsMerge);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_read_property_cached(&_60$$96, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "_defaultNamespace"), 171, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "_namespace"), 180, &_60$$96);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_61$$96, this_ptr, ZEPHIR_INTERNED(_zephir_interned[12], "_defaultModule"), 172, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "_module"), 181, &_61$$96);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_62$$96, this_ptr, ZEPHIR_INTERNED(_zephir_interned[15], "_defaultController"), 173, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[14], "_controller"), 182, &_62$$96);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_63$$96, this_ptr, ZEPHIR_INTERNED(_zephir_interned[18], "_defaultAction"), 174, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[17], "_action"), 183, &_63$$96);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_64$$96, this_ptr, ZEPHIR_INTERNED(_zephir_interned[21], "_defaultParams"), 175, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[20], "_params"), 166, &_64$$96);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Adds a route to the router without any HTTP constraint
 *
 *<code>
 * $router->add('/about', 'About::index');
 *</code>
 *
 * @param string pattern
 * @param string/array paths
 * @param string httpMethods
 * @return Stub\Router\Route
 */
PHP_METHOD(Stub_Router, add)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *pattern, pattern_sub, *paths = NULL, paths_sub, *httpMethods = NULL, httpMethods_sub, __$null, route, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_sub);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_UNDEF(&httpMethods_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_ZVAL(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_ZVAL_OR_NULL(httpMethods)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 2, &pattern, &paths, &httpMethods);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	if (!httpMethods) {
		httpMethods = &httpMethods_sub;
		httpMethods = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_router_route_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], pattern, paths, httpMethods);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CPY_WRT(&route, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_routes"), 167, &route);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&route);
}

/**
 * Adds a route to the router that only match if the HTTP method is GET
 *
 * @param string pattern
 * @param string/array paths
 * @return Stub\Router\Route
 */
PHP_METHOD(Stub_Router, addGet)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *pattern, pattern_sub, *paths = NULL, paths_sub, __$null, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_sub);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 1, &pattern, &paths);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "GET");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], pattern, paths, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Adds a route to the router that only match if the HTTP method is POST
 *
 * @param string pattern
 * @param string/array paths
 * @return Stub\Router\Route
 */
PHP_METHOD(Stub_Router, addPost)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *pattern, pattern_sub, *paths = NULL, paths_sub, __$null, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_sub);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 1, &pattern, &paths);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "POST");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], pattern, paths, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Adds a route to the router that only match if the HTTP method is PUT
 *
 * @param string pattern
 * @param string/array paths
 * @return Stub\Router\Route
 */
PHP_METHOD(Stub_Router, addPut)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *pattern, pattern_sub, *paths = NULL, paths_sub, __$null, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_sub);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 1, &pattern, &paths);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "PUT");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], pattern, paths, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Adds a route to the router that only match if the HTTP method is PATCH
 *
 * @param string pattern
 * @param string/array paths
 * @return Stub\Router\Route
 */
PHP_METHOD(Stub_Router, addPatch)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *pattern, pattern_sub, *paths = NULL, paths_sub, __$null, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_sub);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 1, &pattern, &paths);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "PATCH");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], pattern, paths, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Adds a route to the router that only match if the HTTP method is DELETE
 *
 * @param string pattern
 * @param string/array paths
 * @return Stub\Router\Route
 */
PHP_METHOD(Stub_Router, addDelete)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *pattern, pattern_sub, *paths = NULL, paths_sub, __$null, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_sub);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 1, &pattern, &paths);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "DELETE");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], pattern, paths, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Add a route to the router that only match if the HTTP method is OPTIONS
 *
 * @param string pattern
 * @param string/array paths
 * @return Stub\Router\Route
 */
PHP_METHOD(Stub_Router, addOptions)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *pattern, pattern_sub, *paths = NULL, paths_sub, __$null, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_sub);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 1, &pattern, &paths);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "OPTIONS");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], pattern, paths, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Adds a route to the router that only match if the HTTP method is HEAD
 *
 * @param string pattern
 * @param string/array paths
 * @return Stub\Router\Route
 */
PHP_METHOD(Stub_Router, addHead)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *pattern, pattern_sub, *paths = NULL, paths_sub, __$null, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_sub);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 1, &pattern, &paths);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "HEAD");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], pattern, paths, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Mounts a group of routes in the router
 *
 * @param Stub\Router\Group route
 * @return Stub\Router
 */
PHP_METHOD(Stub_Router, mount)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zend_bool _5$$5, _11$$8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *group, group_sub, groupRoutes, beforeMatch, hostname, routes, route, *_0$$5, _1$$5, _2$$5, *_3$$5, _4$$5, *_6$$8, _7$$8, _8$$8, *_9$$8, _10$$8, _12$$11;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&group_sub);
	ZVAL_UNDEF(&groupRoutes);
	ZVAL_UNDEF(&beforeMatch);
	ZVAL_UNDEF(&hostname);
	ZVAL_UNDEF(&routes);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&_1$$5);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_7$$8);
	ZVAL_UNDEF(&_8$$8);
	ZVAL_UNDEF(&_10$$8);
	ZVAL_UNDEF(&_12$$11);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[15];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(group)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_fetch_params(1, 1, 0, &group);
	if (Z_TYPE_P(group) != IS_OBJECT) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(stub_router_exception_ce, "The group of routes is not valid", "stub/router.zep", 677);
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&groupRoutes, group, "getRoutes", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (!(zephir_fast_count_int(&groupRoutes))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(stub_router_exception_ce, "The group of routes does not contain any routes", "stub/router.zep", 682);
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&beforeMatch, group, "getBeforeMatch", &_zephir_call_cache[1]);
	zephir_check_call_status();
	if (Z_TYPE_P(&beforeMatch) != IS_NULL) {
		if (Z_TYPE_P(&groupRoutes) == IS_STRING) {
			ZEPHIR_INIT_VAR(&_1$$5);
			zephir_string_to_char_array(&_1$$5, &groupRoutes);
			_0$$5 = &_1$$5;
		} else {
			_0$$5 = &groupRoutes;
		}
		ZEPHIR_INIT_NVAR(&_2$$5);
		ZVAL_COPY(&_2$$5, _0$$5);
		zephir_is_iterable(&_2$$5, 0, "stub/router.zep", 692);
		if (Z_TYPE_P(&_2$$5) == IS_ARRAY) {
			ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(&_2$$5), _3$$5)
			{
				ZEPHIR_INIT_NVAR(&route);
				ZVAL_COPY(&route, _3$$5);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "beforeMatch", &_zephir_call_cache[2], &beforeMatch);
				zephir_check_call_status();
			} ZEND_HASH_FOREACH_END();
		} else {
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$5, "rewind", &_zephir_call_cache[3]);
			zephir_check_call_status();
			_5$$5 = 1;
			while (1) {
				if (_5$$5) {
					_5$$5 = 0;
				} else {
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$5, "next", &_zephir_call_cache[4]);
					zephir_check_call_status();
				}
				ZEPHIR_CALL_METHOD_CACHED(&_4$$5, &_2$$5, "valid", &_zephir_call_cache[5]);
				zephir_check_call_status();
				if (!zend_is_true(&_4$$5)) {
					break;
				}
				ZEPHIR_CALL_METHOD_CACHED(&route, &_2$$5, "current", &_zephir_call_cache[6]);
				zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "beforeMatch", &_zephir_call_cache[7], &beforeMatch);
					zephir_check_call_status();
			}
		}
		ZEPHIR_INIT_NVAR(&_2$$5);
	}
	ZEPHIR_CALL_METHOD_CACHED(&hostname, group, "getHostName", &_zephir_call_cache[8]);
	zephir_check_call_status();
	if (Z_TYPE_P(&hostname) != IS_NULL) {
		if (Z_TYPE_P(&groupRoutes) == IS_STRING) {
			ZEPHIR_INIT_VAR(&_7$$8);
			zephir_string_to_char_array(&_7$$8, &groupRoutes);
			_6$$8 = &_7$$8;
		} else {
			_6$$8 = &groupRoutes;
		}
		ZEPHIR_INIT_NVAR(&_8$$8);
		ZVAL_COPY(&_8$$8, _6$$8);
		zephir_is_iterable(&_8$$8, 0, "stub/router.zep", 701);
		if (Z_TYPE_P(&_8$$8) == IS_ARRAY) {
			ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(&_8$$8), _9$$8)
			{
				ZEPHIR_INIT_NVAR(&route);
				ZVAL_COPY(&route, _9$$8);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "setHostName", &_zephir_call_cache[9], &hostname);
				zephir_check_call_status();
			} ZEND_HASH_FOREACH_END();
		} else {
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$8, "rewind", &_zephir_call_cache[10]);
			zephir_check_call_status();
			_11$$8 = 1;
			while (1) {
				if (_11$$8) {
					_11$$8 = 0;
				} else {
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$8, "next", &_zephir_call_cache[11]);
					zephir_check_call_status();
				}
				ZEPHIR_CALL_METHOD_CACHED(&_10$$8, &_8$$8, "valid", &_zephir_call_cache[12]);
				zephir_check_call_status();
				if (!zend_is_true(&_10$$8)) {
					break;
				}
				ZEPHIR_CALL_METHOD_CACHED(&route, &_8$$8, "current", &_zephir_call_cache[13]);
				zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "setHostName", &_zephir_call_cache[14], &hostname);
					zephir_check_call_status();
			}
		}
		ZEPHIR_INIT_NVAR(&_8$$8);
	}
	zephir_memory_observe(&routes);
	zephir_read_property_cached(&routes, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_routes"), 167, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&routes) == IS_ARRAY) {
		ZEPHIR_INIT_VAR(&_12$$11);
		zephir_fast_array_merge(&_12$$11, &routes, &groupRoutes);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_routes"), 167, &_12$$11);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_routes"), 167, &groupRoutes);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_THIS();
}

/**
 * Set a group of paths to be returned when none of the defined routes are matched
 *
 * @param array paths
 * @return Stub\Router
 */
PHP_METHOD(Stub_Router, notFound)
{
	zval *paths, paths_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&paths_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(paths)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &paths);
	if (Z_TYPE_P(paths) != IS_ARRAY) {
		if (Z_TYPE_P(paths) != IS_STRING) {
			ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(stub_router_exception_ce, "The not-found paths must be an array or string", "stub/router.zep", 724);
			return;
		}
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_notFoundPaths"), 179, paths);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Removes all the pre-defined routes
 */
PHP_METHOD(Stub_Router, clear)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_routes"), 167, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Returns the processed namespace name
 *
 * @return string
 */
PHP_METHOD(Stub_Router, getNamespaceName)
{

	RETURN_MEMBER(getThis(), "_namespace");
}

/**
 * Returns the processed module name
 *
 * @return string
 */
PHP_METHOD(Stub_Router, getModuleName)
{

	RETURN_MEMBER(getThis(), "_module");
}

/**
 * Returns the processed controller name
 *
 * @return string
 */
PHP_METHOD(Stub_Router, getControllerName)
{

	RETURN_MEMBER(getThis(), "_controller");
}

/**
 * Returns the processed action name
 *
 * @return string
 */
PHP_METHOD(Stub_Router, getActionName)
{

	RETURN_MEMBER(getThis(), "_action");
}

/**
 * Returns the processed parameters
 *
 * @return array
 */
PHP_METHOD(Stub_Router, getParams)
{

	RETURN_MEMBER(getThis(), "_params");
}

/**
 * Returns the route that matchs the handled URI
 *
 * @return Stub\Router\Route
 */
PHP_METHOD(Stub_Router, getMatchedRoute)
{

	RETURN_MEMBER(getThis(), "_matchedRoute");
}

/**
 * Returns the sub expressions in the regular expression matched
 *
 * @return array
 */
PHP_METHOD(Stub_Router, getMatches)
{

	RETURN_MEMBER(getThis(), "_matches");
}

/**
 * Checks if the router macthes any of the defined routes
 *
 * @return bool
 */
PHP_METHOD(Stub_Router, wasMatched)
{

	RETURN_MEMBER(getThis(), "_wasMatched");
}

/**
 * Returns all the routes defined in the router
 *
 * @return Stub\Router\Route[]
 */
PHP_METHOD(Stub_Router, getRoutes)
{

	RETURN_MEMBER(getThis(), "_routes");
}

/**
 * Returns a route object by its id
 *
 * @param string id
 * @return Stub\Router\Route
 */
PHP_METHOD(Stub_Router, getRouteById)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zend_bool _8, _6$$3, _10$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *id, id_sub, route, _0, *_1, _2, _3, *_4, _7, _5$$3, _9$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&id_sub);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_9$$5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(id)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 1, 0, &id);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_routes"), 167, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_2);
		zephir_string_to_char_array(&_2, &_0);
		_1 = &_2;
	} else {
		_1 = &_0;
	}
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_COPY(&_3, _1);
	zephir_is_iterable(&_3, 0, "stub/router.zep", 844);
	if (Z_TYPE_P(&_3) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(&_3), _4)
		{
			ZEPHIR_INIT_NVAR(&route);
			ZVAL_COPY(&route, _4);
			ZEPHIR_CALL_METHOD_CACHED(&_5$$3, &route, "getRouteId", &_zephir_call_cache[0]);
			zephir_check_call_status();
			_6$$3 = ZEPHIR_IS_EQUAL(&_5$$3, id);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_6$$3) {
				RETURN_CCTOR(&route);
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3, "rewind", &_zephir_call_cache[1]);
		zephir_check_call_status();
		_8 = 1;
		while (1) {
			if (_8) {
				_8 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_3, "next", &_zephir_call_cache[2]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_7, &_3, "valid", &_zephir_call_cache[3]);
			zephir_check_call_status();
			if (!zend_is_true(&_7)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&route, &_3, "current", &_zephir_call_cache[4]);
			zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_9$$5, &route, "getRouteId", &_zephir_call_cache[5]);
				zephir_check_call_status();
				_10$$5 = ZEPHIR_IS_EQUAL(&_9$$5, id);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_10$$5) {
					RETURN_CCTOR(&route);
				}
		}
	}
	ZEPHIR_INIT_NVAR(&_3);
	RETURN_MM_BOOL(0);
}

/**
 * Returns a route object by its name
 *
 * @param string name
 * @return Stub\Router\Route
 */
PHP_METHOD(Stub_Router, getRouteByName)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zend_bool _8, _6$$3, _10$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *name, name_sub, route, _0, *_1, _2, _3, *_4, _7, _5$$3, _9$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_sub);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_9$$5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 1, 0, &name);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_routes"), 167, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_2);
		zephir_string_to_char_array(&_2, &_0);
		_1 = &_2;
	} else {
		_1 = &_0;
	}
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_COPY(&_3, _1);
	zephir_is_iterable(&_3, 0, "stub/router.zep", 862);
	if (Z_TYPE_P(&_3) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(&_3), _4)
		{
			ZEPHIR_INIT_NVAR(&route);
			ZVAL_COPY(&route, _4);
			ZEPHIR_CALL_METHOD_CACHED(&_5$$3, &route, "getName", &_zephir_call_cache[0]);
			zephir_check_call_status();
			_6$$3 = ZEPHIR_IS_EQUAL(&_5$$3, name);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_6$$3) {
				RETURN_CCTOR(&route);
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3, "rewind", &_zephir_call_cache[1]);
		zephir_check_call_status();
		_8 = 1;
		while (1) {
			if (_8) {
				_8 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_3, "next", &_zephir_call_cache[2]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_7, &_3, "valid", &_zephir_call_cache[3]);
			zephir_check_call_status();
			if (!zend_is_true(&_7)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&route, &_3, "current", &_zephir_call_cache[4]);
			zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_9$$5, &route, "getName", &_zephir_call_cache[5]);
				zephir_check_call_status();
				_10$$5 = ZEPHIR_IS_EQUAL(&_9$$5, name);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_10$$5) {
					RETURN_CCTOR(&route);
				}
		}
	}
	ZEPHIR_INIT_NVAR(&_3);
	RETURN_MM_BOOL(0);
}

