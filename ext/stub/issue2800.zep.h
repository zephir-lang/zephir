
extern zend_class_entry *stub_issue2800_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2800);

PHP_METHOD(Stub_Issue2800, addOne);
PHP_METHOD(Stub_Issue2800, subOne);
PHP_METHOD(Stub_Issue2800, mulTwo);
PHP_METHOD(Stub_Issue2800, oneMinus);
PHP_METHOD(Stub_Issue2800, minusOneTimes);
PHP_METHOD(Stub_Issue2800, addUint);
PHP_METHOD(Stub_Issue2800, subUlong);
PHP_METHOD(Stub_Issue2800, mulChar);
PHP_METHOD(Stub_Issue2800, charMinus);
PHP_METHOD(Stub_Issue2800, selfOneMinus);
PHP_METHOD(Stub_Issue2800, assignedToOther);
PHP_METHOD(Stub_Issue2800, compoundRounds);
PHP_METHOD(Stub_Issue2800, byReference);
PHP_METHOD(Stub_Issue2800, divLong);
PHP_METHOD(Stub_Issue2800, longDiv);
PHP_METHOD(Stub_Issue2800, modLong);
PHP_METHOD(Stub_Issue2800, longMod);
PHP_METHOD(Stub_Issue2800, increment);
PHP_METHOD(Stub_Issue2800, decrement);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_addone, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_subone, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_multwo, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_oneminus, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_minusonetimes, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_adduint, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_subulong, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_mulchar, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_charminus, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_selfoneminus, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_assignedtoother, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2800_compoundrounds, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_TYPE_INFO(0, rounds, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2800_byreference, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_divlong, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_TYPE_INFO(0, b, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_longdiv, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, b, IS_LONG, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_modlong, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_TYPE_INFO(0, b, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_longmod, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, b, IS_LONG, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_increment, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2800_decrement, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2800_method_entry) {
	PHP_ME(Stub_Issue2800, addOne, arginfo_stub_issue2800_addone, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, subOne, arginfo_stub_issue2800_subone, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, mulTwo, arginfo_stub_issue2800_multwo, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, oneMinus, arginfo_stub_issue2800_oneminus, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, minusOneTimes, arginfo_stub_issue2800_minusonetimes, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, addUint, arginfo_stub_issue2800_adduint, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, subUlong, arginfo_stub_issue2800_subulong, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, mulChar, arginfo_stub_issue2800_mulchar, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, charMinus, arginfo_stub_issue2800_charminus, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, selfOneMinus, arginfo_stub_issue2800_selfoneminus, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, assignedToOther, arginfo_stub_issue2800_assignedtoother, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, compoundRounds, arginfo_stub_issue2800_compoundrounds, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, byReference, arginfo_stub_issue2800_byreference, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, divLong, arginfo_stub_issue2800_divlong, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, longDiv, arginfo_stub_issue2800_longdiv, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, modLong, arginfo_stub_issue2800_modlong, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, longMod, arginfo_stub_issue2800_longmod, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, increment, arginfo_stub_issue2800_increment, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2800, decrement, arginfo_stub_issue2800_decrement, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
