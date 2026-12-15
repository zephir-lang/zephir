
extern zend_class_entry *stub_issue2803props_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2803Props);

PHP_METHOD(Stub_Issue2803Props, walk);
PHP_METHOD(Stub_Issue2803Props, walkOther);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803props_walk, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2803props_walkother, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, other)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2803props_method_entry) {
	PHP_ME(Stub_Issue2803Props, walk, arginfo_stub_issue2803props_walk, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2803Props, walkOther, arginfo_stub_issue2803props_walkother, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
