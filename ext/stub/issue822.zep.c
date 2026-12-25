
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
#include "kernel/exception.h"


/**
 * `x instanceof C` is false when x is not an object, whatever its type, and
 * when C is not loaded, as in PHP. C can also be an object or a string known
 * only at run time.
 *
 * @see https://github.com/zephir-lang/zephir/issues/822
 */
ZEPHIR_INIT_CLASS(Stub_Issue822)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue822, stub, issue822, stub_issue822_method_entry, 0);

	zend_declare_property_null(stub_issue822_ce, SL("type"), ZEND_ACC_PUBLIC);
	zend_declare_property_long(stub_issue822_ce, SL("calls"), 0, ZEND_ACC_PUBLIC);
	zephir_declare_class_constant_string(stub_issue822_ce, SL("TEXT"), "text");

	zephir_declare_class_constant_string(stub_issue822_ce, SL("CLASS_NAME"), "ArrayObject");

	return SUCCESS;
}

PHP_METHOD(Stub_Issue822, isThis)
{
	zval *value, value_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_instance_of_ev(value, zephir_fetch_class_no_autoload(this_ptr)));
}

PHP_METHOD(Stub_Issue822, isOwnClass)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_instance_of_ev(value, stub_issue822_ce));
}

PHP_METHOD(Stub_Issue822, isSelf)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_instance_of_ev(value, stub_issue822_ce));
}

PHP_METHOD(Stub_Issue822, isStatic)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_instance_of_ev(value, zephir_get_called_scope(execute_data)));
}

PHP_METHOD(Stub_Issue822, isInternalClass)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_is_instance_of(value, SL("ArrayObject")));
}

PHP_METHOD(Stub_Issue822, isNotLoaded)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_is_instance_of(value, SL("Issue822NotLoaded")));
}

PHP_METHOD(Stub_Issue822, isMixed)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_is_instance_of(value, SL("ArrayObject")));
}

PHP_METHOD(Stub_Issue822, isInt)
{
	zval *value_param = NULL;
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value_param);
	RETURN_BOOL(0);
}

PHP_METHOD(Stub_Issue822, isLong)
{
	zval *value_param = NULL;
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value_param);
	RETURN_BOOL(0);
}

PHP_METHOD(Stub_Issue822, isDouble)
{
	zval *value_param = NULL;
	double value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value_param);
	RETURN_BOOL(0);
}

PHP_METHOD(Stub_Issue822, isBool)
{
	zval *value_param = NULL;
	zend_bool value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value_param);
	RETURN_BOOL(0);
}

PHP_METHOD(Stub_Issue822, isChar)
{
	char value;
	value = 'c';
	RETURN_BOOL(0);
}

PHP_METHOD(Stub_Issue822, isString)
{
	zval value_zv;
	zend_string *value = NULL;

	ZVAL_UNDEF(&value_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&value_zv, value);
	RETURN_BOOL(0);
}

PHP_METHOD(Stub_Issue822, isArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value_param = NULL;
	zval value;

	ZVAL_UNDEF(&value);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(value, value_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &value_param);
	zephir_get_arrval(&value, value_param);
	RETURN_MM_BOOL(0);
}

/**
 * Values written in the source, and the ones the compiler folds.
 */
