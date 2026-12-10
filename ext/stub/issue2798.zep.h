
extern zend_class_entry *stub_issue2798_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2798);

PHP_METHOD(Stub_Issue2798, frameUsage);
PHP_METHOD(Stub_Issue2798, nestedUsage);
PHP_METHOD(Stub_Issue2798, manyLocalsUsage);
PHP_METHOD(Stub_Issue2798, stringParamsUsage);
PHP_METHOD(Stub_Issue2798, defaultLiteralUsage);
PHP_METHOD(Stub_Issue2798, defaultLiteral);
PHP_METHOD(Stub_Issue2798, defaultNull);
PHP_METHOD(Stub_Issue2798, defaultLiteralFramed);
PHP_METHOD(Stub_Issue2798, defaultNullFramed);
PHP_METHOD(Stub_Issue2798, earlyReturn);
PHP_METHOD(Stub_Issue2798, earlyReturnDefault);
PHP_METHOD(Stub_Issue2798, observeBeyondSlots);
PHP_METHOD(Stub_Issue2798, zero);
PHP_METHOD(Stub_Issue2798, noop);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_frameusage, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_nestedusage, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, depth, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_manylocalsusage, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_stringparamsusage, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, alias, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_defaultliteralusage, 0, 0, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, text, IS_STRING, 0, "'issue 2798 default'")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_defaultliteral, 0, 0, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, text, IS_STRING, 0, "'issue 2798 default'")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2798_defaultnull, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, text, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_defaultliteralframed, 0, 0, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, text, IS_STRING, 0, "'issue 2798 default'")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2798_defaultnullframed, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, text, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_earlyreturn, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_earlyreturndefault, 0, 0, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, text, IS_STRING, 0, "'issue 2798 default'")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_observebeyondslots, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_zero, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2798_noop, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2798_method_entry) {
	PHP_ME(Stub_Issue2798, frameUsage, arginfo_stub_issue2798_frameusage, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, nestedUsage, arginfo_stub_issue2798_nestedusage, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, manyLocalsUsage, arginfo_stub_issue2798_manylocalsusage, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, stringParamsUsage, arginfo_stub_issue2798_stringparamsusage, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, defaultLiteralUsage, arginfo_stub_issue2798_defaultliteralusage, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, defaultLiteral, arginfo_stub_issue2798_defaultliteral, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, defaultNull, arginfo_stub_issue2798_defaultnull, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, defaultLiteralFramed, arginfo_stub_issue2798_defaultliteralframed, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, defaultNullFramed, arginfo_stub_issue2798_defaultnullframed, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, earlyReturn, arginfo_stub_issue2798_earlyreturn, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, earlyReturnDefault, arginfo_stub_issue2798_earlyreturndefault, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, observeBeyondSlots, arginfo_stub_issue2798_observebeyondslots, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, zero, arginfo_stub_issue2798_zero, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2798, noop, arginfo_stub_issue2798_noop, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
