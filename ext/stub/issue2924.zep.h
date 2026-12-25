
extern zend_class_entry *stub_issue2924_ce;

ZEPHIR_INIT_CLASS(Stub_Issue2924);

PHP_METHOD(Stub_Issue2924, fail);
PHP_METHOD(Stub_Issue2924, nothing);
PHP_METHOD(Stub_Issue2924, values);
PHP_METHOD(Stub_Issue2924, fetched);
PHP_METHOD(Stub_Issue2924, insideCatch);
PHP_METHOD(Stub_Issue2924, twice);
PHP_METHOD(Stub_Issue2924, parameter);
PHP_METHOD(Stub_Issue2924, byDefault);
PHP_METHOD(Stub_Issue2924, nested);
PHP_METHOD(Stub_Issue2924, looped);
PHP_METHOD(Stub_Issue2924, variadic);
PHP_METHOD(Stub_Issue2924, typed);
PHP_METHOD(Stub_Issue2924, known);
PHP_METHOD(Stub_Issue2924, numbers);
PHP_METHOD(Stub_Issue2924, staticVariable);
PHP_METHOD(Stub_Issue2924, captured);
PHP_METHOD(Stub_Issue2924, generated);
PHP_METHOD(Stub_Issue2924, byReference);
PHP_METHOD(Stub_Issue2924, byReferenceLater);
PHP_METHOD(Stub_Issue2924, references);
PHP_METHOD(Stub_Issue2924, text);
void zep_Stub_Issue2924_zephir_gen_step_generated(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2924_fail, 0, 0, 1)
	ZEND_ARG_INFO(0, fails)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_nothing, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_values, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_fetched, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_insidecatch, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_twice, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_parameter, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
	ZEND_ARG_INFO(0, e)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_bydefault, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, e, "null")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, f, "[1, 2]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_nested, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
	ZEND_ARG_INFO(0, e)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_looped, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
	ZEND_ARG_INFO(0, e)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_variadic, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
	ZEND_ARG_VARIADIC_INFO(0, e)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_typed, 0, 5, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
	ZEND_ARG_OBJ_INFO(0, e, Stub\\Issue2924, 0)
	ZEND_ARG_INFO(0, o)
	ZEND_ARG_INFO(0, m)
	ZEND_ARG_OBJ_INFO(0, a, ArrayObject, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_known, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_numbers, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2924_staticvariable, 0, 0, 1)
	ZEND_ARG_INFO(0, fails)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_captured, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2924_generated, 0, 0, 2)
	ZEND_ARG_INFO(0, fails)
	ZEND_ARG_INFO(0, e)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2924_byreference, 0, 0, 2)
	ZEND_ARG_INFO(0, fails)
	ZEND_ARG_INFO(1, e)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2924_byreferencelater, 0, 0, 2)
	ZEND_ARG_INFO(0, fails)
	ZEND_ARG_INFO(1, e)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_stub_issue2924_references, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, fails)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2924_text, 0, 0, 1)
	ZEND_ARG_INFO(0, e)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue2924_zephir_gen_step_generated, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue2924_method_entry) {
	PHP_ME(Stub_Issue2924, fail, arginfo_stub_issue2924_fail, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, nothing, arginfo_stub_issue2924_nothing, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, values, arginfo_stub_issue2924_values, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, fetched, arginfo_stub_issue2924_fetched, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, insideCatch, arginfo_stub_issue2924_insidecatch, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, twice, arginfo_stub_issue2924_twice, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, parameter, arginfo_stub_issue2924_parameter, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, byDefault, arginfo_stub_issue2924_bydefault, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, nested, arginfo_stub_issue2924_nested, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, looped, arginfo_stub_issue2924_looped, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, variadic, arginfo_stub_issue2924_variadic, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, typed, arginfo_stub_issue2924_typed, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, known, arginfo_stub_issue2924_known, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, numbers, arginfo_stub_issue2924_numbers, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, staticVariable, arginfo_stub_issue2924_staticvariable, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, captured, arginfo_stub_issue2924_captured, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, generated, arginfo_stub_issue2924_generated, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, byReference, arginfo_stub_issue2924_byreference, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, byReferenceLater, arginfo_stub_issue2924_byreferencelater, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, references, arginfo_stub_issue2924_references, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue2924, text, arginfo_stub_issue2924_text, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
