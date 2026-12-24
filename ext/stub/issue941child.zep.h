
extern zend_class_entry *stub_issue941child_ce;

ZEPHIR_INIT_CLASS(Stub_Issue941Child);

PHP_METHOD(Stub_Issue941Child, sameNameElsewhere);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941child_samenameelsewhere, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue941child_method_entry) {
PHP_ME(Stub_Issue941Child, sameNameElsewhere, arginfo_stub_issue941child_samenameelsewhere, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