PHP_METHOD(Stub_Issue822, literals)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _2;
	zval result, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);

	ZEPHIR_INIT_VAR(&result);
	array_init(&result);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_BOOL(&_0, 0);
	zephir_array_append(&result, &_0, PH_SEPARATE, "stub/issue822.zep", 99);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 0);
	zephir_array_append(&result, &_0, PH_SEPARATE, "stub/issue822.zep", 100);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 0);
	zephir_array_append(&result, &_0, PH_SEPARATE, "stub/issue822.zep", 101);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 0);
	zephir_array_append(&result, &_0, PH_SEPARATE, "stub/issue822.zep", 102);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 0);
	zephir_array_append(&result, &_0, PH_SEPARATE, "stub/issue822.zep", 103);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 0);
	zephir_array_append(&result, &_0, PH_SEPARATE, "stub/issue822.zep", 104);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_BOOL(&_0, 0);
	zephir_array_append(&result, &_0, PH_SEPARATE, "stub/issue822.zep", 105);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	array_init(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_BOOL(&_1, 0);
	zephir_array_append(&result, &_1, PH_SEPARATE, "stub/issue822.zep", 106);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 2, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 1);
	zephir_array_fast_append(&_2, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 2);
	zephir_array_fast_append(&_2, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, 0);
	zephir_array_append(&result, &_1, PH_SEPARATE, "stub/issue822.zep", 107);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, 0);
	zephir_array_append(&result, &_1, PH_SEPARATE, "stub/issue822.zep", 108);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_BOOL(&_1, 0);
	zephir_array_append(&result, &_1, PH_SEPARATE, "stub/issue822.zep", 109);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&result);
}

/**
 * A native value still has to be computed: it can throw or warn.
 */
PHP_METHOD(Stub_Issue822, isComparison)
{
	zend_bool _0;
	zval *left, left_sub, *right, right_sub;

	ZVAL_UNDEF(&left_sub);
	ZVAL_UNDEF(&right_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(left)
		Z_PARAM_ZVAL(right)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &left, &right);
	_0 = ZEPHIR_LT(left, right);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(((void) (_0), 0));
}

PHP_METHOD(Stub_Issue822, isCast)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(((void) (zephir_get_intval(value)), 0));
}

PHP_METHOD(Stub_Issue822, isRemainder)
{
	zend_long _0;
	zval *left_param = NULL, *right_param = NULL;
	zend_long left, right;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(left)
		Z_PARAM_LONG(right)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &left_param, &right_param);
	_0 = zephir_safe_mod_long_long(left, right);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(((void) (_0), 0));
}

PHP_METHOD(Stub_Issue822, isClassOf)
{
	zend_class_entry *_0;
	zval *value, value_sub, *type, type_sub;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&type_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &value, &type);
	_0 = zephir_fetch_class_no_autoload(type);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(zephir_instance_of_ev(value, _0));
}

PHP_METHOD(Stub_Issue822, isClassOfMixed)
{
	zend_class_entry *_0;
	zval *value, value_sub, *type, type_sub;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&type_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &value, &type);
	_0 = zephir_fetch_class_no_autoload(type);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(zephir_instance_of_ev(value, _0));
}

PHP_METHOD(Stub_Issue822, isNamed)
{
	zend_string *type = NULL;
	zval *value, value_sub, type_zv;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&type_zv);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(value)
		Z_PARAM_STR(type)
	ZEND_PARSE_PARAMETERS_END();
	value = ZEND_CALL_ARG(execute_data, 1);
	ZVAL_STR(&type_zv, type);
	RETURN_BOOL(zephir_instance_of_ev(value, zephir_fetch_class_no_autoload(&type_zv)));
}

PHP_METHOD(Stub_Issue822, isIntClassOf)
{
	zend_class_entry *_0;
	zval *value_param = NULL, *type, type_sub;
	zend_long value;

	ZVAL_UNDEF(&type_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(value)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &value_param, &type);
	_0 = zephir_fetch_class_no_autoload(type);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(0);
}

PHP_METHOD(Stub_Issue822, isLiteralClassOf)
{
	zval *type, type_sub;

	ZVAL_UNDEF(&type_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &type);
	RETURN_BOOL(0);
}

PHP_METHOD(Stub_Issue822, isPropertyClass)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_class_entry *_1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value, value_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &value);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 164, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_fetch_class_no_autoload(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(zephir_instance_of_ev(value, _1));
}

