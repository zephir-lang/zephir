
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
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "ext/spl/spl_exceptions.h"
#include "kernel/exception.h"
#include "kernel/array.h"


/**
 * Arithmetic operations
 */
ZEPHIR_INIT_CLASS(Stub_Arithmetic)
{
	ZEPHIR_REGISTER_CLASS(Stub, Arithmetic, stub, arithmetic, stub_arithmetic_method_entry, 0);

	zend_declare_property_long(stub_arithmetic_ce, SL("tmp1"), 100, ZEND_ACC_PROTECTED);
	return SUCCESS;
}

PHP_METHOD(Stub_Arithmetic, intSum)
{
	zend_long a = 0, b = 0, c = 0;
	a = 1;
	b = 2;
	c = (a + b);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, int2Sum)
{
	zend_long a = 0, c = 0;
	a = 1;
	c = (a + 2);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intSumSimple)
{
	zend_long c = 0;
	c = 3;
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, boolSum)
{
	zend_bool a = 0, b = 0, c = 0;
	a = ((1) ? 1 : 0);
	b = ((2) ? 1 : 0);
	c = ((((zend_long) a + (zend_long) b)) ? 1 : 0);
	RETURN_BOOL(c);
}

PHP_METHOD(Stub_Arithmetic, bool2Sum)
{
	zend_bool a = 0, c = 0;
	a = ((1) ? 1 : 0);
	c = ((((zend_long) a + 2)) ? 1 : 0);
	RETURN_BOOL(c);
}

PHP_METHOD(Stub_Arithmetic, bool3Sum)
{
	zend_bool a = 0, c = 0;
	a = 1;
	c = ((((zend_long) a + (zend_long) 0)) ? 1 : 0);
	RETURN_BOOL(c);
}

PHP_METHOD(Stub_Arithmetic, boolSumSimple)
{
	zend_bool c = 0;
	c = ((3) ? 1 : 0);
	RETURN_BOOL(c);
}

