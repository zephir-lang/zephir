
extern zend_class_entry *stub_80__closure_ce;

ZEPHIR_INIT_CLASS(stub_80__closure);

PHP_METHOD(stub_80__closure, __invoke);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_80__closure___invoke, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "3")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_80__closure_method_entry) {
	PHP_ME(stub_80__closure, __invoke, arginfo_stub_80__closure___invoke, ZEND_ACC_PUBLIC|ZEND_ACC_FINAL)
	PHP_FE_END
};