PHP_METHOD(Stub_Issue822, isElementClass)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_class_entry *_1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval types;
	zval *value, value_sub, *types_param = NULL, _0;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&types);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(value)
		ZEPHIR_Z_PARAM_ARRAY(types, types_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &value, &types_param);
	zephir_get_arrval(&types, types_param);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &types, ZEPHIR_INTERNED(_zephir_interned[0], "key"), PH_NOISY, "stub/issue822.zep", 164);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_fetch_class_no_autoload(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(zephir_instance_of_ev(value, _1));
}

PHP_METHOD(Stub_Issue822, isReturnedClass)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_class_entry *_1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *value, value_sub, *type, type_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&type_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &value, &type);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "countCall", &_zephir_call_cache[0], type);
	zephir_check_call_status();
	_1 = zephir_fetch_class_no_autoload(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(zephir_instance_of_ev(value, _1));
}

PHP_METHOD(Stub_Issue822, isIntReturnedClass)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_class_entry *_1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value_param = NULL, *type, type_sub, _0;
	zend_long value, ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&type_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(value)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &value_param, &type);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "countCall", &_zephir_call_cache[0], type);
	zephir_check_call_status();
	_1 = zephir_fetch_class_no_autoload(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(0);
}

PHP_METHOD(Stub_Issue822, isLiteralName)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_is_instance_of(value, SL("ArrayObject")));
}

PHP_METHOD(Stub_Issue822, isQualifiedLiteralName)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_instance_of_ev(value, stub_issue822_ce));
}

/**
 * A string is a full name: this one is not Stub\Issue822.
 */
PHP_METHOD(Stub_Issue822, isShortLiteralName)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_is_instance_of(value, SL("Issue822")));
}

PHP_METHOD(Stub_Issue822, isEmptyLiteralName)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_instance_of_ev(value, NULL));
}

PHP_METHOD(Stub_Issue822, isConstantName)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_is_instance_of(value, SL("ArrayObject")));
}

PHP_METHOD(Stub_Issue822, ifClassOf)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_class_entry *_0;
	zval result;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value, value_sub, *type, type_sub;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&type_sub);
	ZVAL_UNDEF(&result);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &value, &type);
	ZEPHIR_INIT_VAR(&result);
	ZVAL_STRING(&result, "no");
	_0 = zephir_fetch_class_no_autoload(type);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_instance_of_ev(value, _0)) {
		ZEPHIR_INIT_NVAR(&result);
		ZVAL_STRING(&result, "yes");
	}
	RETURN_CTOR(&result);
}

PHP_METHOD(Stub_Issue822, ifNotClassOf)
{
	zend_class_entry *_0;
	zval *value, value_sub, *type, type_sub;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&type_sub);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &value, &type);
	_0 = zephir_fetch_class_no_autoload(type);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	if (!(zephir_instance_of_ev(value, _0))) {
		RETURN_STRING("no");
	}
	RETURN_STRING("yes");
}

PHP_METHOD(Stub_Issue822, whileClassOf)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_class_entry *_2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, count;
	zephir_fcall_cache_entry *_1 = NULL, *_3 = NULL;
	zval *values_param = NULL, *type, type_sub, _0;
	zval values;

	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&type_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(values, values_param)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &values_param, &type);
	zephir_get_arrval(&values, values_param);
	count = 0;
	while (1) {
		ZEPHIR_CALL_FUNCTION(&_0, "current", &_1, 41, &values);
		zephir_check_call_status();
		_2 = zephir_fetch_class_no_autoload(type);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(zephir_instance_of_ev(&_0, _2))) {
			break;
		}
		ZEPHIR_OBSERVE_IF_UNDEF(&values);
		ZEPHIR_MAKE_REF(&values);
		ZEPHIR_CALL_FUNCTION(NULL, "array_shift", &_3, 3, &values);
		ZEPHIR_UNREF(&values);
		zephir_check_call_status();
		count += 1;
	}
	RETURN_MM_LONG(count);
}

