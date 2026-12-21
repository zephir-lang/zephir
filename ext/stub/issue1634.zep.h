
extern zend_class_entry *stub_issue1634_ce;

ZEPHIR_INIT_CLASS(Stub_Issue1634);

PHP_METHOD(Stub_Issue1634, notString);
PHP_METHOD(Stub_Issue1634, notNotString);
PHP_METHOD(Stub_Issue1634, notOptionalString);
PHP_METHOD(Stub_Issue1634, notStringLocal);
PHP_METHOD(Stub_Issue1634, notStringOrNull);
PHP_METHOD(Stub_Issue1634, notStringAnd);
PHP_METHOD(Stub_Issue1634, notArray);
PHP_METHOD(Stub_Issue1634, notNotArray);
PHP_METHOD(Stub_Issue1634, ifArray);
PHP_METHOD(Stub_Issue1634, ifNotArray);
PHP_METHOD(Stub_Issue1634, notDouble);
PHP_METHOD(Stub_Issue1634, notUlong);
PHP_METHOD(Stub_Issue1634, notChar);
PHP_METHOD(Stub_Issue1634, notUchar);
PHP_METHOD(Stub_Issue1634, notLiterals);
PHP_METHOD(Stub_Issue1634, boolFromStringLiterals);
PHP_METHOD(Stub_Issue1634, boolFromEmptyArray);
PHP_METHOD(Stub_Issue1634, boolFromArray);
PHP_METHOD(Stub_Issue1634, ifDouble);
PHP_METHOD(Stub_Issue1634, boolFromDouble);
PHP_METHOD(Stub_Issue1634, castDouble);
PHP_METHOD(Stub_Issue1634, ternaryDouble);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notstring, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notnotstring, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notoptionalstring, 0, 0, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, s, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notstringlocal, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notstringornull, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notstringand, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notarray, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_ARRAY_INFO(0, a, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notnotarray, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_ARRAY_INFO(0, a, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_ifarray, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_ARRAY_INFO(0, a, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_ifnotarray, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_ARRAY_INFO(0, a, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notdouble, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notulong, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, u, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notchar, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notuchar, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_notliterals, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_boolfromstringliterals, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_boolfromemptyarray, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_boolfromarray, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_ifdouble, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_boolfromdouble, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_castdouble, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1634_ternarydouble, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue1634_method_entry) {
	PHP_ME(Stub_Issue1634, notString, arginfo_stub_issue1634_notstring, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notNotString, arginfo_stub_issue1634_notnotstring, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notOptionalString, arginfo_stub_issue1634_notoptionalstring, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notStringLocal, arginfo_stub_issue1634_notstringlocal, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notStringOrNull, arginfo_stub_issue1634_notstringornull, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notStringAnd, arginfo_stub_issue1634_notstringand, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notArray, arginfo_stub_issue1634_notarray, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notNotArray, arginfo_stub_issue1634_notnotarray, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, ifArray, arginfo_stub_issue1634_ifarray, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, ifNotArray, arginfo_stub_issue1634_ifnotarray, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notDouble, arginfo_stub_issue1634_notdouble, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notUlong, arginfo_stub_issue1634_notulong, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notChar, arginfo_stub_issue1634_notchar, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notUchar, arginfo_stub_issue1634_notuchar, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, notLiterals, arginfo_stub_issue1634_notliterals, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, boolFromStringLiterals, arginfo_stub_issue1634_boolfromstringliterals, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, boolFromEmptyArray, arginfo_stub_issue1634_boolfromemptyarray, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, boolFromArray, arginfo_stub_issue1634_boolfromarray, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, ifDouble, arginfo_stub_issue1634_ifdouble, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, boolFromDouble, arginfo_stub_issue1634_boolfromdouble, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, castDouble, arginfo_stub_issue1634_castdouble, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1634, ternaryDouble, arginfo_stub_issue1634_ternarydouble, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
