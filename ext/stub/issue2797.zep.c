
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
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/reference.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"


/**
 * A write into a property array copies a shared or immutable array once, as
 * PHP does, never a second time to put it back. A compound assignment to a
 * static property applies the operator to the property in place, as PHP's
 * ZEND_ASSIGN_STATIC_PROP_OP does, instead of reading the value out, copying
 * it and writing it back.
 *
 * The test compares every method with the same code in plain PHP
 * (tests/fixtures/mocks/Issue2797Mirror.php).
 *
 * @issue https://github.com/zephir-lang/zephir/issues/2797
 */
ZEPHIR_INIT_CLASS(Stub_Issue2797)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue2797, stub, issue2797, stub_issue2797_method_entry, 0);

	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(stub_issue2797_ce, SL("items"), &_zc0, ZEND_ACC_PUBLIC);
	}

	/**
	 * Typed, so the default is immutable and the first write of each object
	 * separates it. Large enough that a second copy shows in the peak, and
	 * short of its 128 slots, so one more element does not grow it.
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 121);
		add_assoc_long_ex(&_zc0, SL("k0"), 0);
		add_assoc_long_ex(&_zc0, SL("k1"), 1);
		add_assoc_long_ex(&_zc0, SL("k2"), 2);
		add_assoc_long_ex(&_zc0, SL("k3"), 3);
		add_assoc_long_ex(&_zc0, SL("k4"), 4);
		add_assoc_long_ex(&_zc0, SL("k5"), 5);
		add_assoc_long_ex(&_zc0, SL("k6"), 6);
		add_assoc_long_ex(&_zc0, SL("k7"), 7);
		add_assoc_long_ex(&_zc0, SL("k8"), 8);
		add_assoc_long_ex(&_zc0, SL("k9"), 9);
		add_assoc_long_ex(&_zc0, SL("k10"), 10);
		add_assoc_long_ex(&_zc0, SL("k11"), 11);
		add_assoc_long_ex(&_zc0, SL("k12"), 12);
		add_assoc_long_ex(&_zc0, SL("k13"), 13);
		add_assoc_long_ex(&_zc0, SL("k14"), 14);
		add_assoc_long_ex(&_zc0, SL("k15"), 15);
		add_assoc_long_ex(&_zc0, SL("k16"), 16);
		add_assoc_long_ex(&_zc0, SL("k17"), 17);
		add_assoc_long_ex(&_zc0, SL("k18"), 18);
		add_assoc_long_ex(&_zc0, SL("k19"), 19);
		add_assoc_long_ex(&_zc0, SL("k20"), 20);
		add_assoc_long_ex(&_zc0, SL("k21"), 21);
		add_assoc_long_ex(&_zc0, SL("k22"), 22);
		add_assoc_long_ex(&_zc0, SL("k23"), 23);
		add_assoc_long_ex(&_zc0, SL("k24"), 24);
		add_assoc_long_ex(&_zc0, SL("k25"), 25);
		add_assoc_long_ex(&_zc0, SL("k26"), 26);
		add_assoc_long_ex(&_zc0, SL("k27"), 27);
		add_assoc_long_ex(&_zc0, SL("k28"), 28);
		add_assoc_long_ex(&_zc0, SL("k29"), 29);
		add_assoc_long_ex(&_zc0, SL("k30"), 30);
		add_assoc_long_ex(&_zc0, SL("k31"), 31);
		add_assoc_long_ex(&_zc0, SL("k32"), 32);
		add_assoc_long_ex(&_zc0, SL("k33"), 33);
		add_assoc_long_ex(&_zc0, SL("k34"), 34);
		add_assoc_long_ex(&_zc0, SL("k35"), 35);
		add_assoc_long_ex(&_zc0, SL("k36"), 36);
		add_assoc_long_ex(&_zc0, SL("k37"), 37);
		add_assoc_long_ex(&_zc0, SL("k38"), 38);
		add_assoc_long_ex(&_zc0, SL("k39"), 39);
		add_assoc_long_ex(&_zc0, SL("k40"), 40);
		add_assoc_long_ex(&_zc0, SL("k41"), 41);
		add_assoc_long_ex(&_zc0, SL("k42"), 42);
		add_assoc_long_ex(&_zc0, SL("k43"), 43);
		add_assoc_long_ex(&_zc0, SL("k44"), 44);
		add_assoc_long_ex(&_zc0, SL("k45"), 45);
		add_assoc_long_ex(&_zc0, SL("k46"), 46);
		add_assoc_long_ex(&_zc0, SL("k47"), 47);
		add_assoc_long_ex(&_zc0, SL("k48"), 48);
		add_assoc_long_ex(&_zc0, SL("k49"), 49);
		add_assoc_long_ex(&_zc0, SL("k50"), 50);
		add_assoc_long_ex(&_zc0, SL("k51"), 51);
		add_assoc_long_ex(&_zc0, SL("k52"), 52);
		add_assoc_long_ex(&_zc0, SL("k53"), 53);
		add_assoc_long_ex(&_zc0, SL("k54"), 54);
		add_assoc_long_ex(&_zc0, SL("k55"), 55);
		add_assoc_long_ex(&_zc0, SL("k56"), 56);
		add_assoc_long_ex(&_zc0, SL("k57"), 57);
		add_assoc_long_ex(&_zc0, SL("k58"), 58);
		add_assoc_long_ex(&_zc0, SL("k59"), 59);
		add_assoc_long_ex(&_zc0, SL("k60"), 60);
		add_assoc_long_ex(&_zc0, SL("k61"), 61);
		add_assoc_long_ex(&_zc0, SL("k62"), 62);
		add_assoc_long_ex(&_zc0, SL("k63"), 63);
		add_assoc_long_ex(&_zc0, SL("k64"), 64);
		add_assoc_long_ex(&_zc0, SL("k65"), 65);
		add_assoc_long_ex(&_zc0, SL("k66"), 66);
		add_assoc_long_ex(&_zc0, SL("k67"), 67);
		add_assoc_long_ex(&_zc0, SL("k68"), 68);
		add_assoc_long_ex(&_zc0, SL("k69"), 69);
		add_assoc_long_ex(&_zc0, SL("k70"), 70);
		add_assoc_long_ex(&_zc0, SL("k71"), 71);
		add_assoc_long_ex(&_zc0, SL("k72"), 72);
		add_assoc_long_ex(&_zc0, SL("k73"), 73);
		add_assoc_long_ex(&_zc0, SL("k74"), 74);
		add_assoc_long_ex(&_zc0, SL("k75"), 75);
		add_assoc_long_ex(&_zc0, SL("k76"), 76);
		add_assoc_long_ex(&_zc0, SL("k77"), 77);
		add_assoc_long_ex(&_zc0, SL("k78"), 78);
		add_assoc_long_ex(&_zc0, SL("k79"), 79);
		add_assoc_long_ex(&_zc0, SL("k80"), 80);
		add_assoc_long_ex(&_zc0, SL("k81"), 81);
		add_assoc_long_ex(&_zc0, SL("k82"), 82);
		add_assoc_long_ex(&_zc0, SL("k83"), 83);
		add_assoc_long_ex(&_zc0, SL("k84"), 84);
		add_assoc_long_ex(&_zc0, SL("k85"), 85);
		add_assoc_long_ex(&_zc0, SL("k86"), 86);
		add_assoc_long_ex(&_zc0, SL("k87"), 87);
		add_assoc_long_ex(&_zc0, SL("k88"), 88);
		add_assoc_long_ex(&_zc0, SL("k89"), 89);
		add_assoc_long_ex(&_zc0, SL("k90"), 90);
		add_assoc_long_ex(&_zc0, SL("k91"), 91);
		add_assoc_long_ex(&_zc0, SL("k92"), 92);
		add_assoc_long_ex(&_zc0, SL("k93"), 93);
		add_assoc_long_ex(&_zc0, SL("k94"), 94);
		add_assoc_long_ex(&_zc0, SL("k95"), 95);
		add_assoc_long_ex(&_zc0, SL("k96"), 96);
		add_assoc_long_ex(&_zc0, SL("k97"), 97);
		add_assoc_long_ex(&_zc0, SL("k98"), 98);
		add_assoc_long_ex(&_zc0, SL("k99"), 99);
		add_assoc_long_ex(&_zc0, SL("k100"), 100);
		add_assoc_long_ex(&_zc0, SL("k101"), 101);
		add_assoc_long_ex(&_zc0, SL("k102"), 102);
		add_assoc_long_ex(&_zc0, SL("k103"), 103);
		add_assoc_long_ex(&_zc0, SL("k104"), 104);
		add_assoc_long_ex(&_zc0, SL("k105"), 105);
		add_assoc_long_ex(&_zc0, SL("k106"), 106);
		add_assoc_long_ex(&_zc0, SL("k107"), 107);
		add_assoc_long_ex(&_zc0, SL("k108"), 108);
		add_assoc_long_ex(&_zc0, SL("k109"), 109);
		add_assoc_long_ex(&_zc0, SL("k110"), 110);
		add_assoc_long_ex(&_zc0, SL("k111"), 111);
		add_assoc_long_ex(&_zc0, SL("k112"), 112);
		add_assoc_long_ex(&_zc0, SL("k113"), 113);
		add_assoc_long_ex(&_zc0, SL("k114"), 114);
		add_assoc_long_ex(&_zc0, SL("k115"), 115);
		add_assoc_long_ex(&_zc0, SL("k116"), 116);
		add_assoc_long_ex(&_zc0, SL("k117"), 117);
		add_assoc_long_ex(&_zc0, SL("k118"), 118);
		add_assoc_long_ex(&_zc0, SL("k119"), 119);
		zephir_declare_typed_property(stub_issue2797_ce, SL("seeded"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	zend_declare_property_null(stub_issue2797_ce, SL("shared"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	zend_declare_property_null(stub_issue2797_ce, SL("value"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	{
		zval _zc0;
		ZVAL_LONG(&_zc0, 0);
		zephir_declare_typed_property(stub_issue2797_ce, SL("count"), &_zc0, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC, MAY_BE_LONG, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(stub_issue2797_ce, SL("text"), &_zc0, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC, MAY_BE_STRING, NULL, 0);
	}

	/**
	 * Only the reference tests bind it, so the other statics stay plain.
	 */
	zend_declare_property_null(stub_issue2797_ce, SL("bound"), ZEND_ACC_PUBLIC|ZEND_ACC_STATIC);
	return SUCCESS;
}

