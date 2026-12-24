
extern zend_class_entry *stub_82__closure_ce;

ZEPHIR_INIT_CLASS(stub_82__closure);

PHP_METHOD(stub_82__closure, __invoke);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_82__closure___invoke, 0, 0, 2)
	ZEND_ARG_INFO(0, carry)
	ZEND_ARG_INFO(0, row)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_82__closure_method_entry) {
	PHP_ME(stub_82__closure, __invoke, arginfo_stub_82__closure___invoke, ZEND_ACC_PUBLIC|ZEND_ACC_FINAL)
	PHP_FE_END
};
