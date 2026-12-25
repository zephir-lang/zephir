
extern zend_class_entry *stub_issue1824base_ce;

ZEPHIR_INIT_CLASS(Stub_Issue1824Base);

PHP_METHOD(Stub_Issue1824Base, inherited);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824base_inherited, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "self::UP * 2")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue1824base_method_entry) {
	PHP_ME(Stub_Issue1824Base, inherited, arginfo_stub_issue1824base_inherited, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_FE_END
};