PHP_METHOD(Stub_Issue822, andClassOf)
{
	zend_class_entry *_1;
	zval *first_param = NULL, *value, value_sub, *type, type_sub;
	zend_bool first, _0;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&type_sub);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_BOOL(first)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(3, 0, &first_param, &value, &type);
	_0 = first;
	if (_0) {
		_1 = zephir_fetch_class_no_autoload(type);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
		_0 = zephir_instance_of_ev(value, _1);
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue822, orClassOf)
{
	zend_class_entry *_1;
	zval *first_param = NULL, *value, value_sub, *type, type_sub;
	zend_bool first, _0;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&type_sub);
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_BOOL(first)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(3, 0, &first_param, &value, &type);
	_0 = first;
	if (!(_0)) {
		_1 = zephir_fetch_class_no_autoload(type);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
		_0 = zephir_instance_of_ev(value, _1);
	}
	RETURN_BOOL(_0);
}

PHP_METHOD(Stub_Issue822, ternaryClassOf)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_class_entry *_1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value, value_sub, *type, type_sub, _0;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&type_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &value, &type);
	ZEPHIR_INIT_VAR(&_0);
	_1 = zephir_fetch_class_no_autoload(type);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_instance_of_ev(value, _1)) {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "yes");
	} else {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "no");
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Stub_Issue822, caughtClassOf)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_class_entry *_0$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *value, value_sub, *type, type_sub, e, _1;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&type_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(value)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &value, &type);
	/* try_start_1: */

		_0$$3 = zephir_fetch_class_no_autoload(type);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		if (zephir_instance_of_ev(value, _0$$3)) {
			RETURN_MM_STRING("yes");
		}
		RETURN_MM_STRING("no");

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_1);
		ZVAL_OBJ(&_1, EG(exception));
		Z_ADDREF_P(&_1);
		if (zephir_is_instance_of(&_1, SL("Error"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_1);
			ZEPHIR_RETURN_CALL_METHOD_CACHED(&e, "getMessage", &_zephir_call_cache[0]);
			zephir_check_call_status();
			RETURN_MM();
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
}

PHP_METHOD(Stub_Issue822, closureIsThis)
{
	zval *this_ptr = getThis();
	zephir_create_closure_ex(return_value, this_ptr, stub_106__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Issue822, closureIsClassOf)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *type, type_sub, _0;

	ZVAL_UNDEF(&type_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &type);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_107__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 0, type);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_107__closure_ce, SL("__invoke"));
	RETURN_MM();
}

PHP_METHOD(Stub_Issue822, catchNotLoaded)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *exception, exception_sub, e, _0;

	ZVAL_UNDEF(&exception_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(exception)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &exception);
	/* try_start_1: */

		zephir_throw_exception_debug(exception, "stub/issue822.zep", 286);
		goto try_end_1;
	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Issue822NotLoaded"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_0);
			RETURN_MM_STRING("not loaded");
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_MM_STRING("nothing");
}

PHP_METHOD(Stub_Issue822, catchAfterNotLoaded)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *exception, exception_sub, e, _0;

	ZVAL_UNDEF(&exception_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(exception)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &exception);
	/* try_start_1: */

		zephir_throw_exception_debug(exception, "stub/issue822.zep", 299);
		goto try_end_1;
	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_is_instance_of(&_0, SL("Issue822NotLoaded"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_0);
			RETURN_MM_STRING("not loaded");
		} else {
			if (zephir_is_instance_of(&_0, SL("RuntimeException"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(&e, &_0);
				ZEPHIR_RETURN_CALL_METHOD_CACHED(&e, "getMessage", &_zephir_call_cache[0]);
				zephir_check_call_status();
				RETURN_MM();
			} else {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	RETURN_MM_STRING("nothing");
}

PHP_METHOD(Stub_Issue822, countCall)
{
	zval *type, type_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&type_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(type)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &type);
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_property_assign_op(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "calls"), 165, &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETVAL_ZVAL(type, 1, 0);
	return;
}

