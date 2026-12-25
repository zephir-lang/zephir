
extern zend_class_entry *stub_issue1824trait_ce;

ZEPHIR_INIT_CLASS(Stub_Issue1824Trait);

PHP_METHOD(Stub_Issue1824Trait, user);
PHP_METHOD(Stub_Issue1824Trait, inTrait);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824trait_user, 0, 0, 0)
#if PHP_VERSION_ID >= 80100
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "self::class . '!'")
#else
	ZEND_ARG_TYPE_INFO(0, p, IS_STRING, 0)
#endif
#if PHP_VERSION_ID >= 80100
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, c, "self::class")
#else
	ZEND_ARG_INFO(0, c)
#endif
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, t, "'Stub\\\\Issue1824Trait'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824trait_intrait, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "\\DateTimeInterface::ATOM . '!'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, m, "'Stub\\\\Issue1824Trait::inTrait'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue1824trait_method_entry) {
	PHP_ME(Stub_Issue1824Trait, user, arginfo_stub_issue1824trait_user, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1824Trait, inTrait, arginfo_stub_issue1824trait_intrait, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