PHP_METHOD(Stub_Issue2797, setItem)
{
	zval *k, k_sub, *v, v_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &k, &v);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 128, k, v);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, appendItem)
{
	zval *v, v_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 128, v);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, unsetItem)
{
	zval *k, k_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&k_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(k)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &k);
	zephir_unset_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 128, k);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, setNested)
{
	zval *k, k_sub, *j, j_sub, *v, v_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&j_sub);
	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(j)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(3, 0, &k, &j, &v);
	zephir_update_property_array_multi_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 128, v, SL("zz"), 2, k, j);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, appendNested)
{
	zval *k, k_sub, *v, v_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &k, &v);
	zephir_update_property_array_multi_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 128, v, SL("za"), 2, k);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, unsetNested)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *k, k_sub, *j, j_sub, _0, *_1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&j_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(j)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &k, &j);
	zephir_memory_observe(&_0);
	_1 = zephir_fetch_property_write_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 128, &_0);
	{ zval *zephir_unset_offsets[] = { k, j }; zephir_array_unset_path(_1, 2, zephir_unset_offsets); }
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, addItem)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *k, k_sub, *v, v_sub, _0, *_1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&v_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &k, &v);
	zephir_memory_observe(&_0);
	_1 = zephir_fetch_property_rw_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 128, &_0);
	zephir_array_assign_op(_1, v, add_function, SL("z"), 1, k);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, setOn)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *target, target_sub, *k, k_sub, *v, v_sub;

	ZVAL_UNDEF(&target_sub);
	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(target)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 3, 0, &target, &k, &v);
	ZEPHIR_SEPARATE_PARAM(target);
	zephir_update_property_array_cached(target, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 0, k, v);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, shiftItems)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_memory_observe(&_0);
	zephir_property_reference_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "items"), 128);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MAKE_WRITE_REF(&_0);
	ZEPHIR_RETURN_CALL_FUNCTION("array_shift", NULL, 3, &_0);
	zephir_reference_release(&_0);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Stub_Issue2797, setSeeded)
{
	zval *k, k_sub, *v, v_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &k, &v);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "seeded"), 129, k, v);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, appendSeeded)
{
	zval *v, v_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "seeded"), 129, v);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, unsetSeeded)
{
	zval *k, k_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&k_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(k)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &k);
	zephir_unset_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "seeded"), 129, k);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, getSeeded)
{

	RETURN_MEMBER_TYPED(getThis(), "seeded", IS_ARRAY);
}

