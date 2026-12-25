
extern zend_class_entry *stub_issue2275base_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2275Base);

PHP_METHOD(Stub_Issue2275Base, visible);
PHP_METHOD(Stub_Issue2275Base, baseCallable);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2275base_visible, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275base_basecallable, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2275base_method_entry) {
	PHP_ME(Stub_Issue2275Base, visible, arginfo_stub_issue2275base_visible, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2275Base, baseCallable, arginfo_stub_issue2275base_basecallable, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
