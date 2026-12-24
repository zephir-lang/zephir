
extern zend_class_entry *stub_issue2793functions_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2793Functions);

PHP_METHOD(Stub_Issue2793Functions, inLoop);
PHP_METHOD(Stub_Issue2793Functions, once);
PHP_METHOD(Stub_Issue2793Functions, onceMore);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2793functions_inloop, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2793functions_once, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2793functions_oncemore, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2793functions_method_entry) {
	PHP_ME(Stub_Issue2793Functions, inLoop, arginfo_stub_issue2793functions_inloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2793Functions, once, arginfo_stub_issue2793functions_once, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2793Functions, onceMore, arginfo_stub_issue2793functions_oncemore, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
