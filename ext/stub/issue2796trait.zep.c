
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


/**
 * A trait whose methods PHP copies into every PHP class that uses it, each
 * copy running in the scope of its class. With `Child extends Parent`, both
 * using the trait, each class has a private `bag` of its own.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */
ZEPHIR_INIT_CLASS(Stub_Issue2796Trait)
{
	ZEPHIR_REGISTER_TRAIT(Stub, Issue2796Trait, stub, issue2796trait, stub_issue2796trait_method_entry);

	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(stub_issue2796trait_ce, SL("bag"), &_zc0, ZEND_ACC_PRIVATE);
	}

	return SUCCESS;
}

PHP_METHOD(Stub_Issue2796Trait, put)
{
	zval *k, k_sub, *v, v_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &k, &v);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "bag"), 0, k, v);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2796Trait, bag)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval out;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&out);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_memory_observe(&out);
	zephir_read_property_cached(&out, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "bag"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&out);
}

