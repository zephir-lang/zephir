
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
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/array.h"
#include "kernel/fcall.h"
#include "kernel/string.h"
#include "kernel/concat.h"
#include "kernel/iterator.h"
#include "kernel/reference.h"
#include "kernel/main.h"


ZEPHIR_INIT_CLASS(Stub_Closures)
{
	ZEPHIR_REGISTER_CLASS(Stub, Closures, stub, closures, stub_closures_method_entry, 0);

	zend_declare_property_null(stub_closures_ce, SL("_argument"), ZEND_ACC_PROTECTED);
	zend_declare_property_null(stub_closures_ce, SL("_function"), ZEND_ACC_PROTECTED);
	zend_declare_property_string(stub_closures_ce, SL("_name"), "default", ZEND_ACC_PROTECTED);
	zend_declare_property_string(stub_closures_ce, SL("property1873"), "call from closure", ZEND_ACC_PROTECTED);
	return SUCCESS;
}

PHP_METHOD(Stub_Closures, simple1)
{

	zephir_create_closure_ex(return_value, NULL, stub_13__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Closures, simple2)
{

	zephir_create_closure_ex(return_value, NULL, stub_14__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Closures, simple3)
{

	zephir_create_closure_ex(return_value, NULL, stub_15__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Closures, simple4)
{

	zephir_create_closure_ex(return_value, NULL, stub_16__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Closures, simple5)
{

	zephir_create_closure_ex(return_value, NULL, stub_17__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Closures, arrow1)
{

	zephir_create_closure_ex(return_value, NULL, stub_18__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Closures, arrow2)
{

	zephir_create_closure_ex(return_value, NULL, stub_19__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Closures, testUseCommand)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1;
	zend_long abc;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	abc = 1;
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_20__closure_ce);
	ZVAL_UNDEF(&_1);
	ZVAL_LONG(&_1, abc);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "abc"), 0, &_1);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_20__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Closures, issue1860)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *abc_param = NULL, _0;
	zval abc;

	ZVAL_UNDEF(&abc);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(abc, abc_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &abc_param);
	zephir_get_arrval(&abc, abc_param);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_21__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "abc"), 0, &abc);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_21__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/642
 */
PHP_METHOD(Stub_Closures, issue642)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _1;
	zval obj, closure, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&obj);
	ZVAL_UNDEF(&closure);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init(&_0);
	ZEPHIR_CPY_WRT(&obj, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_VAR(&closure);
	zephir_create_closure_ex(&closure, NULL, stub_22__closure_ce, SL("__invoke"));
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 1, 0);
	zephir_array_fast_append(&_1, &obj);
	ZEPHIR_CALL_USER_FUNC_ARRAY(return_value, &closure, &_1);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Closures, issue1036SetArgument)
{
	zval *argument, argument_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&argument_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(argument)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &argument);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_argument"), 35, argument);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Closures, issue1036SetFunction)
{
	zval *func, func_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&func_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_CALLABLE(func)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &func);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_function"), 36, func);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/1036
 */
PHP_METHOD(Stub_Closures, issue1036Call)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_function"), 36, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "_argument"), 35, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 1, 0);
	zephir_array_fast_append(&_2, &_1);
	ZEPHIR_CALL_USER_FUNC_ARGS(return_value, &_0, &_2);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2497
 */
PHP_METHOD(Stub_Closures, issue2497Helper)
{

	RETURN_STRING("hello");
}

