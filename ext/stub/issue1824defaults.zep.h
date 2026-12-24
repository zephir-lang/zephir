
extern zend_class_entry *stub_issue1824defaults_ce;

ZEPHIR_INIT_CLASS(Stub_Issue1824Defaults);

PHP_METHOD(Stub_Issue1824Defaults, viaInterface);
PHP_METHOD(Stub_Issue1824Defaults, constant);
PHP_METHOD(Stub_Issue1824Defaults, stringConstant);
PHP_METHOD(Stub_Issue1824Defaults, untypedConstant);
PHP_METHOD(Stub_Issue1824Defaults, nullConstant);
PHP_METHOD(Stub_Issue1824Defaults, escapedConstant);
PHP_METHOD(Stub_Issue1824Defaults, arrayConstant);
PHP_METHOD(Stub_Issue1824Defaults, intConstantForADouble);
PHP_METHOD(Stub_Issue1824Defaults, sum);
PHP_METHOD(Stub_Issue1824Defaults, flags);
PHP_METHOD(Stub_Issue1824Defaults, partlyFolded);
PHP_METHOD(Stub_Issue1824Defaults, concatenation);
PHP_METHOD(Stub_Issue1824Defaults, concatenatedConstants);
PHP_METHOD(Stub_Issue1824Defaults, reassignedString);
PHP_METHOD(Stub_Issue1824Defaults, reassignedInt);
PHP_METHOD(Stub_Issue1824Defaults, reassignedVariable);
PHP_METHOD(Stub_Issue1824Defaults, ternary);
PHP_METHOD(Stub_Issue1824Defaults, shortTernary);
PHP_METHOD(Stub_Issue1824Defaults, coalesce);
PHP_METHOD(Stub_Issue1824Defaults, coalesceKeepsTheLeft);
PHP_METHOD(Stub_Issue1824Defaults, coalesceOfAMissingOffset);
PHP_METHOD(Stub_Issue1824Defaults, offset);
PHP_METHOD(Stub_Issue1824Defaults, arrayOfExpressions);
PHP_METHOD(Stub_Issue1824Defaults, arrayOfConstants);
PHP_METHOD(Stub_Issue1824Defaults, arrayUnion);
PHP_METHOD(Stub_Issue1824Defaults, emptyArray);
PHP_METHOD(Stub_Issue1824Defaults, intForADouble);
PHP_METHOD(Stub_Issue1824Defaults, division);
PHP_METHOD(Stub_Issue1824Defaults, negative);
PHP_METHOD(Stub_Issue1824Defaults, negation);
PHP_METHOD(Stub_Issue1824Defaults, comparison);
PHP_METHOD(Stub_Issue1824Defaults, nullExpression);
PHP_METHOD(Stub_Issue1824Defaults, nullFromATernary);
PHP_METHOD(Stub_Issue1824Defaults, phpConstant);
PHP_METHOD(Stub_Issue1824Defaults, phpVersion);
PHP_METHOD(Stub_Issue1824Defaults, phpFlags);
PHP_METHOD(Stub_Issue1824Defaults, phpString);
PHP_METHOD(Stub_Issue1824Defaults, constantDefinedLater);
PHP_METHOD(Stub_Issue1824Defaults, neverDefined);
PHP_METHOD(Stub_Issue1824Defaults, laterNumber);
PHP_METHOD(Stub_Issue1824Defaults, laterWord);
PHP_METHOD(Stub_Issue1824Defaults, foreignConstant);
PHP_METHOD(Stub_Issue1824Defaults, foreignString);
PHP_METHOD(Stub_Issue1824Defaults, foreignInAnArray);
PHP_METHOD(Stub_Issue1824Defaults, foreignComparison);
PHP_METHOD(Stub_Issue1824Defaults, foreignIntForADouble);
PHP_METHOD(Stub_Issue1824Defaults, versionDependentFlags);
PHP_METHOD(Stub_Issue1824Defaults, versionDependentSum);
PHP_METHOD(Stub_Issue1824Defaults, versionDependentConstant);
PHP_METHOD(Stub_Issue1824Defaults, className);
PHP_METHOD(Stub_Issue1824Defaults, parentConstant);
PHP_METHOD(Stub_Issue1824Defaults, grouped);
PHP_METHOD(Stub_Issue1824Defaults, groupedCoalesce);
PHP_METHOD(Stub_Issue1824Defaults, groupedSigns);
PHP_METHOD(Stub_Issue1824Defaults, union);
PHP_METHOD(Stub_Issue1824Defaults, closure);
PHP_METHOD(Stub_Issue1824Defaults, closureWithAForeignConstant);
PHP_METHOD(Stub_Issue1824Defaults, calledFromZephir);
PHP_METHOD(Stub_Issue1824Defaults, generator);
void zep_Stub_Issue1824Defaults_zephir_gen_step_generator(int ht, zend_execute_data *execute_data, zval *return_value, zval *this_ptr, int return_value_used, zval *zephir_gen_ext );
PHP_METHOD(Stub_Issue1824Defaults, user);
PHP_METHOD(Stub_Issue1824Defaults, inTrait);

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_viainterface, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "self::FROM . '!'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_constant, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "self::A")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_stringconstant, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "self::S")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_untypedconstant, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "self::D")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_nullconstant, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "self::N")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_escapedconstant, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "self::Q")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_arrayconstant, 0, 0, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_ARRAY, 0, "self::ARR")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_intconstantforadouble, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_DOUBLE, 0, "self::A")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_sum, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "3")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_flags, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "self::A | self::B")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_partlyfolded, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "self::A | 4")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_concatenation, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "'ab'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_concatenatedconstants, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "self::Q . '-' . self::S")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_reassignedstring, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "self::S . '\\'\\\\\n'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_reassignedint, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "self::B * 2")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_reassignedvariable, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "self::B * 2")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_ternary, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "self::T ? self::A : self::B")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_shortternary, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "self::N ?: 'x'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_coalesce, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "self::N ?? 'x'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_coalescekeepstheleft, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "self::A ?? 1")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_coalesceofamissingoffset, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "self::ARR['none']['e'] ?? 'none'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_offset, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "self::ARR['k'][1]")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_arrayofexpressions, 0, 0, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_ARRAY, 0, "[self::A | self::B, 'k' => 2, self::S => [self::D * 2]]")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_arrayofconstants, 0, 0, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_ARRAY, 0, "[self::A, 'k' => self::ARR]")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_arrayunion, 0, 0, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_ARRAY, 0, "self::ARR + ['z' => 1]")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_emptyarray, 0, 0, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_ARRAY, 0, "self::N ?? []")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_intforadouble, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_DOUBLE, 0, "3.0")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_division, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_DOUBLE, 0, "self::D / 2")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_negative, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "-self::A")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_negation, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, _IS_BOOL, 0, "!self::T")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_comparison, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, _IS_BOOL, 0, "self::A < self::B && true")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_nullexpression, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 1, "null")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_nullfromaternary, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 1, "null")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_phpconstant, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "PHP_INT_MAX")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_phpversion, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "PHP_VERSION_ID")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_phpflags, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "E_USER_ERROR | E_USER_WARNING")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_phpstring, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "PHP_EOL . 'x'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_constantdefinedlater, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "ISSUE1824_LATE_CONSTANT . 'x'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_neverdefined, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "ISSUE1824_NEVER_DEFINED")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_laternumber, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "ISSUE1824_LATER_NUMBER")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_laterword, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "ISSUE1824_LATER_WORD")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_foreignconstant, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "\\ArrayObject::ARRAY_AS_PROPS")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_foreignstring, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "\\DateTimeInterface::ATOM . '!'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_foreigninanarray, 0, 0, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_ARRAY, 0, "[\\ArrayObject::STD_PROP_LIST, self::A]")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_foreigncomparison, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, _IS_BOOL, 0, "\\ArrayObject::STD_PROP_LIST > 0")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_foreignintforadouble, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_DOUBLE, 0, "\\ArrayObject::STD_PROP_LIST")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_versiondependentflags, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "\\Attribute::TARGET_CLASS | \\Attribute::IS_REPEATABLE")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_versiondependentsum, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "\\Attribute::TARGET_ALL + 1")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_versiondependentconstant, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "\\Attribute::TARGET_ALL")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_classname, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "'Stub\\\\Issue1824Defaultsx'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_parentconstant, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "parent::UP + 1")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_grouped, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "(self::A + self::B) * self::B - -1")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_groupedcoalesce, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "(self::T ? self::N : 5) ?? self::A . self::B")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_groupedsigns, 0, 0, 0)
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, p, "-(-self::A) - (self::B - self::A)")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_union, 0, 0, 0)
	ZEND_ARG_TYPE_MASK(0, p, MAY_BE_LONG|MAY_BE_STRING, "self::A . 'u'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_closure, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_closurewithaforeignconstant, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_calledfromzephir, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_generator, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_LONG, 0, "self::A | self::B")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_zephir_gen_step_generator, 0, 0, 1)
	ZEND_ARG_INFO(0, zephir_gen)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_user, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "'Stub\\\\Issue1824Defaults!'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, c, "'Stub\\\\Issue1824Defaults'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, t, "'Stub\\\\Issue1824Trait'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_stub_issue1824defaults_intrait, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, p, IS_STRING, 0, "\\DateTimeInterface::ATOM . '!'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, m, "'Stub\\\\Issue1824Trait::inTrait'")
	ZEND_ARG_INFO_WITH_DEFAULT_VALUE(0, z, "9")
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(stub_issue1824defaults_method_entry) {
	PHP_ME(Stub_Issue1824Defaults, viaInterface, arginfo_stub_issue1824defaults_viainterface, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1824Defaults, constant, arginfo_stub_issue1824defaults_constant, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, stringConstant, arginfo_stub_issue1824defaults_stringconstant, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, untypedConstant, arginfo_stub_issue1824defaults_untypedconstant, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, nullConstant, arginfo_stub_issue1824defaults_nullconstant, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, escapedConstant, arginfo_stub_issue1824defaults_escapedconstant, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, arrayConstant, arginfo_stub_issue1824defaults_arrayconstant, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, intConstantForADouble, arginfo_stub_issue1824defaults_intconstantforadouble, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, sum, arginfo_stub_issue1824defaults_sum, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, flags, arginfo_stub_issue1824defaults_flags, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, partlyFolded, arginfo_stub_issue1824defaults_partlyfolded, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, concatenation, arginfo_stub_issue1824defaults_concatenation, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, concatenatedConstants, arginfo_stub_issue1824defaults_concatenatedconstants, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, reassignedString, arginfo_stub_issue1824defaults_reassignedstring, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, reassignedInt, arginfo_stub_issue1824defaults_reassignedint, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, reassignedVariable, arginfo_stub_issue1824defaults_reassignedvariable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, ternary, arginfo_stub_issue1824defaults_ternary, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, shortTernary, arginfo_stub_issue1824defaults_shortternary, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, coalesce, arginfo_stub_issue1824defaults_coalesce, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, coalesceKeepsTheLeft, arginfo_stub_issue1824defaults_coalescekeepstheleft, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, coalesceOfAMissingOffset, arginfo_stub_issue1824defaults_coalesceofamissingoffset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, offset, arginfo_stub_issue1824defaults_offset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, arrayOfExpressions, arginfo_stub_issue1824defaults_arrayofexpressions, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, arrayOfConstants, arginfo_stub_issue1824defaults_arrayofconstants, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, arrayUnion, arginfo_stub_issue1824defaults_arrayunion, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, emptyArray, arginfo_stub_issue1824defaults_emptyarray, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, intForADouble, arginfo_stub_issue1824defaults_intforadouble, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, division, arginfo_stub_issue1824defaults_division, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, negative, arginfo_stub_issue1824defaults_negative, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, negation, arginfo_stub_issue1824defaults_negation, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, comparison, arginfo_stub_issue1824defaults_comparison, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, nullExpression, arginfo_stub_issue1824defaults_nullexpression, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, nullFromATernary, arginfo_stub_issue1824defaults_nullfromaternary, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, phpConstant, arginfo_stub_issue1824defaults_phpconstant, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, phpVersion, arginfo_stub_issue1824defaults_phpversion, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, phpFlags, arginfo_stub_issue1824defaults_phpflags, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, phpString, arginfo_stub_issue1824defaults_phpstring, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, constantDefinedLater, arginfo_stub_issue1824defaults_constantdefinedlater, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, neverDefined, arginfo_stub_issue1824defaults_neverdefined, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, laterNumber, arginfo_stub_issue1824defaults_laternumber, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, laterWord, arginfo_stub_issue1824defaults_laterword, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, foreignConstant, arginfo_stub_issue1824defaults_foreignconstant, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, foreignString, arginfo_stub_issue1824defaults_foreignstring, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, foreignInAnArray, arginfo_stub_issue1824defaults_foreigninanarray, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, foreignComparison, arginfo_stub_issue1824defaults_foreigncomparison, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, foreignIntForADouble, arginfo_stub_issue1824defaults_foreignintforadouble, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, versionDependentFlags, arginfo_stub_issue1824defaults_versiondependentflags, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, versionDependentSum, arginfo_stub_issue1824defaults_versiondependentsum, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, versionDependentConstant, arginfo_stub_issue1824defaults_versiondependentconstant, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, className, arginfo_stub_issue1824defaults_classname, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, parentConstant, arginfo_stub_issue1824defaults_parentconstant, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, grouped, arginfo_stub_issue1824defaults_grouped, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, groupedCoalesce, arginfo_stub_issue1824defaults_groupedcoalesce, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, groupedSigns, arginfo_stub_issue1824defaults_groupedsigns, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, union, arginfo_stub_issue1824defaults_union, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue1824Defaults, closure, arginfo_stub_issue1824defaults_closure, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue1824Defaults, closureWithAForeignConstant, arginfo_stub_issue1824defaults_closurewithaforeignconstant, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
PHP_ME(Stub_Issue1824Defaults, calledFromZephir, arginfo_stub_issue1824defaults_calledfromzephir, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, generator, arginfo_stub_issue1824defaults_generator, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	PHP_ME(Stub_Issue1824Defaults, user, arginfo_stub_issue1824defaults_user, ZEND_ACC_PUBLIC)
	PHP_ME(Stub_Issue1824Defaults, inTrait, arginfo_stub_issue1824defaults_intrait, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
