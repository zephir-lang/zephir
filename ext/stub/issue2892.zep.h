
extern zend_class_entry *stub_issue2892_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2892);

PHP_METHOD(Stub_Issue2892, readMessage);
PHP_METHOD(Stub_Issue2892, readCode);
PHP_METHOD(Stub_Issue2892, readOther);
PHP_METHOD(Stub_Issue2892, writeMessage);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2892_readmessage, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2892_readcode, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2892_readother, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_OBJ_INFO(0, other, Stub\\Issue2892, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2892_writemessage, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2892_method_entry) {
PHP_ME(Stub_Issue2892, readMessage, arginfo_stub_issue2892_readmessage, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2892, readCode, arginfo_stub_issue2892_readcode, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2892, readOther, arginfo_stub_issue2892_readother, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2892, writeMessage, arginfo_stub_issue2892_writemessage, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