PHP_METHOD(Stub_Closures, issue2497ClosureThis)
{
	zval *this_ptr = getThis();
	zephir_create_closure_ex(return_value, this_ptr, stub_23__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Closures, issue2497ClosureThisWithUse)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *name, name_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &name);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_24__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0, name);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "__$zephir_this"), 0, this_ptr);
	zephir_create_closure_bound(return_value, &_0, this_ptr, stub_24__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Closures, issue2497PropertyAccess)
{
	zval *this_ptr = getThis();
	zephir_create_closure_ex(return_value, this_ptr, stub_25__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Closures, issue2497SetName)
{
	zval name_zv;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&name_zv, name);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "_name"), 37, &name_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/1873
 *
 * Original reporter's minimal repro: a closure returned from a method
 * that reads a protected property of the enclosing class via `this->`.
 * Note the return type is `<\Closure>`, not `string` — the PR draft
 * (#2203) declared it `-> string` which is itself a type bug under the
 * runtime-return-type enforcement added for #1991.
 */
PHP_METHOD(Stub_Closures, issue1873)
{
	zval *this_ptr = getThis();
	zephir_create_closure_ex(return_value, this_ptr, stub_26__closure_ce, SL("__invoke"));
	return;
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/1873
 *
 * Variant: closure reads an array property and joins it inside the body.
 * Exercises the property-access + intra-closure expression combination.
 */
PHP_METHOD(Stub_Closures, issue1873ArrayProperty)
{
	zval *this_ptr = getThis();
	zephir_create_closure_ex(return_value, this_ptr, stub_27__closure_ce, SL("__invoke"));
	return;
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/1873
 *
 * Variant: closure reads multiple properties and concatenates them.
 * Ensures multi-property reads inside a single closure compile cleanly.
 */
PHP_METHOD(Stub_Closures, issue1873MultipleProperties)
{
	zval *this_ptr = getThis();
	zephir_create_closure_ex(return_value, this_ptr, stub_28__closure_ce, SL("__invoke"));
	return;
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/1873
 *
 * Variant: closure both reads and writes a property — the binding via
 * Closure::bindTo must preserve mutability of the enclosing instance.
 */
PHP_METHOD(Stub_Closures, issue1873PropertyWriter)
{
	zval *this_ptr = getThis();
	zephir_create_closure_ex(return_value, this_ptr, stub_29__closure_ce, SL("__invoke"));
	return;
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/1873
 *
 * Variant: closure reads a property AND uses a captured local via
 * `use()`. Verifies #1873 (property) and #2497 (use) compose.
 *
 * String-typed captures are covered separately by #2562
 * (see issue2562StringUse).
 */
PHP_METHOD(Stub_Closures, issue1873PropertyAndUse)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *prefix, prefix_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&prefix_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(prefix)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &prefix);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_30__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "prefix"), 0, prefix);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "__$zephir_this"), 0, this_ptr);
	zephir_create_closure_bound(return_value, &_0, this_ptr, stub_30__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2562
 *
 * Capturing a scalar `string`-typed variable in a closure via `use()`.
 * String params are stored as `zend_string *` (#2462), so the capture
 * must box them with ZVAL_STR, not ZVAL_STRING (which expects char *).
 */
PHP_METHOD(Stub_Closures, issue2562StringUse)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval name_zv, _0;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_31__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0, &name_zv);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "__$zephir_this"), 0, this_ptr);
	zephir_create_closure_bound(return_value, &_0, this_ptr, stub_31__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2321
 *
 * Original reporter's symptom: `preg_replace_callback(..., [this, 'private'])`
 * from inside the same class produced "cannot access private method".
 *
 * Root cause sits in the PHP engine: when an internal function
 * (`preg_replace_callback`) validates a `callable` argument, it walks
 * back through `prev_execute_data` to the nearest **user-code** frame
 * to determine the visibility scope. Zephir-compiled methods register
 * as `ZEND_INTERNAL_FUNCTION` so they are skipped, leaving the check
 * with no scope and rejecting otherwise-valid private callbacks.
 *
 * Workaround: use a Zephir closure that calls the private method
 * directly. Closures capture `this` (per #2497) and PHP doesn't
 * re-validate visibility when the callable is already a Closure
 * object.
 */
PHP_METHOD(Stub_Closures, issue2321CallPrivateCallback)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval value_zv;
	zend_string *value = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value_zv);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&value_zv);
	ZVAL_STR_COPY(&value_zv, value);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "issue2321filterQuery", &_zephir_call_cache[0], &value_zv);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Closures, issue2321filterQuery)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval value_zv, _0, _1;
	zend_string *value = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&value_zv);
	ZVAL_STR_COPY(&value_zv, value);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_closure_ex(&_0, this_ptr, stub_32__closure_ce, SL("__invoke"));
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "/(?:[^%:!\\$&'\\(\\)\\*\\+,;=@\\/\\?]+|%(?![A-Fa-f0-9]{2}))/u");
	ZEPHIR_RETURN_CALL_FUNCTION("preg_replace_callback", NULL, 32, &_1, &_0, &value_zv);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Closures, issue2321doUrlEncode)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *matches_param = NULL, _0;
	zval matches;

	ZVAL_UNDEF(&matches);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(matches, matches_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &matches_param);
	zephir_get_arrval(&matches, matches_param);
	zephir_memory_observe(&_0);
	zephir_array_fetch_long(&_0, &matches, 0, PH_NOISY, "stub/closures.zep", 261);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_FUNCTION("rawurlencode", NULL, 33, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2321
 *
 * Variant: protected callback. Same idiom — wrap the method call in
 * a closure that captures `this`, then pass the closure as the
 * callback. PHP doesn't re-validate visibility on Closure callbacks.
 */
PHP_METHOD(Stub_Closures, issue2321ProtectedCallback)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval value_zv, _0, _1;
	zend_string *value = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&value_zv);
	ZVAL_STR_COPY(&value_zv, value);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_closure_ex(&_0, this_ptr, stub_33__closure_ce, SL("__invoke"));
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "/[a-z]/");
	ZEPHIR_RETURN_CALL_FUNCTION("preg_replace_callback", NULL, 32, &_1, &_0, &value_zv);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Closures, issue2321ProtectedUpper)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *matches_param = NULL, _0;
	zval matches;

	ZVAL_UNDEF(&matches);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(matches, matches_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &matches_param);
	zephir_get_arrval(&matches, matches_param);
	zephir_memory_observe(&_0);
	zephir_array_fetch_long(&_0, &matches, 0, PH_NOISY, "stub/closures.zep", 284);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_fast_strtoupper(return_value, &_0);
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2321
 *
 * Variant: array-map over a private method through a Zephir closure.
 * Covers a second common PHP-internal-callable consumer.
 */
