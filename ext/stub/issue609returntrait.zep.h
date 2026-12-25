
extern zend_class_entry *stub_issue609returntrait_ce;

ZEPHIR_INIT_CLASS(Stub_Issue609ReturnTrait);

PHP_METHOD(Stub_Issue609ReturnTrait, fromTrait);
PHP_METHOD(Stub_Issue609ReturnTrait, writesTraitValue);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609returntrait_fromtrait, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609returntrait_writestraitvalue, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue609returntrait_method_entry) {
PHP_ME(Stub_Issue609ReturnTrait, fromTrait, arginfo_stub_issue609returntrait_fromtrait, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609ReturnTrait, writesTraitValue, arginfo_stub_issue609returntrait_writestraitvalue, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
