
extern zend_class_entry *stub_issue822_ce;

ZEPHIR_INIT_CLASS(Stub_Issue822);

PHP_METHOD(Stub_Issue822, isThis);
PHP_METHOD(Stub_Issue822, isOwnClass);
PHP_METHOD(Stub_Issue822, isSelf);
PHP_METHOD(Stub_Issue822, isStatic);
PHP_METHOD(Stub_Issue822, isInternalClass);
PHP_METHOD(Stub_Issue822, isNotLoaded);
PHP_METHOD(Stub_Issue822, isMixed);
PHP_METHOD(Stub_Issue822, isInt);
PHP_METHOD(Stub_Issue822, isLong);
PHP_METHOD(Stub_Issue822, isDouble);
PHP_METHOD(Stub_Issue822, isBool);
PHP_METHOD(Stub_Issue822, isChar);
PHP_METHOD(Stub_Issue822, isString);
PHP_METHOD(Stub_Issue822, isArray);
PHP_METHOD(Stub_Issue822, literals);
PHP_METHOD(Stub_Issue822, isComparison);
PHP_METHOD(Stub_Issue822, isCast);
PHP_METHOD(Stub_Issue822, isRemainder);
PHP_METHOD(Stub_Issue822, isClassOf);
PHP_METHOD(Stub_Issue822, isClassOfMixed);
PHP_METHOD(Stub_Issue822, isNamed);
PHP_METHOD(Stub_Issue822, isIntClassOf);
PHP_METHOD(Stub_Issue822, isLiteralClassOf);
PHP_METHOD(Stub_Issue822, isPropertyClass);
PHP_METHOD(Stub_Issue822, isElementClass);
PHP_METHOD(Stub_Issue822, isReturnedClass);
PHP_METHOD(Stub_Issue822, isIntReturnedClass);
PHP_METHOD(Stub_Issue822, isLiteralName);
PHP_METHOD(Stub_Issue822, isQualifiedLiteralName);
PHP_METHOD(Stub_Issue822, isShortLiteralName);
PHP_METHOD(Stub_Issue822, isEmptyLiteralName);
PHP_METHOD(Stub_Issue822, isConstantName);
PHP_METHOD(Stub_Issue822, ifClassOf);
PHP_METHOD(Stub_Issue822, ifNotClassOf);
PHP_METHOD(Stub_Issue822, whileClassOf);
PHP_METHOD(Stub_Issue822, andClassOf);
PHP_METHOD(Stub_Issue822, orClassOf);
PHP_METHOD(Stub_Issue822, ternaryClassOf);
PHP_METHOD(Stub_Issue822, caughtClassOf);
PHP_METHOD(Stub_Issue822, closureIsThis);
PHP_METHOD(Stub_Issue822, closureIsClassOf);
PHP_METHOD(Stub_Issue822, catchNotLoaded);
PHP_METHOD(Stub_Issue822, catchAfterNotLoaded);
PHP_METHOD(Stub_Issue822, countCall);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isthis, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isownclass, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isself, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isstatic, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isinternalclass, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isnotloaded, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_ismixed, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isint, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_islong, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isdouble, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isbool, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, value, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_ischar, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isstring, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isarray, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_ARRAY_INFO(0, value, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_literals, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_iscomparison, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, left)
	ZEND_ARG_INFO(0, right)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_iscast, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isremainder, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, left, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, right, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isclassof, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isclassofmixed, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isnamed, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_TYPE_INFO(0, type, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isintclassof, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isliteralclassof, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_ispropertyclass, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_iselementclass, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_ARRAY_INFO(0, types, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isreturnedclass, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isintreturnedclass, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isliteralname, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isqualifiedliteralname, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isshortliteralname, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isemptyliteralname, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_isconstantname, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_ifclassof, 0, 2, IS_STRING, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_ifnotclassof, 0, 2, IS_STRING, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_whileclassof, 0, 2, IS_LONG, 0)
	ZEND_ARG_ARRAY_INFO(0, values, 0)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_andclassof, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, first, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_orclassof, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, first, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_ternaryclassof, 0, 2, IS_STRING, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_caughtclassof, 0, 2, IS_STRING, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue822_closureisthis, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue822_closureisclassof, 0, 0, 1)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_catchnotloaded, 0, 1, IS_STRING, 0)
	ZEND_ARG_INFO(0, exception)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue822_catchafternotloaded, 0, 1, IS_STRING, 0)
	ZEND_ARG_INFO(0, exception)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue822_countcall, 0, 0, 1)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue822_method_entry) {
	PHP_ME(Stub_Issue822, isThis, arginfo_stub_issue822_isthis, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isOwnClass, arginfo_stub_issue822_isownclass, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isSelf, arginfo_stub_issue822_isself, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isStatic, arginfo_stub_issue822_isstatic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isInternalClass, arginfo_stub_issue822_isinternalclass, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isNotLoaded, arginfo_stub_issue822_isnotloaded, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isMixed, arginfo_stub_issue822_ismixed, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isInt, arginfo_stub_issue822_isint, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isLong, arginfo_stub_issue822_islong, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isDouble, arginfo_stub_issue822_isdouble, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isBool, arginfo_stub_issue822_isbool, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isChar, arginfo_stub_issue822_ischar, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isString, arginfo_stub_issue822_isstring, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isArray, arginfo_stub_issue822_isarray, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, literals, arginfo_stub_issue822_literals, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isComparison, arginfo_stub_issue822_iscomparison, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isCast, arginfo_stub_issue822_iscast, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isRemainder, arginfo_stub_issue822_isremainder, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isClassOf, arginfo_stub_issue822_isclassof, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isClassOfMixed, arginfo_stub_issue822_isclassofmixed, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isNamed, arginfo_stub_issue822_isnamed, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isIntClassOf, arginfo_stub_issue822_isintclassof, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isLiteralClassOf, arginfo_stub_issue822_isliteralclassof, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isPropertyClass, arginfo_stub_issue822_ispropertyclass, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isElementClass, arginfo_stub_issue822_iselementclass, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isReturnedClass, arginfo_stub_issue822_isreturnedclass, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isIntReturnedClass, arginfo_stub_issue822_isintreturnedclass, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isLiteralName, arginfo_stub_issue822_isliteralname, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isQualifiedLiteralName, arginfo_stub_issue822_isqualifiedliteralname, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isShortLiteralName, arginfo_stub_issue822_isshortliteralname, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isEmptyLiteralName, arginfo_stub_issue822_isemptyliteralname, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, isConstantName, arginfo_stub_issue822_isconstantname, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, ifClassOf, arginfo_stub_issue822_ifclassof, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, ifNotClassOf, arginfo_stub_issue822_ifnotclassof, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, whileClassOf, arginfo_stub_issue822_whileclassof, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, andClassOf, arginfo_stub_issue822_andclassof, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, orClassOf, arginfo_stub_issue822_orclassof, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, ternaryClassOf, arginfo_stub_issue822_ternaryclassof, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, caughtClassOf, arginfo_stub_issue822_caughtclassof, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue822, closureIsThis, arginfo_stub_issue822_closureisthis, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, closureIsClassOf, arginfo_stub_issue822_closureisclassof, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, catchNotLoaded, arginfo_stub_issue822_catchnotloaded, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, catchAfterNotLoaded, arginfo_stub_issue822_catchafternotloaded, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue822, countCall, arginfo_stub_issue822_countcall, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
