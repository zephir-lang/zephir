
extern zend_class_entry *stub_issue2794escapes_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2794Escapes);

PHP_METHOD(Stub_Issue2794Escapes, escapedKeys);
PHP_METHOD(Stub_Issue2794Escapes, escapedUpdate);
PHP_METHOD(Stub_Issue2794Escapes, escapedReads);
PHP_METHOD(Stub_Issue2794Escapes, escapedValues);
PHP_METHOD(Stub_Issue2794Escapes, escapedConcat);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794escapes_escapedkeys, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794escapes_escapedupdate, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794escapes_escapedreads, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794escapes_escapedvalues, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794escapes_escapedconcat, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, haystack)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2794escapes_zephir_init_static_properties_stub_issue2794escapes, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2794escapes_method_entry) {
	PHP_ME(Stub_Issue2794Escapes, escapedKeys, arginfo_stub_issue2794escapes_escapedkeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794Escapes, escapedUpdate, arginfo_stub_issue2794escapes_escapedupdate, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794Escapes, escapedReads, arginfo_stub_issue2794escapes_escapedreads, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794Escapes, escapedValues, arginfo_stub_issue2794escapes_escapedvalues, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794Escapes, escapedConcat, arginfo_stub_issue2794escapes_escapedconcat, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
