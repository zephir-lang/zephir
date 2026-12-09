
extern zend_class_entry *stub_issue2796_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2796);

PHP_METHOD(Stub_Issue2796, set);
PHP_METHOD(Stub_Issue2796, add);
PHP_METHOD(Stub_Issue2796, setNested);
PHP_METHOD(Stub_Issue2796, addNested);
PHP_METHOD(Stub_Issue2796, remove);
PHP_METHOD(Stub_Issue2796, removeNested);
PHP_METHOD(Stub_Issue2796, concat);
PHP_METHOD(Stub_Issue2796, shift);
PHP_METHOD(Stub_Issue2796, has);
PHP_METHOD(Stub_Issue2796, isEmpty);
PHP_METHOD(Stub_Issue2796, drop);
PHP_METHOD(Stub_Issue2796, dropBrace);
PHP_METHOD(Stub_Issue2796, all);
PHP_METHOD(Stub_Issue2796, churn);
PHP_METHOD(Stub_Issue2796, setPub);
PHP_METHOD(Stub_Issue2796, removePub);
PHP_METHOD(Stub_Issue2796, hasPub);
PHP_METHOD(Stub_Issue2796, dropPub);
PHP_METHOD(Stub_Issue2796, allPub);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_set, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_add, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_setnested, 0, 3, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, j)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_addnested, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_remove, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_removenested, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, j)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_concat, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_TYPE_INFO(0, v, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2796_shift, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_has, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_isempty, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_drop, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_dropbrace, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2796_all, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_churn, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_setpub, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_removepub, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, k)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_haspub, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2796_droppub, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2796_allpub, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2796_method_entry) {
	PHP_ME(Stub_Issue2796, set, arginfo_stub_issue2796_set, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, add, arginfo_stub_issue2796_add, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, setNested, arginfo_stub_issue2796_setnested, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, addNested, arginfo_stub_issue2796_addnested, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, remove, arginfo_stub_issue2796_remove, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, removeNested, arginfo_stub_issue2796_removenested, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, concat, arginfo_stub_issue2796_concat, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2796, shift, arginfo_stub_issue2796_shift, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, has, arginfo_stub_issue2796_has, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, isEmpty, arginfo_stub_issue2796_isempty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, drop, arginfo_stub_issue2796_drop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, dropBrace, arginfo_stub_issue2796_dropbrace, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2796, all, arginfo_stub_issue2796_all, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, churn, arginfo_stub_issue2796_churn, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, setPub, arginfo_stub_issue2796_setpub, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, removePub, arginfo_stub_issue2796_removepub, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, hasPub, arginfo_stub_issue2796_haspub, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2796, dropPub, arginfo_stub_issue2796_droppub, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2796, allPub, arginfo_stub_issue2796_allpub, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
