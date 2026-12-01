
extern zend_class_entry *stub_issue2786_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2786);

PHP_METHOD(Stub_Issue2786, invoke);
PHP_METHOD(Stub_Issue2786, invokeAsStatement);
PHP_METHOD(Stub_Issue2786, invokeByName);
PHP_METHOD(Stub_Issue2786, invokeOwnClosure);
PHP_METHOD(Stub_Issue2786, forwardedCount);
PHP_METHOD(Stub_Issue2786, methodExistsKeepsObject);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2786_invoke, 0, 0, 2)
	ZEND_ARG_INFO(0, f)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2786_invokeasstatement, 0, 2, IS_STRING, 0)
	ZEND_ARG_INFO(0, f)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2786_invokebyname, 0, 0, 3)
	ZEND_ARG_INFO(0, f)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2786_invokeownclosure, 0, 0, 1)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2786_forwardedcount, 0, 0, 1)
	ZEND_ARG_INFO(0, it)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2786_methodexistskeepsobject, 0, 1, IS_STRING, 0)
	ZEND_ARG_INFO(0, it)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2786_method_entry) {
	PHP_ME(Stub_Issue2786, invoke, arginfo_stub_issue2786_invoke, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2786, invokeAsStatement, arginfo_stub_issue2786_invokeasstatement, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2786, invokeByName, arginfo_stub_issue2786_invokebyname, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2786, invokeOwnClosure, arginfo_stub_issue2786_invokeownclosure, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2786, forwardedCount, arginfo_stub_issue2786_forwardedcount, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2786, methodExistsKeepsObject, arginfo_stub_issue2786_methodexistskeepsobject, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