PHP_METHOD(Stub_Issue2797, setShared)
{
	zval *k, k_sub, *v, v_sub;

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &k, &v);
	zephir_update_static_property_array_multi_cached(stub_issue2797_ce, stub_issue2797_ce, SL("shared"), &_zephir_sprop_cache[0], v, SL("z"), 1, k);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, appendShared)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_update_static_property_array_multi_cached(stub_issue2797_ce, stub_issue2797_ce, SL("shared"), &_zephir_sprop_cache[0], v, SL("a"), 1);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, unsetShared)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *k, k_sub, _0, *_1;

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(k)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &k);
	zephir_memory_observe(&_0);
	_1 = zephir_fetch_static_property_write_cached(stub_issue2797_ce, stub_issue2797_ce, SL("shared"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	{ zval *zephir_unset_offsets[] = { k }; zephir_array_unset_path(_1, 1, zephir_unset_offsets); }
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, setSharedNested)
{
	zval *k, k_sub, *j, j_sub, *v, v_sub;

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&j_sub);
	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(j)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(3, 0, &k, &j, &v);
	zephir_update_static_property_array_multi_cached(stub_issue2797_ce, stub_issue2797_ce, SL("shared"), &_zephir_sprop_cache[0], v, SL("zz"), 2, k, j);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, addShared)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *k, k_sub, *v, v_sub, _0, *_1;

	ZVAL_UNDEF(&k_sub);
	ZVAL_UNDEF(&v_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(k)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 0, &k, &v);
	zephir_memory_observe(&_0);
	_1 = zephir_fetch_static_property_rw_cached(stub_issue2797_ce, stub_issue2797_ce, SL("shared"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_assign_op(_1, v, add_function, SL("z"), 1, k);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, add)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], v, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, sub)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], v, sub_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, mul)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], v, mul_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, div)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], v, div_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, mod)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], v, mod_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, concat)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], v, concat_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, bitwiseAnd)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], v, bitwise_and_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, bitwiseOr)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], v, bitwise_or_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, bitwiseXor)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], v, bitwise_xor_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, shiftLeft)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], v, shift_left_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, shiftRight)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], v, shift_right_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, concatLiterals)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	char _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval __$true, __$false, __$null, _0, _2;

	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[8];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "s");
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], &_0, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	_1 = 'c';
	ZVAL_STRINGL(&_0, &_1, 1);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[1], &_0, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_2);
	ZVAL_LONG(&_2, 5);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[2], &_2, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_2);
	ZVAL_DOUBLE(&_2, 1.5);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[3], &_2, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[4], &__$true, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[5], &__$false, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[6], &__$null, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "");
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[7], &_0, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, concatObject)
{
	zval *o, o_sub;

	ZVAL_UNDEF(&o_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT(o)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &o);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], o, concat_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, addEmptyArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, arithmeticLiterals)
{
	zval __$true, _0;

	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[6];
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 2);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 'c');
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[1], &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_DOUBLE(&_0, 1.5);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[2], &_0, sub_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 3);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[3], &_0, mul_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[4], &__$true, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 4);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[5], &_0, div_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, bitwiseLiterals)
{
	zval _0;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[6];
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 12);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], &_0, bitwise_or_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 10);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[1], &_0, bitwise_and_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 3);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[2], &_0, bitwise_xor_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 2);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[3], &_0, shift_left_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 1);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[4], &_0, shift_right_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 7);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[5], &_0, mod_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, concatNatives)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *s = NULL;
	zend_bool b;
	double d;
	char c;
	zval *i_param = NULL, *c_param = NULL, *d_param = NULL, *b_param = NULL, s_zv, _0, _1;
	zend_long i;

	ZVAL_UNDEF(&s_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[5];
	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_LONG(i)
		Z_PARAM_ZVAL(c_param)
		Z_PARAM_DOUBLE(d)
		Z_PARAM_BOOL(b)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	i_param = ZEND_CALL_ARG(execute_data, 1);
	c_param = ZEND_CALL_ARG(execute_data, 2);
	d_param = ZEND_CALL_ARG(execute_data, 3);
	b_param = ZEND_CALL_ARG(execute_data, 4);
	c = zephir_get_charval(c_param);
	zephir_memory_observe(&s_zv);
	ZVAL_STR_COPY(&s_zv, s);
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, i);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], &_0, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRINGL(&_1, &c, 1);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[1], &_1, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_DOUBLE(&_0, d);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[2], &_0, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_BOOL(&_0, b);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[3], &_0, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[4], &s_zv, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, arithmeticNatives)
{
	zend_bool b;
	double d;
	char c;
	zval *i_param = NULL, *c_param = NULL, *d_param = NULL, *b_param = NULL, _0;
	zend_long i;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[4];
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_LONG(i)
		Z_PARAM_ZVAL(c_param)
		Z_PARAM_DOUBLE(d)
		Z_PARAM_BOOL(b)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(4, 0, &i_param, &c_param, &d_param, &b_param);
	c = zephir_get_charval(c_param);
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, i);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, c);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[1], &_0, sub_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_DOUBLE(&_0, d);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[2], &_0, mul_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_BOOL(&_0, b);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[3], &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, concatCount)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("count"), &_zephir_sprop_cache[0], v, concat_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, addCount)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("count"), &_zephir_sprop_cache[0], v, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, divCount)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("count"), &_zephir_sprop_cache[0], v, div_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, concatText)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("text"), &_zephir_sprop_cache[0], v, concat_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, addText)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("text"), &_zephir_sprop_cache[0], v, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, concatBound)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("bound"), &_zephir_sprop_cache[0], v, concat_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Stub_Issue2797, addBound)
{
	zval *v, v_sub;

	ZVAL_UNDEF(&v_sub);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &v);
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("bound"), &_zephir_sprop_cache[0], v, add_function);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Changes the property while the right-hand side is evaluated: PHP
 * evaluates it before it reads the property.
 */
