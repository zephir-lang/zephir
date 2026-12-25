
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
 * @link https://github.com/zephir-lang/zephir/issues/2275
 */
ZEPHIR_INIT_CLASS(Stub_Issue2275Base)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2275Base, stub, issue2275base, stub_issue2275base_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue2275Base, visible)
{

	RETURN_STRING("base");
}

PHP_METHOD(Stub_Issue2275Base, baseCallable)
{
	zval *a, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_CALLABLE(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	RETVAL_ZVAL(a, 1, 0);
	return;
}

