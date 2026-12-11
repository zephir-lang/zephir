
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
#include "kernel/string.h"
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/operators.h"
#include "kernel/math.h"
#include "kernel/object.h"
#include "kernel/concat.h"
#include "kernel/fcall.h"


ZEPHIR_INIT_CLASS(Stub_Fasta)
{
	ZEPHIR_REGISTER_CLASS(Stub, Fasta, stub, fasta, stub_fasta_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Stub_Fasta, fastaRepeat)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[26];
	zend_bool _11, _12;
	zval _3, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, seqi, i = 0;
	zend_string *seq = NULL;
	zval *n, n_sub, seq_zv, len, j, k, l, block, str, lines, _0, _1, _2, _4, _9, _10, _14, _6$$3, _7$$3, _8$$3, _13$$6, _15$$7, _16$$7, _17$$7, _18$$7;

	ZVAL_UNDEF(&n_sub);
	ZVAL_UNDEF(&seq_zv);
	ZVAL_UNDEF(&len);
	ZVAL_UNDEF(&j);
	ZVAL_UNDEF(&k);
	ZVAL_UNDEF(&l);
	ZVAL_UNDEF(&block);
	ZVAL_UNDEF(&str);
	ZVAL_UNDEF(&lines);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_13$$6);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_16$$7);
	ZVAL_UNDEF(&_17$$7);
	ZVAL_UNDEF(&_18$$7);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(n)
		Z_PARAM_STR(seq)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 26, __func__);
	n = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&seq_zv);
	ZVAL_STR_COPY(&seq_zv, seq);
	seqi = 0;
	ZEPHIR_INIT_VAR(&len);
	ZVAL_LONG(&len, zephir_fast_strlen_ev(&seq_zv));
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_mul_zval_long(&_1, &len, 60);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	zephir_add_zval_long(&_2, &_1, 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(&_0, zephir_get_intval(&_2), 1);
	zephir_get_arrval(&_3, &_0);
	ZEPHIR_INIT_VAR(&str);
	zephir_fast_join(&str, &seq_zv, &_3);
	ZEPHIR_INIT_VAR(&_4);
	ZEPHIR_INIT_NVAR(&_1);
	mul_function(&_1, &len, &len);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(&_4, zephir_get_intval(&_1), 1);
	zephir_get_arrval(&_5, &_4);
	ZEPHIR_CPY_WRT(&lines, &_5);
	ZEPHIR_INIT_VAR(&j);
	mul_function(&j, &len, &len);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	i = zephir_get_intval(&j);
	while (1) {
		if (ZEPHIR_LE_LONG(&j, -1)) {
			break;
		}
		SEPARATE_ZVAL(&j);
		zephir_decrement(&j);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_6$$3);
		zephir_mul_zval_long(&_6$$3, &j, 60);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZVAL_LONG(&_7$$3, 60);
		ZEPHIR_INIT_NVAR(&_8$$3);
		zephir_substr(&_8$$3, &str, zephir_get_intval(&_6$$3), 60 , 0);
		zephir_array_update_zval(&lines, &j, &_8$$3, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&j);
	ZVAL_LONG(&j, 0);
	ZEPHIR_INIT_VAR(&_9);
	zephir_div_zval_long(&_9, n, 60);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&l);
	ZVAL_DOUBLE(&l, zephir_floor(&_9));
	ZEPHIR_INIT_VAR(&_10);
	zephir_div_zval_long(&_10, &l, i);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&k);
	ZVAL_DOUBLE(&k, zephir_floor(&_10));
	ZEPHIR_INIT_VAR(&block);
	zephir_fast_join_str(&block, SL("\n"), &lines);
	while (1) {
		_11 = ZEPHIR_LT(&j, &k);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(_11)) {
			break;
		}
		zend_print_zval(&block, 0);
		SEPARATE_ZVAL(&j);
		zephir_increment(&j);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&j);
	ZVAL_LONG(&j, 0);
	ZEPHIR_INIT_NVAR(&k);
	zephir_mod_zval_long(&k, &l, i);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	while (1) {
		_12 = ZEPHIR_LT(&j, &k);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(_12)) {
			break;
		}
		ZEPHIR_OBS_NVAR(&_13$$6);
		zephir_array_fetch(&_13$$6, &lines, &j, PH_NOISY, "stub/fasta.zep", 38);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zend_print_zval(&_13$$6, 0);
		SEPARATE_ZVAL(&j);
		zephir_increment(&j);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_14);
	zephir_mod_zval_long(&_14, n, 60);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_GT_LONG(&_14, 0)) {
		zephir_memory_observe(&_15$$7);
		zephir_array_fetch(&_15$$7, &lines, &k, PH_NOISY, "stub/fasta.zep", 43);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_16$$7);
		zephir_mod_zval_long(&_16$$7, n, 60);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZVAL_LONG(&_17$$7, 0);
		ZEPHIR_INIT_VAR(&_18$$7);
		zephir_substr(&_18$$7, &_15$$7, 0 , zephir_get_intval(&_16$$7), 0);
		zend_print_zval(&_18$$7, 0);
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Stub_Fasta, fastRandom)
{

}

