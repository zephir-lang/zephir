
extern zend_class_entry *stub_issue2921_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2921);

PHP_METHOD(Stub_Issue2921, fill);
PHP_METHOD(Stub_Issue2921, change);
PHP_METHOD(Stub_Issue2921, two);
PHP_METHOD(Stub_Issue2921, text);
PHP_METHOD(Stub_Issue2921, concat);
PHP_METHOD(Stub_Issue2921, comparison);
PHP_METHOD(Stub_Issue2921, arithmetic);
PHP_METHOD(Stub_Issue2921, nativeOperands);
PHP_METHOD(Stub_Issue2921, conditions);
PHP_METHOD(Stub_Issue2921, switches);
PHP_METHOD(Stub_Issue2921, output);
PHP_METHOD(Stub_Issue2921, offsets);
PHP_METHOD(Stub_Issue2921, silentOffsets);
PHP_METHOD(Stub_Issue2921, loops);
PHP_METHOD(Stub_Issue2921, otherObject);
PHP_METHOD(Stub_Issue2921, localElement);
PHP_METHOD(Stub_Issue2921, referenceInConcat);
PHP_METHOD(Stub_Issue2921, referenceInComparison);
PHP_METHOD(Stub_Issue2921, referenceInSwitch);
PHP_METHOD(Stub_Issue2921, referenceInLocal);
PHP_METHOD(Stub_Issue2921, referenceInCast);
PHP_METHOD(Stub_Issue2921, referenceInOffset);
PHP_METHOD(Stub_Issue2921, referenceInLoop);
PHP_METHOD(Stub_Issue2921, hinted);
PHP_METHOD(Stub_Issue2921, thrown);
PHP_METHOD(Stub_Issue2921, returned);
PHP_METHOD(Stub_Issue2921, nativeKeys);
PHP_METHOD(Stub_Issue2921, odd);
PHP_METHOD(Stub_Issue2921, value);
PHP_METHOD(Stub_Issue2921, thrownOffsets);
PHP_METHOD(Stub_Issue2921, thrownRead);
PHP_METHOD(Stub_Issue2921, thrownOut);
PHP_METHOD(Stub_Issue2921, readsOfItself);
PHP_METHOD(Stub_Issue2921, pass);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_fill, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2921_change, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, result, "'z'")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_two, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_text, 0, 0, IS_STRING, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, a, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_concat, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, magic)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_comparison, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, magic)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_arithmetic, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_nativeoperands, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, magic)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_conditions, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_switches, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_output, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, magic)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_offsets, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, magic)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_silentoffsets, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_loops, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_otherobject, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_localelement, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_referenceinconcat, 0, 2, IS_STRING, 0)
	ZEND_ARG_ARRAY_INFO(0, p, 0)
	ZEND_ARG_INFO(0, callback)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_referenceincomparison, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_ARRAY_INFO(0, p, 0)
	ZEND_ARG_INFO(0, callback)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_referenceinswitch, 0, 2, IS_LONG, 0)
	ZEND_ARG_ARRAY_INFO(0, p, 0)
	ZEND_ARG_INFO(0, callback)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_referenceinlocal, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, p, 0)
	ZEND_ARG_INFO(0, callback)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_referenceincast, 0, 2, IS_STRING, 0)
	ZEND_ARG_INFO(0, p)
	ZEND_ARG_INFO(0, callback)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2921_referenceinoffset, 0, 0, 2)
	ZEND_ARG_ARRAY_INFO(0, p, 0)
	ZEND_ARG_INFO(0, callback)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_referenceinloop, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, p, 0)
	ZEND_ARG_INFO(0, callback)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_hinted, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2921_thrown, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_returned, 0, 1, IS_STRING, 0)
	ZEND_ARG_INFO(0, magic)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_nativekeys, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, magic)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_odd, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2921_value, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_thrownoffsets, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_thrownread, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_thrownout, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2921_readsofitself, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2921_pass, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2921_zephir_init_static_properties_stub_issue2921, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2921_method_entry) {
	PHP_ME(Stub_Issue2921, fill, arginfo_stub_issue2921_fill, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, change, arginfo_stub_issue2921_change, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, two, arginfo_stub_issue2921_two, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, text, arginfo_stub_issue2921_text, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, concat, arginfo_stub_issue2921_concat, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, comparison, arginfo_stub_issue2921_comparison, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, arithmetic, arginfo_stub_issue2921_arithmetic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, nativeOperands, arginfo_stub_issue2921_nativeoperands, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, conditions, arginfo_stub_issue2921_conditions, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, switches, arginfo_stub_issue2921_switches, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, output, arginfo_stub_issue2921_output, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, offsets, arginfo_stub_issue2921_offsets, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, silentOffsets, arginfo_stub_issue2921_silentoffsets, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, loops, arginfo_stub_issue2921_loops, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, otherObject, arginfo_stub_issue2921_otherobject, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, localElement, arginfo_stub_issue2921_localelement, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, referenceInConcat, arginfo_stub_issue2921_referenceinconcat, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, referenceInComparison, arginfo_stub_issue2921_referenceincomparison, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, referenceInSwitch, arginfo_stub_issue2921_referenceinswitch, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, referenceInLocal, arginfo_stub_issue2921_referenceinlocal, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, referenceInCast, arginfo_stub_issue2921_referenceincast, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, referenceInOffset, arginfo_stub_issue2921_referenceinoffset, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, referenceInLoop, arginfo_stub_issue2921_referenceinloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, hinted, arginfo_stub_issue2921_hinted, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2921, thrown, arginfo_stub_issue2921_thrown, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, returned, arginfo_stub_issue2921_returned, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, nativeKeys, arginfo_stub_issue2921_nativekeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, odd, arginfo_stub_issue2921_odd, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2921, value, arginfo_stub_issue2921_value, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, thrownOffsets, arginfo_stub_issue2921_thrownoffsets, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, thrownRead, arginfo_stub_issue2921_thrownread, ZEND_ACC_PRIVATE)
	PHP_ME(Stub_Issue2921, thrownOut, arginfo_stub_issue2921_thrownout, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, readsOfItself, arginfo_stub_issue2921_readsofitself, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2921, pass, arginfo_stub_issue2921_pass, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
