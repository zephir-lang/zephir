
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
#include "kernel/fcall.h"
#include "kernel/memory.h"


/**
 * In a trait `self` is the class that uses the trait, which is only known at
 * run time when that class is a PHP class.
 *
 * @see https://github.com/zephir-lang/zephir/issues/822
 */
ZEPHIR_INIT_CLASS(Stub_Issue822Trait)
{
	ZEPHIR_REGISTER_TRAIT(Stub, Issue822Trait, stub, issue822trait, stub_issue822trait_method_entry);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue822Trait, isSelf)
{
	zval *value, value_sub;

	ZVAL_UNDEF(&value_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &value);
	RETURN_BOOL(zephir_instance_of_ev(value, zephir_get_calling_scope()));
}

PHP_METHOD(Stub_Issue822Trait, closureIsSelf)
{

	zephir_create_closure_ex(return_value, NULL, stub_107__closure_ce, SL("__invoke"));
	return;
}