PHP_METHOD(Stub_Fasta, main)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *n, n_sub, alu, iub, homoSap, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&n_sub);
	ZVAL_UNDEF(&alu);
	ZVAL_UNDEF(&iub);
	ZVAL_UNDEF(&homoSap);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[15];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(n)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &n);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_SSSSSSS(&_0, "GGCCGGGCGCGGTGGCTCACGCCTGTAATCCCAGCACTTTGG", "GAGGCCGAGGCGGGCGGATCACCTGAGGTCAGGAGTTCGAGA", "CCAGCCTGGCCAACATGGTGAAACCCCGTCTCTACTAAAAAT", "ACAAAAATTAGCCGGGCGTGGTGGCGCGCGCCTGTAATCCCA", "GCTACTCGGGAGGCTGAGGCAGGAGAATCGCTTGAACCCGGG", "AGGCGGAGGTTGCAGTGAGCCGAGATCGCGCCACTGCACTCC", "AGCCTGGGCGACAGAGCGAGACTCCGTCTCAAAAA");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&alu, &_0);
	ZEPHIR_INIT_VAR(&iub);
	zephir_create_array(&iub, 15, 0);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[0], "a"), 0.27);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[1], "c"), 0.12);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[2], "g"), 0.12);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[3], "t"), 0.27);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[4], "B"), 0.02);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[5], "D"), 0.02);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[6], "H"), 0.02);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[7], "K"), 0.02);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[8], "M"), 0.02);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[9], "N"), 0.02);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[10], "R"), 0.02);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[11], "S"), 0.02);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[12], "V"), 0.02);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[13], "W"), 0.02);
	zephir_array_add_key_double(&iub, ZEPHIR_INTERNED(_zephir_interned[14], "Y"), 0.02);
	ZEPHIR_INIT_VAR(&homoSap);
	zephir_create_array(&homoSap, 4, 0);
	zephir_array_add_key_double(&homoSap, ZEPHIR_INTERNED(_zephir_interned[0], "a"), 0.3029549426680);
	zephir_array_add_key_double(&homoSap, ZEPHIR_INTERNED(_zephir_interned[1], "c"), 0.1979883004921);
	zephir_array_add_key_double(&homoSap, ZEPHIR_INTERNED(_zephir_interned[2], "g"), 0.1975473066391);
	zephir_array_add_key_double(&homoSap, ZEPHIR_INTERNED(_zephir_interned[3], "t"), 0.3015094502008);
	php_printf("%s", ">ONE Homo sapiens alu");
	ZEPHIR_INIT_VAR(&_1);
	zephir_mul_zval_long(&_1, n, 2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fastaRepeat", &_zephir_call_cache[0], &_1, &alu);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

