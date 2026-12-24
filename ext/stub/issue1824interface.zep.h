
extern zend_class_entry *stub_issue1824interface_ce;

ZEPHIR_INIT_CLASS(Stub_Issue1824Interface);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824interface_viainterface, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "self::FROM . '!'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue1824interface_method_entry) {
	PHP_ABSTRACT_ME(Stub_Issue1824Interface, viaInterface, arginfo_stub_issue1824interface_viainterface)
	PHP_FE_END
};
