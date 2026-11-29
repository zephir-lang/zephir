
extern zend_class_entry *stub_issue2773_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2773);

PHP_METHOD(Stub_Issue2773, isAbsolutePath);
PHP_METHOD(Stub_Issue2773, isRelativePath);
PHP_METHOD(Stub_Issue2773, startsWithSlash);
PHP_METHOD(Stub_Issue2773, startsWithLowercase);
PHP_METHOD(Stub_Issue2773, startsWithSlashIdentical);
PHP_METHOD(Stub_Issue2773, firstKind);
PHP_METHOD(Stub_Issue2773, countA);
PHP_METHOD(Stub_Issue2773, countAInString);
PHP_METHOD(Stub_Issue2773, charactersOfString);
PHP_METHOD(Stub_Issue2773, reversedBytes);
PHP_METHOD(Stub_Issue2773, reversedKeys);
PHP_METHOD(Stub_Issue2773, firstEqualsCharVariables);
PHP_METHOD(Stub_Issue2773, stringComparedWithChar);
PHP_METHOD(Stub_Issue2773, charComparedWithNumbers);
PHP_METHOD(Stub_Issue2773, isPlus);
PHP_METHOD(Stub_Issue2773, equalsTen);
PHP_METHOD(Stub_Issue2773, notEqualsTen);
PHP_METHOD(Stub_Issue2773, equalsTenThenContinue);
PHP_METHOD(Stub_Issue2773, lessThanB);
PHP_METHOD(Stub_Issue2773, stringLessThanB);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_isabsolutepath, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_isrelativepath, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_startswithslash, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, s)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_startswithlowercase, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, s)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_startswithslashidentical, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, s)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_firstkind, 0, 1, IS_STRING, 0)
	ZEND_ARG_INFO(0, s)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_counta, 0, 1, IS_LONG, 0)
	ZEND_ARG_INFO(0, s)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_countainstring, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_charactersofstring, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_reversedbytes, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_reversedkeys, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_firstequalscharvariables, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, s)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_stringcomparedwithchar, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_charcomparedwithnumbers, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, ch, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_isplus, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, type)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_equalsten, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_notequalsten, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_equalstenthencontinue, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_lessthanb, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2773_stringlessthanb, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2773_method_entry) {
	PHP_ME(Stub_Issue2773, isAbsolutePath, arginfo_stub_issue2773_isabsolutepath, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, isRelativePath, arginfo_stub_issue2773_isrelativepath, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, startsWithSlash, arginfo_stub_issue2773_startswithslash, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, startsWithLowercase, arginfo_stub_issue2773_startswithlowercase, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, startsWithSlashIdentical, arginfo_stub_issue2773_startswithslashidentical, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, firstKind, arginfo_stub_issue2773_firstkind, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, countA, arginfo_stub_issue2773_counta, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, countAInString, arginfo_stub_issue2773_countainstring, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, charactersOfString, arginfo_stub_issue2773_charactersofstring, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, reversedBytes, arginfo_stub_issue2773_reversedbytes, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, reversedKeys, arginfo_stub_issue2773_reversedkeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, firstEqualsCharVariables, arginfo_stub_issue2773_firstequalscharvariables, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, stringComparedWithChar, arginfo_stub_issue2773_stringcomparedwithchar, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, charComparedWithNumbers, arginfo_stub_issue2773_charcomparedwithnumbers, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, isPlus, arginfo_stub_issue2773_isplus, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, equalsTen, arginfo_stub_issue2773_equalsten, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, notEqualsTen, arginfo_stub_issue2773_notequalsten, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, equalsTenThenContinue, arginfo_stub_issue2773_equalstenthencontinue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, lessThanB, arginfo_stub_issue2773_lessthanb, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2773, stringLessThanB, arginfo_stub_issue2773_stringlessthanb, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
