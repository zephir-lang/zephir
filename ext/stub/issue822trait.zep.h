
extern zend_class_entry *stub_issue822trait_ce;

ZEPHIR_INIT_CLASS(Stub_Issue822Trait);

PHP_METHOD(Stub_Issue822Trait, isSelf);
PHP_METHOD(Stub_Issue822Trait, closureIsSelf);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822trait_isself, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue822trait_closureisself, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue822trait_method_entry) {
	PHP_ME(Stub_Issue822Trait, isSelf, arginfo_stub_issue822trait_isself, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue822Trait, closureIsSelf, arginfo_stub_issue822trait_closureisself, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
