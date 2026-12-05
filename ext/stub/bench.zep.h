
extern zend_class_entry *stub_bench_ce;

ZEPHIR_INIT_CLASS(Stub_Bench);

PHP_METHOD(Stub_Bench, __construct);
PHP_METHOD(Stub_Bench, forOverArray);
PHP_METHOD(Stub_Bench, forOverIterator);
PHP_METHOD(Stub_Bench, forOverIteratorWithContinue);
PHP_METHOD(Stub_Bench, propertyReadLoop);
PHP_METHOD(Stub_Bench, arrayFetchStringLoop);
PHP_METHOD(Stub_Bench, methodDispatchLoop);
PHP_METHOD(Stub_Bench, returnConst);
PHP_METHOD(Stub_Bench, stringConcatLoop);
PHP_METHOD(Stub_Bench, newInstanceLoop);
PHP_METHOD(Stub_Bench, variadicSum);
PHP_METHOD(Stub_Bench, variadicSumNarrowLoop);
PHP_METHOD(Stub_Bench, variadicSumWideLoop);
PHP_METHOD(Stub_Bench, funcGetArgsSum);
PHP_METHOD(Stub_Bench, funcGetArgsSumLoop);
PHP_METHOD(Stub_Bench, finalReturnConst);
PHP_METHOD(Stub_Bench, staticReturnConst);
PHP_METHOD(Stub_Bench, finalDispatchLoop);
PHP_METHOD(Stub_Bench, staticDispatchLoop);
PHP_METHOD(Stub_Bench, generatorRange);
PHP_METHOD(Stub_Bench, arrayRange);
PHP_METHOD(Stub_Bench, generatorOverArray);
PHP_METHOD(Stub_Bench, sumViaGenerator);
PHP_METHOD(Stub_Bench, sumViaArray);
PHP_METHOD(Stub_Bench, sumRangeOperator);
PHP_METHOD(Stub_Bench, sumRangeFn);
PHP_METHOD(Stub_Bench, buildMatrix);
PHP_METHOD(Stub_Bench, addAssignUnionLiteral);
PHP_METHOD(Stub_Bench, addAssignUnionVar);
PHP_METHOD(Stub_Bench, addAssignAccumulate);
PHP_METHOD(Stub_Bench, countOptimizedLoop);
PHP_METHOD(Stub_Bench, countUnoptimizedLoop);
PHP_METHOD(Stub_Bench, implodeOptimizedLoop);
PHP_METHOD(Stub_Bench, implodeUnoptimizedLoop);
PHP_METHOD(Stub_Bench, acosLoop);
PHP_METHOD(Stub_Bench, conditionalLocalLoop);
PHP_METHOD(Stub_Bench, conditionalLocalStep);
PHP_METHOD(Stub_Bench, definiteLocalLoop);
PHP_METHOD(Stub_Bench, definiteLocalStep);
PHP_METHOD(Stub_Bench, bufferSumLoop);
PHP_METHOD(Stub_Bench, bufferSumOverArray);
PHP_METHOD(Stub_Bench, bufferWriteLoop);
PHP_METHOD(Stub_Bench, siteMethodLoop);
PHP_METHOD(Stub_Bench, siteMethodOnce);
PHP_METHOD(Stub_Bench, siteOtherLoop);
PHP_METHOD(Stub_Bench, siteOtherOnce);
PHP_METHOD(Stub_Bench, siteStaticLoop);
PHP_METHOD(Stub_Bench, siteStaticOnce);
PHP_METHOD(Stub_Bench, siteIteratorLoop);
PHP_METHOD(Stub_Bench, siteIteratorOnce);
PHP_METHOD(Stub_Bench, polymorphicSiteLoop);
PHP_METHOD(Stub_Bench, dynamicNameLoop);
PHP_METHOD(Stub_Bench, arrayAccessObjectLoop);
void zep_Stub_Bench_zephir_gen_step_generatorRange(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );
void zep_Stub_Bench_zephir_gen_step_generatorOverArray(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_bench___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_foroverarray, 0, 1, IS_LONG, 0)
	ZEND_ARG_ARRAY_INFO(0, arr, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_foroveriterator, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_foroveriteratorwithcontinue, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_propertyreadloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_arrayfetchstringloop, 0, 2, IS_LONG, 0)
	ZEND_ARG_ARRAY_INFO(0, arr, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_methoddispatchloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_returnconst, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_stringconcatloop, 0, 2, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, base, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_newinstanceloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_variadicsum, 0, 0, IS_LONG, 0)
	ZEND_ARG_VARIADIC_INFO(0, numbers)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_variadicsumnarrowloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_variadicsumwideloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_funcgetargssum, 0, 5, IS_LONG, 0)
	ZEND_ARG_INFO(0, a)
	ZEND_ARG_INFO(0, b)
	ZEND_ARG_INFO(0, c)
	ZEND_ARG_INFO(0, d)
	ZEND_ARG_INFO(0, e)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_funcgetargssumloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_finalreturnconst, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_staticreturnconst, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_finaldispatchloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_staticdispatchloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_bench_generatorrange, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_arrayrange, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_bench_generatoroverarray, 0, 0, 1)
	ZEND_ARG_ARRAY_INFO(0, items, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_sumviagenerator, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_sumviaarray, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_sumrangeoperator, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_sumrangefn, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_buildmatrix, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_addassignunionliteral, 0, 1, IS_VOID, 0)

	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_addassignunionvar, 0, 1, IS_VOID, 0)

	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_addassignaccumulate, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_countoptimizedloop, 0, 2, IS_LONG, 0)
	ZEND_ARG_ARRAY_INFO(0, arr, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_countunoptimizedloop, 0, 2, IS_LONG, 0)
	ZEND_ARG_ARRAY_INFO(0, arr, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_implodeoptimizedloop, 0, 2, IS_STRING, 0)
	ZEND_ARG_ARRAY_INFO(0, arr, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_implodeunoptimizedloop, 0, 2, IS_STRING, 0)
	ZEND_ARG_ARRAY_INFO(0, arr, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_acosloop, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_conditionallocalloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, iterations, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_conditionallocalstep, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_definitelocalloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, iterations, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_definitelocalstep, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_buffersumloop, 0, 2, IS_DOUBLE, 0)
	ZEND_ARG_INFO(0, buf)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_buffersumoverarray, 0, 2, IS_DOUBLE, 0)
	ZEND_ARG_ARRAY_INFO(0, arr, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_bufferwriteloop, 0, 2, IS_VOID, 0)

	ZEND_ARG_INFO(0, buf)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_sitemethodloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_sitemethodonce, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_siteotherloop, 0, 2, IS_LONG, 0)
	ZEND_ARG_INFO(0, other)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_siteotheronce, 0, 1, IS_LONG, 0)
	ZEND_ARG_INFO(0, other)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_sitestaticloop, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_sitestaticonce, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_siteiteratorloop, 0, 2, IS_LONG, 0)
	ZEND_ARG_INFO(0, it)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_siteiteratoronce, 0, 1, IS_LONG, 0)
	ZEND_ARG_INFO(0, it)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_polymorphicsiteloop, 0, 3, IS_LONG, 0)
	ZEND_ARG_INFO(0, first)
	ZEND_ARG_INFO(0, second)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_dynamicnameloop, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_bench_arrayaccessobjectloop, 0, 2, IS_LONG, 0)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_bench_zephir_gen_step_generatorrange, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_bench_zephir_gen_step_generatoroverarray, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_bench_method_entry) {
PHP_ME(Stub_Bench, __construct, arginfo_stub_bench___construct, ZEND_ACC_PUBLIC|ZEND_ACC_CTOR)
	PHP_ME(Stub_Bench, forOverArray, arginfo_stub_bench_foroverarray, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, forOverIterator, arginfo_stub_bench_foroveriterator, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, forOverIteratorWithContinue, arginfo_stub_bench_foroveriteratorwithcontinue, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, propertyReadLoop, arginfo_stub_bench_propertyreadloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, arrayFetchStringLoop, arginfo_stub_bench_arrayfetchstringloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, methodDispatchLoop, arginfo_stub_bench_methoddispatchloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, returnConst, arginfo_stub_bench_returnconst, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, stringConcatLoop, arginfo_stub_bench_stringconcatloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, newInstanceLoop, arginfo_stub_bench_newinstanceloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, variadicSum, arginfo_stub_bench_variadicsum, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, variadicSumNarrowLoop, arginfo_stub_bench_variadicsumnarrowloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, variadicSumWideLoop, arginfo_stub_bench_variadicsumwideloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, funcGetArgsSum, arginfo_stub_bench_funcgetargssum, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, funcGetArgsSumLoop, arginfo_stub_bench_funcgetargssumloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, finalReturnConst, arginfo_stub_bench_finalreturnconst, ZEND_ACC_FINAL|ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, staticReturnConst, arginfo_stub_bench_staticreturnconst, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Bench, finalDispatchLoop, arginfo_stub_bench_finaldispatchloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, staticDispatchLoop, arginfo_stub_bench_staticdispatchloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, generatorRange, arginfo_stub_bench_generatorrange, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, arrayRange, arginfo_stub_bench_arrayrange, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, generatorOverArray, arginfo_stub_bench_generatoroverarray, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, sumViaGenerator, arginfo_stub_bench_sumviagenerator, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, sumViaArray, arginfo_stub_bench_sumviaarray, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, sumRangeOperator, arginfo_stub_bench_sumrangeoperator, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, sumRangeFn, arginfo_stub_bench_sumrangefn, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, buildMatrix, arginfo_stub_bench_buildmatrix, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, addAssignUnionLiteral, arginfo_stub_bench_addassignunionliteral, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, addAssignUnionVar, arginfo_stub_bench_addassignunionvar, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, addAssignAccumulate, arginfo_stub_bench_addassignaccumulate, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, countOptimizedLoop, arginfo_stub_bench_countoptimizedloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, countUnoptimizedLoop, arginfo_stub_bench_countunoptimizedloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, implodeOptimizedLoop, arginfo_stub_bench_implodeoptimizedloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, implodeUnoptimizedLoop, arginfo_stub_bench_implodeunoptimizedloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, acosLoop, arginfo_stub_bench_acosloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, conditionalLocalLoop, arginfo_stub_bench_conditionallocalloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, conditionalLocalStep, arginfo_stub_bench_conditionallocalstep, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, definiteLocalLoop, arginfo_stub_bench_definitelocalloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, definiteLocalStep, arginfo_stub_bench_definitelocalstep, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, bufferSumLoop, arginfo_stub_bench_buffersumloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, bufferSumOverArray, arginfo_stub_bench_buffersumoverarray, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, bufferWriteLoop, arginfo_stub_bench_bufferwriteloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, siteMethodLoop, arginfo_stub_bench_sitemethodloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, siteMethodOnce, arginfo_stub_bench_sitemethodonce, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, siteOtherLoop, arginfo_stub_bench_siteotherloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, siteOtherOnce, arginfo_stub_bench_siteotheronce, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, siteStaticLoop, arginfo_stub_bench_sitestaticloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, siteStaticOnce, arginfo_stub_bench_sitestaticonce, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, siteIteratorLoop, arginfo_stub_bench_siteiteratorloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, siteIteratorOnce, arginfo_stub_bench_siteiteratoronce, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, polymorphicSiteLoop, arginfo_stub_bench_polymorphicsiteloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, dynamicNameLoop, arginfo_stub_bench_dynamicnameloop, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Bench, arrayAccessObjectLoop, arginfo_stub_bench_arrayaccessobjectloop, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
