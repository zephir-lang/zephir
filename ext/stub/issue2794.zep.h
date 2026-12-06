
extern zend_class_entry *stub_issue2794_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2794);

PHP_METHOD(Stub_Issue2794, literalKeys);
PHP_METHOD(Stub_Issue2794, literalScalars);
PHP_METHOD(Stub_Issue2794, updateKeys);
PHP_METHOD(Stub_Issue2794, readThree);
PHP_METHOD(Stub_Issue2794, readKey);
PHP_METHOD(Stub_Issue2794, issetKeys);
PHP_METHOD(Stub_Issue2794, fetchKeys);
PHP_METHOD(Stub_Issue2794, emptyKeys);
PHP_METHOD(Stub_Issue2794, unsetKeys);
PHP_METHOD(Stub_Issue2794, unsetPath);
PHP_METHOD(Stub_Issue2794, multiKeys);
PHP_METHOD(Stub_Issue2794, copyThenWrite);
PHP_METHOD(Stub_Issue2794, assignOpKeys);
PHP_METHOD(Stub_Issue2794, byRefCreate);
PHP_METHOD(Stub_Issue2794, keyExists);
PHP_METHOD(Stub_Issue2794, propertyKeys);
PHP_METHOD(Stub_Issue2794, staticPropertyKeys);
PHP_METHOD(Stub_Issue2794, superglobals);
PHP_METHOD(Stub_Issue2794, namedArguments);
PHP_METHOD(Stub_Issue2794, buildLiteral);
PHP_METHOD(Stub_Issue2794, buildUpdate);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_literalkeys, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_literalscalars, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2794_updatekeys, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2794_readthree, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2794_readkey, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_issetkeys, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_fetchkeys, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_emptykeys, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2794_unsetkeys, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2794_unsetpath, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2794_multikeys, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2794_copythenwrite, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2794_assignopkeys, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2794_byrefcreate, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_keyexists, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_propertykeys, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_staticpropertykeys, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_superglobals, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_namedarguments, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_buildliteral, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2794_buildupdate, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2794_zephir_init_static_properties_stub_issue2794, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2794_method_entry) {
	PHP_ME(Stub_Issue2794, literalKeys, arginfo_stub_issue2794_literalkeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, literalScalars, arginfo_stub_issue2794_literalscalars, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, updateKeys, arginfo_stub_issue2794_updatekeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, readThree, arginfo_stub_issue2794_readthree, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, readKey, arginfo_stub_issue2794_readkey, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, issetKeys, arginfo_stub_issue2794_issetkeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, fetchKeys, arginfo_stub_issue2794_fetchkeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, emptyKeys, arginfo_stub_issue2794_emptykeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, unsetKeys, arginfo_stub_issue2794_unsetkeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, unsetPath, arginfo_stub_issue2794_unsetpath, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, multiKeys, arginfo_stub_issue2794_multikeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, copyThenWrite, arginfo_stub_issue2794_copythenwrite, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, assignOpKeys, arginfo_stub_issue2794_assignopkeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, byRefCreate, arginfo_stub_issue2794_byrefcreate, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, keyExists, arginfo_stub_issue2794_keyexists, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, propertyKeys, arginfo_stub_issue2794_propertykeys, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, staticPropertyKeys, arginfo_stub_issue2794_staticpropertykeys, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2794, superglobals, arginfo_stub_issue2794_superglobals, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, namedArguments, arginfo_stub_issue2794_namedarguments, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, buildLiteral, arginfo_stub_issue2794_buildliteral, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2794, buildUpdate, arginfo_stub_issue2794_buildupdate, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
