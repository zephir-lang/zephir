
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


/**
 * @see https://github.com/zephir-lang/zephir/issues/2785
 */
ZEPHIR_INIT_CLASS(Stub_Issue2785Child)
{
	ZEPHIR_REGISTER_CLASS_EX(Stub, Issue2785Child, stub, issue2785child, stub_issue2785_ce, stub_issue2785child_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue2785Child, name)
{

	RETURN_STRING("Issue2785Child");
}

