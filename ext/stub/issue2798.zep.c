
#ifdef HAVE_CONFIG_H
#include "../ext_config.h"
#endif

#include <php.h>
#include "../php_ext.h"
#include "../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/operators.h"


/**
 * A method that opens a memory frame allocates nothing for it, as a PHP method
 * allocates nothing for its call frame: the frame and the addresses it
 * registers live on the C stack, sized for the method's variables. A `string`
 * parameter that defaults to a literal or to null needs no frame at all.
 *
 * Each `*Usage()` method returns memory_get_usage() read inside the method,
 * so the test sees what the call holds while it runs. The test compares every
 * method with the same code in plain PHP
 * (tests/fixtures/mocks/Issue2798Mirror.php).
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2798
 */
ZEPHIR_INIT_CLASS(Stub_Issue2798)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2798, stub, issue2798, stub_issue2798_method_entry, 0);

	return SUCCESS;
}

/**
 * The call opens the frame.
 */
PHP_METHOD(Stub_Issue2798, frameUsage)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval used;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&used);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_CALL_FUNCTION(&used, "memory_get_usage", NULL, 36);
	zephir_check_call_status();
	RETURN_CCTOR(&used);
}

/**
 * Each level holds its own frame while the next one runs.
 */
PHP_METHOD(Stub_Issue2798, nestedUsage)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *depth_param = NULL, used, _0$$3;
	zend_long depth, ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&used);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(depth)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &depth_param);
	if (depth > 1) {
		ZVAL_LONG(&_0$$3, (depth - 1));
		ZEPHIR_CALL_METHOD_CACHED(&used, this_ptr, "nestedUsage", &_zephir_call_cache[0], &_0$$3);
		zephir_check_call_status();
		RETURN_CCTOR(&used);
	}
	ZEPHIR_CALL_FUNCTION(&used, "memory_get_usage", NULL, 36);
	zephir_check_call_status();
	RETURN_CCTOR(&used);
}

/**
 * More variables registered with the frame than a fixed array of 24 holds.
 */
PHP_METHOD(Stub_Issue2798, manyLocalsUsage)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[35];
	zval a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, used, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&a0);
	ZVAL_UNDEF(&a1);
	ZVAL_UNDEF(&a2);
	ZVAL_UNDEF(&a3);
	ZVAL_UNDEF(&a4);
	ZVAL_UNDEF(&a5);
	ZVAL_UNDEF(&a6);
	ZVAL_UNDEF(&a7);
	ZVAL_UNDEF(&a8);
	ZVAL_UNDEF(&a9);
	ZVAL_UNDEF(&a10);
	ZVAL_UNDEF(&a11);
	ZVAL_UNDEF(&a12);
	ZVAL_UNDEF(&a13);
	ZVAL_UNDEF(&a14);
	ZVAL_UNDEF(&a15);
	ZVAL_UNDEF(&a16);
	ZVAL_UNDEF(&a17);
	ZVAL_UNDEF(&a18);
	ZVAL_UNDEF(&a19);
	ZVAL_UNDEF(&a20);
	ZVAL_UNDEF(&a21);
	ZVAL_UNDEF(&a22);
	ZVAL_UNDEF(&a23);
	ZVAL_UNDEF(&a24);
	ZVAL_UNDEF(&a25);
	ZVAL_UNDEF(&a26);
	ZVAL_UNDEF(&a27);
	ZVAL_UNDEF(&a28);
	ZVAL_UNDEF(&a29);
	ZVAL_UNDEF(&a30);
	ZVAL_UNDEF(&a31);
	ZVAL_UNDEF(&used);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[32];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 35, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&a0, this_ptr, "zero", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a1, this_ptr, "zero", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a2, this_ptr, "zero", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a3, this_ptr, "zero", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a4, this_ptr, "zero", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a5, this_ptr, "zero", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a6, this_ptr, "zero", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a7, this_ptr, "zero", &_zephir_call_cache[7]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a8, this_ptr, "zero", &_zephir_call_cache[8]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a9, this_ptr, "zero", &_zephir_call_cache[9]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a10, this_ptr, "zero", &_zephir_call_cache[10]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a11, this_ptr, "zero", &_zephir_call_cache[11]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a12, this_ptr, "zero", &_zephir_call_cache[12]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a13, this_ptr, "zero", &_zephir_call_cache[13]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a14, this_ptr, "zero", &_zephir_call_cache[14]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a15, this_ptr, "zero", &_zephir_call_cache[15]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a16, this_ptr, "zero", &_zephir_call_cache[16]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a17, this_ptr, "zero", &_zephir_call_cache[17]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a18, this_ptr, "zero", &_zephir_call_cache[18]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a19, this_ptr, "zero", &_zephir_call_cache[19]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a20, this_ptr, "zero", &_zephir_call_cache[20]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a21, this_ptr, "zero", &_zephir_call_cache[21]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a22, this_ptr, "zero", &_zephir_call_cache[22]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a23, this_ptr, "zero", &_zephir_call_cache[23]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a24, this_ptr, "zero", &_zephir_call_cache[24]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a25, this_ptr, "zero", &_zephir_call_cache[25]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a26, this_ptr, "zero", &_zephir_call_cache[26]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a27, this_ptr, "zero", &_zephir_call_cache[27]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a28, this_ptr, "zero", &_zephir_call_cache[28]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a29, this_ptr, "zero", &_zephir_call_cache[29]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a30, this_ptr, "zero", &_zephir_call_cache[30]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&a31, this_ptr, "zero", &_zephir_call_cache[31]);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&used, "memory_get_usage", NULL, 36);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	zephir_add_function(&_0, &used, &a0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	zephir_add_function(&_1, &_0, &a1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a9);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a11);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a13);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a14);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a15);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a16);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a17);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a18);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a19);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a20);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a21);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a22);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a23);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a24);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a25);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a26);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a27);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a28);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_add_function(&_1, &_0, &a29);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	zephir_add_function(&_0, &_1, &a30);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_add_function(return_value, &_0, &a31);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Shaped like Phalcon's Container::setAlias(): two string parameters and a
 * call that opens the frame.
 */
