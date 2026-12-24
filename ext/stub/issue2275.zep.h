
extern zend_class_entry *stub_issue2275_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2275);

PHP_METHOD(Stub_Issue2275, visible);
PHP_METHOD(Stub_Issue2275, guarded);
PHP_METHOD(Stub_Issue2275, hidden);
PHP_METHOD(Stub_Issue2275, intValue);
PHP_METHOD(Stub_Issue2275, doubleValue);
PHP_METHOD(Stub_Issue2275, boolValue);
PHP_METHOD(Stub_Issue2275, stringValue);
PHP_METHOD(Stub_Issue2275, arrayValue);
PHP_METHOD(Stub_Issue2275, objectValue);
PHP_METHOD(Stub_Issue2275, reassigned);
PHP_METHOD(Stub_Issue2275, reassignedOptional);
PHP_METHOD(Stub_Issue2275, reassignedDefault);
PHP_METHOD(Stub_Issue2275, constantDefault);
PHP_METHOD(Stub_Issue2275, runTimeDefault);
PHP_METHOD(Stub_Issue2275, captured);
PHP_METHOD(Stub_Issue2275, staticReassigned);
PHP_METHOD(Stub_Issue2275, callableValue);
PHP_METHOD(Stub_Issue2275, callableReassigned);
PHP_METHOD(Stub_Issue2275, callableOptional);
PHP_METHOD(Stub_Issue2275, callableOptionalReassigned);
PHP_METHOD(Stub_Issue2275, staticCallable);
PHP_METHOD(Stub_Issue2275, objectOptional);
PHP_METHOD(Stub_Issue2275, mixedOptional);
PHP_METHOD(Stub_Issue2275, mixedDefault);
PHP_METHOD(Stub_Issue2275, mixedRunTimeDefault);
PHP_METHOD(Stub_Issue2275, order);
PHP_METHOD(Stub_Issue2275, optionals);
PHP_METHOD(Stub_Issue2275, inClosure);
PHP_METHOD(Stub_Issue2275, steps);
PHP_METHOD(Stub_Issue2275, passHidden);
PHP_METHOD(Stub_Issue2275, passSelf);
PHP_METHOD(Stub_Issue2275, passToAnother);
PHP_METHOD(Stub_Issue2275, passNumber);
PHP_METHOD(Stub_Issue2275, passArray);
PHP_METHOD(Stub_Issue2275, passInt);
PHP_METHOD(Stub_Issue2275, passToFunction);
PHP_METHOD(Stub_Issue2275, intVariadic);
PHP_METHOD(Stub_Issue2275, doubleVariadic);
PHP_METHOD(Stub_Issue2275, boolVariadic);
PHP_METHOD(Stub_Issue2275, stringVariadic);
PHP_METHOD(Stub_Issue2275, arrayVariadic);
PHP_METHOD(Stub_Issue2275, objectVariadic);
PHP_METHOD(Stub_Issue2275, callableVariadic);
PHP_METHOD(Stub_Issue2275, classVariadic);
PHP_METHOD(Stub_Issue2275, unionVariadic);
PHP_METHOD(Stub_Issue2275, nullableVariadic);
PHP_METHOD(Stub_Issue2275, mixedVariadic);
PHP_METHOD(Stub_Issue2275, charVariadic);
PHP_METHOD(Stub_Issue2275, resourceVariadic);
PHP_METHOD(Stub_Issue2275, staticVariadic);
PHP_METHOD(Stub_Issue2275, variadicAfterOthers);
PHP_METHOD(Stub_Issue2275, variadicSteps);
PHP_METHOD(Stub_Issue2275, passHiddenToVariadic);
void zep_Stub_Issue2275_zephir_gen_step_steps(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );
void zep_Stub_Issue2275_zephir_gen_step_variadicSteps(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2275_visible, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2275_guarded, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2275_hidden, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_intvalue, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, a, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_doublevalue, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, a, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_boolvalue, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, a, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_stringvalue, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, a, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_arrayvalue, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, a, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_objectvalue, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_reassigned, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, a, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_reassignedoptional, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, a, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_reassigneddefault, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, a, IS_STRING, 0, "'text'")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_constantdefault, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, a, IS_STRING, 0, "self::NAME")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_runtimedefault, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, a, IS_STRING, 0, "PHP_VERSION")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_captured, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, a, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_staticreassigned, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, a, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_callablevalue, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_callablereassigned, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_callableoptional, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, a, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_callableoptionalreassigned, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, a, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_staticcallable, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_objectoptional, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, a, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_mixedoptional, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, a, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_mixeddefault, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, a, "5")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_mixedruntimedefault, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, a, "PHP_VERSION_ID")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_order, 0, 0, 2)
	ZEND_ARG_INFO(0, first)
	ZEND_ARG_TYPE_INFO(0, second, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, third, IS_LONG, 0, "1")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_optionals, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, first, IS_LONG, 0, "1")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, second, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, third, IS_STRING, 0, "'third'")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_inclosure, 0, 0, 1)
	ZEND_ARG_INFO(0, argument)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, number, "1")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_steps, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, a, IS_STRING, 0)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_passhidden, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_passself, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_passtoanother, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, other, Stub\\Issue2275Base, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_passnumber, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_passarray, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_passint, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_passtofunction, 0, 0, 2)
	ZEND_ARG_INFO(0, name)
	ZEND_ARG_INFO(0, text)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_intvariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, a, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_doublevariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, a, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_boolvariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, a, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_stringvariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, a, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_arrayvariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, a, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_objectvariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_callablevariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_classvariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_OBJ_INFO(0, a, Stub\\Issue2275Base, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_unionvariadic, 0, 0, 0)
	ZEND_ARG_TYPE_MASK(0, a, MAY_BE_LONG|MAY_BE_STRING|_ZEND_IS_VARIADIC_BIT, NULL)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_nullablevariadic, 0, 0, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, a, stdClass, MAY_BE_DOUBLE|MAY_BE_NULL|_ZEND_IS_VARIADIC_BIT, NULL)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_mixedvariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_charvariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_resourcevariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_staticvariadic, 0, 0, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, a, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_variadicafterothers, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, first, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, second, IS_LONG, 0, "2")
	ZEND_ARG_VARIADIC_TYPE_INFO(0, a, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_variadicsteps, 0, 0, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, a, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_passhiddentovariadic, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_zephir_gen_step_steps, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2275_zephir_gen_step_variadicsteps, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2275_method_entry) {
	PHP_ME(Stub_Issue2275, visible, arginfo_stub_issue2275_visible, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2275, guarded, arginfo_stub_issue2275_guarded, ZEND_ACC_PROTECTED|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2275, hidden, arginfo_stub_issue2275_hidden, ZEND_ACC_PRIVATE)
	PHP_ME(Stub_Issue2275, intValue, arginfo_stub_issue2275_intvalue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, doubleValue, arginfo_stub_issue2275_doublevalue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, boolValue, arginfo_stub_issue2275_boolvalue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, stringValue, arginfo_stub_issue2275_stringvalue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, arrayValue, arginfo_stub_issue2275_arrayvalue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, objectValue, arginfo_stub_issue2275_objectvalue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, reassigned, arginfo_stub_issue2275_reassigned, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, reassignedOptional, arginfo_stub_issue2275_reassignedoptional, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, reassignedDefault, arginfo_stub_issue2275_reassigneddefault, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, constantDefault, arginfo_stub_issue2275_constantdefault, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, runTimeDefault, arginfo_stub_issue2275_runtimedefault, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, captured, arginfo_stub_issue2275_captured, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, staticReassigned, arginfo_stub_issue2275_staticreassigned, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2275, callableValue, arginfo_stub_issue2275_callablevalue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, callableReassigned, arginfo_stub_issue2275_callablereassigned, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, callableOptional, arginfo_stub_issue2275_callableoptional, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, callableOptionalReassigned, arginfo_stub_issue2275_callableoptionalreassigned, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, staticCallable, arginfo_stub_issue2275_staticcallable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2275, objectOptional, arginfo_stub_issue2275_objectoptional, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, mixedOptional, arginfo_stub_issue2275_mixedoptional, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, mixedDefault, arginfo_stub_issue2275_mixeddefault, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, mixedRunTimeDefault, arginfo_stub_issue2275_mixedruntimedefault, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, order, arginfo_stub_issue2275_order, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, optionals, arginfo_stub_issue2275_optionals, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, inClosure, arginfo_stub_issue2275_inclosure, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, steps, arginfo_stub_issue2275_steps, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2275, passHidden, arginfo_stub_issue2275_passhidden, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2275, passSelf, arginfo_stub_issue2275_passself, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, passToAnother, arginfo_stub_issue2275_passtoanother, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2275, passNumber, arginfo_stub_issue2275_passnumber, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2275, passArray, arginfo_stub_issue2275_passarray, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2275, passInt, arginfo_stub_issue2275_passint, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, passToFunction, arginfo_stub_issue2275_passtofunction, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, intVariadic, arginfo_stub_issue2275_intvariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, doubleVariadic, arginfo_stub_issue2275_doublevariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, boolVariadic, arginfo_stub_issue2275_boolvariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, stringVariadic, arginfo_stub_issue2275_stringvariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, arrayVariadic, arginfo_stub_issue2275_arrayvariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, objectVariadic, arginfo_stub_issue2275_objectvariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, callableVariadic, arginfo_stub_issue2275_callablevariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, classVariadic, arginfo_stub_issue2275_classvariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, unionVariadic, arginfo_stub_issue2275_unionvariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, nullableVariadic, arginfo_stub_issue2275_nullablevariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, mixedVariadic, arginfo_stub_issue2275_mixedvariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, charVariadic, arginfo_stub_issue2275_charvariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, resourceVariadic, arginfo_stub_issue2275_resourcevariadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, staticVariadic, arginfo_stub_issue2275_staticvariadic, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue2275, variadicAfterOthers, arginfo_stub_issue2275_variadicafterothers, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2275, variadicSteps, arginfo_stub_issue2275_variadicsteps, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue2275, passHiddenToVariadic, arginfo_stub_issue2275_passhiddentovariadic, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
