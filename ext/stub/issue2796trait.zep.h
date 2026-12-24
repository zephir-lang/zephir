
extern zend_class_entry *stub_issue2796trait_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2796Trait);

PHP_METHOD(Stub_Issue2796Trait, put);
PHP_METHOD(Stub_Issue2796Trait, bag);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796trait_put, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2796trait_bag, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2796trait_method_entry) {
	PHP_ME(Stub_Issue2796Trait, put, arginfo_stub_issue2796trait_put, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2796Trait, bag, arginfo_stub_issue2796trait_bag, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
