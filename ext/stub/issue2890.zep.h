
extern zend_class_entry *stub_issue2890_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2890);

PHP_METHOD(Stub_Issue2890, set);
PHP_METHOD(Stub_Issue2890, setList);
PHP_METHOD(Stub_Issue2890, getItems);
PHP_METHOD(Stub_Issue2890, getList);
PHP_METHOD(Stub_Issue2890, touch);
PHP_METHOD(Stub_Issue2890, localOfProperty);
PHP_METHOD(Stub_Issue2890, returnParameter);
PHP_METHOD(Stub_Issue2890, build);
PHP_METHOD(Stub_Issue2890, returnCall);
PHP_METHOD(Stub_Issue2890, returnStaticCall);
PHP_METHOD(Stub_Issue2890, returnFunctionCall);
PHP_METHOD(Stub_Issue2890, readItems);
PHP_METHOD(Stub_Issue2890, holdCallResult);
PHP_METHOD(Stub_Issue2890, appendToCall);
PHP_METHOD(Stub_Issue2890, setIndexOfCall);
PHP_METHOD(Stub_Issue2890, setNestedOfCall);
PHP_METHOD(Stub_Issue2890, appendNestedOfCall);
PHP_METHOD(Stub_Issue2890, addToIndexOfCall);
PHP_METHOD(Stub_Issue2890, concatToIndexOfCall);
PHP_METHOD(Stub_Issue2890, unsetIndexOfCall);
PHP_METHOD(Stub_Issue2890, unsetNestedOfCall);
PHP_METHOD(Stub_Issue2890, unionWithCall);
PHP_METHOD(Stub_Issue2890, mergeAppendToCall);
PHP_METHOD(Stub_Issue2890, sortCall);
PHP_METHOD(Stub_Issue2890, ksortCall);
PHP_METHOD(Stub_Issue2890, pushToCall);
PHP_METHOD(Stub_Issue2890, unshiftToCall);
PHP_METHOD(Stub_Issue2890, popFromCall);
PHP_METHOD(Stub_Issue2890, spliceCall);
PHP_METHOD(Stub_Issue2890, pushMethodOnCall);
PHP_METHOD(Stub_Issue2890, appendToTypedCall);
PHP_METHOD(Stub_Issue2890, appendToStaticCall);
PHP_METHOD(Stub_Issue2890, appendToFunctionCall);
PHP_METHOD(Stub_Issue2890, appendToCallUserFunc);
PHP_METHOD(Stub_Issue2890, appendToReturnedCall);
PHP_METHOD(Stub_Issue2890, appendToReturnedLocal);
PHP_METHOD(Stub_Issue2890, writePropertyAfterCall);
PHP_METHOD(Stub_Issue2890, loopOverCallWritingProperty);
PHP_METHOD(Stub_Issue2890, setNestedOfOffsetGet);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_set, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, items)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_setlist, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, list)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_getitems, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_getlist, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_touch, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_localofproperty, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_returnparameter, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_build, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_returncall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_returnstaticcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_returnfunctioncall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_readitems, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_holdcallresult, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_appendtocall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_setindexofcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_setnestedofcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_appendnestedofcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_addtoindexofcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_concattoindexofcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_unsetindexofcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_unsetnestedofcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_unionwithcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_mergeappendtocall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_sortcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_ksortcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_pushtocall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_unshifttocall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_popfromcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_splicecall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_pushmethodoncall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_appendtotypedcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_appendtostaticcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_appendtofunctioncall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_appendtocalluserfunc, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_appendtoreturnedcall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_appendtoreturnedlocal, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_writepropertyaftercall, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_loopovercallwritingproperty, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2890_setnestedofoffsetget, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, store)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2890_zephir_init_static_properties_stub_issue2890, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2890_method_entry) {
	PHP_ME(Stub_Issue2890, set, arginfo_stub_issue2890_set, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, setList, arginfo_stub_issue2890_setlist, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2890, getItems, arginfo_stub_issue2890_getitems, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, getList, arginfo_stub_issue2890_getlist, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2890, touch, arginfo_stub_issue2890_touch, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, localOfProperty, arginfo_stub_issue2890_localofproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, returnParameter, arginfo_stub_issue2890_returnparameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, build, arginfo_stub_issue2890_build, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, returnCall, arginfo_stub_issue2890_returncall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, returnStaticCall, arginfo_stub_issue2890_returnstaticcall, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2890, returnFunctionCall, arginfo_stub_issue2890_returnfunctioncall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, readItems, arginfo_stub_issue2890_readitems, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, holdCallResult, arginfo_stub_issue2890_holdcallresult, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, appendToCall, arginfo_stub_issue2890_appendtocall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, setIndexOfCall, arginfo_stub_issue2890_setindexofcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, setNestedOfCall, arginfo_stub_issue2890_setnestedofcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, appendNestedOfCall, arginfo_stub_issue2890_appendnestedofcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, addToIndexOfCall, arginfo_stub_issue2890_addtoindexofcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, concatToIndexOfCall, arginfo_stub_issue2890_concattoindexofcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, unsetIndexOfCall, arginfo_stub_issue2890_unsetindexofcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, unsetNestedOfCall, arginfo_stub_issue2890_unsetnestedofcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, unionWithCall, arginfo_stub_issue2890_unionwithcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, mergeAppendToCall, arginfo_stub_issue2890_mergeappendtocall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, sortCall, arginfo_stub_issue2890_sortcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, ksortCall, arginfo_stub_issue2890_ksortcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, pushToCall, arginfo_stub_issue2890_pushtocall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, unshiftToCall, arginfo_stub_issue2890_unshifttocall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, popFromCall, arginfo_stub_issue2890_popfromcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, spliceCall, arginfo_stub_issue2890_splicecall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, pushMethodOnCall, arginfo_stub_issue2890_pushmethodoncall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, appendToTypedCall, arginfo_stub_issue2890_appendtotypedcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, appendToStaticCall, arginfo_stub_issue2890_appendtostaticcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, appendToFunctionCall, arginfo_stub_issue2890_appendtofunctioncall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, appendToCallUserFunc, arginfo_stub_issue2890_appendtocalluserfunc, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, appendToReturnedCall, arginfo_stub_issue2890_appendtoreturnedcall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, appendToReturnedLocal, arginfo_stub_issue2890_appendtoreturnedlocal, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, writePropertyAfterCall, arginfo_stub_issue2890_writepropertyaftercall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, loopOverCallWritingProperty, arginfo_stub_issue2890_loopovercallwritingproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2890, setNestedOfOffsetGet, arginfo_stub_issue2890_setnestedofoffsetget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
