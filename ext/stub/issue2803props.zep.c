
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
#include "kernel/memory.h"
#include "kernel/iterator.h"
#include "kernel/array.h"
#include "kernel/object.h"


/**
 * A `for` loop over an object that is not `Traversable` walks the properties
 * the calling scope can see, like PHP's `foreach`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2803
 */
ZEPHIR_INIT_CLASS(Stub_Issue2803Props)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2803Props, stub, issue2803props, stub_issue2803props_method_entry, 0);

	zend_declare_property_long(stub_issue2803props_ce, SL("pub"), 1, ZEND_ACC_PUBLIC);
	zend_declare_property_long(stub_issue2803props_ce, SL("prot"), 2, ZEND_ACC_PROTECTED);
	zend_declare_property_long(stub_issue2803props_ce, SL("priv"), 3, ZEND_ACC_PRIVATE);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue2803Props, walk)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _5$$3;
	zephir_foreach_cursor _4;
	HashPosition _1;
	zval k, v, out, _0, *_2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&out);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5$$3);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_INIT_VAR(&out);
	array_init(&out);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, this_ptr, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_4, 0, &_3);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&v);
		ZVAL_COPY_DEREF(&v, _2);
		ZEPHIR_INIT_NVAR(&k);
		ZVAL_COPY_VALUE(&k, &_3);
			ZEPHIR_INIT_NVAR(&_5$$3);
			zephir_create_array(&_5$$3, 2, 0);
			zephir_array_fast_append(&_5$$3, &k);
			zephir_array_fast_append(&_5$$3, &v);
			zephir_array_append(&out, &_5$$3, PH_SEPARATE, "stub/issue2803props.zep", 22);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&out);
}

PHP_METHOD(Stub_Issue2803Props, walkOther)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval _5$$3;
	zephir_foreach_cursor _4;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *other, other_sub, k, v, out, _0, *_2, _3;

	ZVAL_UNDEF(&other_sub);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&v);
	ZVAL_UNDEF(&out);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5$$3);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(other)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 1, 0, &other);
	ZEPHIR_INIT_VAR(&out);
	array_init(&out);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, other, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_4, 0, &_3);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&v);
		ZVAL_COPY_DEREF(&v, _2);
		ZEPHIR_INIT_NVAR(&k);
		ZVAL_COPY_VALUE(&k, &_3);
			ZEPHIR_INIT_NVAR(&_5$$3);
			zephir_create_array(&_5$$3, 2, 0);
			zephir_array_fast_append(&_5$$3, &k);
			zephir_array_fast_append(&_5$$3, &v);
			zephir_array_append(&out, &_5$$3, PH_SEPARATE, "stub/issue2803props.zep", 33);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&out);
}

