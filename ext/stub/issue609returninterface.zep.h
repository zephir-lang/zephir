
extern zend_class_entry *stub_issue609returninterface_ce;

ZEPHIR_INIT_CLASS(Stub_Issue609ReturnInterface);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609returninterface_property, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609returninterface_typedreturn, 1, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue609returninterface_method_entry) {
	PHP_ABSTRACT_ME(Stub_Issue609ReturnInterface, property, arginfo_stub_issue609returninterface_property)
	PHP_ABSTRACT_ME(Stub_Issue609ReturnInterface, typedReturn, arginfo_stub_issue609returninterface_typedreturn)
	PHP_FE_END
};
