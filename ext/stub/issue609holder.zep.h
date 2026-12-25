
extern zend_class_entry *stub_issue609holder_ce;

ZEPHIR_INIT_CLASS(Stub_Issue609Holder);

PHP_METHOD(Stub_Issue609Holder, __construct);
PHP_METHOD(Stub_Issue609Holder, add);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609holder___construct, 0, 0, 1)
	ZEND_ARG_INFO(1, target)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609holder_add, 0, 0, 1)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue609holder_method_entry) {
	PHP_ME(Stub_Issue609Holder, __construct, arginfo_stub_issue609holder___construct, ZEND_ACC_PUBLIC|ZEND_ACC_CTOR)
	PHP_ME(Stub_Issue609Holder, add, arginfo_stub_issue609holder_add, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
