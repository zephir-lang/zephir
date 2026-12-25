
#ifdef HAVE_CONFIG_H
#include "../ext_config.h"
#endif

#include <php.h>
#include "../php_ext.h"
#include "../ext.h"

#include <Zend/zend_exceptions.h>

#include "kernel/main.h"


/**
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
ZEPHIR_INIT_CLASS(Stub_Issue609ReturnInterface)
{
	ZEPHIR_REGISTER_INTERFACE(Stub, Issue609ReturnInterface, stub, issue609returninterface, stub_issue609returninterface_method_entry);

	return SUCCESS;
}

ZEPHIR_DOC_METHOD(Stub_Issue609ReturnInterface, property);
ZEPHIR_DOC_METHOD(Stub_Issue609ReturnInterface, typedReturn);
