
extern zend_class_entry *stub_issue609binding_ce;

ZEPHIR_INIT_CLASS(Stub_Issue609Binding);

PHP_METHOD(Stub_Issue609Binding, locals);
PHP_METHOD(Stub_Issue609Binding, rebinds);
PHP_METHOD(Stub_Issue609Binding, toItself);
PHP_METHOD(Stub_Issue609Binding, undefined);
PHP_METHOD(Stub_Issue609Binding, operators);
PHP_METHOD(Stub_Issue609Binding, typedLocals);
PHP_METHOD(Stub_Issue609Binding, parameters);
PHP_METHOD(Stub_Issue609Binding, inBranch);
PHP_METHOD(Stub_Issue609Binding, unsets);
PHP_METHOD(Stub_Issue609Binding, elements);
PHP_METHOD(Stub_Issue609Binding, createsElements);
PHP_METHOD(Stub_Issue609Binding, path);
PHP_METHOD(Stub_Issue609Binding, tree);
PHP_METHOD(Stub_Issue609Binding, inLoop);
PHP_METHOD(Stub_Issue609Binding, toElements);
PHP_METHOD(Stub_Issue609Binding, replacesElement);
PHP_METHOD(Stub_Issue609Binding, literal);
PHP_METHOD(Stub_Issue609Binding, callsWithLiteral);
PHP_METHOD(Stub_Issue609Binding, property);
PHP_METHOD(Stub_Issue609Binding, toProperties);
PHP_METHOD(Stub_Issue609Binding, propertyByName);
PHP_METHOD(Stub_Issue609Binding, propertyByLiteralName);
PHP_METHOD(Stub_Issue609Binding, staticProperty);
PHP_METHOD(Stub_Issue609Binding, objectProperty);
PHP_METHOD(Stub_Issue609Binding, toObjectProperty);
PHP_METHOD(Stub_Issue609Binding, betweenProperties);
PHP_METHOD(Stub_Issue609Binding, typedProperty);
PHP_METHOD(Stub_Issue609Binding, toTypedProperty);
PHP_METHOD(Stub_Issue609Binding, typedStaticProperty);
PHP_METHOD(Stub_Issue609Binding, toTypedStaticProperty);
PHP_METHOD(Stub_Issue609Binding, take);
PHP_METHOD(Stub_Issue609Binding, takeInt);
PHP_METHOD(Stub_Issue609Binding, takesOffsetOfProperty);
PHP_METHOD(Stub_Issue609Binding, bind);
PHP_METHOD(Stub_Issue609Binding, bindsToBoth);
PHP_METHOD(Stub_Issue609Binding, bindsOffsetOfProperty);
PHP_METHOD(Stub_Issue609Binding, survivesTheObject);
PHP_METHOD(Stub_Issue609Binding, takeElement);
PHP_METHOD(Stub_Issue609Binding, bindElement);
PHP_METHOD(Stub_Issue609Binding, appendElement);
PHP_METHOD(Stub_Issue609Binding, order);
PHP_METHOD(Stub_Issue609Binding, logged);
PHP_METHOD(Stub_Issue609Binding, destroysOldValue);
PHP_METHOD(Stub_Issue609Binding, captured);
PHP_METHOD(Stub_Issue609Binding, staticVariable);
PHP_METHOD(Stub_Issue609Binding, caught);
PHP_METHOD(Stub_Issue609Binding, borrowedRead);
PHP_METHOD(Stub_Issue609Binding, superglobals);
PHP_METHOD(Stub_Issue609Binding, give);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_locals, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_rebinds, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_toitself, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_undefined, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_operators, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_typedlocals, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_parameters, 0, 0, 3)
	ZEND_ARG_ARRAY_INFO(0, list, 0)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_inbranch, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_unsets, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_elements, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, list, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_createselements, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_path, 0, 0, 2)
	ZEND_ARG_ARRAY_INFO(0, keys, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_tree, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, rows, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_inloop, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, list, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_toelements, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_replaceselement, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, list, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_literal, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_callswithliteral, 0, 0, 1)
	ZEND_ARG_INFO(0, f)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_property, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_toproperties, 0, 0, 1)
	ZEND_ARG_INFO(1, x)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_propertybyname, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_propertybyliteralname, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_staticproperty, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_objectproperty, 0, 0, 2)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_toobjectproperty, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_betweenproperties, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_typedproperty, 0, 0, 1)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_totypedproperty, 0, 0, 2)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, next)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_typedstaticproperty, 0, 0, 1)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_totypedstaticproperty, 0, 0, 2)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, next)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_take, 0, 0, 3)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_takeint, 0, 0, 2)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_takesoffsetofproperty, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_bind, 0, 0, 4)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_INFO(0, value)
	ZEND_ARG_INFO(0, next)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_bindstoboth, 0, 0, 2)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_bindsoffsetofproperty, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_survivestheobject, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_takeelement, 0, 0, 3)
	ZEND_ARG_INFO(0, container)
	ZEND_ARG_INFO(0, key)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_bindelement, 0, 0, 2)
	ZEND_ARG_INFO(0, container)
	ZEND_ARG_INFO(0, key)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_appendelement, 0, 0, 1)
	ZEND_ARG_INFO(0, container)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_order, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_logged, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, what, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_destroysoldvalue, 0, 0, 2)
	ZEND_ARG_INFO(0, old)
	ZEND_ARG_INFO(0, f)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_captured, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_staticvariable, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_caught, 0, 0, 1)
	ZEND_ARG_INFO(0, o)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_borrowedread, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, list, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_superglobals, 0, 0, 1)
	ZEND_ARG_INFO(0, other)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_give, 0, 0, 2)
	ZEND_ARG_INFO(1, x)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue609binding_zephir_init_static_properties_stub_issue609binding, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue609binding_method_entry) {
PHP_ME(Stub_Issue609Binding, locals, arginfo_stub_issue609binding_locals, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, rebinds, arginfo_stub_issue609binding_rebinds, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, toItself, arginfo_stub_issue609binding_toitself, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, undefined, arginfo_stub_issue609binding_undefined, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, operators, arginfo_stub_issue609binding_operators, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, typedLocals, arginfo_stub_issue609binding_typedlocals, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, parameters, arginfo_stub_issue609binding_parameters, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, inBranch, arginfo_stub_issue609binding_inbranch, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, unsets, arginfo_stub_issue609binding_unsets, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, elements, arginfo_stub_issue609binding_elements, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, createsElements, arginfo_stub_issue609binding_createselements, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, path, arginfo_stub_issue609binding_path, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, tree, arginfo_stub_issue609binding_tree, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, inLoop, arginfo_stub_issue609binding_inloop, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, toElements, arginfo_stub_issue609binding_toelements, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, replacesElement, arginfo_stub_issue609binding_replaceselement, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, literal, arginfo_stub_issue609binding_literal, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, callsWithLiteral, arginfo_stub_issue609binding_callswithliteral, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, property, arginfo_stub_issue609binding_property, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, toProperties, arginfo_stub_issue609binding_toproperties, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, propertyByName, arginfo_stub_issue609binding_propertybyname, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, propertyByLiteralName, arginfo_stub_issue609binding_propertybyliteralname, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, staticProperty, arginfo_stub_issue609binding_staticproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, objectProperty, arginfo_stub_issue609binding_objectproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, toObjectProperty, arginfo_stub_issue609binding_toobjectproperty, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, betweenProperties, arginfo_stub_issue609binding_betweenproperties, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, typedProperty, arginfo_stub_issue609binding_typedproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, toTypedProperty, arginfo_stub_issue609binding_totypedproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, typedStaticProperty, arginfo_stub_issue609binding_typedstaticproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, toTypedStaticProperty, arginfo_stub_issue609binding_totypedstaticproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, take, arginfo_stub_issue609binding_take, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, takeInt, arginfo_stub_issue609binding_takeint, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, takesOffsetOfProperty, arginfo_stub_issue609binding_takesoffsetofproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, bind, arginfo_stub_issue609binding_bind, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, bindsToBoth, arginfo_stub_issue609binding_bindstoboth, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, bindsOffsetOfProperty, arginfo_stub_issue609binding_bindsoffsetofproperty, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, survivesTheObject, arginfo_stub_issue609binding_survivestheobject, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, takeElement, arginfo_stub_issue609binding_takeelement, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, bindElement, arginfo_stub_issue609binding_bindelement, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, appendElement, arginfo_stub_issue609binding_appendelement, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, order, arginfo_stub_issue609binding_order, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, logged, arginfo_stub_issue609binding_logged, ZEND_ACC_PRIVATE)
	PHP_ME(Stub_Issue609Binding, destroysOldValue, arginfo_stub_issue609binding_destroysoldvalue, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, captured, arginfo_stub_issue609binding_captured, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue609Binding, staticVariable, arginfo_stub_issue609binding_staticvariable, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, caught, arginfo_stub_issue609binding_caught, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, borrowedRead, arginfo_stub_issue609binding_borrowedread, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, superglobals, arginfo_stub_issue609binding_superglobals, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue609Binding, give, arginfo_stub_issue609binding_give, ZEND_ACC_PRIVATE)
	PHP_FE_END
};