PHP_METHOD(Stub_Closures, issue2321ArrayMapPrivate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *values_param = NULL, _0;
	zval values;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(values, values_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &values_param);
	zephir_get_arrval(&values, values_param);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_create_closure_ex(&_0, this_ptr, stub_34__closure_ce, SL("__invoke"));
	ZEPHIR_RETURN_CALL_FUNCTION("array_map", NULL, 5, &_0, &values);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Closures, issue2321Doubled)
{
	zval *val_param = NULL;
	zend_long val;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(val)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &val_param);
	RETURN_LONG((val * 2));
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2638
 *
 * Capturing a `string` **local**. Locals never use the native
 * `zend_string *` strategy, so the capture is already a zval and must
 * not be boxed again — boxing it emitted `ZVAL_STRING` on a zval, which
 * does not compile.
 */
PHP_METHOD(Stub_Closures, issue2638StringLocalUse)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0;
	zval name;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&name);
	ZVAL_STRING(&name, "");
	ZEPHIR_INIT_NVAR(&name);
	ZVAL_STRING(&name, "abc");
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_35__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0, &name);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_35__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2638
 *
 * Variant: a `string` **parameter** that is reassigned in the body. Two
 * mutations disqualify it from the native-string strategy, so it is held
 * as a zval exactly like a local — the same capture path, reachable
 * without changing any compiler option.
 */
PHP_METHOD(Stub_Closures, issue2638StringParamMutatedUse)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *name_param = NULL, _1;
	zval name, _0;

	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_STR(name_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &name_param);
	zephir_get_strval(&name, name_param);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, &name, "!");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&name, &_0);
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_36__closure_ce);
	zephir_update_property_zval_cached(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0, &name);
	zephir_create_closure_bound(return_value, &_1, NULL, stub_36__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * Captures used to live in `public static` properties on the synthetic
 * per-source-site closure class, so every closure created from one source
 * line shared a single slot and the newest creation overwrote the older
 * ones. Each of the methods below is called twice with different arguments
 * and both closures are kept alive, which is exactly the shape that fails.
 */
PHP_METHOD(Stub_Closures, issue2652Scalar)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *n_param = NULL, _0, _1;
	zend_long n;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(n)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &n_param);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_37__closure_ce);
	ZVAL_UNDEF(&_1);
	ZVAL_LONG(&_1, n);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "n"), 0, &_1);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_37__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * A native `zend_string *` parameter: the capture goes through the
 * companion `<name>_zv` zval rather than the boxing switch.
 */
PHP_METHOD(Stub_Closures, issue2652Str)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval name_zv, _0;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_38__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0, &name_zv);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_38__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 */
PHP_METHOD(Stub_Closures, issue2652Arr)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *items_param = NULL, _0;
	zval items;

	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(items, items_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &items_param);
	zephir_get_arrval(&items, items_param);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_39__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 0, &items);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_39__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * An object capture is by handle in PHP: mutating the object after the
 * closure was created is visible inside it.
 */
