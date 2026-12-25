
extern zend_class_entry *stub_issue1824related_ce;

ZEPHIR_INIT_CLASS(Stub_Issue1824Related);

PHP_METHOD(Stub_Issue1824Related, __construct);
PHP_METHOD(Stub_Issue1824Related, issetNested);
PHP_METHOD(Stub_Issue1824Related, issetParenthesized);
PHP_METHOD(Stub_Issue1824Related, issetVariable);
PHP_METHOD(Stub_Issue1824Related, emptyNested);
PHP_METHOD(Stub_Issue1824Related, emptyVariable);
PHP_METHOD(Stub_Issue1824Related, fetchNested);
PHP_METHOD(Stub_Issue1824Related, issetUndefinedStatic);
PHP_METHOD(Stub_Issue1824Related, issetStatic);
PHP_METHOD(Stub_Issue1824Related, issetLateStatic);
PHP_METHOD(Stub_Issue1824Related, issetLateStaticOffset);
PHP_METHOD(Stub_Issue1824Related, emptyLateStatic);
PHP_METHOD(Stub_Issue1824Related, constantOffset);
PHP_METHOD(Stub_Issue1824Related, twoShortTernaries);
PHP_METHOD(Stub_Issue1824Related, twoTernaries);
PHP_METHOD(Stub_Issue1824Related, ternariesInAnArray);
PHP_METHOD(Stub_Issue1824Related, ternariesInACall);
PHP_METHOD(Stub_Issue1824Related, ternariesConcatenated);
PHP_METHOD(Stub_Issue1824Related, shortTernaryLoop);
PHP_METHOD(Stub_Issue1824Related, ternaryLoop);
PHP_METHOD(Stub_Issue1824Related, callInATernary);
PHP_METHOD(Stub_Issue1824Related, drop);
PHP_METHOD(Stub_Issue1824Related, keepsValueAcrossTernary);
PHP_METHOD(Stub_Issue1824Related, keepsValueAcrossShortTernary);
PHP_METHOD(Stub_Issue1824Related, readsItselfInBranches);
PHP_METHOD(Stub_Issue1824Related, arrayOfItselfInBranches);
PHP_METHOD(Stub_Issue1824Related, ternaryOfItselfInBranches);
PHP_METHOD(Stub_Issue1824Related, coalesceOfItselfInBranches);
PHP_METHOD(Stub_Issue1824Related, readBeforeItIsAssigned);
PHP_METHOD(Stub_Issue1824Related, readInACondition);
PHP_METHOD(Stub_Issue1824Related, readInACall);
PHP_METHOD(Stub_Issue1824Related, assignedBeforeTheBranches);
PHP_METHOD(Stub_Issue1824Related, nullWhenUnassigned);
PHP_METHOD(Stub_Issue1824Related, identicalToNullWhenUnassigned);
PHP_METHOD(Stub_Issue1824Related, passedWhenUnassigned);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824related_issetnested, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824related_issetparenthesized, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824related_issetvariable, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, k)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824related_emptynested, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824related_emptyvariable, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, k)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_fetchnested, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824related_issetundefinedstatic, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824related_issetstatic, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, k)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824related_issetlatestatic, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824related_issetlatestaticoffset, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, k)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824related_emptylatestatic, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_constantoffset, 0, 0, 1)
	ZEND_ARG_INFO(0, k)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_twoshortternaries, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_twoternaries, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_ternariesinanarray, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_ternariesinacall, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_ternariesconcatenated, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_shortternaryloop, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_ternaryloop, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_callinaternary, 0, 0, 3)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_drop, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_keepsvalueacrossternary, 0, 0, 1)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_keepsvalueacrossshortternary, 0, 0, 1)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_readsitselfinbranches, 0, 0, 2)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_arrayofitselfinbranches, 0, 0, 2)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_ternaryofitselfinbranches, 0, 0, 2)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_coalesceofitselfinbranches, 0, 0, 2)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_readbeforeitisassigned, 0, 0, 2)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_readinacondition, 0, 0, 2)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_readinacall, 0, 0, 2)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_assignedbeforethebranches, 0, 0, 1)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_nullwhenunassigned, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, c, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_identicaltonullwhenunassigned, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, c, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_passedwhenunassigned, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, c, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824related_zephir_init_static_properties_stub_issue1824related, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue1824related_method_entry) {
PHP_ME(Stub_Issue1824Related, __construct, arginfo_stub_issue1824related___construct, ZEND_ACC_PUBLIC|ZEND_ACC_CTOR)
	PHP_ME(Stub_Issue1824Related, issetNested, arginfo_stub_issue1824related_issetnested, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, issetParenthesized, arginfo_stub_issue1824related_issetparenthesized, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, issetVariable, arginfo_stub_issue1824related_issetvariable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, emptyNested, arginfo_stub_issue1824related_emptynested, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, emptyVariable, arginfo_stub_issue1824related_emptyvariable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, fetchNested, arginfo_stub_issue1824related_fetchnested, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, issetUndefinedStatic, arginfo_stub_issue1824related_issetundefinedstatic, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, issetStatic, arginfo_stub_issue1824related_issetstatic, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, issetLateStatic, arginfo_stub_issue1824related_issetlatestatic, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, issetLateStaticOffset, arginfo_stub_issue1824related_issetlatestaticoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, emptyLateStatic, arginfo_stub_issue1824related_emptylatestatic, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, constantOffset, arginfo_stub_issue1824related_constantoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, twoShortTernaries, arginfo_stub_issue1824related_twoshortternaries, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, twoTernaries, arginfo_stub_issue1824related_twoternaries, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, ternariesInAnArray, arginfo_stub_issue1824related_ternariesinanarray, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, ternariesInACall, arginfo_stub_issue1824related_ternariesinacall, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, ternariesConcatenated, arginfo_stub_issue1824related_ternariesconcatenated, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, shortTernaryLoop, arginfo_stub_issue1824related_shortternaryloop, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, ternaryLoop, arginfo_stub_issue1824related_ternaryloop, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, callInATernary, arginfo_stub_issue1824related_callinaternary, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue1824Related, drop, arginfo_stub_issue1824related_drop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1824Related, keepsValueAcrossTernary, arginfo_stub_issue1824related_keepsvalueacrossternary, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1824Related, keepsValueAcrossShortTernary, arginfo_stub_issue1824related_keepsvalueacrossshortternary, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1824Related, readsItselfInBranches, arginfo_stub_issue1824related_readsitselfinbranches, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, arrayOfItselfInBranches, arginfo_stub_issue1824related_arrayofitselfinbranches, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, ternaryOfItselfInBranches, arginfo_stub_issue1824related_ternaryofitselfinbranches, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, coalesceOfItselfInBranches, arginfo_stub_issue1824related_coalesceofitselfinbranches, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, readBeforeItIsAssigned, arginfo_stub_issue1824related_readbeforeitisassigned, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, readInACondition, arginfo_stub_issue1824related_readinacondition, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, readInACall, arginfo_stub_issue1824related_readinacall, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, assignedBeforeTheBranches, arginfo_stub_issue1824related_assignedbeforethebranches, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, nullWhenUnassigned, arginfo_stub_issue1824related_nullwhenunassigned, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, identicalToNullWhenUnassigned, arginfo_stub_issue1824related_identicaltonullwhenunassigned, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Related, passedWhenUnassigned, arginfo_stub_issue1824related_passedwhenunassigned, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_FE_END
};
