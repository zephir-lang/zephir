
extern zend_class_entry *stub_84__closure_ce;

ZEPHIR_INIT_CLASS(stub_84__closure);

PHP_METHOD(stub_84__closure, __invoke);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_84__closure___invoke, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, numbers, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_84__closure_method_entry) {
	PHP_ME(stub_84__closure, __invoke, arginfo_stub_84__closure___invoke, ZEND_ACC_PUBLIC|ZEND_ACC_FINAL)
	PHP_FE_END
};