PHP_METHOD(Stub_Closures, issue2652Obj)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *box, box_sub, _0;

	ZVAL_UNDEF(&box_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(box)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &box);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_40__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "box"), 0, box);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_40__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * Capture plus `this`: the closure's bound `$this` is the only
 * per-instance slot the engine gives an internal-function closure, so it
 * now holds the capture carrier and the enclosing object rides along on
 * it.
 */
PHP_METHOD(Stub_Closures, issue2652WithThis)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *name, name_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &name);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_41__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0, name);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "__$zephir_this"), 0, this_ptr);
	zephir_create_closure_bound(return_value, &_0, this_ptr, stub_41__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * `return this->prop;` is emitted as `RETURN_MEMBER(getThis(), ...)`,
 * which does not follow the rebound `this_ptr`. Without the fix this
 * reads the property off the capture carrier instead of the enclosing
 * object.
 */
PHP_METHOD(Stub_Closures, issue2652ReturnProperty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *suffix, suffix_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&suffix_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(suffix)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &suffix);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_42__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "suffix"), 0, suffix);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "__$zephir_this"), 0, this_ptr);
	zephir_create_closure_bound(return_value, &_0, this_ptr, stub_42__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * Same story for `return this;`, emitted as `RETURN_THIS()`.
 */
PHP_METHOD(Stub_Closures, issue2652ReturnThis)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *tag, tag_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&tag_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(tag)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &tag);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_43__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "tag"), 0, tag);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "__$zephir_this"), 0, this_ptr);
	zephir_create_closure_bound(return_value, &_0, this_ptr, stub_43__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * Closures built in a loop each capture their own iteration value.
 */
PHP_METHOD(Stub_Closures, issue2652Loop)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_foreach_cursor _4;
	HashPosition _2;
	zval _0;
	zval result, i, _1, *_3, _5$$3, _6$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&i);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&result);
	array_init(&result);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 3, 0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 0);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &_0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_1, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_1, &_4, 0, NULL);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&i);
		ZVAL_COPY_DEREF(&i, _3);
			ZEPHIR_INIT_NVAR(&_5$$3);
			object_init_ex(&_5$$3, stub_44__closure_ce);
			zephir_update_property_zval_cached(&_5$$3, ZEPHIR_INTERNED(_zephir_interned[0], "i"), 0, &i);
			ZEPHIR_INIT_NVAR(&_6$$3);
			ZEPHIR_INIT_NVAR(&_6$$3);
			zephir_create_closure_bound(&_6$$3, &_5$$3, NULL, stub_44__closure_ce, SL("__invoke"));
			zephir_array_append(&result, &_6$$3, PH_SEPARATE, "stub/closures.zep", 460);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&result);
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * A by-value capture is a snapshot taken when the closure is created;
 * later writes to the enclosing variable are not visible inside it.
 */
PHP_METHOD(Stub_Closures, issue2652Snapshot)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval callback, _0, _1;
	zend_long value = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&callback);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	value = 5;
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_45__closure_ce);
	ZVAL_UNDEF(&_1);
	ZVAL_LONG(&_1, value);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 0, &_1);
	ZEPHIR_INIT_VAR(&callback);
	zephir_create_closure_bound(&callback, &_0, NULL, stub_45__closure_ce, SL("__invoke"));
	value = 99;
	RETURN_CCTOR(&callback);
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * Writing to a by-value capture inside the body is local to the call: PHP
 * re-seeds the bound variable on every invocation, so two calls of the
 * same closure both return the same value.
 */
PHP_METHOD(Stub_Closures, issue2652BodyMutation)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *n_param = NULL, _0, _1;
	zend_long n;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(n)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &n_param);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_46__closure_ce);
	ZVAL_UNDEF(&_1);
	ZVAL_LONG(&_1, n);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "n"), 0, &_1);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_46__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * `use (&x)` shares one storage slot: writes inside the closure are
 * visible to every other holder of the same capture, and persist across
 * calls.
 */
