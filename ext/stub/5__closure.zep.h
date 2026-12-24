
extern zend_class_entry *stub_5__closure_ce;

ZEPHIR_INIT_CLASS(stub_5__closure);

PHP_METHOD(stub_5__closure, __invoke);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_5__closure___invoke, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, part, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_5__closure_method_entry) {
	PHP_ME(stub_5__closure, __invoke, arginfo_stub_5__closure___invoke, ZEND_ACC_PUBLIC|ZEND_ACC_FINAL)
	PHP_FE_END
};
