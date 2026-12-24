PHP_ARG_ENABLE(%PROJECT_EXTNAME%, whether to enable %PROJECT_EXTNAME%, [ --enable-%PROJECT_EXTNAME%   Enable %PROJECT_CAMELIZE%])

if test "$PHP_%PROJECT_UPPER%" = "yes"; then

	%PROJECT_PACKAGE_DEPENDENCIES%

	if ! test "x%PROJECT_EXTRA_LIBS%" = "x"; then
		PHP_EVAL_LIBLINE(%PROJECT_EXTRA_LIBS%, %PROJECT_UPPER%_SHARED_LIBADD)
	fi

	AC_DEFINE(HAVE_%PROJECT_UPPER%, 1, [Whether you have %PROJECT_CAMELIZE%])
	%PROJECT_LOWER%_sources="%PROJECT_LOWER_SAFE%.c kernel/main.c kernel/memory.c kernel/exception.c kernel/debug.c kernel/backtrace.c kernel/object.c kernel/array.c kernel/string.c kernel/fcall.c kernel/require.c kernel/file.c kernel/operators.c kernel/math.c kernel/concat.c kernel/variables.c kernel/filter.c kernel/iterator.c kernel/time.c kernel/exit.c kernel/generator.c kernel/buffer.c kernel/static.c kernel/reference.c %FILES_COMPILED% %EXTRA_FILES_COMPILED%"
	%PROJECT_MODULE_NAME%PHP_NEW_EXTENSION(%PROJECT_LOWER%, $%PROJECT_LOWER%_sources, $ext_shared,, %PROJECT_EXTRA_CFLAGS%)
	PHP_ADD_BUILD_DIR([$ext_builddir/kernel/])
	for dir in "%PROJECT_BUILD_DIRS%"; do
		PHP_ADD_BUILD_DIR([$ext_builddir/$dir])
	done

	dnl Every Zephir extension carries its own copy of the kernel. PHP 8.5 and
	dnl later load extensions without RTLD_DEEPBIND, so a build that exports its
	dnl symbols would call the kernel of the Zephir extension loaded first.
	AS_CASE([$host_alias], [*linux*], [%PROJECT_UPPER%_SHARED_LIBADD="$%PROJECT_UPPER%_SHARED_LIBADD -Wl,-Bsymbolic"])
	PHP_SUBST(%PROJECT_UPPER%_SHARED_LIBADD)

	old_CPPFLAGS=$CPPFLAGS
	CPPFLAGS="$CPPFLAGS $INCLUDES"

	AC_CHECK_DECL(
		[HAVE_BUNDLED_PCRE],
		[
			AC_CHECK_HEADERS(
				[ext/pcre/php_pcre.h],
				[
					PHP_ADD_EXTENSION_DEP([%PROJECT_LOWER%], [pcre])
					AC_DEFINE([ZEPHIR_USE_PHP_PCRE], [1], [Whether PHP pcre extension is present at compile time])
				],
				,
				[[#include "main/php.h"]]
			)
		],
		,
		[[#include "php_config.h"]]
	)

	dnl kernel/buffer.c uses ext/json, built in unconditionally since PHP 8.0.
	dnl Probe for its header: php-src stopped declaring HAVE_JSON in 8.4.
	AC_CHECK_HEADERS(
		[ext/json/php_json.h],
		[
			PHP_ADD_EXTENSION_DEP([%PROJECT_LOWER%], [json])
		],
		,
		[[#include "main/php.h"]]
	)

	CPPFLAGS=$old_CPPFLAGS

	dnl Detection of zend_parse_arg_array(zval **) was removed; the inline
	dnl function has always taken zval** since PHP 7.0. ZEPHIR_Z_PARAM_ARRAY
	dnl now unconditionally feeds the zval* companion. See kernel/main.h.

	PHP_INSTALL_HEADERS([ext/%PROJECT_LOWER%], [%HEADERS_COMPILED%])

fi
