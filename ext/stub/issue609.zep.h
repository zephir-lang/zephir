
extern zend_class_entry *stub_issue609_ce;

ZEPHIR_INIT_CLASS(Stub_Issue609);

PHP_METHOD(Stub_Issue609, assign);
PHP_METHOD(Stub_Issue609, append);
PHP_METHOD(Stub_Issue609, path);
PHP_METHOD(Stub_Issue609, increment);
PHP_METHOD(Stub_Issue609, addOne);
PHP_METHOD(Stub_Issue609, decrement);
PHP_METHOD(Stub_Issue609, concat);
PHP_METHOD(Stub_Issue609, arithmetic);
PHP_METHOD(Stub_Issue609, bits);
PHP_METHOD(Stub_Issue609, read);
PHP_METHOD(Stub_Issue609, isEmpty);
PHP_METHOD(Stub_Issue609, withDefault);
PHP_METHOD(Stub_Issue609, typed);
PHP_METHOD(Stub_Issue609, union);
PHP_METHOD(Stub_Issue609, nullable);
PHP_METHOD(Stub_Issue609, callableParameter);
PHP_METHOD(Stub_Issue609, callableOptional);
PHP_METHOD(Stub_Issue609, objectParameter);
PHP_METHOD(Stub_Issue609, objectOptional);
PHP_METHOD(Stub_Issue609, mixedParameter);
PHP_METHOD(Stub_Issue609, resourceParameter);
PHP_METHOD(Stub_Issue609, callsWithCallable);
PHP_METHOD(Stub_Issue609, hidden);
PHP_METHOD(Stub_Issue609, variadic);
PHP_METHOD(Stub_Issue609, swap);
PHP_METHOD(Stub_Issue609, same);
PHP_METHOD(Stub_Issue609, unsetParameter);
PHP_METHOD(Stub_Issue609, loops);
PHP_METHOD(Stub_Issue609, range);
PHP_METHOD(Stub_Issue609, caught);
PHP_METHOD(Stub_Issue609, fetched);
PHP_METHOD(Stub_Issue609, destructured);
PHP_METHOD(Stub_Issue609, matched);
PHP_METHOD(Stub_Issue609, sorted);
PHP_METHOD(Stub_Issue609, captured);
PHP_METHOD(Stub_Issue609, assignStatic);
PHP_METHOD(Stub_Issue609, assignProtected);
PHP_METHOD(Stub_Issue609, assignPrivate);
void zep_Stub_Issue609_assignInternal(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *x_byref_ext , zval *value_ext );
extern zend_internal_function zephir_frame_zep_Stub_Issue609_assignInternal;
void zep_Stub_Issue609_sortInternal(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *x_param_ext);
extern zend_internal_function zephir_frame_zep_Stub_Issue609_sortInternal;
PHP_METHOD(Stub_Issue609, sortPrivate);
PHP_METHOD(Stub_Issue609, callsMethods);
PHP_METHOD(Stub_Issue609, callsWithWrittenOperator);
PHP_METHOD(Stub_Issue609, callsFunction);
PHP_METHOD(Stub_Issue609, callsConstructor);
PHP_METHOD(Stub_Issue609, callsWithUndeclaredType);
PHP_METHOD(Stub_Issue609, passesProperties);
PHP_METHOD(Stub_Issue609, passesElements);
PHP_METHOD(Stub_Issue609, passesNamed);
PHP_METHOD(Stub_Issue609, passesOn);
PHP_METHOD(Stub_Issue609, passesToValueParameter);
PHP_METHOD(Stub_Issue609, inLoop);
PHP_METHOD(Stub_Issue609, blockLocal);
PHP_METHOD(Stub_Issue609, callsCallable);
PHP_METHOD(Stub_Issue609, callsCallableWithElement);
PHP_METHOD(Stub_Issue609, callsObject);
PHP_METHOD(Stub_Issue609, callsOwnMethodByName);
PHP_METHOD(Stub_Issue609, callsStaticByName);
PHP_METHOD(Stub_Issue609, callsMagic);
PHP_METHOD(Stub_Issue609, callsReturningReference);
PHP_METHOD(Stub_Issue609, bindsParameter);
PHP_METHOD(Stub_Issue609, bindsStatement);
PHP_METHOD(Stub_Issue609, closureParameter);
PHP_METHOD(Stub_Issue609, optimizers);
PHP_METHOD(Stub_Issue609, parentheses);
PHP_METHOD(Stub_Issue609, values);
PHP_METHOD(Stub_Issue609, scans);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_assign, 0, 0, 2)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_append, 0, 0, 2)
	ZEND_ARG_ARRAY_INFO(1, x, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_path, 0, 0, 2)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609_increment, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, by, IS_LONG, 0, "1")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_addone, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_decrement, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_concat, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(1, x, IS_STRING, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_arithmetic, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_bits, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_read, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609_isempty, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_withdefault, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(1, x, "null")
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(1, rest, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_typed, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(1, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(1, y, _IS_BOOL, 0)
	ZEND_ARG_OBJ_TYPE_MASK(1, z, ArrayObject, MAY_BE_NULL, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_union, 0, 0, 1)
	ZEND_ARG_TYPE_MASK(1, x, MAY_BE_LONG|MAY_BE_STRING, NULL)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_nullable, 0, 0, 0)
	ZEND_ARG_OBJ_TYPE_MASK(1, z, ArrayObject, MAY_BE_NULL, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callableparameter, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609_callableoptional, 0, 0, _IS_BOOL, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(1, x, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_objectparameter, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_objectoptional, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(1, x, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_mixedparameter, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(1, x, "5")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609_resourceparameter, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(1, y, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609_callswithcallable, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609_hidden, 0, 1, IS_STRING, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_variadic, 0, 0, 1)
	ZEND_ARG_INFO(0, first)
	ZEND_ARG_VARIADIC_INFO(1, rest)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_swap, 0, 0, 2)
	ZEND_ARG_INFO(1, a)
	ZEND_ARG_INFO(1, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_same, 0, 0, 2)
	ZEND_ARG_INFO(1, a)
	ZEND_ARG_INFO(1, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_unsetparameter, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_loops, 0, 0, 3)
	ZEND_ARG_INFO(1, k)
	ZEND_ARG_INFO(1, v)
	ZEND_ARG_ARRAY_INFO(0, source, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_range, 0, 0, 1)
	ZEND_ARG_INFO(1, v)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_caught, 0, 0, 2)
	ZEND_ARG_INFO(1, e)
	ZEND_ARG_INFO(0, message)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609_fetched, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO(0, source)
	ZEND_ARG_INFO(0, key)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_destructured, 0, 0, 3)
	ZEND_ARG_INFO(1, a)
	ZEND_ARG_INFO(1, b)
	ZEND_ARG_ARRAY_INFO(0, source, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_matched, 0, 0, 2)
	ZEND_ARG_INFO(1, matches)
	ZEND_ARG_TYPE_INFO(0, subject, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_sorted, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_captured, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_assignstatic, 0, 0, 2)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_assignprotected, 0, 0, 2)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_assignprivate, 0, 0, 2)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_assigninternal, 0, 0, 2)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_sortinternal, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, x, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_sortprivate, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, x, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callsmethods, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callswithwrittenoperator, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callsfunction, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callsconstructor, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callswithundeclaredtype, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
	ZEND_ARG_ARRAY_INFO(0, list, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_passesproperties, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_passeselements, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_passesnamed, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_passeson, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_passestovalueparameter, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_inloop, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, list, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_blocklocal, 0, 0, 1)
	ZEND_ARG_INFO(0, flag)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callscallable, 0, 0, 1)
	ZEND_ARG_INFO(0, callback)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callscallablewithelement, 0, 0, 1)
	ZEND_ARG_INFO(0, callback)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callsobject, 0, 0, 2)
	ZEND_ARG_INFO(0, target)
	ZEND_ARG_INFO(0, method)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callsownmethodbyname, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, data, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callsstaticbyname, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callsmagic, 0, 0, 1)
	ZEND_ARG_INFO(0, target)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_callsreturningreference, 0, 0, 1)
	ZEND_ARG_INFO(0, target)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_bindsparameter, 0, 0, 1)
	ZEND_ARG_INFO(0, statement)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_bindsstatement, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, statement, SQLite3Stmt, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_closureparameter, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_optimizers, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_parentheses, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_values, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_scans, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609_zephir_init_static_properties_stub_issue609, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue609_method_entry) {
	PHP_ME(Stub_Issue609, assign, arginfo_stub_issue609_assign, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, append, arginfo_stub_issue609_append, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, path, arginfo_stub_issue609_path, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, increment, arginfo_stub_issue609_increment, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, addOne, arginfo_stub_issue609_addone, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, decrement, arginfo_stub_issue609_decrement, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, concat, arginfo_stub_issue609_concat, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, arithmetic, arginfo_stub_issue609_arithmetic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, bits, arginfo_stub_issue609_bits, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, read, arginfo_stub_issue609_read, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, isEmpty, arginfo_stub_issue609_isempty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, withDefault, arginfo_stub_issue609_withdefault, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, typed, arginfo_stub_issue609_typed, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, union, arginfo_stub_issue609_union, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, nullable, arginfo_stub_issue609_nullable, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, callableParameter, arginfo_stub_issue609_callableparameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, callableOptional, arginfo_stub_issue609_callableoptional, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, objectParameter, arginfo_stub_issue609_objectparameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, objectOptional, arginfo_stub_issue609_objectoptional, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, mixedParameter, arginfo_stub_issue609_mixedparameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, resourceParameter, arginfo_stub_issue609_resourceparameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, callsWithCallable, arginfo_stub_issue609_callswithcallable, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, hidden, arginfo_stub_issue609_hidden, ZEND_ACC_PRIVATE)
	PHP_ME(Stub_Issue609, variadic, arginfo_stub_issue609_variadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, swap, arginfo_stub_issue609_swap, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, same, arginfo_stub_issue609_same, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, unsetParameter, arginfo_stub_issue609_unsetparameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, loops, arginfo_stub_issue609_loops, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, range, arginfo_stub_issue609_range, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, caught, arginfo_stub_issue609_caught, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, fetched, arginfo_stub_issue609_fetched, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, destructured, arginfo_stub_issue609_destructured, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, matched, arginfo_stub_issue609_matched, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, sorted, arginfo_stub_issue609_sorted, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, captured, arginfo_stub_issue609_captured, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, assignStatic, arginfo_stub_issue609_assignstatic, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue609, assignProtected, arginfo_stub_issue609_assignprotected, ZEND_ACC_PROTECTED)
	PHP_ME(Stub_Issue609, assignPrivate, arginfo_stub_issue609_assignprivate, ZEND_ACC_PRIVATE)
	PHP_ME(Stub_Issue609, sortPrivate, arginfo_stub_issue609_sortprivate, ZEND_ACC_PRIVATE)
PHP_ME(Stub_Issue609, callsMethods, arginfo_stub_issue609_callsmethods, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609, callsWithWrittenOperator, arginfo_stub_issue609_callswithwrittenoperator, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609, callsFunction, arginfo_stub_issue609_callsfunction, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609, callsConstructor, arginfo_stub_issue609_callsconstructor, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, callsWithUndeclaredType, arginfo_stub_issue609_callswithundeclaredtype, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609, passesProperties, arginfo_stub_issue609_passesproperties, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609, passesElements, arginfo_stub_issue609_passeselements, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609, passesNamed, arginfo_stub_issue609_passesnamed, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, passesOn, arginfo_stub_issue609_passeson, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, passesToValueParameter, arginfo_stub_issue609_passestovalueparameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, inLoop, arginfo_stub_issue609_inloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, blockLocal, arginfo_stub_issue609_blocklocal, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, callsCallable, arginfo_stub_issue609_callscallable, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, callsCallableWithElement, arginfo_stub_issue609_callscallablewithelement, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, callsObject, arginfo_stub_issue609_callsobject, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, callsOwnMethodByName, arginfo_stub_issue609_callsownmethodbyname, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, callsStaticByName, arginfo_stub_issue609_callsstaticbyname, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, callsMagic, arginfo_stub_issue609_callsmagic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, callsReturningReference, arginfo_stub_issue609_callsreturningreference, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, bindsParameter, arginfo_stub_issue609_bindsparameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, bindsStatement, arginfo_stub_issue609_bindsstatement, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609, closureParameter, arginfo_stub_issue609_closureparameter, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609, optimizers, arginfo_stub_issue609_optimizers, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609, parentheses, arginfo_stub_issue609_parentheses, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, values, arginfo_stub_issue609_values, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609, scans, arginfo_stub_issue609_scans, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
