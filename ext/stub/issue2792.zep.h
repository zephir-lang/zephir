
extern zend_class_entry *stub_issue2792_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2792);

PHP_METHOD(Stub_Issue2792, map);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2792_map, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, callback)
	ZEND_ARG_ARRAY_INFO(0, items, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2792_method_entry) {
	PHP_ME(Stub_Issue2792, map, arginfo_stub_issue2792_map, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
