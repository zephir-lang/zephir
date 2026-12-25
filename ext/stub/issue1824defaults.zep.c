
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
#include "kernel/array.h"
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/operators.h"
#include "kernel/concat.h"
#include "kernel/fcall.h"
#include "kernel/generator.h"


/**
 * Constant expressions as the default of a parameter. Every method has a twin
 * in Issue1824DefaultsMirror, the same code in plain PHP.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
ZEPHIR_INIT_CLASS(Stub_Issue1824Defaults)
{
	ZEPHIR_REGISTER_CLASS_EX(Stub, Issue1824Defaults, stub, issue1824defaults, stub_issue1824base_ce, stub_issue1824defaults_method_entry, 0);

	zephir_declare_class_constant_long(stub_issue1824defaults_ce, SL("A"), 1);

	zephir_declare_class_constant_long(stub_issue1824defaults_ce, SL("B"), 2);

	zephir_declare_class_constant_string(stub_issue1824defaults_ce, SL("S"), "s");

	zephir_declare_class_constant_string(stub_issue1824defaults_ce, SL("Q"), "it's \"q\" \\ \n");

	zephir_declare_class_constant_double(stub_issue1824defaults_ce, SL("D"), 1.5);

	zephir_declare_class_constant_bool(stub_issue1824defaults_ce, SL("T"), 1);

	zephir_declare_class_constant_null(stub_issue1824defaults_ce, SL("N"));

	{
		zval _zc0;
		array_init_size(&_zc0, 2);
		zval _zc1;
		array_init_size(&_zc1, 3);
		add_next_index_long(&_zc1, 1);
		add_next_index_long(&_zc1, 2);
		add_assoc_zval_ex(&_zc0, SL("k"), &_zc1);
		zephir_declare_class_constant_array(stub_issue1824defaults_ce, SL("ARR"), &_zc0);
	}

	zend_class_implements(stub_issue1824defaults_ce, 1, stub_issue1824interface_ce);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue1824Defaults, viaInterface)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval p_zv, *z = NULL, z_sub;
	zend_string *p = NULL;

	ZVAL_UNDEF(&p_zv);
	ZVAL_UNDEF(&z_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		z = ZEND_CALL_ARG(execute_data, 2);
	}
	if (!p) {
		p = ZEPHIR_INTERNED(_zephir_interned[0], "interface!");
		ZVAL_STR(&p_zv, p);
	} else {
		ZVAL_STR(&p_zv, p);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p_zv);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, constant)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = 1;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, stringConstant)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval p_zv, *z = NULL, z_sub;
	zend_string *p = NULL;

	ZVAL_UNDEF(&p_zv);
	ZVAL_UNDEF(&z_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		z = ZEND_CALL_ARG(execute_data, 2);
	}
	if (!p) {
		p = ZEPHIR_INTERNED(_zephir_interned[0], "s");
		ZVAL_STR(&p_zv, p);
	} else {
		ZVAL_STR(&p_zv, p);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p_zv);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, untypedConstant)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_DOUBLE(p, 1.5);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, nullConstant)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub, __$null;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZVAL_NULL(&__$null);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		p = &__$null;
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, escapedConstant)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_STRING(p, "it's \"q\" \\ \n");
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, arrayConstant)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0, _2;
	zval p, _1;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&_0);
		zephir_create_array(&_0, 1, 0);
		ZEPHIR_INIT_VAR(&_1);
		zephir_create_array(&_1, 2, 0);
		ZEPHIR_INIT_VAR(&_2);
		ZVAL_LONG(&_2, 1);
		zephir_array_fast_append(&_1, &_2);
		ZEPHIR_INIT_NVAR(&_2);
		ZVAL_LONG(&_2, 2);
		zephir_array_fast_append(&_1, &_2);
		zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_1, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&p, &_0);
	} else {
		zephir_get_arrval(&p, p_param);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, intConstantForADouble)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	double p = (double) 1;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_DOUBLE(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_DOUBLE(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, sum)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = 3;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, flags)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = 3;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, partlyFolded)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = 5;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, concatenation)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval p_zv, *z = NULL, z_sub;
	zend_string *p = NULL;

	ZVAL_UNDEF(&p_zv);
	ZVAL_UNDEF(&z_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		z = ZEND_CALL_ARG(execute_data, 2);
	}
	if (!p) {
		p = ZEPHIR_INTERNED(_zephir_interned[0], "ab");
		ZVAL_STR(&p_zv, p);
	} else {
		ZVAL_STR(&p_zv, p);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p_zv);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, concatenatedConstants)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval p_zv, *z = NULL, z_sub;
	zend_string *p = NULL;

	ZVAL_UNDEF(&p_zv);
	ZVAL_UNDEF(&z_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		z = ZEND_CALL_ARG(execute_data, 2);
	}
	if (!p) {
		p = ZEPHIR_INTERNED(_zephir_interned[0], "it's \"q\" \\ \n-s");
		ZVAL_STR(&p_zv, p);
	} else {
		ZVAL_STR(&p_zv, p);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p_zv);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, reassignedString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub;
	zval p, _0;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_STR(p_param)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&p);
		ZVAL_STRING(&p, "s'\\\n");
	} else {
		zephir_get_strval(&p, p_param);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_VS(&_0, &p, "m");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&p, &_0);
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, reassignedInt)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = 4;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	p = (p + 1);
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, reassignedVariable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub, _0;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_LONG(p, 4);
	} else {
		ZEPHIR_SEPARATE_PARAM(p);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	zephir_array_fast_append(&_0, p);
	ZEPHIR_CPY_WRT(p, &_0);
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, ternary)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_LONG(p, 1);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, shortTernary)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_STRING(p, "x");
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, coalesce)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_STRING(p, "x");
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, coalesceKeepsTheLeft)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = 1;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, coalesceOfAMissingOffset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_STRING(p, "none");
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, offset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_LONG(p, 2);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, arrayOfExpressions)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0, _1;
	zval p, _2;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&_0);
		zephir_create_array(&_0, 3, 0);
		ZEPHIR_INIT_VAR(&_1);
		ZVAL_LONG(&_1, 3);
		zephir_array_fast_append(&_0, &_1);
		zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "k"), 2);
		ZEPHIR_INIT_VAR(&_2);
		zephir_create_array(&_2, 1, 0);
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_DOUBLE(&_1, 3.0);
		zephir_array_fast_append(&_2, &_1);
		zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "s"), &_2, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&p, &_0);
	} else {
		zephir_get_arrval(&p, p_param);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, arrayOfConstants)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0, _1;
	zval p, _2, _3;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&_0);
		zephir_create_array(&_0, 2, 0);
		ZEPHIR_INIT_VAR(&_1);
		ZVAL_LONG(&_1, 1);
		zephir_array_fast_append(&_0, &_1);
		ZEPHIR_INIT_VAR(&_2);
		zephir_create_array(&_2, 1, 0);
		ZEPHIR_INIT_VAR(&_3);
		zephir_create_array(&_3, 2, 0);
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_LONG(&_1, 1);
		zephir_array_fast_append(&_3, &_1);
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_LONG(&_1, 2);
		zephir_array_fast_append(&_3, &_1);
		zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_3, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_2, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&p, &_0);
	} else {
		zephir_get_arrval(&p, p_param);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, arrayUnion)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0, _2;
	zval p, _1;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&_0);
		zephir_create_array(&_0, 2, 0);
		ZEPHIR_INIT_VAR(&_1);
		zephir_create_array(&_1, 2, 0);
		ZEPHIR_INIT_VAR(&_2);
		ZVAL_LONG(&_2, 1);
		zephir_array_fast_append(&_1, &_2);
		ZEPHIR_INIT_NVAR(&_2);
		ZVAL_LONG(&_2, 2);
		zephir_array_fast_append(&_1, &_2);
		zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "k"), &_1, PH_COPY | PH_SEPARATE);
		zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "z"), 1);
		ZEPHIR_CPY_WRT(&p, &_0);
	} else {
		zephir_get_arrval(&p, p_param);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, emptyArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&p);
		array_init(&p);
	} else {
		zephir_get_arrval(&p, p_param);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, intForADouble)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	double p = (double) 3;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_DOUBLE(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_DOUBLE(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, division)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	double p = 0.75;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_DOUBLE(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_DOUBLE(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, negative)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = -1;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, negation)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_bool p = 0;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_BOOL(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, comparison)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_bool p = 1;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_BOOL(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, nullExpression)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval p_zv, *z = NULL, z_sub;
	zend_string *p = NULL;

	ZVAL_UNDEF(&p_zv);
	ZVAL_UNDEF(&z_sub);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		z = ZEND_CALL_ARG(execute_data, 2);
	}
	if (!p) {
		ZVAL_NULL(&p_zv);
	} else {
		ZVAL_STR(&p_zv, p);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p_zv);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, nullFromATernary)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub;
	zend_long p = 0;

	ZVAL_UNDEF(&z_sub);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG_OR_NULL(p, is_null_true)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 1, 0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, phpConstant)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _1, _0;
	zend_long p = 0;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&_1);
		if (UNEXPECTED(zephir_default_value(&_1, "PHP_INT_MAX", stub_issue1824defaults_ce, MAY_BE_LONG, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		p = Z_LVAL_P(&_1);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, phpVersion)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		if (UNEXPECTED(zephir_default_value(p, "PHP_VERSION_ID", stub_issue1824defaults_ce, MAY_BE_ANY, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, phpFlags)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_LONG(p, 768);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, phpString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_STR(p_param)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&p);
		if (UNEXPECTED(zephir_default_value(&p, "PHP_EOL . 'x'", stub_issue1824defaults_ce, MAY_BE_STRING, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_get_strval(&p, p_param);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, constantDefinedLater)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_STR(p_param)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&p);
		if (UNEXPECTED(zephir_default_value(&p, "ISSUE1824_LATE_CONSTANT . 'x'", stub_issue1824defaults_ce, MAY_BE_STRING, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_get_strval(&p, p_param);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, neverDefined)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		if (UNEXPECTED(zephir_default_value(p, "ISSUE1824_NEVER_DEFINED", stub_issue1824defaults_ce, MAY_BE_ANY, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, laterNumber)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _1, _0;
	zend_long p = 0;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&_1);
		if (UNEXPECTED(zephir_default_value(&_1, "ISSUE1824_LATER_NUMBER", stub_issue1824defaults_ce, MAY_BE_LONG, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		p = Z_LVAL_P(&_1);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, laterWord)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _1, _0;
	zend_long p = 0;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&_1);
		if (UNEXPECTED(zephir_default_value(&_1, "ISSUE1824_LATER_WORD", stub_issue1824defaults_ce, MAY_BE_LONG, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		p = Z_LVAL_P(&_1);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, foreignConstant)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _1, _0;
	zend_long p = 0;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&_1);
		if (UNEXPECTED(zephir_default_value(&_1, "\\ArrayObject::ARRAY_AS_PROPS", stub_issue1824defaults_ce, MAY_BE_LONG, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		p = Z_LVAL_P(&_1);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, foreignString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_STR(p_param)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&p);
		if (UNEXPECTED(zephir_default_value(&p, "\\DateTimeInterface::ATOM . '!'", stub_issue1824defaults_ce, MAY_BE_STRING, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_get_strval(&p, p_param);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, foreignInAnArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(p, p_param)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&p);
		if (UNEXPECTED(zephir_default_value(&p, "[\\ArrayObject::STD_PROP_LIST, self::A]", stub_issue1824defaults_ce, MAY_BE_ARRAY, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_get_arrval(&p, p_param);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, foreignComparison)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _1, _0;
	zend_bool p = 0;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&_1);
		if (UNEXPECTED(zephir_default_value(&_1, "\\ArrayObject::STD_PROP_LIST > 0", stub_issue1824defaults_ce, MAY_BE_BOOL, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		p = (Z_TYPE_P(&_1) == IS_TRUE);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_BOOL(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, foreignIntForADouble)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _1, _0;
	double p = 0;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_DOUBLE(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&_1);
		if (UNEXPECTED(zephir_default_value(&_1, "\\ArrayObject::STD_PROP_LIST", stub_issue1824defaults_ce, MAY_BE_DOUBLE, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		p = Z_DVAL_P(&_1);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_DOUBLE(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, versionDependentFlags)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = ZEND_ATTRIBUTE_TARGET_CLASS | ZEND_ATTRIBUTE_IS_REPEATABLE;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, versionDependentSum)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		if (UNEXPECTED(zephir_default_value(p, "\\Attribute::TARGET_ALL + 1", stub_issue1824defaults_ce, MAY_BE_ANY, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, versionDependentConstant)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = ZEND_ATTRIBUTE_TARGET_ALL;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, className)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval p_zv, *z = NULL, z_sub;
	zend_string *p = NULL;

	ZVAL_UNDEF(&p_zv);
	ZVAL_UNDEF(&z_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		z = ZEND_CALL_ARG(execute_data, 2);
	}
	if (!p) {
		p = ZEPHIR_INTERNED(_zephir_interned[0], "Stub\\Issue1824Defaultsx");
		ZVAL_STR(&p_zv, p);
	} else {
		ZVAL_STR(&p_zv, p);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &p_zv);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, parentConstant)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = 8;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, grouped)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub, _0;
	zend_long p = 7;

	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, groupedCoalesce)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_STRING(p, "12");
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, groupedSigns)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_LONG(p, 0);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, union)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p = NULL, p_sub, *z = NULL, z_sub;

	ZVAL_UNDEF(&p_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	if (p && UNEXPECTED(!zephir_verify_union_arg(p, 1))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &p, &z);
	if (!p) {
		p = &p_sub;
		ZEPHIR_INIT_VAR(p);
		ZVAL_STRING(p, "1u");
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, p);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, closure)
{

	zephir_create_closure_ex(return_value, NULL, stub_80__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Issue1824Defaults, closureWithAForeignConstant)
{

	zephir_create_closure_ex(return_value, NULL, stub_81__closure_ce, SL("__invoke"));
	return;
}

PHP_METHOD(Stub_Issue1824Defaults, calledFromZephir)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_create_array(return_value, 5, 0);
	ZEPHIR_CALL_SELF_CACHED(&_0, "sum", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_CALL_SELF_CACHED(&_0, "foreignConstant", &_zephir_call_cache[1]);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_CALL_SELF_CACHED(&_0, "flags", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_CALL_SELF_CACHED(&_0, "constantDefinedLater", &_zephir_call_cache[3]);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_0);
	ZEPHIR_CALL_SELF_CACHED(&_0, "concatenatedConstants", &_zephir_call_cache[4]);
	zephir_check_call_status();
	zephir_array_fast_append(return_value, &_0);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, generator)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *z = NULL, z_sub;
	zend_long p = 3;

	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 0, 2, &p_param, &z);
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_generator_create(return_value, NULL, stub_issue1824defaults_ce, zep_Stub_Issue1824Defaults_zephir_gen_step_generator, 2);
	zephir_generator_slot_set_long(return_value, 0, (zend_long) p);
	zephir_generator_slot_set(return_value, 1, z);
	ZEPHIR_MM_RESTORE();
	return;
}

void zep_Stub_Issue1824Defaults_zephir_gen_step_generator(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval z, *zephir_gen, zephir_gen_sub, _0;
	zend_long p;
		ZVAL_UNDEF(&z);
	ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 3);
	if (Z_TYPE_P(zephir_generator_slot(zephir_gen, 0)) != IS_UNDEF) { p = (zend_long) Z_LVAL_P(zephir_generator_slot(zephir_gen, 0)); }
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 1, &z);
	ZEPHIR_GEN_RESTORE_ZVAL(zephir_gen, 2, &_0);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		default: break;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_generator_yield(zephir_gen, NULL, &_0, 1);
	zephir_generator_slot_set_long(zephir_gen, 0, (zend_long) p);
		zephir_generator_slot_set(zephir_gen, 1, &z);
		zephir_generator_slot_set(zephir_gen, 2, &_0);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;
	zephir_generator_yield(zephir_gen, NULL, &z, 2);
	zephir_generator_slot_set_long(zephir_gen, 0, (zend_long) p);
		zephir_generator_slot_set(zephir_gen, 1, &z);
		zephir_generator_slot_set(zephir_gen, 2, &_0);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue1824Defaults, user)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval p_zv, *c = NULL, c_sub, *t = NULL, t_sub, *z = NULL, z_sub;
	zend_string *p = NULL;

	ZVAL_UNDEF(&p_zv);
	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&t_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 4)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(p)
		Z_PARAM_ZVAL(c)
		Z_PARAM_ZVAL(t)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		c = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		t = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		z = ZEND_CALL_ARG(execute_data, 4);
	}
	if (!p) {
		p = ZEPHIR_INTERNED(_zephir_interned[0], "Stub\\Issue1824Defaults!");
		ZVAL_STR(&p_zv, p);
	} else {
		ZVAL_STR(&p_zv, p);
	}
	if (!c) {
		c = &c_sub;
		ZEPHIR_INIT_VAR(c);
		ZVAL_STRING(c, "Stub\\Issue1824Defaults");
	}
	if (!t) {
		t = &t_sub;
		ZEPHIR_INIT_VAR(t);
		ZVAL_STRING(t, "Stub\\Issue1824Trait");
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 4, 0);
	zephir_array_fast_append(return_value, &p_zv);
	zephir_array_fast_append(return_value, c);
	zephir_array_fast_append(return_value, t);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Defaults, inTrait)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *m = NULL, m_sub, *z = NULL, z_sub;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&m_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 3)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_STR(p_param)
		Z_PARAM_ZVAL(m)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 3, &p_param, &m, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&p);
		if (UNEXPECTED(zephir_default_value(&p, "\\DateTimeInterface::ATOM . '!'", stub_issue1824defaults_ce, MAY_BE_STRING, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_get_strval(&p, p_param);
	}
	if (!m) {
		m = &m_sub;
		ZEPHIR_INIT_VAR(m);
		ZVAL_STRING(m, "Stub\\Issue1824Trait::inTrait");
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, m);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

static void zep_f_Stub_issue1824_defaults(INTERNAL_FUNCTION_PARAMETERS);

PHP_FUNCTION(f_Stub_issue1824_defaults) {
	ZEPHIR_RUN_FUNCTION_BODY(zep_f_Stub_issue1824_defaults);
}

static void zep_f_Stub_issue1824_defaults(INTERNAL_FUNCTION_PARAMETERS) {
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *n = NULL;
	zval *p_param = NULL, *q = NULL, q_sub, n_zv, *z = NULL, z_sub, _0;
	zend_long p = 3;
		ZVAL_UNDEF(&q_sub);
	ZVAL_UNDEF(&n_zv);
	ZVAL_UNDEF(&z_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 4)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(p)
		Z_PARAM_ZVAL(q)
		Z_PARAM_STR(n)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 0) {
		p_param = ZEND_CALL_ARG(execute_data, 1);
	}
	if (ZEND_NUM_ARGS() > 1) {
		q = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 3) {
		z = ZEND_CALL_ARG(execute_data, 4);
	}
	if (!q) {
		q = &q_sub;
		ZEPHIR_INIT_VAR(q);
		if (UNEXPECTED(zephir_default_value(q, "PHP_VERSION_ID", NULL, MAY_BE_ANY, 2) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (!n) {
		n = ZEPHIR_INTERNED(_zephir_interned[0], "in Stub\\issue1824_defaults");
		ZVAL_STR(&n_zv, n);
	} else {
		zephir_memory_observe(&n_zv);
	ZVAL_STR_COPY(&n_zv, n);
	}
	if (!z) {
		z = &z_sub;
		ZEPHIR_INIT_VAR(z);
		ZVAL_LONG(z, 9);
	}
	zephir_create_array(return_value, 4, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, p);
	zephir_array_fast_append(return_value, &_0);
	zephir_array_fast_append(return_value, q);
	zephir_array_fast_append(return_value, &n_zv);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

