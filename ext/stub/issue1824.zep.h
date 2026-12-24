
extern zend_class_entry *stub_issue1824_ce;

ZEPHIR_INIT_CLASS(Stub_Issue1824);

PHP_METHOD(Stub_Issue1824, offset);
PHP_METHOD(Stub_Issue1824, offsetVariable);
PHP_METHOD(Stub_Issue1824, nestedOffset);
PHP_METHOD(Stub_Issue1824, deepOffset);
PHP_METHOD(Stub_Issue1824, parenthesized);
PHP_METHOD(Stub_Issue1824, property);
PHP_METHOD(Stub_Issue1824, propertyChain);
PHP_METHOD(Stub_Issue1824, dynamicProperty);
PHP_METHOD(Stub_Issue1824, staticProperty);
PHP_METHOD(Stub_Issue1824, staticPropertyOffset);
PHP_METHOD(Stub_Issue1824, undefinedStaticProperty);
PHP_METHOD(Stub_Issue1824, undefinedStaticPropertyOffset);
PHP_METHOD(Stub_Issue1824, constantOffset);
PHP_METHOD(Stub_Issue1824, nestedConstantOffset);
PHP_METHOD(Stub_Issue1824, literalOffset);
PHP_METHOD(Stub_Issue1824, stringLiteralOffset);
PHP_METHOD(Stub_Issue1824, callResult);
PHP_METHOD(Stub_Issue1824, callResultOffset);
PHP_METHOD(Stub_Issue1824, chain);
PHP_METHOD(Stub_Issue1824, lazy);
PHP_METHOD(Stub_Issue1824, callInIndex);
PHP_METHOD(Stub_Issue1824, undefinedIndex);
PHP_METHOD(Stub_Issue1824, twoArguments);
PHP_METHOD(Stub_Issue1824, operands);
PHP_METHOD(Stub_Issue1824, concatOnBothSides);
PHP_METHOD(Stub_Issue1824, concatOnTheRight);
PHP_METHOD(Stub_Issue1824, beforeTernary);
PHP_METHOD(Stub_Issue1824, rightOfOr);
PHP_METHOD(Stub_Issue1824, leftOfOr);
PHP_METHOD(Stub_Issue1824, negated);
PHP_METHOD(Stub_Issue1824, beforeShortTernary);
PHP_METHOD(Stub_Issue1824, loopSource);
PHP_METHOD(Stub_Issue1824, loopSourceWithKeys);
PHP_METHOD(Stub_Issue1824, condition);
PHP_METHOD(Stub_Issue1824, conditionWithAnd);
PHP_METHOD(Stub_Issue1824, elseIfCondition);
PHP_METHOD(Stub_Issue1824, whileCondition);
PHP_METHOD(Stub_Issue1824, likelyCondition);
PHP_METHOD(Stub_Issue1824, switchSubject);
PHP_METHOD(Stub_Issue1824, ownOffset);
PHP_METHOD(Stub_Issue1824, ownDefault);
PHP_METHOD(Stub_Issue1824, keptWhenTheRightThrows);
PHP_METHOD(Stub_Issue1824, arrayLiteral);
PHP_METHOD(Stub_Issue1824, assignedToInt);
PHP_METHOD(Stub_Issue1824, castToString);
PHP_METHOD(Stub_Issue1824, assignedToArray);
PHP_METHOD(Stub_Issue1824, assignedToBool);
PHP_METHOD(Stub_Issue1824, assignedToDouble);
PHP_METHOD(Stub_Issue1824, stringOffset);
PHP_METHOD(Stub_Issue1824, nativeTypes);
PHP_METHOD(Stub_Issue1824, unassignedVariable);
PHP_METHOD(Stub_Issue1824, unassignedVariableOffset);
PHP_METHOD(Stub_Issue1824, nullableString);
PHP_METHOD(Stub_Issue1824, inClosure);
PHP_METHOD(Stub_Issue1824, callOnResult);
PHP_METHOD(Stub_Issue1824, thrown);
PHP_METHOD(Stub_Issue1824, ownProperty);
PHP_METHOD(Stub_Issue1824, undefinedOwnProperty);
PHP_METHOD(Stub_Issue1824, propertyDefault);
PHP_METHOD(Stub_Issue1824, superglobalOffset);
PHP_METHOD(Stub_Issue1824, nestedSuperglobalOffset);
PHP_METHOD(Stub_Issue1824, yielded);
PHP_METHOD(Stub_Issue1824, echoed);
PHP_METHOD(Stub_Issue1824, writtenToOffsets);
PHP_METHOD(Stub_Issue1824, resultIsACopy);
PHP_METHOD(Stub_Issue1824, repeated);
PHP_METHOD(Stub_Issue1824, maybeAnInt);
PHP_METHOD(Stub_Issue1824, maybeADouble);
PHP_METHOD(Stub_Issue1824, maybeABool);
PHP_METHOD(Stub_Issue1824, maybeAssignedInALoop);
void zep_Stub_Issue1824_zephir_gen_step_yielded(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_offset, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_offsetvariable, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_nestedoffset, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_deepoffset, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_parenthesized, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_property, 0, 0, 2)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_propertychain, 0, 0, 2)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_dynamicproperty, 0, 0, 3)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, n)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_staticproperty, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_staticpropertyoffset, 0, 0, 2)
	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_undefinedstaticproperty, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_undefinedstaticpropertyoffset, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_constantoffset, 0, 0, 2)
	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_nestedconstantoffset, 0, 0, 2)
	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_literaloffset, 0, 0, 2)
	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_stringliteraloffset, 0, 0, 2)
	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_callresult, 0, 0, 2)
	ZEND_ARG_INFO(0, f)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_callresultoffset, 0, 0, 2)
	ZEND_ARG_INFO(0, f)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_chain, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_lazy, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_callinindex, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_undefinedindex, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_twoarguments, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_operands, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_concatonbothsides, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_concatontheright, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_beforeternary, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_rightofor, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_leftofor, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_negated, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_beforeshortternary, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_loopsource, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_loopsourcewithkeys, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_condition, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_conditionwithand, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_elseifcondition, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_whilecondition, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_likelycondition, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_switchsubject, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_ownoffset, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_owndefault, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_keptwhentherightthrows, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_arrayliteral, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824_assignedtoint, 0, 1, IS_LONG, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824_casttostring, 0, 1, IS_STRING, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824_assignedtoarray, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824_assignedtobool, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue1824_assignedtodouble, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_stringoffset, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_nativetypes, 0, 0, 4)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, f, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_unassignedvariable, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_unassignedvariableoffset, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_nullablestring, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, s, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_inclosure, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_callonresult, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_thrown, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_ownproperty, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_undefinedownproperty, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_propertydefault, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_superglobaloffset, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_nestedsuperglobaloffset, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_yielded, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_echoed, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_writtentooffsets, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_resultisacopy, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_repeated, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_maybeanint, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, c, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_maybeadouble, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, c, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_maybeabool, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, c, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_maybeassignedinaloop, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, c, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_zephir_gen_step_yielded, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824_zephir_init_static_properties_stub_issue1824, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue1824_method_entry) {
	PHP_ME(Stub_Issue1824, offset, arginfo_stub_issue1824_offset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, offsetVariable, arginfo_stub_issue1824_offsetvariable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, nestedOffset, arginfo_stub_issue1824_nestedoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, deepOffset, arginfo_stub_issue1824_deepoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, parenthesized, arginfo_stub_issue1824_parenthesized, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, property, arginfo_stub_issue1824_property, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, propertyChain, arginfo_stub_issue1824_propertychain, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, dynamicProperty, arginfo_stub_issue1824_dynamicproperty, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, staticProperty, arginfo_stub_issue1824_staticproperty, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, staticPropertyOffset, arginfo_stub_issue1824_staticpropertyoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, undefinedStaticProperty, arginfo_stub_issue1824_undefinedstaticproperty, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, undefinedStaticPropertyOffset, arginfo_stub_issue1824_undefinedstaticpropertyoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, constantOffset, arginfo_stub_issue1824_constantoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, nestedConstantOffset, arginfo_stub_issue1824_nestedconstantoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, literalOffset, arginfo_stub_issue1824_literaloffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, stringLiteralOffset, arginfo_stub_issue1824_stringliteraloffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, callResult, arginfo_stub_issue1824_callresult, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, callResultOffset, arginfo_stub_issue1824_callresultoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, chain, arginfo_stub_issue1824_chain, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, lazy, arginfo_stub_issue1824_lazy, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, callInIndex, arginfo_stub_issue1824_callinindex, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, undefinedIndex, arginfo_stub_issue1824_undefinedindex, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, twoArguments, arginfo_stub_issue1824_twoarguments, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, operands, arginfo_stub_issue1824_operands, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, concatOnBothSides, arginfo_stub_issue1824_concatonbothsides, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, concatOnTheRight, arginfo_stub_issue1824_concatontheright, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, beforeTernary, arginfo_stub_issue1824_beforeternary, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, rightOfOr, arginfo_stub_issue1824_rightofor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, leftOfOr, arginfo_stub_issue1824_leftofor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, negated, arginfo_stub_issue1824_negated, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, beforeShortTernary, arginfo_stub_issue1824_beforeshortternary, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, loopSource, arginfo_stub_issue1824_loopsource, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, loopSourceWithKeys, arginfo_stub_issue1824_loopsourcewithkeys, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, condition, arginfo_stub_issue1824_condition, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, conditionWithAnd, arginfo_stub_issue1824_conditionwithand, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, elseIfCondition, arginfo_stub_issue1824_elseifcondition, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, whileCondition, arginfo_stub_issue1824_whilecondition, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, likelyCondition, arginfo_stub_issue1824_likelycondition, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, switchSubject, arginfo_stub_issue1824_switchsubject, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, ownOffset, arginfo_stub_issue1824_ownoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, ownDefault, arginfo_stub_issue1824_owndefault, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, keptWhenTheRightThrows, arginfo_stub_issue1824_keptwhentherightthrows, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, arrayLiteral, arginfo_stub_issue1824_arrayliteral, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, assignedToInt, arginfo_stub_issue1824_assignedtoint, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, castToString, arginfo_stub_issue1824_casttostring, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, assignedToArray, arginfo_stub_issue1824_assignedtoarray, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, assignedToBool, arginfo_stub_issue1824_assignedtobool, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, assignedToDouble, arginfo_stub_issue1824_assignedtodouble, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, stringOffset, arginfo_stub_issue1824_stringoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, nativeTypes, arginfo_stub_issue1824_nativetypes, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue1824, unassignedVariable, arginfo_stub_issue1824_unassignedvariable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue1824, unassignedVariableOffset, arginfo_stub_issue1824_unassignedvariableoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, nullableString, arginfo_stub_issue1824_nullablestring, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, inClosure, arginfo_stub_issue1824_inclosure, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, callOnResult, arginfo_stub_issue1824_callonresult, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, thrown, arginfo_stub_issue1824_thrown, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, ownProperty, arginfo_stub_issue1824_ownproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1824, undefinedOwnProperty, arginfo_stub_issue1824_undefinedownproperty, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue1824, propertyDefault, arginfo_stub_issue1824_propertydefault, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1824, superglobalOffset, arginfo_stub_issue1824_superglobaloffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, nestedSuperglobalOffset, arginfo_stub_issue1824_nestedsuperglobaloffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, yielded, arginfo_stub_issue1824_yielded, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, echoed, arginfo_stub_issue1824_echoed, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, writtenToOffsets, arginfo_stub_issue1824_writtentooffsets, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, resultIsACopy, arginfo_stub_issue1824_resultisacopy, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, repeated, arginfo_stub_issue1824_repeated, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, maybeAnInt, arginfo_stub_issue1824_maybeanint, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, maybeADouble, arginfo_stub_issue1824_maybeadouble, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, maybeABool, arginfo_stub_issue1824_maybeabool, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824, maybeAssignedInALoop, arginfo_stub_issue1824_maybeassignedinaloop, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_FE_END
};
