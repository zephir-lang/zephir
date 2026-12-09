
extern zend_class_entry *stub_issue2797_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2797);

PHP_METHOD(Stub_Issue2797, setItem);
PHP_METHOD(Stub_Issue2797, appendItem);
PHP_METHOD(Stub_Issue2797, unsetItem);
PHP_METHOD(Stub_Issue2797, setNested);
PHP_METHOD(Stub_Issue2797, appendNested);
PHP_METHOD(Stub_Issue2797, unsetNested);
PHP_METHOD(Stub_Issue2797, addItem);
PHP_METHOD(Stub_Issue2797, setOn);
PHP_METHOD(Stub_Issue2797, shiftItems);
PHP_METHOD(Stub_Issue2797, setSeeded);
PHP_METHOD(Stub_Issue2797, appendSeeded);
PHP_METHOD(Stub_Issue2797, unsetSeeded);
PHP_METHOD(Stub_Issue2797, getSeeded);
PHP_METHOD(Stub_Issue2797, setShared);
PHP_METHOD(Stub_Issue2797, appendShared);
PHP_METHOD(Stub_Issue2797, unsetShared);
PHP_METHOD(Stub_Issue2797, setSharedNested);
PHP_METHOD(Stub_Issue2797, addShared);
PHP_METHOD(Stub_Issue2797, add);
PHP_METHOD(Stub_Issue2797, sub);
PHP_METHOD(Stub_Issue2797, mul);
PHP_METHOD(Stub_Issue2797, div);
PHP_METHOD(Stub_Issue2797, mod);
PHP_METHOD(Stub_Issue2797, concat);
PHP_METHOD(Stub_Issue2797, bitwiseAnd);
PHP_METHOD(Stub_Issue2797, bitwiseOr);
PHP_METHOD(Stub_Issue2797, bitwiseXor);
PHP_METHOD(Stub_Issue2797, shiftLeft);
PHP_METHOD(Stub_Issue2797, shiftRight);
PHP_METHOD(Stub_Issue2797, concatLiterals);
PHP_METHOD(Stub_Issue2797, concatObject);
PHP_METHOD(Stub_Issue2797, addEmptyArray);
PHP_METHOD(Stub_Issue2797, arithmeticLiterals);
PHP_METHOD(Stub_Issue2797, bitwiseLiterals);
PHP_METHOD(Stub_Issue2797, concatNatives);
PHP_METHOD(Stub_Issue2797, arithmeticNatives);
PHP_METHOD(Stub_Issue2797, concatCount);
PHP_METHOD(Stub_Issue2797, addCount);
PHP_METHOD(Stub_Issue2797, divCount);
PHP_METHOD(Stub_Issue2797, concatText);
PHP_METHOD(Stub_Issue2797, addText);
PHP_METHOD(Stub_Issue2797, concatBound);
PHP_METHOD(Stub_Issue2797, addBound);
PHP_METHOD(Stub_Issue2797, bump);
PHP_METHOD(Stub_Issue2797, concatBump);
PHP_METHOD(Stub_Issue2797, bumpNumber);
PHP_METHOD(Stub_Issue2797, mulBump);
PHP_METHOD(Stub_Issue2797, concatItself);
PHP_METHOD(Stub_Issue2797, addItself);
PHP_METHOD(Stub_Issue2797, concatAfterRead);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_setitem, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_appenditem, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_unsetitem, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_setnested, 0, 3, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, j)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_appendnested, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_unsetnested, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, j)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_additem, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_seton, 0, 3, IS_VOID, 0)

	ZEND_ARG_INFO(0, target)
	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2797_shiftitems, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_setseeded, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_appendseeded, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_unsetseeded, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_getseeded, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_setshared, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_appendshared, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_unsetshared, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_setsharednested, 0, 3, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, j)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_addshared, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_add, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_sub, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_mul, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_div, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_mod, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_concat, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_bitwiseand, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_bitwiseor, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_bitwisexor, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_shiftleft, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_shiftright, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_concatliterals, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_concatobject, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_addemptyarray, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_arithmeticliterals, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_bitwiseliterals, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_concatnatives, 0, 5, IS_VOID, 0)

	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, c, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, b, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_arithmeticnatives, 0, 4, IS_VOID, 0)

	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, c, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, b, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_concatcount, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_addcount, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_divcount, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_concattext, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_addtext, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_concatbound, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_addbound, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_bump, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_concatbump, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_bumpnumber, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_mulbump, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_concatitself, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2797_additself, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2797_concatafterread, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2797_zephir_init_static_properties_stub_issue2797, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2797_method_entry) {
	PHP_ME(Stub_Issue2797, setItem, arginfo_stub_issue2797_setitem, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, appendItem, arginfo_stub_issue2797_appenditem, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, unsetItem, arginfo_stub_issue2797_unsetitem, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, setNested, arginfo_stub_issue2797_setnested, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, appendNested, arginfo_stub_issue2797_appendnested, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, unsetNested, arginfo_stub_issue2797_unsetnested, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, addItem, arginfo_stub_issue2797_additem, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, setOn, arginfo_stub_issue2797_seton, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2797, shiftItems, arginfo_stub_issue2797_shiftitems, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, setSeeded, arginfo_stub_issue2797_setseeded, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, appendSeeded, arginfo_stub_issue2797_appendseeded, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, unsetSeeded, arginfo_stub_issue2797_unsetseeded, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, getSeeded, arginfo_stub_issue2797_getseeded, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2797, setShared, arginfo_stub_issue2797_setshared, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, appendShared, arginfo_stub_issue2797_appendshared, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, unsetShared, arginfo_stub_issue2797_unsetshared, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, setSharedNested, arginfo_stub_issue2797_setsharednested, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, addShared, arginfo_stub_issue2797_addshared, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, add, arginfo_stub_issue2797_add, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, sub, arginfo_stub_issue2797_sub, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, mul, arginfo_stub_issue2797_mul, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, div, arginfo_stub_issue2797_div, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, mod, arginfo_stub_issue2797_mod, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, concat, arginfo_stub_issue2797_concat, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, bitwiseAnd, arginfo_stub_issue2797_bitwiseand, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, bitwiseOr, arginfo_stub_issue2797_bitwiseor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, bitwiseXor, arginfo_stub_issue2797_bitwisexor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, shiftLeft, arginfo_stub_issue2797_shiftleft, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, shiftRight, arginfo_stub_issue2797_shiftright, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, concatLiterals, arginfo_stub_issue2797_concatliterals, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, concatObject, arginfo_stub_issue2797_concatobject, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, addEmptyArray, arginfo_stub_issue2797_addemptyarray, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, arithmeticLiterals, arginfo_stub_issue2797_arithmeticliterals, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, bitwiseLiterals, arginfo_stub_issue2797_bitwiseliterals, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, concatNatives, arginfo_stub_issue2797_concatnatives, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, arithmeticNatives, arginfo_stub_issue2797_arithmeticnatives, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, concatCount, arginfo_stub_issue2797_concatcount, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, addCount, arginfo_stub_issue2797_addcount, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, divCount, arginfo_stub_issue2797_divcount, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, concatText, arginfo_stub_issue2797_concattext, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, addText, arginfo_stub_issue2797_addtext, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, concatBound, arginfo_stub_issue2797_concatbound, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, addBound, arginfo_stub_issue2797_addbound, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, bump, arginfo_stub_issue2797_bump, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, concatBump, arginfo_stub_issue2797_concatbump, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, bumpNumber, arginfo_stub_issue2797_bumpnumber, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, mulBump, arginfo_stub_issue2797_mulbump, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, concatItself, arginfo_stub_issue2797_concatitself, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2797, addItself, arginfo_stub_issue2797_additself, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue2797, concatAfterRead, arginfo_stub_issue2797_concatafterread, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_FE_END
};
