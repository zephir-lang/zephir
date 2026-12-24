
extern zend_class_entry *stub_issue2785_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2785);

PHP_METHOD(Stub_Issue2785, name);
PHP_METHOD(Stub_Issue2785, label);
PHP_METHOD(Stub_Issue2785, names);
PHP_METHOD(Stub_Issue2785, labels);
PHP_METHOD(Stub_Issue2785, arguments);
PHP_METHOD(Stub_Issue2785, failing);
PHP_METHOD(Stub_Issue2785, collect);
void zep_Stub_Issue2785_zephir_gen_step_names(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );
void zep_Stub_Issue2785_zephir_gen_step_labels(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );
void zep_Stub_Issue2785_zephir_gen_step_arguments(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );
void zep_Stub_Issue2785_zephir_gen_step_failing(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2785_name, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2785_label, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2785_names, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2785_labels, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2785_arguments, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, b, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2785_failing, 0, 0, 1)
	ZEND_ARG_INFO(0, callback)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2785_collect, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, gen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2785_zephir_gen_step_names, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2785_zephir_gen_step_labels, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2785_zephir_gen_step_arguments, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2785_zephir_gen_step_failing, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2785_method_entry) {
	PHP_ME(Stub_Issue2785, name, arginfo_stub_issue2785_name, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2785, label, arginfo_stub_issue2785_label, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2785, names, arginfo_stub_issue2785_names, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue2785, labels, arginfo_stub_issue2785_labels, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2785, arguments, arginfo_stub_issue2785_arguments, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2785, failing, arginfo_stub_issue2785_failing, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2785, collect, arginfo_stub_issue2785_collect, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_FE_END
};
