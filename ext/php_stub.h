
/* This file was generated automatically by Zephir do not modify it! */

#ifndef PHP_STUB_H
#define PHP_STUB_H 1

#ifdef PHP_WIN32
#define ZEPHIR_RELEASE 1
#endif

#include "kernel/globals.h"

#define PHP_STUB_NAME        "Test Extension"
#define PHP_STUB_VERSION     "1.0.0"
#define PHP_STUB_EXTNAME     "stub"
#define PHP_STUB_AUTHOR      "Phalcon Team and contributors"
#define PHP_STUB_ZEPVERSION  "1.11.0-$Id$"
#define PHP_STUB_DESCRIPTION "Description <b>test</b> for<br/>Test Extension."

#define ZEPHIR_GENERATOR_ENABLED 1
#define ZEPHIR_GENERATOR_NAMESPACE "Stub"

#define ZEPHIR_BUFFER_ENABLED 1
#define ZEPHIR_BUFFER_NAMESPACE "Stub"

typedef struct _zephir_struct_db { 
	zend_bool my_setting_1;
	zend_ini_entry * zephir_ini_my_setting_1;
	zend_long my_setting_2;
	zend_ini_entry * zephir_ini_my_setting_2;
	double my_setting_3;
	zend_ini_entry * zephir_ini_my_setting_3;
} zephir_struct_db;

typedef struct _zephir_struct_orm { 
	zend_long cache_level;
	zend_ini_entry * zephir_ini_cache_level;
	zend_bool cache_enable;
	zend_ini_entry * zephir_ini_cache_enable;
	char * cache_prefix;
	char * zephir_owned_cache_prefix;
	zend_ini_entry * zephir_ini_cache_prefix;
	HashTable * ast_cache;
} zephir_struct_orm;

typedef struct _zephir_struct_extension { 
	zend_bool test_ini_variable;
	zend_ini_entry * zephir_ini_test_ini_variable;
} zephir_struct_extension;



ZEND_BEGIN_MODULE_GLOBALS(stub)

	int initialized;

	/** Function cache */
	HashTable *fcache;

	zephir_fcall_cache_entry *scache[ZEPHIR_MAX_CACHE_SLOTS];

	/* Inline property cache slots (issue #1902): [ce, offset, prop_info] per site */
	void *pcache[ZEPHIR_MAX_PROPERTY_CACHE_SLOTS * ZEPHIR_PROPERTY_CACHE_SLOT_SIZE];

	/* Cache enabled */
	unsigned int cache_enabled;

	/* The request this thread is serving: a call site's inline cache filled in an earlier one is stale (#2790) */
	uint64_t request_number;

	/* Max recursion control */
	unsigned int recursive_lock;

	/* Static variables of methods and functions, made by the first one a request runs (#941) */
	HashTable *static_variables;

	
	zephir_struct_db db;
	zephir_struct_orm orm;
	zephir_struct_extension extension;
	zend_bool my_setting_1;
	zend_ini_entry * zephir_ini_my_setting_1;
	zend_bool test_setting_1;
	zend_ini_entry * zephir_ini_test_setting_1;
	zend_long my_setting_2;
	zend_ini_entry * zephir_ini_my_setting_2;
	double my_setting_3;
	zend_ini_entry * zephir_ini_my_setting_3;
	char my_setting_4;
	zend_ini_entry * zephir_ini_my_setting_4;
	char * my_setting_5;
	char * zephir_owned_my_setting_5;
	zend_ini_entry * zephir_ini_my_setting_5;
	zend_ulong my_setting_6;
	zend_ini_entry * zephir_ini_my_setting_6;
	HashTable * my_setting_7;
	zend_bool module_setting;

ZEND_END_MODULE_GLOBALS(stub)

#ifdef ZTS
#include "TSRM.h"
#endif

ZEND_EXTERN_MODULE_GLOBALS(stub)

#ifdef ZTS
	#define ZEPHIR_GLOBAL(v) ZEND_MODULE_GLOBALS_ACCESSOR(stub, v)
#else
	#define ZEPHIR_GLOBAL(v) (stub_globals.v)
#endif

#ifdef ZTS
	ZEND_TSRMLS_CACHE_EXTERN()
	#define ZEPHIR_VGLOBAL ((zend_stub_globals *) (*((void ***) tsrm_get_ls_cache()))[TSRM_UNSHUFFLE_RSRC_ID(stub_globals_id)])
#else
	#define ZEPHIR_VGLOBAL &(stub_globals)
#endif

#define ZEPHIR_API ZEND_API

#define zephir_globals_def stub_globals
#define zend_zephir_globals_def zend_stub_globals

extern zend_module_entry stub_module_entry;
#define phpext_stub_ptr &stub_module_entry

#endif