PHP_METHOD(Stub_Arithmetic, boolSumExpression)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zend_bool a = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	a = 1;
	ZVAL_LONG(&_0, 0);
	ZEPHIR_CALL_FUNCTION(&_1, "exp", NULL, 4, &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_BOOL(&_2, a);
	zephir_add_function(return_value, &_2, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Arithmetic, doubleSum)
{
	double a = 0, b = 0, c = 0;
	a = (double) (1);
	b = (double) (2);
	c =  ((a + b));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, double2Sum)
{
	double a = 0, b = 0, c = 0;
	a =  (1.0);
	b =  (2.0);
	c =  ((a + b));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, doubleSumSimple)
{
	double c = 0;
	c = (double) (3);
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, doubleSum2Simple)
{
	double c = 0;
	c =  (3);
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, doubleSumExpression)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZVAL_LONG(&_0, 0);
	ZEPHIR_CALL_FUNCTION(&_1, "exp", NULL, 4, &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_DOUBLE(&_2, 1.0);
	zephir_add_function(return_value, &_2, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Arithmetic, doubleSumVarExpression)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	double a = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	a =  (1.0);
	ZVAL_LONG(&_0, 0);
	ZEPHIR_CALL_FUNCTION(&_1, "exp", NULL, 4, &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_DOUBLE(&_2, a);
	zephir_add_function(return_value, &_2, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Stub_Arithmetic, varSum)
{
	zend_long a = 0, b = 0, c = 0;
	a = 1;
	b = 2;
	c = (a + b);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, varSumSimple)
{
	zend_long c = 0;
	c = 3;
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intDoubleSum)
{
	double a = 0;
	zend_long b = 0, c = 0;
	a = (double) (1);
	b = 2;
	c = (long) ((a + (double) (b)));
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intDoubleSumSimple)
{
	zend_long c = 0;
	c = (long) (3);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, doubleIntSum)
{
	double a = 0, c = 0;
	zend_long b = 0;
	a = (double) (1);
	b = 2;
	c =  ((a + (double) (b)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, doubleIntSumSimple)
{
	double c = 0;
	c =  (3);
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, varIntSum)
{
	zend_long b = 0, c = 0, a = 0;
	a = 1;
	b = 2;
	c = (a + b);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intVarSum)
{
	zend_long b = 0, c = 0, a = 0;
	a = 1;
	b = 2;
	c = (b + a);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intVarImplicitCastSum)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_long c = 0;
	zval a, b, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&a);
	ZVAL_STRING(&a, "1");
	ZEPHIR_INIT_VAR(&b);
	ZVAL_STRING(&b, "2");
	ZEPHIR_INIT_VAR(&_0);
	zephir_add_function(&_0, &b, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	c = zephir_get_intval(&_0);
	RETURN_MM_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intVarImplicitCast2Sum)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_long b = 0, c = 0;
	zval a, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&a);
	ZVAL_STRING(&a, "1");
	b = 2;
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, b);
	ZEPHIR_INIT_VAR(&_1);
	zephir_add_function(&_1, &_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	c = zephir_get_intval(&_1);
	RETURN_MM_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complexSum)
{
	double c = 0;
	c =  (3);
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex2Sum)
{
	zend_long c = 0;
	c = ((zend_long) 1 + (zend_long) 1);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex3Sum)
{
	double c = 0;
	c =  (((double) ((zend_long) 1) + 1.0));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex4Sum)
{
	double c = 0;
	c =  ((1.0 + (double) ((zend_long) 1)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex5Sum)
{
	zend_long c = 0;
	c = (1 + (zend_long) 1);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex6Sum)
{
	zend_long c = 0;
	c = ((zend_long) 1 + 1);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex7Sum)
{
	zend_long b = 0, c = 0;
	zend_bool a = 0;
	a = ((1) ? 1 : 0);
	b = 2;
	c = ((zend_long) a + b);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex9Sum)
{
	zend_long b = 0, c = 0;
	zend_bool a = 0;
	a = ((1) ? 1 : 0);
	b = 2;
	c = (b + (zend_long) a);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex10Sum)
{
	double c = 0;
	zend_long b = 0;
	zend_bool a = 0;
	a = ((1.0 != 0.0) ? 1 : 0);
	b = 2;
	c = (double) ((b + (zend_long) a));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex11Sum)
{
	double c = 0;
	zend_long b = 0;
	zend_bool a = 0;
	a = ((1) ? 1 : 0);
	b = (long) (2.0);
	c = (double) ((b + (zend_long) a));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex12Sum)
{
	zend_long b = 0, c = 0;
	zend_bool a = 0;
	a = ((1) ? 1 : 0);
	b = (long) (2.0);
	c = (b + (zend_long) a);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex13Sum)
{
	zend_long c = 0;
	zend_bool a = 0, b = 0;
	a = ((1) ? 1 : 0);
	b = ((2.0 != 0.0) ? 1 : 0);
	c = ((zend_long) b + (zend_long) a);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex14Sum)
{
	zend_bool b = 0;
	zend_long a = 0, c = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	c = ((zend_long) b + a);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex15Sum)
{
	zend_bool c = 0;
	double b = 0;
	zend_long a = 0;
	a = 1;
	b =  (2.0);
	c = (((b + (double) (a)) != 0.0) ? 1 : 0);
	RETURN_BOOL(c);
}

PHP_METHOD(Stub_Arithmetic, complex16Sum)
{
	double b = 0, c = 0;
	zend_long a = 0;
	a = 1;
	b =  (2.0);
	c =  ((b + (double) (a)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex17Sum)
{
	double c = 0;
	zend_bool b = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	c = (double) ((a + (zend_long) b));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex18Sum)
{
	zend_bool b = 0;
	double d = 0, c = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((a + (zend_long) b));
	c =  (((double) ((a + (zend_long) b)) + d));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex19Sum)
{
	zend_bool b = 0;
	double d = 0, c = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((a + (zend_long) b));
	c =  ((((double) (a) + d) + (double) ((zend_long) b)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex20Sum)
{
	zend_bool b = 0;
	double d = 0, c = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((a + (zend_long) b));
	c =  ((((d + d) + d) + d));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex21Sum)
{
	zend_bool b = 0;
	double d = 0, c = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((a + (zend_long) b));
	c =  (((((((((double) ((zend_long) b) + d) + (double) ((zend_long) b)) + d) + d) + (double) ((zend_long) b)) + d) + (double) ((zend_long) b)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex22Sum)
{
	double d = 0, c = 0;
	zend_long a = 0, b = 0;
	a = 1;
	b = (long) (2.0);
	d = (double) ((a + b));
	c =  (((((((((double) (b) + d) + d) + d) + d) + (double) (b)) + d) + (double) (b)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex23Sum)
{
	double d = 0;
	zend_bool b = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((a + (zend_long) b));
	RETURN_DOUBLE(d);
}

PHP_METHOD(Stub_Arithmetic, complex24Sum)
{
	zend_bool b = 0;
	double d = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((((1 + a) + (zend_long) 0) + (zend_long) b));
	RETURN_DOUBLE(d);
}

PHP_METHOD(Stub_Arithmetic, addSum1)
{
	zend_long a = 0;
	a = 0;
	a += 10;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum2)
{
	zend_long a = 0;
	a = 0;
	a += 0;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum2b)
{
	zend_long a = 0;
	a = 5;
	a += 0;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum3)
{
	zend_long a = 0;
	a = 0;
	a += 1;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum4)
{
	zend_long a = 0;
	a = 0;
	a += 0;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum5)
{
	zend_long a = 0;
	a = 0;
	a += (long) (1.0);
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum6)
{
	zend_long a = 0;
	a = 0;
	a += (long) (1.0);
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum7)
{
	double a = 0;
	a =  (0.0);
	a += (double) (10);
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, addSum8)
{
	double a = 0;
	a =  (0.0);
	a += 0.0;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, addSum8b)
{
	double a = 0;
	a =  (6.3);
	a += 0.0;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, addSum9)
{
	double a = 0;
	a =  (0.0);
	a += 1;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, addSum10)
{
	double a = 0;
	a =  (0.0);
	a += 0;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, addSum11)
{
	double a = 0;
	a =  (0.0);
	a +=  (1.0);
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, addSum12)
{
	zend_long a = 0, b = 0;
	a = 0;
	b = 10;
	a += b;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum13)
{
	zend_bool b = 0;
	zend_long a = 0;
	a = 0;
	b = 1;
	a += b;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum14)
{
	zend_bool b = 0;
	zend_long a = 0;
	a = 0;
	b = 0;
	a += b;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum15)
{
	double b = 0;
	zend_long a = 0;
	a = 0;
	b =  (1.0);
	a += (long) b;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum16)
{
	double a = 0, b = 0;
	a =  (0.0);
	b =  (10.0);
	a +=  b;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, addSum17)
{
	zend_bool b = 0;
	double a = 0;
	a =  (0.0);
	b = 1;
	a += (double) b;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, addSum18)
{
	zend_bool b = 0;
	double a = 0;
	a =  (0.0);
	b = 0;
	a += (double) b;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, addSum19)
{
	zend_long b = 0;
	double a = 0;
	a =  (0.0);
	b = 1;
	a += (double) b;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, addSum20)
{
	zend_long a = 0, b = 0;
	a = (long) (0.0);
	b = 1;
	a += b;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum21)
{
	zend_long b = 0;
	double a = 0;
	a =  (0.0);
	b = 1;
	a += (double) b;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, addSum22)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_long b = 0;
	zval a, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&a);
	ZVAL_DOUBLE(&a, 0.0);
	b = 1;
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, b);
	ZEPHIR_INIT_VAR(&_1);
	zephir_add_function(&_1, &a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&a, &_1);
	RETURN_CCTOR(&a);
}

PHP_METHOD(Stub_Arithmetic, addSum23)
{
	zend_long a = 0;
	a = 1;
	a += 1024;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, addSum24)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a = NULL, a_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_SEPARATE_PARAM(a);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, 1024);
	ZEPHIR_INIT_VAR(&_1);
	zephir_add_function(&_1, a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(a, &_1);
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Arithmetic, intSub)
{
	zend_long a = 0, b = 0, c = 0;
	a = 1;
	b = 2;
	c = (a - b);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intLetSub)
{
	zend_long b = 0, c = 0;
	c = 1;
	b = 2;
	c -= b;
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intSub2)
{
	zend_long a = 0, c = 0;
	a = 1;
	c = (a - 2);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intSubSimple)
{
	zend_long c = 0;
	c = -1;
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, boolSub)
{
	zend_bool a = 0, b = 0, c = 0;
	a = ((1) ? 1 : 0);
	b = ((2) ? 1 : 0);
	c = ((((zend_long) a - (zend_long) b)) ? 1 : 0);
	RETURN_BOOL(c);
}

PHP_METHOD(Stub_Arithmetic, bool2Sub)
{
	zend_bool a = 0, c = 0;
	a = ((1) ? 1 : 0);
	c = ((((zend_long) a - 2)) ? 1 : 0);
	RETURN_BOOL(c);
}

PHP_METHOD(Stub_Arithmetic, bool3Sub)
{
	zend_bool a = 0, c = 0;
	a = 1;
	c = ((((zend_long) a - (zend_long) 0)) ? 1 : 0);
	RETURN_BOOL(c);
}

PHP_METHOD(Stub_Arithmetic, bool4Sub)
{
	zend_bool a = 0, c = 0;
	a = 1;
	c = ((((zend_long) a - (zend_long) 1)) ? 1 : 0);
	RETURN_BOOL(c);
}

PHP_METHOD(Stub_Arithmetic, boolSubSimple)
{
	zend_bool c = 0;
	c = ((-1) ? 1 : 0);
	RETURN_BOOL(c);
}

PHP_METHOD(Stub_Arithmetic, doubleSub)
{
	double a = 0, b = 0, c = 0;
	a = (double) (1);
	b = (double) (2);
	c =  ((a - b));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, double2Sub)
{
	double a = 0, b = 0, c = 0;
	a =  (1.0);
	b =  (2.0);
	c =  ((a - b));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, doubleSubSimple)
{
	double c = 0;
	c = (double) (-1);
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, doubleSub2Simple)
{
	double c = 0;
	c =  (-1);
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, varSub)
{
	zend_long a = 0, b = 0, c = 0;
	a = 1;
	b = 2;
	c = (a - b);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, varSubSimple)
{
	zend_long c = 0;
	c = -1;
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intDoubleSub)
{
	double a = 0;
	zend_long b = 0, c = 0;
	a = (double) (1);
	b = 2;
	c = (long) ((a - (double) (b)));
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intDoubleSubSimple)
{
	zend_long c = 0;
	c = (long) (-1);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, doubleIntSub)
{
	double a = 0, c = 0;
	zend_long b = 0;
	a = (double) (1);
	b = 2;
	c =  ((a - (double) (b)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, doubleIntSubSimple)
{
	double c = 0;
	c =  (-1);
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, varIntSub)
{
	zend_long b = 0, c = 0, a = 0;
	a = 1;
	b = 2;
	c = (a - b);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intVarSub)
{
	zend_long b = 0, c = 0, a = 0;
	a = 1;
	b = 2;
	c = (b - a);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intVarImplicitCastSub)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_long c = 0;
	zval a, b, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&b);
	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&a);
	ZVAL_STRING(&a, "1");
	ZEPHIR_INIT_VAR(&b);
	ZVAL_STRING(&b, "2");
	ZEPHIR_INIT_VAR(&_0);
	zephir_sub_function(&_0, &b, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	c = zephir_get_intval(&_0);
	RETURN_MM_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, intVarImplicitCast2Sub)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_long b = 0, c = 0;
	zval a, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&a);
	ZVAL_STRING(&a, "1");
	b = 2;
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, b);
	ZEPHIR_INIT_VAR(&_1);
	zephir_sub_function(&_1, &_0, &a);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	c = zephir_get_intval(&_1);
	RETURN_MM_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complexSub)
{
	double c = 0;
	c =  (1);
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex2Sub)
{
	zend_long c = 0;
	c = ((zend_long) 1 - (zend_long) 1);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex3Sub)
{
	double c = 0;
	c =  (((double) ((zend_long) 1) - 1.0));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex4Sub)
{
	double c = 0;
	c =  ((1.0 - (double) ((zend_long) 1)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex5Sub)
{
	zend_long c = 0;
	c = (1 - (zend_long) 1);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex6Sub)
{
	zend_long c = 0;
	c = ((zend_long) 1 - 1);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex7Sub)
{
	zend_long b = 0, c = 0;
	zend_bool a = 0;
	a = ((1) ? 1 : 0);
	b = 2;
	c = ((zend_long) a - b);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex9Sub)
{
	zend_long b = 0, c = 0;
	zend_bool a = 0;
	a = ((1) ? 1 : 0);
	b = 2;
	c = (b - (zend_long) a);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex10Sub)
{
	double c = 0;
	zend_long b = 0;
	zend_bool a = 0;
	a = ((1.0 != 0.0) ? 1 : 0);
	b = 2;
	c = (double) ((b - (zend_long) a));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex11Sub)
{
	double c = 0;
	zend_long b = 0;
	zend_bool a = 0;
	a = ((1) ? 1 : 0);
	b = (long) (2.0);
	c = (double) ((b - (zend_long) a));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex12Sub)
{
	zend_long b = 0, c = 0;
	zend_bool a = 0;
	a = ((1) ? 1 : 0);
	b = (long) (2.0);
	c = (b - (zend_long) a);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex13Sub)
{
	zend_long c = 0;
	zend_bool a = 0, b = 0;
	a = ((1) ? 1 : 0);
	b = ((2.0 != 0.0) ? 1 : 0);
	c = ((zend_long) b - (zend_long) a);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex14Sub)
{
	zend_bool b = 0;
	zend_long a = 0, c = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	c = ((zend_long) b - a);
	RETURN_LONG(c);
}

PHP_METHOD(Stub_Arithmetic, complex15Sub)
{
	zend_bool c = 0;
	double b = 0;
	zend_long a = 0;
	a = 1;
	b =  (2.0);
	c = (((b - (double) (a)) != 0.0) ? 1 : 0);
	RETURN_BOOL(c);
}

PHP_METHOD(Stub_Arithmetic, complex16Sub)
{
	double b = 0, c = 0;
	zend_long a = 0;
	a = 1;
	b =  (2.0);
	c =  ((b - (double) (a)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex17Sub)
{
	double c = 0;
	zend_bool b = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	c = (double) ((a - (zend_long) b));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex18Sub)
{
	zend_bool b = 0;
	double d = 0, c = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((a - (zend_long) b));
	c =  (((double) ((a - (zend_long) b)) - d));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex19Sub)
{
	zend_bool b = 0;
	double d = 0, c = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((a - (zend_long) b));
	c =  ((((double) (a) - d) - (double) ((zend_long) b)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex20Sub)
{
	zend_bool b = 0;
	double d = 0, c = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((a - (zend_long) b));
	c =  ((((d - d) - d) - d));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex21Sub)
{
	zend_bool b = 0;
	double d = 0, c = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((a - (zend_long) b));
	c =  (((((((((double) ((zend_long) b) - d) - (double) ((zend_long) b)) - d) - d) - (double) ((zend_long) b)) - d) - (double) ((zend_long) b)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex22Sub)
{
	double d = 0, c = 0;
	zend_long a = 0, b = 0;
	a = 1;
	b = (long) (2.0);
	d = (double) ((a - b));
	c =  (((((((((double) (b) - d) - d) - d) - d) - (double) (b)) - d) - (double) (b)));
	RETURN_DOUBLE(c);
}

PHP_METHOD(Stub_Arithmetic, complex23Sub)
{
	double d = 0;
	zend_bool b = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((a - (zend_long) b));
	RETURN_DOUBLE(d);
}

PHP_METHOD(Stub_Arithmetic, complex24Sub)
{
	zend_bool b = 0;
	double d = 0;
	zend_long a = 0;
	a = 1;
	b = ((2.0 != 0.0) ? 1 : 0);
	d = (double) ((((1 - a) - (zend_long) 0) - (zend_long) b));
	RETURN_DOUBLE(d);
}

PHP_METHOD(Stub_Arithmetic, sub1)
{
	zend_long a = 0;
	a = 0;
	a -= 10;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub2)
{
	zend_long a = 0;
	a = 0;
	a -= 0;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub2b)
{
	zend_long a = 0;
	a = 5;
	a -= 0;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub3)
{
	zend_long a = 0;
	a = 0;
	a -= 1;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub4)
{
	zend_long a = 0;
	a = 0;
	a -= 0;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub5)
{
	zend_long a = 0;
	a = 0;
	a -= (long) (1.0);
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub6)
{
	zend_long a = 0;
	a = 0;
	a -= (long) (1.0);
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub7)
{
	double a = 0;
	a =  (0.0);
	a -= (double) (10);
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, sub8)
{
	double a = 0;
	a =  (0.0);
	a -= 0.0;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, sub8b)
{
	double a = 0;
	a =  (6.3);
	a -= 0.0;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, sub9)
{
	double a = 0;
	a =  (0.0);
	a -= 1;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, sub10)
{
	double a = 0;
	a =  (0.0);
	a -= 0;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, sub11)
{
	double a = 0;
	a =  (0.0);
	a -=  (1.0);
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, sub12)
{
	zend_long a = 0, b = 0;
	a = 0;
	b = 10;
	a -= b;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub13)
{
	zend_bool b = 0;
	zend_long a = 0;
	a = 0;
	b = 1;
	a -= b;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub14)
{
	zend_bool b = 0;
	zend_long a = 0;
	a = 0;
	b = 0;
	a -= b;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub15)
{
	double b = 0;
	zend_long a = 0;
	a = 0;
	b =  (1.0);
	a -= (long) b;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub16)
{
	double a = 0, b = 0;
	a =  (0.0);
	b =  (10.0);
	a -=  b;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, sub17)
{
	zend_bool b = 0;
	double a = 0;
	a =  (0.0);
	b = 1;
	a -= (double) b;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, sub18)
{
	zend_bool b = 0;
	double a = 0;
	a =  (0.0);
	b = 0;
	a -= (double) b;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, sub19)
{
	zend_long b = 0;
	double a = 0;
	a =  (0.0);
	b = 1;
	a -= (double) b;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, sub20)
{
	zend_long a = 0, b = 0;
	a = (long) (0.0);
	b = 1;
	a -= b;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub21)
{
	zend_long b = 0;
	double a = 0;
	a =  (0.0);
	b = 1;
	a -= (double) b;
	RETURN_DOUBLE(a);
}

PHP_METHOD(Stub_Arithmetic, sub22)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_long b = 0;
	zval a, _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&a);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&a);
	ZVAL_DOUBLE(&a, 0.0);
	b = 1;
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, b);
	ZEPHIR_INIT_VAR(&_1);
	zephir_sub_function(&_1, &a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&a, &_1);
	RETURN_CCTOR(&a);
}

PHP_METHOD(Stub_Arithmetic, sub23)
{
	zend_long a = 0;
	a = 1;
	a -= 1024;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, sub24)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a = NULL, a_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_SEPARATE_PARAM(a);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, 1024);
	ZEPHIR_INIT_VAR(&_1);
	zephir_sub_function(&_1, a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(a, &_1);
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Arithmetic, mul1)
{
	zend_long a;
	a = 1;
	a *= 5;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, mul2)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *a = NULL, a_sub, _0, _1;

	ZVAL_UNDEF(&a_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &a);
	ZEPHIR_SEPARATE_PARAM(a);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, 5);
	ZEPHIR_INIT_VAR(&_1);
	mul_function(&_1, a, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(a, &_1);
	RETVAL_ZVAL(a, 1, 0);
	RETURN_MM();
}

PHP_METHOD(Stub_Arithmetic, mul3)
{
	zend_long a;
	a = 1;
	a *= 1024;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, less1)
{
	zend_long a, b;
	a = 1;
	b = 2;
	RETURN_BOOL(a < b);
}

PHP_METHOD(Stub_Arithmetic, less2)
{
	zend_long a, b;
	a = 2;
	b = 1;
	RETURN_BOOL(a < b);
}

PHP_METHOD(Stub_Arithmetic, less3)
{
	zval *a, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	RETURN_BOOL(ZEPHIR_LT_LONG(a, 5));
}

PHP_METHOD(Stub_Arithmetic, less4)
{
	zval *a, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	RETURN_BOOL(ZEPHIR_LT_DOUBLE(a, 5.0));
}

PHP_METHOD(Stub_Arithmetic, greater1)
{
	zend_long a, b;
	a = 1;
	b = 2;
	RETURN_BOOL(a > b);
}

PHP_METHOD(Stub_Arithmetic, greater2)
{
	zend_long a, b;
	a = 2;
	b = 1;
	RETURN_BOOL(a > b);
}

PHP_METHOD(Stub_Arithmetic, greater3)
{
	zval *a, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	RETURN_BOOL(ZEPHIR_GT_LONG(a, 5));
}

PHP_METHOD(Stub_Arithmetic, greater4)
{
	zval *a, a_sub;

	ZVAL_UNDEF(&a_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(a)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &a);
	RETURN_BOOL(ZEPHIR_GT_DOUBLE(a, 5.0));
}

PHP_METHOD(Stub_Arithmetic, letStatementIntMinus)
{
	zend_long a = 0;
	a = -1;
	RETURN_LONG(a);
}

PHP_METHOD(Stub_Arithmetic, declaredIntMinus)
{
	zend_long a;
	a = -1;
	RETURN_LONG(a);
}

/**
 * Boolean var can`t be -1 when we set -1
 */
PHP_METHOD(Stub_Arithmetic, letStatementBoolMinus)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool a = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *b, b_sub, _0;

	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &b);
	ZEPHIR_INIT_VAR(&_0);
	zephir_negate(&_0, b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	a = zephir_is_true(&_0);
	RETURN_MM_BOOL(a);
}

PHP_METHOD(Stub_Arithmetic, letStatementVarMinus)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *b, b_sub, a;

	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&a);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &b);
	ZEPHIR_INIT_VAR(&a);
	zephir_negate(&a, b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&a);
}

PHP_METHOD(Stub_Arithmetic, div1)
{
	zend_long a;
	a = 100;
	zephir_div_long_long(return_value, ((a - 1)), 4);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	return;
}

PHP_METHOD(Stub_Arithmetic, div2)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "tmp1"), 16, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 1);
	ZEPHIR_INIT_VAR(&_2);
	zephir_sub_function(&_2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_div_zval_long(return_value, &_2, 4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/812
 */
PHP_METHOD(Stub_Arithmetic, absParam)
{
	zval *val_param = NULL;
	zend_ulong val;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(val)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &val_param);
	if (UNEXPECTED(Z_TYPE_P(val_param) != IS_LONG)) {
		zephir_throw_exception_string(spl_ce_InvalidArgumentException, SL("Parameter 'val' must be of the type uint"));
		RETURN_NULL();
	}
	val = ZEND_ABS(Z_LVAL_P(val_param));
	RETURN_LONG(val);
}

PHP_METHOD(Stub_Arithmetic, negativeInt)
{
	zval *val_param = NULL;
	zend_long val;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(val)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &val_param);
	RETURN_LONG(val);
}

PHP_METHOD(Stub_Arithmetic, negativeLong)
{
	zval *val_param = NULL;
	zend_long val;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(val)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &val_param);
	RETURN_LONG(val);
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2010
 * Adding a dynamic operand to a long must keep int64 precision
 * (no implicit promotion to double via zephir_get_numberval).
 */
PHP_METHOD(Stub_Arithmetic, longPlusVar)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_long n = 0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *b, b_sub, _0, _1;

	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &b);
	n = 1000000000000000000;
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, n);
	ZEPHIR_INIT_VAR(&_1);
	zephir_add_function(&_1, &_0, b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	n = zephir_get_intval(&_1);
	RETURN_MM_LONG(n);
}

