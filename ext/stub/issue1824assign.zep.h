
extern zend_class_entry *stub_issue1824assign_ce;

ZEPHIR_INIT_CLASS(Stub_Issue1824Assign);

PHP_METHOD(Stub_Issue1824Assign, variable);
PHP_METHOD(Stub_Issue1824Assign, lazy);
PHP_METHOD(Stub_Issue1824Assign, unassignedVariable);
PHP_METHOD(Stub_Issue1824Assign, assignedFromAnOffset);
PHP_METHOD(Stub_Issue1824Assign, offset);
PHP_METHOD(Stub_Issue1824Assign, nestedOffset);
PHP_METHOD(Stub_Issue1824Assign, callInIndex);
PHP_METHOD(Stub_Issue1824Assign, expressionInIndex);
PHP_METHOD(Stub_Issue1824Assign, callsInIndexes);
PHP_METHOD(Stub_Issue1824Assign, property);
PHP_METHOD(Stub_Issue1824Assign, dynamicProperty);
PHP_METHOD(Stub_Issue1824Assign, quotedProperty);
PHP_METHOD(Stub_Issue1824Assign, propertyOffset);
PHP_METHOD(Stub_Issue1824Assign, propertyOfAProperty);
PHP_METHOD(Stub_Issue1824Assign, staticProperty);
PHP_METHOD(Stub_Issue1824Assign, staticPropertyOffset);
PHP_METHOD(Stub_Issue1824Assign, nativeTypes);
PHP_METHOD(Stub_Issue1824Assign, nullableString);
PHP_METHOD(Stub_Issue1824Assign, nullableArray);
PHP_METHOD(Stub_Issue1824Assign, arrayOffset);
PHP_METHOD(Stub_Issue1824Assign, itself);
PHP_METHOD(Stub_Issue1824Assign, keptWhenTheRightThrows);
PHP_METHOD(Stub_Issue1824Assign, grouped);
PHP_METHOD(Stub_Issue1824Assign, groupedByHand);
PHP_METHOD(Stub_Issue1824Assign, inBranches);
PHP_METHOD(Stub_Issue1824Assign, dynamicVariable);
PHP_METHOD(Stub_Issue1824Assign, quotedVariable);
PHP_METHOD(Stub_Issue1824Assign, several);
PHP_METHOD(Stub_Issue1824Assign, chain);
PHP_METHOD(Stub_Issue1824Assign, inClosure);
PHP_METHOD(Stub_Issue1824Assign, staticVariable);
PHP_METHOD(Stub_Issue1824Assign, superglobalOffset);
PHP_METHOD(Stub_Issue1824Assign, betweenYields);
PHP_METHOD(Stub_Issue1824Assign, ownProperties);
PHP_METHOD(Stub_Issue1824Assign, deepPropertyOffset);
PHP_METHOD(Stub_Issue1824Assign, repeated);
PHP_METHOD(Stub_Issue1824Assign, cost);
PHP_METHOD(Stub_Issue1824Assign, maybeAnInt);
void zep_Stub_Issue1824Assign_zephir_gen_step_betweenYields(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_variable, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_lazy, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_unassignedvariable, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_assignedfromanoffset, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, a, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_offset, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_nestedoffset, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_callinindex, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_expressioninindex, 0, 0, 3)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_callsinindexes, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_property, 0, 0, 2)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_dynamicproperty, 0, 0, 3)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, n)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_quotedproperty, 0, 0, 2)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_propertyoffset, 0, 0, 3)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_propertyofaproperty, 0, 0, 2)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_staticproperty, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_staticpropertyoffset, 0, 0, 2)
	ZEND_ARG_INFO(0, k)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_nativetypes, 0, 0, 4)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, f, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_nullablestring, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, s, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_nullablearray, 0, 0, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, a, IS_ARRAY, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_arrayoffset, 0, 0, 2)
	ZEND_ARG_ARRAY_INFO(0, a, 0)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_itself, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_keptwhentherightthrows, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_grouped, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, l, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_groupedbyhand, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, l, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_inbranches, 0, 0, 2)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_dynamicvariable, 0, 0, 2)
	ZEND_ARG_INFO(0, n)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_quotedvariable, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_several, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_chain, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_inclosure, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_staticvariable, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_superglobaloffset, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_betweenyields, 0, 0, 1)
	ZEND_ARG_INFO(0, a)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_ownproperties, 0, 0, 1)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_deeppropertyoffset, 0, 0, 2)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, b)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_repeated, 0, 0, 2)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_cost, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_maybeanint, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, c, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_zephir_gen_step_betweenyields, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824assign_zephir_init_static_properties_stub_issue1824assign, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue1824assign_method_entry) {
	PHP_ME(Stub_Issue1824Assign, variable, arginfo_stub_issue1824assign_variable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, lazy, arginfo_stub_issue1824assign_lazy, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, unassignedVariable, arginfo_stub_issue1824assign_unassignedvariable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, assignedFromAnOffset, arginfo_stub_issue1824assign_assignedfromanoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, offset, arginfo_stub_issue1824assign_offset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, nestedOffset, arginfo_stub_issue1824assign_nestedoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, callInIndex, arginfo_stub_issue1824assign_callinindex, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, expressionInIndex, arginfo_stub_issue1824assign_expressioninindex, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, callsInIndexes, arginfo_stub_issue1824assign_callsinindexes, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, property, arginfo_stub_issue1824assign_property, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, dynamicProperty, arginfo_stub_issue1824assign_dynamicproperty, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, quotedProperty, arginfo_stub_issue1824assign_quotedproperty, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, propertyOffset, arginfo_stub_issue1824assign_propertyoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, propertyOfAProperty, arginfo_stub_issue1824assign_propertyofaproperty, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, staticProperty, arginfo_stub_issue1824assign_staticproperty, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, staticPropertyOffset, arginfo_stub_issue1824assign_staticpropertyoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, nativeTypes, arginfo_stub_issue1824assign_nativetypes, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, nullableString, arginfo_stub_issue1824assign_nullablestring, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, nullableArray, arginfo_stub_issue1824assign_nullablearray, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, arrayOffset, arginfo_stub_issue1824assign_arrayoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, itself, arginfo_stub_issue1824assign_itself, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, keptWhenTheRightThrows, arginfo_stub_issue1824assign_keptwhentherightthrows, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, grouped, arginfo_stub_issue1824assign_grouped, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, groupedByHand, arginfo_stub_issue1824assign_groupedbyhand, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, inBranches, arginfo_stub_issue1824assign_inbranches, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, dynamicVariable, arginfo_stub_issue1824assign_dynamicvariable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, quotedVariable, arginfo_stub_issue1824assign_quotedvariable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, several, arginfo_stub_issue1824assign_several, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, chain, arginfo_stub_issue1824assign_chain, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, inClosure, arginfo_stub_issue1824assign_inclosure, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue1824Assign, staticVariable, arginfo_stub_issue1824assign_staticvariable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, superglobalOffset, arginfo_stub_issue1824assign_superglobaloffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, betweenYields, arginfo_stub_issue1824assign_betweenyields, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, ownProperties, arginfo_stub_issue1824assign_ownproperties, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1824Assign, deepPropertyOffset, arginfo_stub_issue1824assign_deeppropertyoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, repeated, arginfo_stub_issue1824assign_repeated, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, cost, arginfo_stub_issue1824assign_cost, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Assign, maybeAnInt, arginfo_stub_issue1824assign_maybeanint, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_FE_END
};
