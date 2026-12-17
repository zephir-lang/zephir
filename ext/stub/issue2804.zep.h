
extern zend_class_entry *stub_issue2804_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2804);

PHP_METHOD(Stub_Issue2804, match);
PHP_METHOD(Stub_Issue2804, matchCaptures);
PHP_METHOD(Stub_Issue2804, matchFlags);
PHP_METHOD(Stub_Issue2804, matchOffset);
PHP_METHOD(Stub_Issue2804, matchAll);
PHP_METHOD(Stub_Issue2804, matchAllSetOrder);
PHP_METHOD(Stub_Issue2804, matchLiteral);
PHP_METHOD(Stub_Issue2804, countLiteral);
PHP_METHOD(Stub_Issue2804, stopsAfterThrow);
PHP_METHOD(Stub_Issue2804, catchesInTry);
PHP_METHOD(Stub_Issue2804, jsonDecode);
PHP_METHOD(Stub_Issue2804, jsonDecodeOne);
PHP_METHOD(Stub_Issue2804, jsonEncode);
PHP_METHOD(Stub_Issue2804, jsonEncodeOne);
PHP_METHOD(Stub_Issue2804, sqrtOfIntval);
PHP_METHOD(Stub_Issue2804, microtimeExtra);
PHP_METHOD(Stub_Issue2804, roundExtra);
PHP_METHOD(Stub_Issue2804, strposExtra);
PHP_METHOD(Stub_Issue2804, explodeExtra);
PHP_METHOD(Stub_Issue2804, classExistsExtra);
PHP_METHOD(Stub_Issue2804, interfaceExistsExtra);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_match, 0, 0, 2)
	ZEND_ARG_INFO(0, pattern)
	ZEND_ARG_INFO(0, subject)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_matchcaptures, 0, 0, 2)
	ZEND_ARG_INFO(0, pattern)
	ZEND_ARG_INFO(0, subject)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_matchflags, 0, 0, 3)
	ZEND_ARG_INFO(0, pattern)
	ZEND_ARG_INFO(0, subject)
	ZEND_ARG_INFO(0, flags)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_matchoffset, 0, 0, 4)
	ZEND_ARG_INFO(0, pattern)
	ZEND_ARG_INFO(0, subject)
	ZEND_ARG_INFO(0, flags)
	ZEND_ARG_INFO(0, offset)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_matchall, 0, 0, 3)
	ZEND_ARG_INFO(0, pattern)
	ZEND_ARG_INFO(0, subject)
	ZEND_ARG_INFO(0, flags)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_matchallsetorder, 0, 0, 1)
	ZEND_ARG_INFO(0, subject)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_matchliteral, 0, 0, 1)
	ZEND_ARG_INFO(0, subject)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2804_countliteral, 0, 1, IS_LONG, 0)
	ZEND_ARG_INFO(0, items)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_stopsafterthrow, 0, 0, 2)
	ZEND_ARG_INFO(0, pattern)
	ZEND_ARG_INFO(0, subject)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_catchesintry, 0, 0, 2)
	ZEND_ARG_INFO(0, pattern)
	ZEND_ARG_INFO(0, subject)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_jsondecode, 0, 0, 4)
	ZEND_ARG_INFO(0, json)
	ZEND_ARG_INFO(0, assoc)
	ZEND_ARG_INFO(0, depth)
	ZEND_ARG_INFO(0, flags)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_jsondecodeone, 0, 0, 1)
	ZEND_ARG_INFO(0, json)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_jsonencode, 0, 0, 3)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, flags)
	ZEND_ARG_INFO(0, depth)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_jsonencodeone, 0, 0, 1)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2804_sqrtofintval, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_microtimeextra, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_roundextra, 0, 0, 4)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, d)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_strposextra, 0, 0, 4)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, d)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_explodeextra, 0, 0, 4)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, d)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_classexistsextra, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2804_interfaceexistsextra, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2804_method_entry) {
	PHP_ME(Stub_Issue2804, match, arginfo_stub_issue2804_match, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, matchCaptures, arginfo_stub_issue2804_matchcaptures, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, matchFlags, arginfo_stub_issue2804_matchflags, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, matchOffset, arginfo_stub_issue2804_matchoffset, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, matchAll, arginfo_stub_issue2804_matchall, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, matchAllSetOrder, arginfo_stub_issue2804_matchallsetorder, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, matchLiteral, arginfo_stub_issue2804_matchliteral, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, countLiteral, arginfo_stub_issue2804_countliteral, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, stopsAfterThrow, arginfo_stub_issue2804_stopsafterthrow, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, catchesInTry, arginfo_stub_issue2804_catchesintry, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, jsonDecode, arginfo_stub_issue2804_jsondecode, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, jsonDecodeOne, arginfo_stub_issue2804_jsondecodeone, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, jsonEncode, arginfo_stub_issue2804_jsonencode, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, jsonEncodeOne, arginfo_stub_issue2804_jsonencodeone, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, sqrtOfIntval, arginfo_stub_issue2804_sqrtofintval, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, microtimeExtra, arginfo_stub_issue2804_microtimeextra, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, roundExtra, arginfo_stub_issue2804_roundextra, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, strposExtra, arginfo_stub_issue2804_strposextra, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, explodeExtra, arginfo_stub_issue2804_explodeextra, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, classExistsExtra, arginfo_stub_issue2804_classexistsextra, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2804, interfaceExistsExtra, arginfo_stub_issue2804_interfaceexistsextra, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
