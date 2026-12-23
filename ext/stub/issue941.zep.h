
extern zend_class_entry *stub_issue941_ce;

ZEPHIR_INIT_CLASS(Stub_Issue941);

PHP_METHOD(Stub_Issue941, issue);
PHP_METHOD(Stub_Issue941, counter);
PHP_METHOD(Stub_Issue941, staticCounter);
PHP_METHOD(Stub_Issue941, sameNameElsewhere);
PHP_METHOD(Stub_Issue941, withoutValue);
PHP_METHOD(Stub_Issue941, several);
PHP_METHOD(Stub_Issue941, literals);
PHP_METHOD(Stub_Issue941, arithmetic);
PHP_METHOD(Stub_Issue941, concat);
PHP_METHOD(Stub_Issue941, appendTo);
PHP_METHOD(Stub_Issue941, nested);
PHP_METHOD(Stub_Issue941, unsetOffset);
PHP_METHOD(Stub_Issue941, shareThenWrite);
PHP_METHOD(Stub_Issue941, sameObject);
PHP_METHOD(Stub_Issue941, objectOfAnotherClass);
PHP_METHOD(Stub_Issue941, neverUsed);
PHP_METHOD(Stub_Issue941, fetchInto);
PHP_METHOD(Stub_Issue941, loopVariable);
PHP_METHOD(Stub_Issue941, destructure);
PHP_METHOD(Stub_Issue941, referenceArgument);
PHP_METHOD(Stub_Issue941, sorted);
PHP_METHOD(Stub_Issue941, checks);
PHP_METHOD(Stub_Issue941, recursive);
PHP_METHOD(Stub_Issue941, inLoop);
PHP_METHOD(Stub_Issue941, inIf);
PHP_METHOD(Stub_Issue941, inSwitch);
PHP_METHOD(Stub_Issue941, inTry);
PHP_METHOD(Stub_Issue941, runTimeValue);
PHP_METHOD(Stub_Issue941, dependentValues);
PHP_METHOD(Stub_Issue941, objectValue);
PHP_METHOD(Stub_Issue941, throwingValue);
PHP_METHOD(Stub_Issue941, recursiveValue);
PHP_METHOD(Stub_Issue941, failIf);
PHP_METHOD(Stub_Issue941, captureValue);
PHP_METHOD(Stub_Issue941, captureReference);
PHP_METHOD(Stub_Issue941, closure);
PHP_METHOD(Stub_Issue941, closureWithCapture);
PHP_METHOD(Stub_Issue941, closureWithThis);
PHP_METHOD(Stub_Issue941, closureWithoutValue);
PHP_METHOD(Stub_Issue941, closureInStatic);
PHP_METHOD(Stub_Issue941, nestedClosures);
PHP_METHOD(Stub_Issue941, callback);
PHP_METHOD(Stub_Issue941, ownReference);
PHP_METHOD(Stub_Issue941, generator);
PHP_METHOD(Stub_Issue941, generatorDeclaresLate);
PHP_METHOD(Stub_Issue941, generatorReference);
PHP_METHOD(Stub_Issue941, throughInternal);
void zep_Stub_Issue941_hidden(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used);
extern zend_internal_function zephir_frame_zep_Stub_Issue941_hidden;
PHP_METHOD(Stub_Issue941, __toString);
void zep_Stub_Issue941_zephir_gen_step_generator(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );
void zep_Stub_Issue941_zephir_gen_step_generatorDeclaresLate(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );
void zep_Stub_Issue941_zephir_gen_step_generatorReference(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_issue, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_counter, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_staticcounter, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_samenameelsewhere, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_withoutvalue, 0, 0, 1)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_several, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_literals, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_arithmetic, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_concat, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, part, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_appendto, 0, 0, 2)
	ZEND_ARG_INFO(0, key)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_nested, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, key, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_unsetoffset, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_sharethenwrite, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_sameobject, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_objectofanotherclass, 0, 0, 1)
	ZEND_ARG_INFO(0, next)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_neverused, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_fetchinto, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, source, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_loopvariable, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, source, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_destructure, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, pair, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_referenceargument, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, subject, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_sorted, 0, 0, 1)
	ZEND_ARG_INFO(0, value)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_checks, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_recursive, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, depth, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_inloop, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_inif, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_inswitch, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, which, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_intry, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, fail, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_runtimevalue, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_dependentvalues, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_objectvalue, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_throwingvalue, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, fail, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_recursivevalue, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, depth, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_failif, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, fail, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_capturevalue, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_capturereference, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_closure, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_closurewithcapture, 0, 0, 1)
	ZEND_ARG_INFO(0, step)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_closurewiththis, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_closurewithoutvalue, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_closureinstatic, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_nestedclosures, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_callback, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, items, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_ownreference, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_generator, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_generatordeclareslate, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_generatorreference, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_throughinternal, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_hidden, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue941___tostring, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_zephir_gen_step_generator, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_zephir_gen_step_generatordeclareslate, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue941_zephir_gen_step_generatorreference, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue941_method_entry) {
PHP_ME(Stub_Issue941, issue, arginfo_stub_issue941_issue, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, counter, arginfo_stub_issue941_counter, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, staticCounter, arginfo_stub_issue941_staticcounter, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue941, sameNameElsewhere, arginfo_stub_issue941_samenameelsewhere, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, withoutValue, arginfo_stub_issue941_withoutvalue, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, several, arginfo_stub_issue941_several, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, literals, arginfo_stub_issue941_literals, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, arithmetic, arginfo_stub_issue941_arithmetic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, concat, arginfo_stub_issue941_concat, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, appendTo, arginfo_stub_issue941_appendto, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, nested, arginfo_stub_issue941_nested, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, unsetOffset, arginfo_stub_issue941_unsetoffset, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, shareThenWrite, arginfo_stub_issue941_sharethenwrite, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, sameObject, arginfo_stub_issue941_sameobject, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, objectOfAnotherClass, arginfo_stub_issue941_objectofanotherclass, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, neverUsed, arginfo_stub_issue941_neverused, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, fetchInto, arginfo_stub_issue941_fetchinto, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, loopVariable, arginfo_stub_issue941_loopvariable, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, destructure, arginfo_stub_issue941_destructure, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, referenceArgument, arginfo_stub_issue941_referenceargument, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, sorted, arginfo_stub_issue941_sorted, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, checks, arginfo_stub_issue941_checks, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, recursive, arginfo_stub_issue941_recursive, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, inLoop, arginfo_stub_issue941_inloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, inIf, arginfo_stub_issue941_inif, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, inSwitch, arginfo_stub_issue941_inswitch, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, inTry, arginfo_stub_issue941_intry, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, runTimeValue, arginfo_stub_issue941_runtimevalue, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, dependentValues, arginfo_stub_issue941_dependentvalues, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, objectValue, arginfo_stub_issue941_objectvalue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, throwingValue, arginfo_stub_issue941_throwingvalue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, recursiveValue, arginfo_stub_issue941_recursivevalue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, failIf, arginfo_stub_issue941_failif, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, captureValue, arginfo_stub_issue941_capturevalue, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, captureReference, arginfo_stub_issue941_capturereference, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, closure, arginfo_stub_issue941_closure, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, closureWithCapture, arginfo_stub_issue941_closurewithcapture, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, closureWithThis, arginfo_stub_issue941_closurewiththis, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, closureWithoutValue, arginfo_stub_issue941_closurewithoutvalue, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, closureInStatic, arginfo_stub_issue941_closureinstatic, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue941, nestedClosures, arginfo_stub_issue941_nestedclosures, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue941, callback, arginfo_stub_issue941_callback, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, ownReference, arginfo_stub_issue941_ownreference, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, generator, arginfo_stub_issue941_generator, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, generatorDeclaresLate, arginfo_stub_issue941_generatordeclareslate, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, generatorReference, arginfo_stub_issue941_generatorreference, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, throughInternal, arginfo_stub_issue941_throughinternal, ZEND_ACC_PUBLIC)
PHP_ME(Stub_Issue941, __toString, arginfo_stub_issue941___tostring, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