PHP_METHOD(Stub_Arithmetic, longLiteralPlusVar)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *b, b_sub, _0;

	ZVAL_UNDEF(&b_sub);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &b);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_LONG(&_0, 1000000000000000000);
	zephir_add_function(return_value, &_0, b);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * @issue https://github.com/zephir-lang/zephir/issues/2010
 * Shift/or precedence must match PHP (HOTP truncation).
 */
PHP_METHOD(Stub_Arithmetic, shiftOrPrecedence)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long offset, code = 0;
	zval *hmac, hmac_sub, *offset_param = NULL, _0, _1, _2, _3, _4, _5;

	ZVAL_UNDEF(&hmac_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(hmac)
		Z_PARAM_LONG(offset)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 2, 0, &hmac, &offset_param);
	zephir_memory_observe(&_0);
	zephir_array_fetch_long(&_0, hmac, (offset + 0), PH_NOISY, "stub/arithmetic.zep", 1511);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, 0x7F);
	ZEPHIR_INIT_VAR(&_2);
	zephir_bitwise_and_function(&_2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 24);
	ZEPHIR_INIT_VAR(&_3);
	zephir_shift_left_function(&_3, &_2, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_long(&_0, hmac, (offset + 1), PH_NOISY, "stub/arithmetic.zep", 1511);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 0xFF);
	ZEPHIR_INIT_NVAR(&_2);
	zephir_bitwise_and_function(&_2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 16);
	ZEPHIR_INIT_VAR(&_4);
	zephir_shift_left_function(&_4, &_2, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_bitwise_or_function(&_1, &_3, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_long(&_0, hmac, (offset + 2), PH_NOISY, "stub/arithmetic.zep", 1511);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_LONG(&_3, 0xFF);
	ZEPHIR_INIT_NVAR(&_2);
	zephir_bitwise_and_function(&_2, &_0, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_LONG(&_3, 8);
	ZEPHIR_INIT_NVAR(&_4);
	zephir_shift_left_function(&_4, &_2, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_3);
	zephir_bitwise_or_function(&_3, &_1, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_long(&_0, hmac, (offset + 3), PH_NOISY, "stub/arithmetic.zep", 1511);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_LONG(&_1, 0xFF);
	ZEPHIR_INIT_NVAR(&_2);
	zephir_bitwise_and_function(&_2, &_0, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	zephir_bitwise_or_function(&_5, &_3, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	code = zephir_get_intval(&_5);
	RETURN_MM_LONG(code);
}