PHP_METHOD(Stub_Closures, issue2652ByRefShared)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval counter, bump, read, _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&counter);
	ZVAL_UNDEF(&bump);
	ZVAL_UNDEF(&read);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&counter);
	zephir_make_local_reference(&counter);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 0);
	zephir_reference_assign(&counter, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_47__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "counter"), &counter);
	ZEPHIR_INIT_VAR(&bump);
	zephir_create_closure_bound(&bump, &_1, NULL, stub_47__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	object_init_ex(&_2, stub_48__closure_ce);
	zephir_update_property_reference_fast(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "counter"), &counter);
	ZEPHIR_INIT_VAR(&read);
	zephir_create_closure_bound(&read, &_2, NULL, stub_48__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &bump);
	zephir_array_fast_append(return_value, &read);
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * A by-reference write inside the closure is visible to the enclosing
 * scope.
 */
PHP_METHOD(Stub_Closures, issue2652ByRefWritesOut)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval value, bump, _0, _1, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&bump);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&value);
	zephir_make_local_reference(&value);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 0);
	zephir_reference_assign(&value, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_49__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "value"), &value);
	ZEPHIR_INIT_VAR(&bump);
	zephir_create_closure_bound(&bump, &_1, NULL, stub_49__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_CALL_USER_FUNC(&_2, &bump);
	zephir_check_call_status();
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_CALL_USER_FUNC(&_3, &bump);
	zephir_check_call_status();
	zephir_release_temporaries(1, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&value));
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2652
 *
 * And a write in the enclosing scope after the closure was created is
 * visible inside it, which is what separates `use (&x)` from `use (x)`.
 */
PHP_METHOD(Stub_Closures, issue2652ByRefReadsLateWrite)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval value, reader, _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&reader);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&value);
	zephir_make_local_reference(&value);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_reference_assign(&value, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_50__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "value"), &value);
	ZEPHIR_INIT_VAR(&reader);
	zephir_create_closure_bound(&reader, &_1, NULL, stub_50__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 42);
	zephir_reference_assign(&value, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&reader);
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2667
 *
 * Captures live on a carrier object bound as the closure's `$this`, so
 * every rebinding entry point has to carry them across to the closure it
 * builds.
 */
PHP_METHOD(Stub_Closures, issue2667Scalar)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *n_param = NULL, _0, _1;
	zend_long n;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(n)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &n_param);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_51__closure_ce);
	ZVAL_UNDEF(&_1);
	ZVAL_LONG(&_1, n);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "n"), 0, &_1);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_51__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2667
 */
PHP_METHOD(Stub_Closures, issue2667Str)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval name_zv, _0;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_52__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0, &name_zv);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_52__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2667
 */
PHP_METHOD(Stub_Closures, issue2667Arr)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *items_param = NULL, _0;
	zval items;

	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(items, items_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &items_param);
	zephir_get_arrval(&items, items_param);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_53__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 0, &items);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_53__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2667
 */
PHP_METHOD(Stub_Closures, issue2667Obj)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *box, box_sub, _0;

	ZVAL_UNDEF(&box_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(box)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &box);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_54__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "box"), 0, box);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_54__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2667
 *
 * A body that reads `this` gets the enclosing object off the carrier, so a
 * rebind has to replace that too.
 */
PHP_METHOD(Stub_Closures, issue2667WithThis)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *tag, tag_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&tag_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(tag)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &tag);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_55__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "tag"), 0, tag);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "__$zephir_this"), 0, this_ptr);
	zephir_create_closure_bound(return_value, &_0, this_ptr, stub_55__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2667
 *
 * The reference ends up held by this one closure, so a rebind splits off a
 * private copy, exactly as PHP's `zend_array_dup_value()` does.
 */
PHP_METHOD(Stub_Closures, issue2667ByRef)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval counter, bump, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&counter);
	ZVAL_UNDEF(&bump);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&counter);
	zephir_make_local_reference(&counter);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 0);
	zephir_reference_assign(&counter, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_56__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "counter"), &counter);
	ZEPHIR_INIT_VAR(&bump);
	zephir_create_closure_bound(&bump, &_1, NULL, stub_56__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 1, 0);
	zephir_array_fast_append(return_value, &bump);
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2667
 *
 * Here two closures hold the same reference, so a rebind keeps sharing it.
 */
