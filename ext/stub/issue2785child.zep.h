
extern zend_class_entry *stub_issue2785child_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2785Child);

PHP_METHOD(Stub_Issue2785Child, name);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2785child_name, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2785child_method_entry) {
	PHP_ME(Stub_Issue2785Child, name, arginfo_stub_issue2785child_name, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_FE_END
};
