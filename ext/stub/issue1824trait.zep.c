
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
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/object.h"


/**
 * `self` and `__CLASS__` in the default of a parameter name the class that uses
 * the trait: a Zephir one compiles a copy of the method, a PHP one runs it.
 *
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
ZEPHIR_INIT_CLASS(Stub_Issue1824Trait)
{
	ZEPHIR_REGISTER_TRAIT(Stub, Issue1824Trait, stub, issue1824trait, stub_issue1824trait_method_entry);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue1824Trait, user)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *p_param = NULL, *c = NULL, c_sub, *t = NULL, t_sub, *z = NULL, z_sub;
	zval p;

	ZVAL_UNDEF(&p);
	ZVAL_UNDEF(&c_sub);
	ZVAL_UNDEF(&t_sub);
	ZVAL_UNDEF(&z_sub);
	ZEND_PARSE_PARAMETERS_START(0, 4)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_STR(p_param)
		Z_PARAM_ZVAL(c)
		Z_PARAM_ZVAL(t)
		Z_PARAM_ZVAL(z)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 0, 4, &p_param, &c, &t, &z);
	if (!p_param) {
		ZEPHIR_INIT_VAR(&p);
		if (UNEXPECTED(zephir_default_value(&p, "self::class . '!'", zephir_get_calling_scope(), MAY_BE_STRING, 1) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_get_strval(&p, p_param);
	}
	if (!c) {
		c = &c_sub;
		ZEPHIR_INIT_VAR(c);
		if (UNEXPECTED(zephir_default_value(c, "self::class", zephir_get_calling_scope(), MAY_BE_ANY, 2) == FAILURE)) {
			ZEPHIR_MM_RESTORE();
			return;
		}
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
	zephir_array_fast_append(return_value, &p);
	zephir_array_fast_append(return_value, c);
	zephir_array_fast_append(return_value, t);
	zephir_array_fast_append(return_value, z);
	RETURN_MM();
}

PHP_METHOD(Stub_Issue1824Trait, inTrait)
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
		if (UNEXPECTED(zephir_default_value(&p, "\\DateTimeInterface::ATOM . '!'", zephir_get_calling_scope(), MAY_BE_STRING, 1) == FAILURE)) {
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