PHP_METHOD(Stub_Closures, issue2667ByRefShared)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval counter, bump, read, _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&counter);
	ZVAL_UNDEF(&bump);
	ZVAL_UNDEF(&read);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&counter);
	zephir_make_local_reference(&counter);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 0);
	zephir_reference_assign(&counter, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_57__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "counter"), &counter);
	ZEPHIR_INIT_VAR(&bump);
	zephir_create_closure_bound(&bump, &_1, NULL, stub_57__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	object_init_ex(&_2, stub_58__closure_ce);
	zephir_update_property_reference_fast(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "counter"), &counter);
	ZEPHIR_INIT_VAR(&read);
	zephir_create_closure_bound(&read, &_2, NULL, stub_58__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &bump);
	zephir_array_fast_append(return_value, &read);
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2667
 *
 * A closure with no captures binds no carrier and rebinds unchanged.
 */
PHP_METHOD(Stub_Closures, issue2667Plain)
{

	zephir_create_closure_ex(return_value, NULL, stub_59__closure_ce, SL("__invoke"));
	return;
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * The shape from the issue. A parameter keeps its native C shape under a
 * shadow name and the declared name becomes the shared reference, so the
 * closure carries the parameter's slot the way PHP's `use (&$param)` does.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefParam)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *seed_byref, seed_byref_sub, seed, _0;

	ZVAL_UNDEF(&seed_byref_sub);
	ZVAL_UNDEF(&seed);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(seed_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&seed);
	zephir_make_local_reference(&seed);
	zephir_fetch_params(1, 1, 0, &seed_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&seed), seed_byref);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_60__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "seed"), &seed);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_60__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * Two closures over one parameter get one reference between them, the way
 * PHP's second by-reference bind reuses the reference the first one made.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefParamShared)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *seed_byref, seed_byref_sub, seed, bump, read, _0, _1;

	ZVAL_UNDEF(&seed_byref_sub);
	ZVAL_UNDEF(&seed);
	ZVAL_UNDEF(&bump);
	ZVAL_UNDEF(&read);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(seed_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&seed);
	zephir_make_local_reference(&seed);
	zephir_fetch_params(1, 1, 0, &seed_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&seed), seed_byref);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_61__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "seed"), &seed);
	ZEPHIR_INIT_VAR(&bump);
	zephir_create_closure_bound(&bump, &_0, NULL, stub_61__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_62__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "seed"), &seed);
	ZEPHIR_INIT_VAR(&read);
	zephir_create_closure_bound(&read, &_1, NULL, stub_62__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &bump);
	zephir_array_fast_append(return_value, &read);
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * A by-value capture is a snapshot taken when the closure is created; the
 * by-reference one keeps seeing the enclosing scope's later writes.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefAndByValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *seed_byref, seed_byref_sub, seed, byRef, byValue, _0, _1, _2;

	ZVAL_UNDEF(&seed_byref_sub);
	ZVAL_UNDEF(&seed);
	ZVAL_UNDEF(&byRef);
	ZVAL_UNDEF(&byValue);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(seed_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&seed);
	zephir_make_local_reference(&seed);
	zephir_fetch_params(1, 1, 0, &seed_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&seed), seed_byref);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_63__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "seed"), &seed);
	ZEPHIR_INIT_VAR(&byRef);
	zephir_create_closure_bound(&byRef, &_0, NULL, stub_63__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_64__closure_ce);
	zephir_update_property_zval_cached(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "seed"), 0, Z_REFVAL_P(&seed));
	ZEPHIR_INIT_VAR(&byValue);
	zephir_create_closure_bound(&byValue, &_1, NULL, stub_64__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_LONG(&_2, 100);
	zephir_reference_assign(&seed, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &byRef);
	zephir_array_fast_append(return_value, &byValue);
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * Zephir has no by-reference parameters, so the argument is the caller's
 * own copy: a write through the capture stays inside this call.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefParamIsLocal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *seed_byref, seed_byref_sub, seed, write, _0, _1;

	ZVAL_UNDEF(&seed_byref_sub);
	ZVAL_UNDEF(&seed);
	ZVAL_UNDEF(&write);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(seed_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&seed);
	zephir_make_local_reference(&seed);
	zephir_fetch_params(1, 1, 0, &seed_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&seed), seed_byref);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_65__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "seed"), &seed);
	ZEPHIR_INIT_VAR(&write);
	zephir_create_closure_bound(&write, &_0, NULL, stub_65__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_CALL_USER_FUNC(&_1, &write);
	zephir_check_call_status();
	zephir_release_temporaries(1, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 1, 0);
	zephir_array_fast_append(return_value, Z_REFVAL_P(&seed));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * A write before the closure is created is the value it starts from.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefParamWrittenFirst)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *seed_byref, seed_byref_sub, seed, _0, _1;

	ZVAL_UNDEF(&seed_byref_sub);
	ZVAL_UNDEF(&seed);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(seed_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&seed);
	zephir_make_local_reference(&seed);
	zephir_fetch_params(1, 1, 0, &seed_byref);
	ZVAL_COPY_DEREF(Z_REFVAL_P(&seed), seed_byref);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, 7);
	zephir_reference_assign(&seed, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, stub_66__closure_ce);
	zephir_update_property_reference_fast(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "seed"), &seed);
	zephir_create_closure_bound(return_value, &_1, NULL, stub_66__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * A typed parameter is unboxed into a C scalar, so its shadow is what the
 * `ZEND_PARSE_PARAMETERS` block fills and the reference is seeded from it.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefTypedInt)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *n_byref_param = NULL, n, _0;
	zend_long n_byref;

	ZVAL_UNDEF(&n);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(n_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&n);
	zephir_make_local_reference(&n);
	zephir_fetch_params(1, 1, 0, &n_byref_param);
	ZVAL_LONG(Z_REFVAL_P(&n), n_byref);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_67__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "n"), &n);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_67__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * A `string` parameter is a native `zend_string *`; the reference is
 * seeded from the companion zval the prologue always fills.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefTypedString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval s_byref_zv, s, _0;
	zend_string *s_byref = NULL;

	ZVAL_UNDEF(&s_byref_zv);
	ZVAL_UNDEF(&s);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&s);
	zephir_make_local_reference(&s);
	zephir_memory_observe(&s_byref_zv);
	ZVAL_STR_COPY(&s_byref_zv, s_byref);
	ZVAL_COPY(Z_REFVAL_P(&s), &s_byref_zv);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_68__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "s"), &s);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_68__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * Appending through the shared slot has to keep working after the method
 * that owned the parameter returned.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefTypedArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *items_byref_param = NULL, items, _0;
	zval items_byref;

	ZVAL_UNDEF(&items_byref);
	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(items_byref, items_byref_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&items);
	zephir_make_local_reference(&items);
	zephir_fetch_params(1, 1, 0, &items_byref_param);
	zephir_get_arrval(&items_byref, items_byref_param);
	ZVAL_COPY(Z_REFVAL_P(&items), &items_byref);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_69__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "items"), &items);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_69__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * An optional parameter's default is assigned to the shadow by the usual
 * default-value machinery before the reference is seeded from it.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefOptionalParam)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *seed_byref = NULL, seed_byref_sub, seed, _0;

	ZVAL_UNDEF(&seed_byref_sub);
	ZVAL_UNDEF(&seed);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(seed_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&seed);
	zephir_make_local_reference(&seed);
	zephir_fetch_params(1, 0, 1, &seed_byref);
	if (!seed_byref) {
		seed_byref = &seed_byref_sub;
		ZEPHIR_INIT_VAR(seed_byref);
		ZVAL_LONG(seed_byref, 3);
	}
	ZVAL_COPY_DEREF(Z_REFVAL_P(&seed), seed_byref);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_70__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "seed"), &seed);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_70__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * A variadic is collected into a plain local, so it only needs the same
 * copy into the reference.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefVariadicParam)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval rest_byref, rest, _0;

	ZVAL_UNDEF(&rest_byref);
	ZVAL_UNDEF(&rest);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&rest);
	zephir_make_local_reference(&rest);
	ZEPHIR_INIT_VAR(&rest_byref);
	zephir_get_args_from(&rest_byref, 0);
	ZVAL_COPY(Z_REFVAL_P(&rest), &rest_byref);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_71__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "rest"), &rest);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_71__closure_ce, SL("__invoke"));
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * Rewriting a refcounted value through the shared slot has to release the
 * one it replaces. A literal is the shape that shows it: `ZVAL_STRING()`
 * allocates a fresh `zend_string` and overwrites without a destructor, so
 * without the release every rewrite drops one on the floor.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefRewrite)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, i;
	zval s_byref_zv, s, hold, _0, _1$$3;
	zend_string *s_byref = NULL;

	ZVAL_UNDEF(&s_byref_zv);
	ZVAL_UNDEF(&s);
	ZVAL_UNDEF(&hold);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(s_byref)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&s);
	zephir_make_local_reference(&s);
	zephir_memory_observe(&s_byref_zv);
	ZVAL_STR_COPY(&s_byref_zv, s_byref);
	ZVAL_COPY(Z_REFVAL_P(&s), &s_byref_zv);
	i = 0;
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_72__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "s"), &s);
	ZEPHIR_INIT_VAR(&hold);
	zephir_create_closure_bound(&hold, &_0, NULL, stub_72__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		if (!(i < 20)) {
			break;
		}
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "a rewritten value long enough not to be interned by luck");
		zephir_reference_assign(&s, &_1$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_release_temporaries(1, &_1$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		i = (i + 1);
	}
	ZEPHIR_CALL_USER_FUNC(return_value, &hold);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2668
 *
 * Same shape for an array: `zephir_create_array()` builds a new
 * `zend_array` over whatever the slot held.
 */
PHP_METHOD(Stub_Closures, issue2668ByRefRewriteArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, i;
	zval *items_byref_param = NULL, items, hold, _0, _1$$3, _2$$3, _3$$3;
	zval items_byref;

	ZVAL_UNDEF(&items_byref);
	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&hold);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(items_byref, items_byref_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&items);
	zephir_make_local_reference(&items);
	zephir_fetch_params(1, 1, 0, &items_byref_param);
	zephir_get_arrval(&items_byref, items_byref_param);
	ZVAL_COPY(Z_REFVAL_P(&items), &items_byref);
	i = 0;
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_73__closure_ce);
	zephir_update_property_reference_fast(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "items"), &items);
	ZEPHIR_INIT_VAR(&hold);
	zephir_create_closure_bound(&hold, &_0, NULL, stub_73__closure_ce, SL("__invoke"));
	zephir_release_temporaries(1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		if (!(i < 50)) {
			break;
		}
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZEPHIR_INIT_NVAR(&_2$$3);
		zephir_create_array(&_2$$3, 8, 0);
		ZEPHIR_INIT_NVAR(&_3$$3);
		ZVAL_LONG(&_3$$3, 1);
		zephir_array_fast_append(&_2$$3, &_3$$3);
		ZEPHIR_INIT_NVAR(&_3$$3);
		ZVAL_LONG(&_3$$3, 2);
		zephir_array_fast_append(&_2$$3, &_3$$3);
		ZEPHIR_INIT_NVAR(&_3$$3);
		ZVAL_LONG(&_3$$3, 3);
		zephir_array_fast_append(&_2$$3, &_3$$3);
		ZEPHIR_INIT_NVAR(&_3$$3);
		ZVAL_LONG(&_3$$3, 4);
		zephir_array_fast_append(&_2$$3, &_3$$3);
		ZEPHIR_INIT_NVAR(&_3$$3);
		ZVAL_LONG(&_3$$3, 5);
		zephir_array_fast_append(&_2$$3, &_3$$3);
		ZEPHIR_INIT_NVAR(&_3$$3);
		ZVAL_LONG(&_3$$3, 6);
		zephir_array_fast_append(&_2$$3, &_3$$3);
		ZEPHIR_INIT_NVAR(&_3$$3);
		ZVAL_LONG(&_3$$3, 7);
		zephir_array_fast_append(&_2$$3, &_3$$3);
		ZEPHIR_INIT_NVAR(&_3$$3);
		ZVAL_LONG(&_3$$3, 8);
		zephir_array_fast_append(&_2$$3, &_3$$3);
		ZEPHIR_CPY_WRT(&_1$$3, &_2$$3);
		zephir_reference_assign(&items, &_1$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_release_temporaries(3, &_1$$3, &_2$$3, &_3$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		i = (i + 1);
	}
	ZEPHIR_CALL_USER_FUNC(return_value, &hold);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2686
 */
PHP_METHOD(Stub_Closures, issue2686ArrowAliasConstant)
{

	zephir_create_closure_ex(return_value, NULL, stub_74__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Closures, issue2686ArrowAliasInstanceOf)
{

	zephir_create_closure_ex(return_value, NULL, stub_75__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Closures, issue2686ArrowAliasClassName)
{

	zephir_create_closure_ex(return_value, NULL, stub_76__closure_ce, SL("__invoke"));
	return;
}