PHP_METHOD(Stub_Issue2798, stringParamsUsage)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, alias_zv, used;
	zend_string *name = NULL, *alias = NULL;

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&alias_zv);
	ZVAL_UNDEF(&used);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_STR(alias)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	zephir_memory_observe(&alias_zv);
	ZVAL_STR_COPY(&alias_zv, alias);
	if (ZEPHIR_IS_IDENTICAL(&name_zv, &alias_zv)) {
		RETURN_MM_LONG(-1);
	}
	ZEPHIR_CALL_FUNCTION(&used, "memory_get_usage", NULL, 36);
	zephir_check_call_status();
	RETURN_CCTOR(&used);
}

PHP_METHOD(Stub_Issue2798, defaultLiteralUsage)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval text_zv, used;
	zend_string *text = NULL;

	ZVAL_UNDEF(&text_zv);
	ZVAL_UNDEF(&used);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(text)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	if (!text) {
		text = ZEPHIR_INTERNED(_zephir_interned[0], "issue 2798 default");
		ZVAL_STR(&text_zv, text);
	} else {
		zephir_memory_observe(&text_zv);
	ZVAL_STR_COPY(&text_zv, text);
	}
	ZEPHIR_CALL_FUNCTION(&used, "memory_get_usage", NULL, 36);
	zephir_check_call_status();
	if (ZEPHIR_IS_STRING_IDENTICAL(&text_zv, "")) {
		RETURN_MM_LONG(-1);
	}
	RETURN_CCTOR(&used);
}

PHP_METHOD(Stub_Issue2798, defaultLiteral)
{
	zval text_zv;
	zend_string *text = NULL;

	ZVAL_UNDEF(&text_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(text)
	ZEND_PARSE_PARAMETERS_END();
	if (!text) {
		text = ZEPHIR_INTERNED(_zephir_interned[0], "issue 2798 default");
		ZVAL_STR(&text_zv, text);
	} else {
		ZVAL_STR(&text_zv, text);
	}
	RETURN_STR(zend_string_copy(text));
}

PHP_METHOD(Stub_Issue2798, defaultNull)
{
	zval text_zv;
	zend_string *text = NULL;

	ZVAL_UNDEF(&text_zv);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(text)
	ZEND_PARSE_PARAMETERS_END();
	if (!text) {
		ZVAL_NULL(&text_zv);
	} else {
		ZVAL_STR(&text_zv, text);
	}
	if (text) {
		RETURN_STR(zend_string_copy(text));
	}
	RETURN_NULL();
}

PHP_METHOD(Stub_Issue2798, defaultLiteralFramed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval text_zv;
	zend_string *text = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&text_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(text)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	if (!text) {
		text = ZEPHIR_INTERNED(_zephir_interned[0], "issue 2798 default");
		ZVAL_STR(&text_zv, text);
	} else {
		zephir_memory_observe(&text_zv);
	ZVAL_STR_COPY(&text_zv, text);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "noop", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM_STR(zend_string_copy(text));
}

PHP_METHOD(Stub_Issue2798, defaultNullFramed)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval text_zv;
	zend_string *text = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&text_zv);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(text)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	if (!text) {
		ZVAL_NULL(&text_zv);
	} else {
		zephir_memory_observe(&text_zv);
	ZVAL_STR_COPY(&text_zv, text);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "noop", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (text) {
		RETURN_MM_STR(zend_string_copy(text));
	}
	RETURN_MM_NULL();
}

/**
 * The first return comes before the call that opens the frame.
 */
PHP_METHOD(Stub_Issue2798, earlyReturn)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval text_zv;
	zend_string *text = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&text_zv);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(text)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&text_zv);
	ZVAL_STR_COPY(&text_zv, text);
	if (!ZEPHIR_IS_STRING(&text_zv, "x")) {
		RETURN_MM_STR(zend_string_copy(text));
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "noop", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM_STR(zend_string_copy(text));
}

PHP_METHOD(Stub_Issue2798, earlyReturnDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval text_zv;
	zend_string *text = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&text_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(text)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	if (!text) {
		text = ZEPHIR_INTERNED(_zephir_interned[0], "issue 2798 default");
		ZVAL_STR(&text_zv, text);
	} else {
		zephir_memory_observe(&text_zv);
	ZVAL_STR_COPY(&text_zv, text);
	}
	if (!ZEPHIR_IS_STRING(&text_zv, "x")) {
		RETURN_MM_STR(zend_string_copy(text));
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "noop", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM_STR(zend_string_copy(text));
}

/**
 * Registers more variables than the compiler counted, which only C code
 * can do: the frame has to take them all and release them all.
 */
PHP_METHOD(Stub_Issue2798, observeBeyondSlots)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *count_param = NULL, used;
	zend_long count, ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&used);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(count)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &count_param);
	
        zval extra[128];
        zend_long i;

        for (i = 0; i < count && i < 128; i++) {
            zephir_memory_observe(&extra[i]);
            ZVAL_STR(&extra[i], zend_string_init("registered beyond the slots", sizeof("registered beyond the slots") - 1, 0));
        }
        
	ZEPHIR_CALL_FUNCTION(&used, "memory_get_usage", NULL, 36);
	zephir_check_call_status();
	RETURN_CCTOR(&used);
}

PHP_METHOD(Stub_Issue2798, zero)
{

	RETURN_LONG(0);
}

PHP_METHOD(Stub_Issue2798, noop)
{

}

