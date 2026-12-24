
extern zend_class_entry *stub_issue2795_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2795);

PHP_METHOD(Stub_Issue2795, set);
PHP_METHOD(Stub_Issue2795, setTyped);
PHP_METHOD(Stub_Issue2795, setNamed);
PHP_METHOD(Stub_Issue2795, writeLocalAfterShare);
PHP_METHOD(Stub_Issue2795, writePropertyAfterShare);
PHP_METHOD(Stub_Issue2795, writeNestedAfterShare);
PHP_METHOD(Stub_Issue2795, compoundAfterShare);
PHP_METHOD(Stub_Issue2795, setEach);
PHP_METHOD(Stub_Issue2795, mergeAppendParameter);
PHP_METHOD(Stub_Issue2795, mergeAppendLocal);
PHP_METHOD(Stub_Issue2795, mergeAppendProperty);
PHP_METHOD(Stub_Issue2795, mergeAppendElement);
PHP_METHOD(Stub_Issue2795, mergeAppendStatic);
PHP_METHOD(Stub_Issue2795, getList);
PHP_METHOD(Stub_Issue2795, mergeAppendSelf);
PHP_METHOD(Stub_Issue2795, touch);
PHP_METHOD(Stub_Issue2795, elseifWrite);
PHP_METHOD(Stub_Issue2795, nestedUnset);
PHP_METHOD(Stub_Issue2795, elseifWriteElement);
PHP_METHOD(Stub_Issue2795, superGlobalCopyThenWrite);
PHP_METHOD(Stub_Issue2795, superGlobalCopyThenAppend);
PHP_METHOD(Stub_Issue2795, superGlobalCopyThenUnset);
PHP_METHOD(Stub_Issue2795, superGlobalCopyThenCompound);
PHP_METHOD(Stub_Issue2795, superGlobalCopyThenNested);
PHP_METHOD(Stub_Issue2795, superGlobalPropertyThenWrite);
PHP_METHOD(Stub_Issue2795, forInWriteLocal);
PHP_METHOD(Stub_Issue2795, forInWriteParameter);
PHP_METHOD(Stub_Issue2795, forInWriteProperty);
PHP_METHOD(Stub_Issue2795, forInDropProperty);
PHP_METHOD(Stub_Issue2795, forInDropIterator);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_set, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_settyped, 0, 1, IS_VOID, 0)

	ZEND_ARG_ARRAY_INFO(0, value, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_setnamed, 0, 2, IS_VOID, 0)

	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_writelocalaftershare, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, value, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_writepropertyaftershare, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, value, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_writenestedaftershare, 0, 1, IS_VOID, 0)

	ZEND_ARG_ARRAY_INFO(0, value, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_compoundaftershare, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, value, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_seteach, 0, 1, IS_VOID, 0)

	ZEND_ARG_ARRAY_INFO(0, values, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_mergeappendparameter, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, values, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_mergeappendlocal, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, value, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_mergeappendproperty, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, value, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_mergeappendelement, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, value, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_mergeappendstatic, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, value, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_getlist, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_mergeappendself, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, value, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_touch, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_elseifwrite, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_nestedunset, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_elseifwriteelement, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, source, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_superglobalcopythenwrite, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_superglobalcopythenappend, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_superglobalcopythenunset, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, key, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_superglobalcopythencompound, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_superglobalcopythennested, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_superglobalpropertythenwrite, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_forinwritelocal, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_forinwriteparameter, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, values, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_forinwriteproperty, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_forindropproperty, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2795_forindropiterator, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, iterator)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2795_zephir_init_static_properties_stub_issue2795, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2795_method_entry) {
	PHP_ME(Stub_Issue2795, set, arginfo_stub_issue2795_set, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, setTyped, arginfo_stub_issue2795_settyped, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, setNamed, arginfo_stub_issue2795_setnamed, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, writeLocalAfterShare, arginfo_stub_issue2795_writelocalaftershare, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, writePropertyAfterShare, arginfo_stub_issue2795_writepropertyaftershare, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, writeNestedAfterShare, arginfo_stub_issue2795_writenestedaftershare, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, compoundAfterShare, arginfo_stub_issue2795_compoundaftershare, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, setEach, arginfo_stub_issue2795_seteach, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, mergeAppendParameter, arginfo_stub_issue2795_mergeappendparameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, mergeAppendLocal, arginfo_stub_issue2795_mergeappendlocal, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, mergeAppendProperty, arginfo_stub_issue2795_mergeappendproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, mergeAppendElement, arginfo_stub_issue2795_mergeappendelement, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, mergeAppendStatic, arginfo_stub_issue2795_mergeappendstatic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, getList, arginfo_stub_issue2795_getlist, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2795, mergeAppendSelf, arginfo_stub_issue2795_mergeappendself, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, touch, arginfo_stub_issue2795_touch, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, elseifWrite, arginfo_stub_issue2795_elseifwrite, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, nestedUnset, arginfo_stub_issue2795_nestedunset, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, elseifWriteElement, arginfo_stub_issue2795_elseifwriteelement, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, superGlobalCopyThenWrite, arginfo_stub_issue2795_superglobalcopythenwrite, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, superGlobalCopyThenAppend, arginfo_stub_issue2795_superglobalcopythenappend, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, superGlobalCopyThenUnset, arginfo_stub_issue2795_superglobalcopythenunset, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, superGlobalCopyThenCompound, arginfo_stub_issue2795_superglobalcopythencompound, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, superGlobalCopyThenNested, arginfo_stub_issue2795_superglobalcopythennested, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, superGlobalPropertyThenWrite, arginfo_stub_issue2795_superglobalpropertythenwrite, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, forInWriteLocal, arginfo_stub_issue2795_forinwritelocal, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, forInWriteParameter, arginfo_stub_issue2795_forinwriteparameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, forInWriteProperty, arginfo_stub_issue2795_forinwriteproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, forInDropProperty, arginfo_stub_issue2795_forindropproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2795, forInDropIterator, arginfo_stub_issue2795_forindropiterator, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
