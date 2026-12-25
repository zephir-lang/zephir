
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
#include "kernel/static.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/object.h"
#include "kernel/generator.h"


ZEPHIR_INIT_CLASS(Stub_Issue941SecondUser)
{
	ZEPHIR_REGISTER_CLASS(Stub, Issue941SecondUser, stub, issue941seconduser, stub_issue941seconduser_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Issue941SecondUser, traitCounter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval n;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&n);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 0);
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&n));
}

PHP_METHOD(Stub_Issue941SecondUser, traitStatic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval n;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&n);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&n);
	ZVAL_NULL(&n);

	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 0);
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(Z_REFVAL_P(&n));
}

PHP_METHOD(Stub_Issue941SecondUser, traitGenerator)
{
	zval *this_ptr = getThis();
	zephir_generator_create(return_value, this_ptr, stub_issue941seconduser_ce, zep_Stub_Issue941SecondUser_zephir_gen_step_traitGenerator, 0);
	return;
}

PHP_METHOD(Stub_Issue941SecondUser, traitClosure)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, stub_109__closure_ce);
	zephir_create_closure_bound(return_value, &_0, NULL, stub_109__closure_ce, SL("__invoke"));
	RETURN_MM();
}

void zep_Stub_Issue941SecondUser_zephir_gen_step_traitGenerator(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext )
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *zephir_gen, zephir_gen_sub, n;
		ZVAL_UNDEF(&zephir_gen_sub);
	ZVAL_UNDEF(&n);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	ZEPHIR_OBS_NVAR(&n);
	ZVAL_NULL(&n);
	zephir_gen = zephir_gen_ext;
	/* Generator resume dispatch (issue #1849) */
	zephir_generator_slots_ensure(zephir_gen, 1);
	zephir_generator_restore_reference(zephir_gen, 0, &n);
	switch (zephir_generator_get_state(zephir_gen)) {
		case 1: goto zephir_yield_resume_1;
		case 2: goto zephir_yield_resume_2;
		default: break;
	}
	{
		static char zephir_static_site;
		if (!zephir_static_bind(&n, zephir_static_slot(execute_data->func, &zephir_static_site))) {
			ZEPHIR_INIT_NVAR(Z_REFVAL_P(&n));
			ZVAL_LONG(Z_REFVAL_P(&n), 0);
			zephir_static_init(&n, zephir_static_slot(execute_data->func, &zephir_static_site));
		}
	}
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_generator_yield(zephir_gen, NULL, Z_REFVAL_P(&n), 1);
	zephir_generator_slot_set(zephir_gen, 0, &n);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_1:;
	SEPARATE_ZVAL(Z_REFVAL_P(&n));
	zephir_increment(Z_REFVAL_P(&n));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_generator_yield(zephir_gen, NULL, Z_REFVAL_P(&n), 2);
	zephir_generator_slot_set(zephir_gen, 0, &n);
	ZEPHIR_MM_RESTORE();
	return;
	zephir_yield_resume_2:;
	zephir_generator_finish(zephir_gen, NULL);
	ZEPHIR_MM_RESTORE();
}