PHP_METHOD(Stub_Issue2797, bump)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZVAL_UNDEF(&_0);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "bumped");
	zephir_update_static_property_cached(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_STRING("!");
}

PHP_METHOD(Stub_Issue2797, concatBump)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_CALL_SELF_CACHED(&_0, "bump", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], &_0, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, bumpNumber)
{
	zval _0;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 10);
	zephir_update_static_property_cached(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_LONG(3);
}

PHP_METHOD(Stub_Issue2797, mulBump)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_CALL_SELF_CACHED(&_0, "bumpNumber", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], &_0, mul_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, concatItself)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_memory_observe(&_0);
	zephir_read_static_property_cached(&_0, stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[1], &_0, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, addItself)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_memory_observe(&_0);
	zephir_read_static_property_cached(&_0, stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[1], &_0, add_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Issue2797, concatAfterRead)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval before, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	zephir_memory_observe(&before);
	zephir_read_static_property_cached(&before, stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[0], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "x");
	zephir_static_property_assign_op(stub_issue2797_ce, stub_issue2797_ce, SL("value"), &_zephir_sprop_cache[1], &_0, concat_function);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&before);
}

void zephir_init_static_properties_Stub_Issue2797()
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
		ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_static_property_cached(stub_issue2797_ce, stub_issue2797_ce, SL("shared"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

