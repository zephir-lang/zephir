
extern zend_class_entry *stub_issue609return_ce;

ZEPHIR_INIT_CLASS(Stub_Issue609Return);

PHP_METHOD(Stub_Issue609Return, nothing);
PHP_METHOD(Stub_Issue609Return, returnsNothing);
PHP_METHOD(Stub_Issue609Return, literal);
PHP_METHOD(Stub_Issue609Return, itself);
PHP_METHOD(Stub_Issue609Return, created);
PHP_METHOD(Stub_Issue609Return, property);
PHP_METHOD(Stub_Issue609Return, undefined);
PHP_METHOD(Stub_Issue609Return, local);
PHP_METHOD(Stub_Issue609Return, nativeLocal);
PHP_METHOD(Stub_Issue609Return, plainResult);
PHP_METHOD(Stub_Issue609Return, returnedReference);
PHP_METHOD(Stub_Issue609Return, plain);
PHP_METHOD(Stub_Issue609Return, element);
PHP_METHOD(Stub_Issue609Return, overloaded);
PHP_METHOD(Stub_Issue609Return, ternary);
PHP_METHOD(Stub_Issue609Return, parentheses);
PHP_METHOD(Stub_Issue609Return, staticProperty);
PHP_METHOD(Stub_Issue609Return, parameter);
PHP_METHOD(Stub_Issue609Return, typedReturn);
PHP_METHOD(Stub_Issue609Return, throws);
PHP_METHOD(Stub_Issue609Return, inBranch);
PHP_METHOD(Stub_Issue609Return, closure);
PHP_METHOD(Stub_Issue609Return, byValue);
PHP_METHOD(Stub_Issue609Return, takes);
PHP_METHOD(Stub_Issue609Return, takePlain);
PHP_METHOD(Stub_Issue609Return, takeForElements);
PHP_METHOD(Stub_Issue609Return, takeForProperty);
PHP_METHOD(Stub_Issue609Return, takeStatic);
PHP_METHOD(Stub_Issue609Return, takeForStaticProperty);
PHP_METHOD(Stub_Issue609Return, takeDynamic);
PHP_METHOD(Stub_Issue609Return, takeCallable);
PHP_METHOD(Stub_Issue609Return, takeInvoke);
PHP_METHOD(Stub_Issue609Return, loops);
PHP_METHOD(Stub_Issue609Return, loopsOwn);
PHP_METHOD(Stub_Issue609Return, items);
PHP_METHOD(Stub_Issue609Return, takeNested);
PHP_METHOD(Stub_Issue609Return, setsAndReturns);
PHP_METHOD(Stub_Issue609Return, fromFunction);
PHP_METHOD(Stub_Issue609Return, __get);
PHP_METHOD(Stub_Issue609Return, offsetGet);
PHP_METHOD(Stub_Issue609Return, offsetSet);
PHP_METHOD(Stub_Issue609Return, offsetExists);
PHP_METHOD(Stub_Issue609Return, offsetUnset);
PHP_METHOD(Stub_Issue609Return, typedProperty);
PHP_METHOD(Stub_Issue609Return, writesTypedProperty);
PHP_METHOD(Stub_Issue609Return, assignsTypedProperty);
PHP_METHOD(Stub_Issue609Return, survivesNesting);
PHP_METHOD(Stub_Issue609Return, passes);
PHP_METHOD(Stub_Issue609Return, passesReference);
PHP_METHOD(Stub_Issue609Return, passesPlain);
PHP_METHOD(Stub_Issue609Return, passesNested);
PHP_METHOD(Stub_Issue609Return, passesToStatic);
PHP_METHOD(Stub_Issue609Return, passesCallable);
PHP_METHOD(Stub_Issue609Return, passesToFunctions);
PHP_METHOD(Stub_Issue609Return, passesPlainToFunction);
PHP_METHOD(Stub_Issue609Return, passesWhereAValueIsTaken);
PHP_METHOD(Stub_Issue609Return, passesToTrait);
PHP_METHOD(Stub_Issue609Return, writes);
PHP_METHOD(Stub_Issue609Return, writesStatic);
PHP_METHOD(Stub_Issue609Return, fromTrait);
PHP_METHOD(Stub_Issue609Return, writesTraitValue);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_nothing, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_returnsnothing, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_literal, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_itself, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_created, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_property, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_undefined, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_local, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_nativelocal, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_plainresult, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_returnedreference, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_plain, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_element, 0, 1, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_overloaded, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_ternary, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_parentheses, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_staticproperty, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_parameter, 0, 1, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609return_typedreturn, 1, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_throws, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_inbranch, 0, 1, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_closure, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_byvalue, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_takes, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_takeplain, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_takeforelements, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_takeforproperty, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_takestatic, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_takeforstaticproperty, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_takedynamic, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, n, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_takecallable, 0, 0, 1)
	ZEND_ARG_INFO(0, f)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_takeinvoke, 0, 0, 1)
	ZEND_ARG_INFO(0, f)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_loops, 0, 0, 1)
	ZEND_ARG_INFO(0, f)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_loopsown, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_items, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_takenested, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_setsandreturns, 0, 1, 1)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_fromfunction, 0, 1, 1)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return___get, 0, 1, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609return_offsetget, 1, 1, IS_MIXED, 0)
	ZEND_ARG_INFO(0, offset)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609return_offsetset, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, offset)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609return_offsetexists, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, offset)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue609return_offsetunset, 0, 1, IS_VOID, 0)

	ZEND_ARG_INFO(0, offset)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_typedproperty, 0, 1, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_writestypedproperty, 0, 0, 2)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_assignstypedproperty, 0, 0, 2)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, f)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_survivesnesting, 0, 0, 1)
	ZEND_ARG_INFO(0, f)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_passes, 0, 1, 1)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_passesreference, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_passesplain, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_passesnested, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_passestostatic, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_passescallable, 0, 0, 1)
	ZEND_ARG_INFO(0, f)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_passestofunctions, 0, 0, 1)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_passesplaintofunction, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_passeswhereavalueistaken, 0, 0, 1)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_passestotrait, 0, 0, 1)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_writes, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_writesstatic, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_fromtrait, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609return_writestraitvalue, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue609return_method_entry) {
PHP_ME(Stub_Issue609Return, nothing, arginfo_stub_issue609return_nothing, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, returnsNothing, arginfo_stub_issue609return_returnsnothing, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, literal, arginfo_stub_issue609return_literal, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, itself, arginfo_stub_issue609return_itself, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, created, arginfo_stub_issue609return_created, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, property, arginfo_stub_issue609return_property, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, undefined, arginfo_stub_issue609return_undefined, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, local, arginfo_stub_issue609return_local, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, nativeLocal, arginfo_stub_issue609return_nativelocal, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, plainResult, arginfo_stub_issue609return_plainresult, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, returnedReference, arginfo_stub_issue609return_returnedreference, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, plain, arginfo_stub_issue609return_plain, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, element, arginfo_stub_issue609return_element, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, overloaded, arginfo_stub_issue609return_overloaded, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, ternary, arginfo_stub_issue609return_ternary, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, parentheses, arginfo_stub_issue609return_parentheses, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, staticProperty, arginfo_stub_issue609return_staticproperty, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue609Return, parameter, arginfo_stub_issue609return_parameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, typedReturn, arginfo_stub_issue609return_typedreturn, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, throws, arginfo_stub_issue609return_throws, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, inBranch, arginfo_stub_issue609return_inbranch, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, closure, arginfo_stub_issue609return_closure, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, byValue, arginfo_stub_issue609return_byvalue, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, takes, arginfo_stub_issue609return_takes, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, takePlain, arginfo_stub_issue609return_takeplain, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, takeForElements, arginfo_stub_issue609return_takeforelements, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, takeForProperty, arginfo_stub_issue609return_takeforproperty, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, takeStatic, arginfo_stub_issue609return_takestatic, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, takeForStaticProperty, arginfo_stub_issue609return_takeforstaticproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, takeDynamic, arginfo_stub_issue609return_takedynamic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, takeCallable, arginfo_stub_issue609return_takecallable, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, takeInvoke, arginfo_stub_issue609return_takeinvoke, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, loops, arginfo_stub_issue609return_loops, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, loopsOwn, arginfo_stub_issue609return_loopsown, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, items, arginfo_stub_issue609return_items, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, takeNested, arginfo_stub_issue609return_takenested, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, setsAndReturns, arginfo_stub_issue609return_setsandreturns, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, fromFunction, arginfo_stub_issue609return_fromfunction, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, __get, arginfo_stub_issue609return___get, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, offsetGet, arginfo_stub_issue609return_offsetget, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, offsetSet, arginfo_stub_issue609return_offsetset, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, offsetExists, arginfo_stub_issue609return_offsetexists, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, offsetUnset, arginfo_stub_issue609return_offsetunset, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, typedProperty, arginfo_stub_issue609return_typedproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, writesTypedProperty, arginfo_stub_issue609return_writestypedproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, assignsTypedProperty, arginfo_stub_issue609return_assignstypedproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, survivesNesting, arginfo_stub_issue609return_survivesnesting, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, passes, arginfo_stub_issue609return_passes, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, passesReference, arginfo_stub_issue609return_passesreference, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, passesPlain, arginfo_stub_issue609return_passesplain, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, passesNested, arginfo_stub_issue609return_passesnested, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, passesToStatic, arginfo_stub_issue609return_passestostatic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, passesCallable, arginfo_stub_issue609return_passescallable, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, passesToFunctions, arginfo_stub_issue609return_passestofunctions, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Return, passesPlainToFunction, arginfo_stub_issue609return_passesplaintofunction, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, passesWhereAValueIsTaken, arginfo_stub_issue609return_passeswhereavalueistaken, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, passesToTrait, arginfo_stub_issue609return_passestotrait, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, writes, arginfo_stub_issue609return_writes, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, writesStatic, arginfo_stub_issue609return_writesstatic, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue609Return, fromTrait, arginfo_stub_issue609return_fromtrait, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Return, writesTraitValue, arginfo_stub_issue609return_writestraitvalue, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
