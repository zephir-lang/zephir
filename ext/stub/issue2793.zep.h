
extern zend_class_entry *stub_issue2793_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2793);

PHP_METHOD(Stub_Issue2793, callDoThing);
PHP_METHOD(Stub_Issue2793, callGetValue);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2793_calldothing, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2793_callgetvalue, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, objects, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2793_method_entry) {
	PHP_ME(Stub_Issue2793, callDoThing, arginfo_stub_issue2793_calldothing, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2793, callGetValue, arginfo_stub_issue2793_callgetvalue, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
