
#ifdef HAVE_CONFIG_H
#include "../ext_config.h"
#endif

#include <php.h>
#include "../php_ext.h"
#include "../ext.h"

#include <Zend/zend_exceptions.h>

#include "kernel/main.h"


/**
 * @issue https://github.com/zephir-lang/zephir/issues/1824
 */
ZEPHIR_INIT_CLASS(Stub_Issue1824Interface)
{
	ZEPHIR_REGISTER_INTERFACE(Stub, Issue1824Interface, stub, issue1824interface, stub_issue1824interface_method_entry);

	zephir_declare_class_constant_string(stub_issue1824interface_ce, SL("FROM"), "interface");

	return SUCCESS;
}

ZEPHIR_DOC_METHOD(Stub_Issue1824Interface, viaInterface);
