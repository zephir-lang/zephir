
extern zend_class_entry *stub_issue2921locals_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2921Locals);

PHP_METHOD(Stub_Issue2921Locals, __construct);
PHP_METHOD(Stub_Issue2921Locals, propertyWrite);
PHP_METHOD(Stub_Issue2921Locals, propertyUnset);
PHP_METHOD(Stub_Issue2921Locals, propertyAppend);
PHP_METHOD(Stub_Issue2921Locals, namedPropertyWrite);
PHP_METHOD(Stub_Issue2921Locals, writeThroughAlias);
PHP_METHOD(Stub_Issue2921Locals, created);
PHP_METHOD(Stub_Issue2921Locals, arrayProperty);
PHP_METHOD(Stub_Issue2921Locals, propertyElement);
PHP_METHOD(Stub_Issue2921Locals, propertyLoop);
PHP_METHOD(Stub_Issue2921Locals, earlierLine);
PHP_METHOD(Stub_Issue2921Locals, elementWrite);
PHP_METHOD(Stub_Issue2921Locals, elementUnset);
PHP_METHOD(Stub_Issue2921Locals, nestedElement);
PHP_METHOD(Stub_Issue2921Locals, containerReplaced);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2921locals___construct, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, owner, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_propertywrite, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_propertyunset, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_propertyappend, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_namedpropertywrite, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_writethroughalias, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_created, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_arrayproperty, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_propertyelement, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_propertyloop, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_earlierline, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_elementwrite, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_elementunset, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_nestedelement, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921locals_containerreplaced, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2921locals_method_entry) {
	PHP_ME(Stub_Issue2921Locals, __construct, arginfo_stub_issue2921locals___construct, ZEND_ACC_PUBLIC|ZEND_ACC_CTOR)
	PHP_ME(Stub_Issue2921Locals, propertyWrite, arginfo_stub_issue2921locals_propertywrite, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, propertyUnset, arginfo_stub_issue2921locals_propertyunset, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, propertyAppend, arginfo_stub_issue2921locals_propertyappend, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, namedPropertyWrite, arginfo_stub_issue2921locals_namedpropertywrite, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, writeThroughAlias, arginfo_stub_issue2921locals_writethroughalias, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, created, arginfo_stub_issue2921locals_created, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, arrayProperty, arginfo_stub_issue2921locals_arrayproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, propertyElement, arginfo_stub_issue2921locals_propertyelement, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, propertyLoop, arginfo_stub_issue2921locals_propertyloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, earlierLine, arginfo_stub_issue2921locals_earlierline, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, elementWrite, arginfo_stub_issue2921locals_elementwrite, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, elementUnset, arginfo_stub_issue2921locals_elementunset, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, nestedElement, arginfo_stub_issue2921locals_nestedelement, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921Locals, containerReplaced, arginfo_stub_issue2921locals_containerreplaced, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
