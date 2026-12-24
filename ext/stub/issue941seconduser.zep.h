
extern zend_class_entry *stub_issue941seconduser_ce;

ZEPHIR_INIT_CLASS(Stub_Issue941SecondUser);

PHP_METHOD(Stub_Issue941SecondUser, traitCounter);
PHP_METHOD(Stub_Issue941SecondUser, traitStatic);
PHP_METHOD(Stub_Issue941SecondUser, traitGenerator);
PHP_METHOD(Stub_Issue941SecondUser, traitClosure);
void zep_Stub_Issue941SecondUser_zephir_gen_step_traitGenerator(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941seconduser_traitcounter, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941seconduser_traitstatic, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941seconduser_traitgenerator, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941seconduser_traitclosure, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941seconduser_zephir_gen_step_traitgenerator, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue941seconduser_method_entry) {
PHP_ME(Stub_Issue941SecondUser, traitCounter, arginfo_stub_issue941seconduser_traitcounter, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941SecondUser, traitStatic, arginfo_stub_issue941seconduser_traitstatic, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue941SecondUser, traitGenerator, arginfo_stub_issue941seconduser_traitgenerator, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941SecondUser, traitClosure, arginfo_stub_issue941seconduser_traitclosure, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
