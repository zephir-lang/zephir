
extern zend_class_entry *stub_issue609lifetime_ce;

ZEPHIR_INIT_CLASS(Stub_Issue609Lifetime);

PHP_METHOD(Stub_Issue609Lifetime, assign);
PHP_METHOD(Stub_Issue609Lifetime, append);
PHP_METHOD(Stub_Issue609Lifetime, pair);
PHP_METHOD(Stub_Issue609Lifetime, three);
PHP_METHOD(Stub_Issue609Lifetime, same);
PHP_METHOD(Stub_Issue609Lifetime, counts);
PHP_METHOD(Stub_Issue609Lifetime, wrap);
PHP_METHOD(Stub_Issue609Lifetime, keep);
PHP_METHOD(Stub_Issue609Lifetime, copied);
PHP_METHOD(Stub_Issue609Lifetime, nestedElement);
PHP_METHOD(Stub_Issue609Lifetime, nestedNewElement);
PHP_METHOD(Stub_Issue609Lifetime, nestedProperty);
PHP_METHOD(Stub_Issue609Lifetime, nestedStatic);
PHP_METHOD(Stub_Issue609Lifetime, nestedSort);
PHP_METHOD(Stub_Issue609Lifetime, nestedBinding);
PHP_METHOD(Stub_Issue609Lifetime, nestedLoop);
PHP_METHOD(Stub_Issue609Lifetime, nestedOrder);
PHP_METHOD(Stub_Issue609Lifetime, logged);
PHP_METHOD(Stub_Issue609Lifetime, inLiteral);
PHP_METHOD(Stub_Issue609Lifetime, inUserFunctionArray);
PHP_METHOD(Stub_Issue609Lifetime, inNewObject);
PHP_METHOD(Stub_Issue609Lifetime, inClosure);
PHP_METHOD(Stub_Issue609Lifetime, inPassedClosure);
PHP_METHOD(Stub_Issue609Lifetime, inResult);
PHP_METHOD(Stub_Issue609Lifetime, inReceiver);
PHP_METHOD(Stub_Issue609Lifetime, inAssigned);
PHP_METHOD(Stub_Issue609Lifetime, inLaterArgument);
PHP_METHOD(Stub_Issue609Lifetime, inCondition);
PHP_METHOD(Stub_Issue609Lifetime, inSecondCondition);
PHP_METHOD(Stub_Issue609Lifetime, inLoopCondition);
PHP_METHOD(Stub_Issue609Lifetime, inSwitch);
PHP_METHOD(Stub_Issue609Lifetime, inTernary);
PHP_METHOD(Stub_Issue609Lifetime, inLoopSubject);
PHP_METHOD(Stub_Issue609Lifetime, inTry);
PHP_METHOD(Stub_Issue609Lifetime, throws);
PHP_METHOD(Stub_Issue609Lifetime, results);
PHP_METHOD(Stub_Issue609Lifetime, laterWrite);
PHP_METHOD(Stub_Issue609Lifetime, laterWriteOfInt);
PHP_METHOD(Stub_Issue609Lifetime, laterWriteOfArray);
PHP_METHOD(Stub_Issue609Lifetime, neverAssigned);
PHP_METHOD(Stub_Issue609Lifetime, neverAssignedThenLet);
PHP_METHOD(Stub_Issue609Lifetime, neverAssignedInBranch);
PHP_METHOD(Stub_Issue609Lifetime, neverAssignedRead);
PHP_METHOD(Stub_Issue609Lifetime, nullDefault);
PHP_METHOD(Stub_Issue609Lifetime, boolDefault);
PHP_METHOD(Stub_Issue609Lifetime, declaredReceiver);
PHP_METHOD(Stub_Issue609Lifetime, newReceiver);
PHP_METHOD(Stub_Issue609Lifetime, bindsAfterThrow);
PHP_METHOD(Stub_Issue609Lifetime, loopsAfterThrow);
PHP_METHOD(Stub_Issue609Lifetime, suspended);
PHP_METHOD(Stub_Issue609Lifetime, bindsProperty);
PHP_METHOD(Stub_Issue609Lifetime, newByName);
PHP_METHOD(Stub_Issue609Lifetime, passesProperties);
PHP_METHOD(Stub_Issue609Lifetime, passesWrongProperty);
PHP_METHOD(Stub_Issue609Lifetime, bindsLocal);
PHP_METHOD(Stub_Issue609Lifetime, bindsTyped);
PHP_METHOD(Stub_Issue609Lifetime, loopsProperties);
PHP_METHOD(Stub_Issue609Lifetime, concatenates);
PHP_METHOD(Stub_Issue609Lifetime, adds);
PHP_METHOD(Stub_Issue609Lifetime, integers);
PHP_METHOD(Stub_Issue609Lifetime, lists);
PHP_METHOD(Stub_Issue609Lifetime, callables);
PHP_METHOD(Stub_Issue609Lifetime, objects);
PHP_METHOD(Stub_Issue609Lifetime, classes);
PHP_METHOD(Stub_Issue609Lifetime, character);
PHP_METHOD(Stub_Issue609Lifetime, characters);
PHP_METHOD(Stub_Issue609Lifetime, union);
PHP_METHOD(Stub_Issue609Lifetime, unionWithClass);
PHP_METHOD(Stub_Issue609Lifetime, prepared);
PHP_METHOD(Stub_Issue609Lifetime, replaced);
PHP_METHOD(Stub_Issue609Lifetime, nextKey);
PHP_METHOD(Stub_Issue609Lifetime, offsetOfInner);
PHP_METHOD(Stub_Issue609Lifetime, offsetsOfInner);
PHP_METHOD(Stub_Issue609Lifetime, offsetOfInnerBound);
PHP_METHOD(Stub_Issue609Lifetime, offsetOfInnerLoop);
PHP_METHOD(Stub_Issue609Lifetime, offsetOfHeld);
PHP_METHOD(Stub_Issue609Lifetime, offsetOfElement);
PHP_METHOD(Stub_Issue609Lifetime, offsetOfProperty);
PHP_METHOD(Stub_Issue609Lifetime, offsetOfShared);
PHP_METHOD(Stub_Issue609Lifetime, offsetsInOrder);
PHP_METHOD(Stub_Issue609Lifetime, itself);
PHP_METHOD(Stub_Issue609Lifetime, offsetReadLate);
PHP_METHOD(Stub_Issue609Lifetime, offsetsOfTypes);
PHP_METHOD(Stub_Issue609Lifetime, keyInCompound);
PHP_METHOD(Stub_Issue609Lifetime, keyInCompoundShared);
PHP_METHOD(Stub_Issue609Lifetime, keyInLocal);
PHP_METHOD(Stub_Issue609Lifetime, keyInLocalAppend);
PHP_METHOD(Stub_Issue609Lifetime, keyInBinding);
PHP_METHOD(Stub_Issue609Lifetime, keyInUnset);
PHP_METHOD(Stub_Issue609Lifetime, keyInUnsetShared);
PHP_METHOD(Stub_Issue609Lifetime, offsetInUnsetProperty);
PHP_METHOD(Stub_Issue609Lifetime, replacedByObject);
PHP_METHOD(Stub_Issue609Lifetime, swap);
PHP_METHOD(Stub_Issue609Lifetime, swapList);
PHP_METHOD(Stub_Issue609Lifetime, borrowedByConcat);
PHP_METHOD(Stub_Issue609Lifetime, borrowedByComparison);
PHP_METHOD(Stub_Issue609Lifetime, borrowedBySwitch);
PHP_METHOD(Stub_Issue609Lifetime, borrowedByOffset);
PHP_METHOD(Stub_Issue609Lifetime, borrowedByIsset);
PHP_METHOD(Stub_Issue609Lifetime, borrowedByFunction);
PHP_METHOD(Stub_Issue609Lifetime, borrowedByConstructor);
PHP_METHOD(Stub_Issue609Lifetime, filled);
PHP_METHOD(Stub_Issue609Lifetime, borrowedByLocal);
PHP_METHOD(Stub_Issue609Lifetime, borrowedPropertyByLocal);
PHP_METHOD(Stub_Issue609Lifetime, borrowedFromLiteral);
PHP_METHOD(Stub_Issue609Lifetime, borrowedFromBinding);
PHP_METHOD(Stub_Issue609Lifetime, borrowedFromCast);
PHP_METHOD(Stub_Issue609Lifetime, borrowedFromParameter);
PHP_METHOD(Stub_Issue609Lifetime, borrowedWhileUsed);
PHP_METHOD(Stub_Issue609Lifetime, parameterWhileUsed);
PHP_METHOD(Stub_Issue609Lifetime, castWhileUsed);
PHP_METHOD(Stub_Issue609Lifetime, boundWhileUsed);
PHP_METHOD(Stub_Issue609Lifetime, unsetWhileUsed);
PHP_METHOD(Stub_Issue609Lifetime, referenced);
PHP_METHOD(Stub_Issue609Lifetime, callsBack);
PHP_METHOD(Stub_Issue609Lifetime, callsBackByReference);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_assign, 0, 0, 2)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_append, 0, 0, 2)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_pair, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_three, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_same, 0, 0, 1)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_counts, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, x, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_wrap, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_keep, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_copied, 0, 0, 1)
	ZEND_ARG_INFO(0, list)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_nestedelement, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_nestednewelement, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_nestedproperty, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_nestedstatic, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_nestedsort, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_nestedbinding, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_nestedloop, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_nestedorder, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_logged, 0, 0, 1)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_inliteral, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_inuserfunctionarray, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_innewobject, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_inclosure, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_inpassedclosure, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_inresult, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_inreceiver, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_inassigned, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_inlaterargument, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_incondition, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_insecondcondition, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_inloopcondition, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_inswitch, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_internary, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_inloopsubject, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_intry, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_throws, 0, 0, 1)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_results, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_laterwrite, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_laterwriteofint, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_laterwriteofarray, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, a, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_neverassigned, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_neverassignedthenlet, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_neverassignedinbranch, 0, 0, 1)
	ZEND_ARG_INFO(0, first)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_neverassignedread, 0, 0, 1)
	ZEND_ARG_INFO(0, first)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_nulldefault, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, x, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_booldefault, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, x, "false")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_declaredreceiver, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, other, Stub\\Issue609Lifetime, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_newreceiver, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_bindsafterthrow, 0, 0, 1)
	ZEND_ARG_INFO(1, thrower)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_loopsafterthrow, 0, 0, 1)
	ZEND_ARG_INFO(1, thrower)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_suspended, 0, 0, 1)
	ZEND_ARG_INFO(0, other)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_bindsproperty, 0, 0, 2)
	ZEND_ARG_INFO(0, other)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_newbyname, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_passesproperties, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_passeswrongproperty, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_bindslocal, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_bindstyped, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_loopsproperties, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_concatenates, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_adds, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_integers, 0, 0, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(1, x, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_lists, 0, 0, 1)
	ZEND_ARG_INFO(0, first)
	ZEND_ARG_VARIADIC_TYPE_INFO(1, x, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_callables, 0, 0, 0)
	ZEND_ARG_VARIADIC_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_objects, 0, 0, 0)
	ZEND_ARG_VARIADIC_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_classes, 0, 0, 0)
	ZEND_ARG_VARIADIC_OBJ_INFO(1, x, ArrayObject, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_character, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(1, x, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_characters, 0, 0, 0)
	ZEND_ARG_VARIADIC_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_union, 0, 0, 0)
	ZEND_ARG_TYPE_MASK(1, x, MAY_BE_LONG|MAY_BE_STRING|_ZEND_IS_VARIADIC_BIT, NULL)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_unionwithclass, 0, 0, 0)
	ZEND_ARG_OBJ_TYPE_MASK(1, x, ArrayObject, MAY_BE_LONG|_ZEND_IS_VARIADIC_BIT, NULL)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_prepared, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_replaced, 0, 0, 1)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_nextkey, 0, 0, 1)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetofinner, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetsofinner, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetofinnerbound, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetofinnerloop, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetofheld, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetofelement, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetofproperty, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetofshared, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetsinorder, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_itself, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetreadlate, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetsoftypes, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, b, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_keyincompound, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_keyincompoundshared, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_keyinlocal, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_keyinlocalappend, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_keyinbinding, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_keyinunset, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_keyinunsetshared, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_offsetinunsetproperty, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_replacedbyobject, 0, 0, 1)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_swap, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_swaplist, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedbyconcat, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedbycomparison, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedbyswitch, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedbyoffset, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedbyisset, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedbyfunction, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedbyconstructor, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_filled, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, holder, Stub\\Issue609Holder, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedbylocal, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedpropertybylocal, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedfromliteral, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedfrombinding, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedfromcast, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedfromparameter, 0, 0, 2)
	ZEND_ARG_ARRAY_INFO(0, a, 0)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_borrowedwhileused, 0, 0, 2)
	ZEND_ARG_INFO(0, fill)
	ZEND_ARG_TYPE_INFO(0, how, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_parameterwhileused, 0, 0, 2)
	ZEND_ARG_ARRAY_INFO(0, a, 0)
	ZEND_ARG_TYPE_INFO(0, how, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_castwhileused, 0, 0, 1)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_boundwhileused, 0, 0, 1)
	ZEND_ARG_INFO(0, fill)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_unsetwhileused, 0, 0, 1)
	ZEND_ARG_INFO(0, fill)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_referenced, 0, 1, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_callsback, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_callsbackbyreference, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609lifetime_zephir_init_static_properties_stub_issue609lifetime, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue609lifetime_method_entry) {
	PHP_ME(Stub_Issue609Lifetime, assign, arginfo_stub_issue609lifetime_assign, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, append, arginfo_stub_issue609lifetime_append, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, pair, arginfo_stub_issue609lifetime_pair, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, three, arginfo_stub_issue609lifetime_three, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, same, arginfo_stub_issue609lifetime_same, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, counts, arginfo_stub_issue609lifetime_counts, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, wrap, arginfo_stub_issue609lifetime_wrap, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, keep, arginfo_stub_issue609lifetime_keep, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, copied, arginfo_stub_issue609lifetime_copied, ZEND_ACC_PRIVATE)
PHP_ME(Stub_Issue609Lifetime, nestedElement, arginfo_stub_issue609lifetime_nestedelement, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, nestedNewElement, arginfo_stub_issue609lifetime_nestednewelement, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, nestedProperty, arginfo_stub_issue609lifetime_nestedproperty, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, nestedStatic, arginfo_stub_issue609lifetime_nestedstatic, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, nestedSort, arginfo_stub_issue609lifetime_nestedsort, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, nestedBinding, arginfo_stub_issue609lifetime_nestedbinding, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, nestedLoop, arginfo_stub_issue609lifetime_nestedloop, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, nestedOrder, arginfo_stub_issue609lifetime_nestedorder, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, logged, arginfo_stub_issue609lifetime_logged, ZEND_ACC_PRIVATE)
PHP_ME(Stub_Issue609Lifetime, inLiteral, arginfo_stub_issue609lifetime_inliteral, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inUserFunctionArray, arginfo_stub_issue609lifetime_inuserfunctionarray, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inNewObject, arginfo_stub_issue609lifetime_innewobject, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inClosure, arginfo_stub_issue609lifetime_inclosure, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inPassedClosure, arginfo_stub_issue609lifetime_inpassedclosure, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inResult, arginfo_stub_issue609lifetime_inresult, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inReceiver, arginfo_stub_issue609lifetime_inreceiver, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inAssigned, arginfo_stub_issue609lifetime_inassigned, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inLaterArgument, arginfo_stub_issue609lifetime_inlaterargument, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inCondition, arginfo_stub_issue609lifetime_incondition, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inSecondCondition, arginfo_stub_issue609lifetime_insecondcondition, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inLoopCondition, arginfo_stub_issue609lifetime_inloopcondition, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inSwitch, arginfo_stub_issue609lifetime_inswitch, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inTernary, arginfo_stub_issue609lifetime_internary, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inLoopSubject, arginfo_stub_issue609lifetime_inloopsubject, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, inTry, arginfo_stub_issue609lifetime_intry, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, throws, arginfo_stub_issue609lifetime_throws, ZEND_ACC_PRIVATE)
PHP_ME(Stub_Issue609Lifetime, results, arginfo_stub_issue609lifetime_results, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, laterWrite, arginfo_stub_issue609lifetime_laterwrite, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, laterWriteOfInt, arginfo_stub_issue609lifetime_laterwriteofint, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, laterWriteOfArray, arginfo_stub_issue609lifetime_laterwriteofarray, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, neverAssigned, arginfo_stub_issue609lifetime_neverassigned, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, neverAssignedThenLet, arginfo_stub_issue609lifetime_neverassignedthenlet, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, neverAssignedInBranch, arginfo_stub_issue609lifetime_neverassignedinbranch, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, neverAssignedRead, arginfo_stub_issue609lifetime_neverassignedread, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, nullDefault, arginfo_stub_issue609lifetime_nulldefault, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, boolDefault, arginfo_stub_issue609lifetime_booldefault, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, declaredReceiver, arginfo_stub_issue609lifetime_declaredreceiver, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, newReceiver, arginfo_stub_issue609lifetime_newreceiver, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, bindsAfterThrow, arginfo_stub_issue609lifetime_bindsafterthrow, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, loopsAfterThrow, arginfo_stub_issue609lifetime_loopsafterthrow, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, suspended, arginfo_stub_issue609lifetime_suspended, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, bindsProperty, arginfo_stub_issue609lifetime_bindsproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, newByName, arginfo_stub_issue609lifetime_newbyname, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, passesProperties, arginfo_stub_issue609lifetime_passesproperties, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, passesWrongProperty, arginfo_stub_issue609lifetime_passeswrongproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, bindsLocal, arginfo_stub_issue609lifetime_bindslocal, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, bindsTyped, arginfo_stub_issue609lifetime_bindstyped, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, loopsProperties, arginfo_stub_issue609lifetime_loopsproperties, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, concatenates, arginfo_stub_issue609lifetime_concatenates, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, adds, arginfo_stub_issue609lifetime_adds, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, integers, arginfo_stub_issue609lifetime_integers, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, lists, arginfo_stub_issue609lifetime_lists, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, callables, arginfo_stub_issue609lifetime_callables, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, objects, arginfo_stub_issue609lifetime_objects, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, classes, arginfo_stub_issue609lifetime_classes, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, character, arginfo_stub_issue609lifetime_character, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, characters, arginfo_stub_issue609lifetime_characters, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, union, arginfo_stub_issue609lifetime_union, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, unionWithClass, arginfo_stub_issue609lifetime_unionwithclass, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, prepared, arginfo_stub_issue609lifetime_prepared, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, replaced, arginfo_stub_issue609lifetime_replaced, ZEND_ACC_PRIVATE)
	PHP_ME(Stub_Issue609Lifetime, nextKey, arginfo_stub_issue609lifetime_nextkey, ZEND_ACC_PRIVATE)
PHP_ME(Stub_Issue609Lifetime, offsetOfInner, arginfo_stub_issue609lifetime_offsetofinner, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, offsetsOfInner, arginfo_stub_issue609lifetime_offsetsofinner, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, offsetOfInnerBound, arginfo_stub_issue609lifetime_offsetofinnerbound, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, offsetOfInnerLoop, arginfo_stub_issue609lifetime_offsetofinnerloop, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, offsetOfHeld, arginfo_stub_issue609lifetime_offsetofheld, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, offsetOfElement, arginfo_stub_issue609lifetime_offsetofelement, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, offsetOfProperty, arginfo_stub_issue609lifetime_offsetofproperty, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, offsetOfShared, arginfo_stub_issue609lifetime_offsetofshared, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, offsetsInOrder, arginfo_stub_issue609lifetime_offsetsinorder, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, itself, arginfo_stub_issue609lifetime_itself, ZEND_ACC_PRIVATE)
PHP_ME(Stub_Issue609Lifetime, offsetReadLate, arginfo_stub_issue609lifetime_offsetreadlate, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, offsetsOfTypes, arginfo_stub_issue609lifetime_offsetsoftypes, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, keyInCompound, arginfo_stub_issue609lifetime_keyincompound, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, keyInCompoundShared, arginfo_stub_issue609lifetime_keyincompoundshared, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, keyInLocal, arginfo_stub_issue609lifetime_keyinlocal, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, keyInLocalAppend, arginfo_stub_issue609lifetime_keyinlocalappend, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, keyInBinding, arginfo_stub_issue609lifetime_keyinbinding, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, keyInUnset, arginfo_stub_issue609lifetime_keyinunset, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, keyInUnsetShared, arginfo_stub_issue609lifetime_keyinunsetshared, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, offsetInUnsetProperty, arginfo_stub_issue609lifetime_offsetinunsetproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, replacedByObject, arginfo_stub_issue609lifetime_replacedbyobject, ZEND_ACC_PRIVATE)
	PHP_ME(Stub_Issue609Lifetime, swap, arginfo_stub_issue609lifetime_swap, ZEND_ACC_PRIVATE)
	PHP_ME(Stub_Issue609Lifetime, swapList, arginfo_stub_issue609lifetime_swaplist, ZEND_ACC_PRIVATE)
PHP_ME(Stub_Issue609Lifetime, borrowedByConcat, arginfo_stub_issue609lifetime_borrowedbyconcat, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, borrowedByComparison, arginfo_stub_issue609lifetime_borrowedbycomparison, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, borrowedBySwitch, arginfo_stub_issue609lifetime_borrowedbyswitch, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, borrowedByOffset, arginfo_stub_issue609lifetime_borrowedbyoffset, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, borrowedByIsset, arginfo_stub_issue609lifetime_borrowedbyisset, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, borrowedByFunction, arginfo_stub_issue609lifetime_borrowedbyfunction, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, borrowedByConstructor, arginfo_stub_issue609lifetime_borrowedbyconstructor, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, filled, arginfo_stub_issue609lifetime_filled, ZEND_ACC_PRIVATE)
PHP_ME(Stub_Issue609Lifetime, borrowedByLocal, arginfo_stub_issue609lifetime_borrowedbylocal, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, borrowedPropertyByLocal, arginfo_stub_issue609lifetime_borrowedpropertybylocal, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, borrowedFromLiteral, arginfo_stub_issue609lifetime_borrowedfromliteral, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, borrowedFromBinding, arginfo_stub_issue609lifetime_borrowedfrombinding, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, borrowedFromCast, arginfo_stub_issue609lifetime_borrowedfromcast, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, borrowedFromParameter, arginfo_stub_issue609lifetime_borrowedfromparameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, borrowedWhileUsed, arginfo_stub_issue609lifetime_borrowedwhileused, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, parameterWhileUsed, arginfo_stub_issue609lifetime_parameterwhileused, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, castWhileUsed, arginfo_stub_issue609lifetime_castwhileused, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, boundWhileUsed, arginfo_stub_issue609lifetime_boundwhileused, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Lifetime, unsetWhileUsed, arginfo_stub_issue609lifetime_unsetwhileused, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, referenced, arginfo_stub_issue609lifetime_referenced, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, callsBack, arginfo_stub_issue609lifetime_callsback, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Lifetime, callsBackByReference, arginfo_stub_issue609lifetime_callsbackbyreference, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
