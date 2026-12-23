
extern zend_class_entry *stub_issue941user_ce;

ZEPHIR_INIT_CLASS(Stub_Issue941User);

PHP_METHOD(Stub_Issue941User, traitCounter);
PHP_METHOD(Stub_Issue941User, traitStatic);
PHP_METHOD(Stub_Issue941User, traitGenerator);
PHP_METHOD(Stub_Issue941User, traitClosure);
void zep_Stub_Issue941User_zephir_gen_step_traitGenerator(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941user_traitcounter, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941user_traitstatic, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941user_traitgenerator, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941user_traitclosure, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941user_zephir_gen_step_traitgenerator, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue941user_method_entry) {
PHP_ME(Stub_Issue941User, traitCounter, arginfo_stub_issue941user_traitcounter, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941User, traitStatic, arginfo_stub_issue941user_traitstatic, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue941User, traitGenerator, arginfo_stub_issue941user_traitgenerator, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941User, traitClosure, arginfo_stub_issue941user_traitclosure, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
