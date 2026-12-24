
extern zend_class_entry *stub_issue2803_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2803);

PHP_METHOD(Stub_Issue2803, pairs);
PHP_METHOD(Stub_Issue2803, values);
PHP_METHOD(Stub_Issue2803, discardKey);
PHP_METHOD(Stub_Issue2803, keysOnly);
PHP_METHOD(Stub_Issue2803, reversed);
PHP_METHOD(Stub_Issue2803, last);
PHP_METHOD(Stub_Issue2803, skipAndStop);
PHP_METHOD(Stub_Issue2803, nested);
PHP_METHOD(Stub_Issue2803, caught);
PHP_METHOD(Stub_Issue2803, returnsFirst);
PHP_METHOD(Stub_Issue2803, renameDuring);
PHP_METHOD(Stub_Issue2803, countLoops);
PHP_METHOD(Stub_Issue2803, viaIterator);
PHP_METHOD(Stub_Issue2803, viaIteratorCaught);
PHP_METHOD(Stub_Issue2803, generated);
void zep_Stub_Issue2803_zephir_gen_step_generated(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_pairs, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_values, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_discardkey, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_keysonly, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_reversed, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_last, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_skipandstop, 0, 3, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, source)
	ZEND_ARG_INFO(0, skip)
	ZEND_ARG_INFO(0, stop)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_nested, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, outer)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_caught, 0, 1, IS_STRING, 0)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2803_returnsfirst, 0, 0, 1)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_renameduring, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_countloops, 0, 2, IS_LONG, 0)
	ZEND_ARG_INFO(0, source)
	ZEND_ARG_TYPE_INFO(0, times, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_viaiterator, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803_viaiteratorcaught, 0, 1, IS_STRING, 0)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2803_generated, 0, 0, 1)
	ZEND_ARG_INFO(0, source)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2803_zephir_gen_step_generated, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2803_method_entry) {
	PHP_ME(Stub_Issue2803, pairs, arginfo_stub_issue2803_pairs, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, values, arginfo_stub_issue2803_values, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, discardKey, arginfo_stub_issue2803_discardkey, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, keysOnly, arginfo_stub_issue2803_keysonly, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, reversed, arginfo_stub_issue2803_reversed, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, last, arginfo_stub_issue2803_last, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, skipAndStop, arginfo_stub_issue2803_skipandstop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, nested, arginfo_stub_issue2803_nested, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, caught, arginfo_stub_issue2803_caught, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, returnsFirst, arginfo_stub_issue2803_returnsfirst, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, renameDuring, arginfo_stub_issue2803_renameduring, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, countLoops, arginfo_stub_issue2803_countloops, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, viaIterator, arginfo_stub_issue2803_viaiterator, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, viaIteratorCaught, arginfo_stub_issue2803_viaiteratorcaught, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803, generated, arginfo_stub_issue2803_generated, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
