# Change Log
All notable changes to this project will be documented in this file.

The format based on [Keep a Changelog](https://keepachangelog.com)
and this project adheres to [Semantic Versioning](https://semver.org).

## [Unreleased]

### Fixed
- Fixed constant folding of strings written with escapes, such as `"\x4" . "1"` and `"\n" == "\x0a"`, which worked on the source text instead of the string values

## [2.0.0] - 2026-12-25

### Added
- Added `zephir lint` to check the syntax of the project's `.zep` files, or of the given files and directories, without writing any file [#1333](https://github.com/zephir-lang/zephir/issues/1333)
- Added a namespace in any case, such as `AmaTeam`, a source directory in another case than the namespace, and hyphens in `extension-name`, such as `main-first` for `extension=main-first` [#1626](https://github.com/zephir-lang/zephir/issues/1626)
- Added a sub namespace to `zephir init`, such as `zephir init 'Main\First'` [#1883](https://github.com/zephir-lang/zephir/issues/1883)
- Added PHP's null coalescing operators, `a ?? b` and `let a ??= b`, also in constants and parameter defaults [#1824](https://github.com/zephir-lang/zephir/issues/1824)
- Added constant expressions as the default of a parameter, such as `int flags = self::A | self::B` or `string path = "a" . "b"` [#1824](https://github.com/zephir-lang/zephir/issues/1824)
- Added `zephir api --format=json`, or `"format": "json"` under `api` in `config.json`, to write the API to one `api.json` that phalcon/quill 0.6.0 reads (its model version 7) [#1799](https://github.com/zephir-lang/zephir/issues/1799)
- Added the class docblock, constants and properties to the pages of `zephir api` [#1799](https://github.com/zephir-lang/zephir/issues/1799)
- Added `zephir api --format=markdown`, or `"format": "markdown"` under `api` in `config.json`, to write the API as Markdown pages from a built-in theme or from one with `"extends": "markdown"` in its `theme.json` [#1798](https://github.com/zephir-lang/zephir/issues/1798)
- Added PHP references: `let a = &b`, `&` parameters, `for &v in x`, `[&a]`, `function &f()` and `f(&x)` for a callee only known at run time [#609](https://github.com/zephir-lang/zephir/issues/609)

### Changed
- Raised the minimum PHP version for running Zephir from 8.0 to 8.3, while the generated C code still compiles with PHP 8.0 and later
- Changed syntax errors to name the unexpected token like PHP, such as `Syntax error, unexpected token "return"`, instead of only "Syntax error" or the rest of the source file [#1333](https://github.com/zephir-lang/zephir/issues/1333)
- Changed parsing to always use the built-in parser, whether or not `ext-zephir_parser` is loaded and whatever its version [#2912](https://github.com/zephir-lang/zephir/issues/2912)
- Changed the build to use the compiler in `CC`, then `cc`, then `gcc`, like `phpize`, and `sudo` only for a user other than root and where there is one, as on FreeBSD [#1323](https://github.com/zephir-lang/zephir/issues/1323)
- Changed the folder of the generated stubs and the classes behind `yield` and `kernel-classes.buffer` to be spelled like the namespace in the sources, such as `AmaTeam` instead of `Amateam` [#1626](https://github.com/zephir-lang/zephir/issues/1626)
- Changed the default of a parameter that reads a constant to name it in Reflection like PHP, and to read a constant of a class outside the extension when the method runs instead of when it is built [#1824](https://github.com/zephir-lang/zephir/issues/1824)
- Changed a `callable` parameter to throw PHP's TypeError for a value that cannot be called instead of accepting anything [#2275](https://github.com/zephir-lang/zephir/issues/2275)
- Changed a typed variadic parameter, such as `int ...a`, to convert or refuse each argument like PHP instead of accepting anything, and to show its class or union type in Reflection [#2275](https://github.com/zephir-lang/zephir/issues/2275)
- Changed a wrong argument for a parameter that had the strict type mark `!` to be converted or refused with a TypeError like in PHP instead of throwing `InvalidArgumentException`, and a negative `uint! a` to stay negative [#2275](https://github.com/zephir-lang/zephir/issues/2275)
- Changed passing the result of a call to a PHP function by reference, such as `end(this->items())`, to give PHP's notice, or to pass the reference a function returned [#609](https://github.com/zephir-lang/zephir/issues/609)

### Fixed
- Fixed an expression, a `switch`, or a local assigned from a property or element, reading freed memory once a call or a later write replaced the value, and offsets such as `this->arr[this->f()]` running after their container was read [#2921](https://github.com/zephir-lang/zephir/issues/2921)
- Fixed a call that throws in the offset of a call result, such as `let r[] = this->all()[this->f(i)]` in a loop, releasing a shared value twice and corrupting the heap [#2921](https://github.com/zephir-lang/zephir/issues/2921)
- Fixed a catch variable freeing its value twice when assigned later, and a parameter, static, captured, class-typed or number variable as the catch variable, which did not compile, lost the exception or corrupted the heap [#2924](https://github.com/zephir-lang/zephir/issues/2924)
- Fixed an assignment in a `catch` body to a local that held a number or a bool before, such as `let x = 2.5` after `let x = 1`, being converted to the old type [#2924](https://github.com/zephir-lang/zephir/issues/2924)
- Fixed wrong line numbers after a multi-line string or C block, and an unclosed string or unknown character hiding an earlier syntax error of the file [#1333](https://github.com/zephir-lang/zephir/issues/1333)
- Fixed an `extension-name` that cannot be built, such as `main.first`, ending in a build without an extension instead of an error [#1626](https://github.com/zephir-lang/zephir/issues/1626)
- Fixed `make install` skipping `php_<extension>.h` on a case-sensitive file system, `config.w32` naming a missing file for an extension named `zend`, and the "Add extension" hint after installing an extension that is loaded under its `extension-name` [#1626](https://github.com/zephir-lang/zephir/issues/1626)
- Fixed two `--dev` builds loaded together on PHP 8.5 and later sharing one kernel, such as `Main\Second` returning a `Main\First\Generator`, by linking with `-Wl,-Bsymbolic` on Linux [#1883](https://github.com/zephir-lang/zephir/issues/1883)
- Fixed a sub namespace in `external-dependencies`, such as `Main\First`, failing with a regular expression error [#1883](https://github.com/zephir-lang/zephir/issues/1883)
- Fixed classes in a namespace such as `Main\Domain` of an extension `main` failing to compile, and their stubs landing in `Main\Do` [#1883](https://github.com/zephir-lang/zephir/issues/1883)
- Fixed `a ?: b` and `a ? b : c` used twice in one expression, such as `max(a ?: 1, b ?: 2)`, or as the list of a `for`, giving a wrong value [#1824](https://github.com/zephir-lang/zephir/issues/1824)
- Fixed `isset`, `empty` and `fetch` of a nested offset of an `ArrayAccess` object not calling `offsetExists()` first, and ignoring an offset of an illegal type instead of throwing a TypeError like PHP [#1824](https://github.com/zephir-lang/zephir/issues/1824)
- Fixed `isset (a["x"])["y"]` warning about a missing `x` [#1824](https://github.com/zephir-lang/zephir/issues/1824)
- Fixed `isset` of a static property that does not exist or is declared in a subclass, and of an offset of it, failing to compile or being false [#1824](https://github.com/zephir-lang/zephir/issues/1824)
- Fixed an offset of an array constant, such as `self::ARR[k]`, failing to compile [#1824](https://github.com/zephir-lang/zephir/issues/1824)
- Fixed a variable that every branch of an `if` assigns being reset before a branch reads it, such as `let x = x . "a"` [#1824](https://github.com/zephir-lang/zephir/issues/1824)
- Fixed a variable assigned in only some branches being 0, 0.0 or false instead of null when read after them, and `isset` of its offset warning about it [#1824](https://github.com/zephir-lang/zephir/issues/1824)
- Fixed the pages of `zephir api` showing `variable` for a parameter with no type or a union, `void` for a method with no return type and "Class" for an interface or trait, and listing methods PHP does not see [#1799](https://github.com/zephir-lang/zephir/issues/1799)
- Fixed `zephir api` dropping every `*` of a docblock and cutting its text at an `@` inside a line or a code sample [#1799](https://github.com/zephir-lang/zephir/issues/1799)
- Fixed the GitHub links of `zephir api` having backslashes on Windows [#1799](https://github.com/zephir-lang/zephir/issues/1799)
- Fixed a comment above `namespace`, such as a licence, becoming the docblock of the class in stubs and `zephir api`, unlike PHP [#1799](https://github.com/zephir-lang/zephir/issues/1799)
- Fixed `zephir api` failing with a PHP TypeError when the theme is not in the first directory of `theme-directories`, or in none [#1798](https://github.com/zephir-lang/zephir/issues/1798)
- Fixed a `string` parameter that the method assigns, or whose default is a class constant, not being checked like in PHP, such as an array becoming "Array" [#2275](https://github.com/zephir-lang/zephir/issues/2275)
- Fixed `object a = null`, `callable a = null`, `resource a = null` and a default of a `mixed` parameter failing to compile [#2275](https://github.com/zephir-lang/zephir/issues/2275)
- Fixed what a function taking a reference writes being lost or crashing for `int` and `double` variables, `sscanf()` arguments and superglobal elements, and breaking the type of a typed property [#609](https://github.com/zephir-lang/zephir/issues/609)
- Fixed the result of a function that returns a reference being tied to its variable, or lost for `&offsetGet()` [#609](https://github.com/zephir-lang/zephir/issues/609)
- Fixed a crash when a function keeps a reference it was given [#609](https://github.com/zephir-lang/zephir/issues/609)
- Fixed copies of an array changing with it after a function wrote a nested element, such as `sort(a["x"]["y"])`, and an argument changing with a later one, such as `f(a, sort(a))` [#609](https://github.com/zephir-lang/zephir/issues/609)
- Fixed a variable that only a function taking a reference writes, such as `preg_match()`, being undefined instead of null when that call does not run [#609](https://github.com/zephir-lang/zephir/issues/609)
- Fixed a crash when an offset frees the one before it, such as `let a[this->k][this->next()] = 1`, also with `[]`, `.=` and `unset` [#609](https://github.com/zephir-lang/zephir/issues/609)
- Fixed a crash when `offsetUnset()` replaces the object it was called on, such as in `unset this->p["k"]`, or `p["k"]->m()` the element of an `array` parameter through a reference [#609](https://github.com/zephir-lang/zephir/issues/609)
- Fixed a memory leak when a function writes an element of a parameter whose default is null, such as `settype(a["k"], "array")` [#609](https://github.com/zephir-lang/zephir/issues/609)
- Fixed `.=`, `+=` and `++` on a typed property of a lazy proxy storing a value of another type [#609](https://github.com/zephir-lang/zephir/issues/609)
- Fixed a memory leak in each `preg_match()` and `preg_match_all()` whose matches variable is declared without a value, such as `var matches;` [#2932](https://github.com/zephir-lang/zephir/issues/2932)
- Fixed throwing an `Error`, such as `throw new \TypeError("text")`, adding a second error as its previous one, naming the file and line of the caller and leaking a string [#2933](https://github.com/zephir-lang/zephir/issues/2933)
- Fixed a memory leak of the static variables at the top level of an included file or of `eval` on PHP 8.1 and later [#2934](https://github.com/zephir-lang/zephir/issues/2934)
- Fixed a memory leak of a variable exported after `create_symbol_table()` to an included file when the calling PHP code has a variable of the same name [#2936](https://github.com/zephir-lang/zephir/issues/2936)

### Removed
- Removed the `ZEPHIR_FORCE_PHP_PARSER` environment variable, `ext-zephir_parser` from the `suggest` list of `composer.json`, `Zephir\Parser\Parser::getVersion()`, `isExtensionLoaded()`, `isAvailable()` and `FORCE_PHP_ENV`, and `Zephir\Parser\Manager::isExtensionUsable()`, `isAvailable()`, `requirements()`, `MINIMUM_PARSER_VERSION` and `PARSER_HOME_PAGE` [#2912](https://github.com/zephir-lang/zephir/issues/2912)
- Removed the strict type mark `!` from parameter and return types, such as `int! a`, which is now a syntax error, with the `deprecated-strict-type` warning and the `mandatory` key of the parser's output [#2275](https://github.com/zephir-lang/zephir/issues/2275)

## [1.12.0] - 2026-12-23

### Added
- Added static variables, such as `static n = 0;`, in functions, methods and closures [#941](https://github.com/zephir-lang/zephir/issues/941)
- Added a visibility to property shortcuts, such as `protected get` or `private set` [#2872](https://github.com/zephir-lang/zephir/issues/2872)

### Changed
- Raised the minimum `ext-zephir_parser` to 2.13.0 for static variables and a visibility on property shortcuts [#941](https://github.com/zephir-lang/zephir/issues/941)
- Changed `return x` of a local and the result of a method or function call to share an array like PHP instead of copying it [#2890](https://github.com/zephir-lang/zephir/issues/2890)
- Changed `preg_match()` and `preg_match_all()` with a literal pattern to make the pattern once for the process instead of a new string on each call [#2804](https://github.com/zephir-lang/zephir/issues/2804)
- Changed `substr()` with a literal offset or length, and `sqrt()`, `sin()`, `cos()`, `tan()`, `acos()` and `asin()` of a native value, to skip converting an argument they never use [#2804](https://github.com/zephir-lang/zephir/issues/2804)
- Changed `json_encode()` and `json_decode()` to call PHP's functions instead of Zephir's own [#2804](https://github.com/zephir-lang/zephir/issues/2804)
- Changed a `for` loop over a value whose type is only known at run time to emit its body once and walk an object through its engine iterator like PHP's `foreach`, instead of a second copy of the body calling `rewind()`, `valid()`, `current()`, `key()` and `next()` by name [#2803](https://github.com/zephir-lang/zephir/issues/2803)
- Changed a `for` loop over null, a bool, an int or a float to warn and skip the loop like PHP's `foreach` instead of throwing "The argument is not initialized or iterable()" [#2803](https://github.com/zephir-lang/zephir/issues/2803)
- Changed `globals_set()` of an INI-backed global to be undone at the end of the request or by `ini_restore()`, like `error_reporting()` in PHP, instead of re-applying every directive at the start of each request [#2801](https://github.com/zephir-lang/zephir/issues/2801)
- Changed `+`, `-`, `*`, `/` and `%` of a variable and an integer, such as `a + 1`, and `++` and `--` of a variable, to compute an int value inline instead of calling PHP's operator [#2800](https://github.com/zephir-lang/zephir/issues/2800)
- Changed the memory frame of a method to live on the C stack, sized for its variables, instead of three allocations on each call, and a `string` parameter defaulting to a literal or `null` to need no frame [#2798](https://github.com/zephir-lang/zephir/issues/2798)
- Changed compound assignments to a static property, such as `let self::s .= x` or `let self::a += b`, to apply the operator in place like PHP instead of copying the string or array [#2797](https://github.com/zephir-lang/zephir/issues/2797)
- Changed `this->p[k]` writes, appends and unsets, `this->p` passed by reference, and `isset`, `empty` and `unset` of `this->p` to use the property's inline cache like other property reads and writes [#2796](https://github.com/zephir-lang/zephir/issues/2796)
- Changed assigning an array to a property, such as `let this->x = arr`, to share the array like PHP instead of copying it [#2795](https://github.com/zephir-lang/zephir/issues/2795)
- Changed literal array keys, property names and superglobal names to be made and hashed once for the process instead of on each access [#2794](https://github.com/zephir-lang/zephir/issues/2794)
- Changed method and function calls to use the name each call site made once, as written and lowercase, instead of copying and lower-casing it on each call [#2793](https://github.com/zephir-lang/zephir/issues/2793)
- Changed method and function calls that reach an internal function, such as a Zephir method or a PHP function, to call it directly instead of through `zend_call_function()` [#2792](https://github.com/zephir-lang/zephir/issues/2792)
- Changed calling a value that is not callable, such as `{f}()` with an int, null or an object, to throw PHP's "Value of type int is not callable" or "Object of type X is not callable" instead of "Call to undefined function undefined()" [#2788](https://github.com/zephir-lang/zephir/issues/2788)

### Fixed
- Fixed what a closure writes to a `use (&x)` capture being lost by `Closure::call()` and shared with its clones [#941](https://github.com/zephir-lang/zephir/issues/941)
- Fixed a generator and a closure with `use (&x)` no longer sharing `x` after a `yield` [#941](https://github.com/zephir-lang/zephir/issues/941)
- Fixed `instanceof` to follow PHP: `false` for a left operand that is not an object and for a class that is not loaded, without a warning, compile error or autoload, and an object, `this` or a string as the class [#822](https://github.com/zephir-lang/zephir/issues/822)
- Fixed `!` of a `string`, `array`, `double`, `char`, `uchar` or `ulong` variable, or of a string, double, char, null or array literal, failing to compile with "Unknown type" [#1634](https://github.com/zephir-lang/zephir/issues/1634)
- Fixed `if` of an `array` variable, and assigning a string or array literal to a `boolean`, failing to compile [#1634](https://github.com/zephir-lang/zephir/issues/1634)
- Fixed a NAN `double` in a condition, `!`, cast or `boolean` assignment not warning "unexpected NAN value was coerced to bool" like PHP 8.5 and later [#1634](https://github.com/zephir-lang/zephir/issues/1634)
- Fixed two extensions sharing a root namespace, such as `Acme\One` and `Acme\Two`, registering the same class for `yield` and `kernel-classes.buffer` and crashing, by naming it after the whole namespace, such as `Acme\One\Generator` [#2895](https://github.com/zephir-lang/zephir/issues/2895)
- Fixed a protected property declared in a grandparent class outside the extension, such as `this->image` in a class extending `Phalcon\Image\Adapter\Imagick`, failing to compile [#2892](https://github.com/zephir-lang/zephir/issues/2892)
- Fixed a method narrowing the visibility of the parent or interface method it overrides stopping PHP at startup instead of failing to compile [#2872](https://github.com/zephir-lang/zephir/issues/2872)
- Fixed the type of a shortcut in a trait resolving in the namespace of the using class instead of the trait's [#2872](https://github.com/zephir-lang/zephir/issues/2872)
- Fixed `preg_match()` and `preg_match_all()` taking a pattern, subject, flags or offset of another type without PHP's coercion, deprecation or TypeError, such as an array subject or `"abc"` flags [#2804](https://github.com/zephir-lang/zephir/issues/2804)
- Fixed an exception thrown by `preg_match()` or `preg_match_all()`, such as the ValueError of invalid flags, not stopping the method or reaching the `catch` of an enclosing `try` [#2804](https://github.com/zephir-lang/zephir/issues/2804)
- Fixed `json_encode()` and `json_decode()` ignoring their depth and flags, `json_encode()` returning a string instead of false on failure, and `json_decode()` not clearing `json_last_error()` [#2804](https://github.com/zephir-lang/zephir/issues/2804)
- Fixed `sqrt()`, `sin()`, `cos()`, `tan()`, `acos()` and `asin()` running a call in their argument twice, such as warning twice for `sqrt(intval(o))` [#2804](https://github.com/zephir-lang/zephir/issues/2804)
- Fixed `microtime()`, `round()`, `strpos()`, `explode()`, `class_exists()` and `interface_exists()` ignoring arguments past the ones PHP takes instead of throwing PHP's ArgumentCountError [#2804](https://github.com/zephir-lang/zephir/issues/2804)
- Fixed a `for` loop over an `IteratorAggregate` or an object that is not `Traversable` throwing instead of iterating it like PHP [#2803](https://github.com/zephir-lang/zephir/issues/2803)
- Fixed a `for` loop over an `Iterator` calling `key()` before `current()`, and calling `key()` for a `_` key, unlike PHP [#2803](https://github.com/zephir-lang/zephir/issues/2803)
- Fixed an exception thrown by the iterator of a `for` loop, also with `iterator()`, skipping the `catch` of an enclosing `try` [#2803](https://github.com/zephir-lang/zephir/issues/2803)
- Fixed the value of a `for` loop over an array holding references staying a reference and leaking one on each iteration [#2803](https://github.com/zephir-lang/zephir/issues/2803)
- Fixed `for v in iterator(x)` failing to compile when its body has a `yield`, and a `for` loop over a string in a generator throwing [#2803](https://github.com/zephir-lang/zephir/issues/2803)
- Fixed `*` with a literal on the left, such as `3 * a`, naming the operand types of its TypeError in the other order than PHP [#2800](https://github.com/zephir-lang/zephir/issues/2800)
- Fixed returning a `string` parameter before a later call in the method leaking the parameter and the memory frame [#2798](https://github.com/zephir-lang/zephir/issues/2798)
- Fixed a method of a Zephir trait run through `parent::` on an object of a PHP class that also uses the trait reaching that class's private property instead of its own [#2796](https://github.com/zephir-lang/zephir/issues/2796)
- Fixed `merge_append(a, b)` also changing the caller's array, or a property or variable sharing the array `a` [#2795](https://github.com/zephir-lang/zephir/issues/2795)
- Fixed a write in an `elseif` branch or a nested `unset x[k][j]` after `let x = this->p` or `let x = arr[k]` changing the property or element it was read from [#2795](https://github.com/zephir-lang/zephir/issues/2795)
- Fixed writing or unsetting an offset of a superglobal after copying it, such as `let copy = _GET; let _GET[k] = v`, not changing the superglobal and freeing it [#2795](https://github.com/zephir-lang/zephir/issues/2795)
- Fixed a `for` loop reading freed memory when its body writes or replaces the array or object it iterates, instead of iterating what it started with like PHP [#2795](https://github.com/zephir-lang/zephir/issues/2795)
- Fixed assigning a reference, such as the value of a `for` loop over an array holding references, to a property binding the property to it [#2795](https://github.com/zephir-lang/zephir/issues/2795)
- Fixed a string literal key or value written with a PHP escape, such as `\z`, `\e`, `\x41BC` or `\u{41}`, holding another string than in PHP or failing to compile [#2794](https://github.com/zephir-lang/zephir/issues/2794)
- Fixed a method or function call made by Zephir code after the extension's request shutdown, such as by a session save handler, crashing [#2793](https://github.com/zephir-lang/zephir/issues/2793)
- Fixed comparing a string offset or another string with a char, such as `s[0] == '/'`, being always false instead of comparing the character like PHP [#2773](https://github.com/zephir-lang/zephir/issues/2773)
- Fixed `==` and `!=` with a string literal not comparing a number, a numeric string, a bool or a stringable object like PHP, such as `10 == "10"` being false [#2773](https://github.com/zephir-lang/zephir/issues/2773)
- Fixed `<`, `<=`, `>` and `>=` with a string literal on the right failing to compile [#2773](https://github.com/zephir-lang/zephir/issues/2773)
- Fixed comparing a `char` variable with a `var` or a number, or a `string` variable with a char or a number, failing to compile [#2773](https://github.com/zephir-lang/zephir/issues/2773)
- Fixed `for c in s` over a `string` variable failing to compile when `c` is a `var` [#2773](https://github.com/zephir-lang/zephir/issues/2773)
- Fixed `for c in reverse s` over a `string` variable starting with a NUL byte before the last character [#2773](https://github.com/zephir-lang/zephir/issues/2773)
- Fixed `static::`, `get_called_class()` and `new static` in a generator taking the class of the code iterating it instead of the class the generator was called on [#2785](https://github.com/zephir-lang/zephir/issues/2785)
- Fixed `self::` and `static::` calls in a generator passing the object of the code iterating it as `$this` [#2785](https://github.com/zephir-lang/zephir/issues/2785)
- Fixed PHP functions called in a generator, such as `get_object_vars(this)` or `debug_backtrace()`, running in the scope of the code iterating it [#2785](https://github.com/zephir-lang/zephir/issues/2785)
- Fixed `func_get_args()`, `func_num_args()` and `func_get_arg()` in a generator reading the arguments of the code iterating it instead of the generator's own [#2785](https://github.com/zephir-lang/zephir/issues/2785)
- Fixed an instance generator method declared after a static method failing to compile [#2785](https://github.com/zephir-lang/zephir/issues/2785)
- Fixed a generator method of a trait failing to compile in a class that uses the trait [#2785](https://github.com/zephir-lang/zephir/issues/2785)
- Fixed `self::class` and `__CLASS__` in a trait method, and `self::` in a trait generator, naming the trait instead of the PHP class that uses it [#2785](https://github.com/zephir-lang/zephir/issues/2785)
- Fixed `static::prop` reading the static property of the class the code is written in instead of the called class [#2785](https://github.com/zephir-lang/zephir/issues/2785)
- Fixed `is_callable()` returning false for a private or protected method of the class it is called in [#2785](https://github.com/zephir-lang/zephir/issues/2785)
- Fixed calling a method an object provides through its class's `get_method` handler, such as `closure->__invoke()`, failing with "Call to undefined method" [#2786](https://github.com/zephir-lang/zephir/issues/2786)
- Fixed method calls on XMLReader, SPL iterator, SPL file, PDO and FFI objects not running the method PHP runs, such as `reader->open()` on an instance making a static call [#2786](https://github.com/zephir-lang/zephir/issues/2786)
- Fixed `method_exists()` on an SPL iterator replacing the variable with the iterator it wraps [#2786](https://github.com/zephir-lang/zephir/issues/2786)
- Fixed a typed receiver of an internal class, or `this` in a class extending one, failing to compile for a method its handler provides, now a `nonexistent-method` warning [#2786](https://github.com/zephir-lang/zephir/issues/2786)
- Fixed a call that cannot be made, such as an undefined method or a method call on null, evaluating its arguments before throwing [#2788](https://github.com/zephir-lang/zephir/issues/2788)
- Fixed fully qualified `\call_user_func()` and `\call_user_func_array()` evaluating the other arguments before checking the callback [#2788](https://github.com/zephir-lang/zephir/issues/2788)
- Fixed `this->p->m(this->clear())` crashing when an argument drops the property, and a method call on a variable an argument reassigns calling the new value [#2788](https://github.com/zephir-lang/zephir/issues/2788)
- Fixed an argument read from a property crashing when a later argument drops the property, and a variable argument taking the value a later argument assigns [#2788](https://github.com/zephir-lang/zephir/issues/2788)
- Fixed an undefined method of a class with only `__callStatic()`, or called statically on a class with only `__call()`, failing with "Invalid callback" instead of "Call to undefined method" [#2788](https://github.com/zephir-lang/zephir/issues/2788)
- Fixed a callback naming a missing class, such as `"Missing::m"`, running the autoloader twice [#2788](https://github.com/zephir-lang/zephir/issues/2788)
- Fixed `call_user_func_array()` leaking memory when the callback goes to `__call()` and the arguments are not an array [#2788](https://github.com/zephir-lang/zephir/issues/2788)
- Fixed `preg_match()` leaking the previous value of its matches variable on PHP built with an external PCRE library [#2788](https://github.com/zephir-lang/zephir/issues/2788)
- Fixed `new` of a class without a constructor ignoring named arguments instead of throwing "Unknown named parameter" at the first one [#2847](https://github.com/zephir-lang/zephir/issues/2847)
- Fixed `new stdClass()` with arguments failing to compile instead of evaluating them like PHP [#2847](https://github.com/zephir-lang/zephir/issues/2847)
- Fixed an unknown named argument, or one naming a parameter already passed by position, throwing only after the arguments that follow it are evaluated [#2847](https://github.com/zephir-lang/zephir/issues/2847)
- Fixed `call_user_func(f, callback: x)` throwing "Unknown named parameter $callback" instead of "Named parameter $callback overwrites previous argument" [#2847](https://github.com/zephir-lang/zephir/issues/2847)
- Fixed the compile error for too many arguments to a method reporting "the method has: 0" instead of its number of parameters
- Fixed `new {x}()` with an object `x` not instantiating its class, and with any other non-string throwing `Class "<undefined class>" not found` instead of PHP's "Class name must be a valid object or a string" [#2848](https://github.com/zephir-lang/zephir/issues/2848)
- Fixed `new {x}()` with the string `"self"`, `"static"` or `"parent"` resolving it as a keyword instead of throwing `Class "static" not found` like PHP [#2848](https://github.com/zephir-lang/zephir/issues/2848)
- Fixed `new {x}()` with a variable named `self`, `stdclass` or after a PHP class such as `exception` using that name instead of the class in the variable [#2848](https://github.com/zephir-lang/zephir/issues/2848)
- Fixed `require` and `require_once` crashing the tracing JIT or making it resume the wrong code when they run inside a JIT trace: `zend_execute()` left `EG(jit_trace_num)` at another trace [phalcon/cphalcon#17767](https://github.com/phalcon/cphalcon/issues/17767)

## [1.11.0] - 2026-11-28

### Changed
- Changed a constant of a PHP class or of another extension's class read in a method to be read when the code runs like PHP, instead of taking the value of the PHP that runs `zephir generate` [#2869](https://github.com/zephir-lang/zephir/issues/2869)
- Changed an array property default that reads no constant to be declared on the class like PHP does, instead of being built for each new object [#2799](https://github.com/zephir-lang/zephir/issues/2799)

### Fixed
- Fixed `PDO::FETCH_GROUP`, `FETCH_UNIQUE`, `FETCH_CLASSTYPE`, `FETCH_PROPS_LATE` and `FETCH_SERIALIZE` taking the value of the PHP that runs `zephir generate` instead of the PHP that compiles the extension [#2869](https://github.com/zephir-lang/zephir/issues/2869)
- Fixed `FilesystemIterator::FOLLOW_SYMLINKS` and `OTHER_MODE_MASK` taking the value of the PHP that runs `zephir generate` instead of the PHP that compiles the extension [#2869](https://github.com/zephir-lang/zephir/issues/2869)
- Fixed reading a constant of a class that is not loaded stopping PHP with a fatal error instead of throwing `Error` like PHP [#2869](https://github.com/zephir-lang/zephir/issues/2869)
- Fixed `ReflectionProperty::getDefaultValue()`, `ReflectionClass::getDefaultProperties()` and `get_class_vars()` reporting `null` for an array property default [#2799](https://github.com/zephir-lang/zephir/issues/2799)
- Fixed a PHP subclass that redeclares an array property of a Zephir class getting the parent's array instead of its own default [#2799](https://github.com/zephir-lang/zephir/issues/2799)
- Fixed a class with an array property default that extends `\Exception`, `\ArrayObject` or another class with its own object handler skipping that handler [#2799](https://github.com/zephir-lang/zephir/issues/2799)
- Fixed a string spanning lines in a constant, a property default or a parameter default generating C that does not compile [#2799](https://github.com/zephir-lang/zephir/issues/2799)
- Fixed calling a non-static method or a constructor through a class name failing to compile instead of running on `this` [#2854](https://github.com/zephir-lang/zephir/issues/2854)
- Fixed `{class}::method()`, and `Class::{name}()` in a closure, throwing instead of running a non-static method on `this` [#2854](https://github.com/zephir-lang/zephir/issues/2854)
- Fixed a static method called through the name of its own class passing on the called class [#2854](https://github.com/zephir-lang/zephir/issues/2854)
- Fixed `parent::__construct()` without a parent constructor failing to compile instead of throwing `Cannot call constructor` when reached [#2852](https://github.com/zephir-lang/zephir/issues/2852)
- Fixed `parent::__construct()` on a private constructor failing to compile instead of throwing `Cannot call private X::__construct()` [#2853](https://github.com/zephir-lang/zephir/issues/2853)
- Fixed `let`, `++` and `--` on a native or `string` local declared in a nested block failing to compile or changing an outer local of the same name [#2772](https://github.com/zephir-lang/zephir/issues/2772)
- Fixed `for k, v in iterator(...)` failing to compile with `_` or a local declared in a nested block as the key [#2772](https://github.com/zephir-lang/zephir/issues/2772)
- Fixed a closure failing to compile when it captures a local declared in a nested block [#2772](https://github.com/zephir-lang/zephir/issues/2772)
- Fixed a `use (&x)` capture of a local declared in a nested block being passed by value to a by-reference parameter [#2772](https://github.com/zephir-lang/zephir/issues/2772)
- Fixed `fetch a, a[k]` on a local declared in a nested block releasing `a` before reading it [#2772](https://github.com/zephir-lang/zephir/issues/2772)
- Fixed a local declared without a value in a nested block being undefined instead of null when read before it is assigned [#2772](https://github.com/zephir-lang/zephir/issues/2772)
- Fixed the TypeError of an `array` local declared in a nested block naming `$a$$N` instead of `$a` [#2772](https://github.com/zephir-lang/zephir/issues/2772)
- Fixed reading a protected property of an object of a known class from an unrelated class compiling instead of failing like a private one [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed `isset`, `empty` and `fetch` through a private, protected or undeclared property, such as `isset o->priv["k"]`, failing to compile where PHP answers quietly [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed a read that `__get()` answers, such as a parent's private property or an undeclared one, failing to compile [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed a closure failing to compile when it reads a private property of its class on another object [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed `return this->x` compiling for a parent's private property that `let v = this->x` refuses [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed `unset o->x` removing a protected or private property from outside its class, or skipping `__unset()`, instead of throwing PHP's Error [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed `unset this->x` in a parent's method leaving its private property on a subclass instance [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed `unset o->{n}` with a non-string name, such as an `int`, doing nothing [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed `unset o->x[k]` calling `__isset()` before `__get()` and missing PHP's "Indirect modification" notice [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed an offset write or a by-reference argument on an inaccessible property throwing the same Error twice [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed a function reaching the protected and private properties of the class that calls it [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed `let o->x = v` in a function crashing the compiler [#2784](https://github.com/zephir-lang/zephir/issues/2784)

## [1.10.0] - 2026-11-24

### Changed
- Changed `internal-call-transformation` to also cover overridable methods, methods with optional parameters and constructors, checked at run time to call the method PHP would call [#2791](https://github.com/zephir-lang/zephir/issues/2791)

### Fixed
- Fixed `internal-call-transformation` converting an argument PHP refuses instead of throwing PHP's TypeError or deprecation [#2791](https://github.com/zephir-lang/zephir/issues/2791)
- Fixed `internal-call-transformation` releasing too early, or leaking, an argument the called method changes [#2791](https://github.com/zephir-lang/zephir/issues/2791)
- Fixed `internal-call-transformation` calling a final method on a variable that holds null or an object of another class [#2791](https://github.com/zephir-lang/zephir/issues/2791)
- Fixed `internal-call-transformation` skipping the deprecation of a `deprecated` method [#2791](https://github.com/zephir-lang/zephir/issues/2791)
- Fixed `func_get_args()`, `func_num_args()` and `func_get_arg()` reading the caller's arguments under `internal-call-transformation` [#2791](https://github.com/zephir-lang/zephir/issues/2791)
- Fixed `self::` under `internal-call-transformation` running a non-static method without `this` and giving a static one its declaring class as the called class [#2791](https://github.com/zephir-lang/zephir/issues/2791)
- Fixed a `ulong` parameter failing to compile under `internal-call-transformation` [#2791](https://github.com/zephir-lang/zephir/issues/2791)
- Fixed `internal-call-transformation` returning a local assigned on one path only without initializing it [#2791](https://github.com/zephir-lang/zephir/issues/2791)
- Fixed a runaway recursion under `internal-call-transformation` crashing instead of throwing the stack limit Error of PHP 8.6 [#2791](https://github.com/zephir-lang/zephir/issues/2791)
- Fixed a warning raised in an internal method, or in the C copy `internal-call-transformation` makes of a method, crashing instead of naming the method [#2791](https://github.com/zephir-lang/zephir/issues/2791)
- Fixed `new` inside `try` leaving the method instead of reaching `catch` when the constructor cannot be called [#2802](https://github.com/zephir-lang/zephir/issues/2802)
- Fixed `let x = new X()` and `return new X()` taking the object before its constructor returns, so a failing constructor inside `try` changed `x` or the return value, and `x` released its old object first [#2802](https://github.com/zephir-lang/zephir/issues/2802)
- Fixed `new` in a function, or in a closure written in one, checking the constructor visibility against the calling class instead of the global scope [#2802](https://github.com/zephir-lang/zephir/issues/2802)
- Fixed `new` running the destructor of an object whose constructor or argument threw [#2802](https://github.com/zephir-lang/zephir/issues/2802)
- Fixed `new static()` of an abstract class going on with the method after PHP's Error [#2802](https://github.com/zephir-lang/zephir/issues/2802)
- Fixed `new` of a class without a constructor not evaluating its arguments [#2802](https://github.com/zephir-lang/zephir/issues/2802)
- Fixed `new` of a class that does not exist being a fatal error instead of PHP's Error [#2802](https://github.com/zephir-lang/zephir/issues/2802)
- Fixed calling an abstract method returning null, or throwing the wrong Error, instead of throwing PHP's Error [#2789](https://github.com/zephir-lang/zephir/issues/2789)
- Fixed an `abstract static` method of a class or a trait raising a warning at every startup [#2789](https://github.com/zephir-lang/zephir/issues/2789)
- Fixed a static call through an interface failing to compile, or crashing with a dynamic class, instead of throwing PHP's Error [#2789](https://github.com/zephir-lang/zephir/issues/2789)
- Fixed a `Class::method` string or a `[class, method]` array called as a function throwing the wrong Error [#2789](https://github.com/zephir-lang/zephir/issues/2789)
- Fixed `this->join()` and the other array built-in method names calling the PHP function of that name instead of the method of an object [#2770](https://github.com/zephir-lang/zephir/issues/2770)
- Fixed the array built-in `hasKey()` passing its arguments to `array_key_exists()` in the wrong order [#2770](https://github.com/zephir-lang/zephir/issues/2770)
- Fixed a dynamic method call through a variable named like an array built-in failing to compile [#2770](https://github.com/zephir-lang/zephir/issues/2770)
- Fixed a `mixed` variable failing to compile as an object, and `clone` of one crashing the compiler [#2770](https://github.com/zephir-lang/zephir/issues/2770)
- Fixed writing a property of an `object`, `mixed` or `callable` parameter failing to compile, and of an object without a known class crashing the compiler [#2770](https://github.com/zephir-lang/zephir/issues/2770)
- Fixed `let o->a[k][] = v` on a local object generating C that does not compile [#2770](https://github.com/zephir-lang/zephir/issues/2770)
- Fixed `let _SESSION = []` and any other assignment to a superglobal freeing the array the global still uses instead of writing the new value to it [#2856](https://github.com/zephir-lang/zephir/issues/2856)
- Fixed assigning an expression to a superglobal merging it into the old array instead of replacing it [#2856](https://github.com/zephir-lang/zephir/issues/2856)
- Fixed `fetch`, destructuring, `for` and `catch` variables and by-reference arguments named like a superglobal freeing its array [#2856](https://github.com/zephir-lang/zephir/issues/2856)
- Fixed `preg_match()` with a superglobal as `matches` failing to compile [#2856](https://github.com/zephir-lang/zephir/issues/2856)
- Fixed reading a superglobal from Zephir breaking a reference to it, such as the session's, or replacing an object in it with an empty array [#2856](https://github.com/zephir-lang/zephir/issues/2856)
- Fixed assigning a variable to a local declared with a superglobal name leaving the local unchanged [#2856](https://github.com/zephir-lang/zephir/issues/2856)
- Fixed the key and value of a `for` loop over an array or object being null after the loop instead of keeping the last element [#2856](https://github.com/zephir-lang/zephir/issues/2856)
- Fixed an optional `bool`, `int` or `double` parameter left out of a call getting an undefined value instead of its default with some C compilers [#2857](https://github.com/zephir-lang/zephir/issues/2857)

## [1.9.0] - 2026-11-20

### Added
- Added PHP 8.6 support [#2670](https://github.com/zephir-lang/zephir/issues/2670)

### Changed
- Raised the minimum `ext-zephir_parser` to 2.12.0 for all-caps class names in a cast, a type hint, a return type or `catch`, and a keyword as a named argument name [#2824](https://github.com/zephir-lang/zephir/issues/2824)
- Changed `doubleval()` to call PHP's function instead of inlining it, so PHP 8.6 reports its deprecation [#2670](https://github.com/zephir-lang/zephir/issues/2670)
- Changed `call_user_func()` and `call_user_func_array()` to throw PHP's TypeError for an invalid callback, such as an unknown method or a private method of another class, where they gave a warning and returned null; a private callback of the calling class is now accepted [#2824](https://github.com/zephir-lang/zephir/issues/2824)

### Fixed
- Fixed a method using `func_get_arg()` throwing when called through a callable such as `call_user_func()` [#2670](https://github.com/zephir-lang/zephir/issues/2670)
- Fixed `unique_key()` leaking a string for every number it converts [#2670](https://github.com/zephir-lang/zephir/issues/2670)
- Fixed `fetch` of a property skipping `__isset()`, visibility and initialization, and missing a property named by a non-string such as `1` [#2832](https://github.com/zephir-lang/zephir/issues/2832)
- Fixed an exception from `__isset()`, `__get()` or the property name during `fetch` not stopping the method [#2832](https://github.com/zephir-lang/zephir/issues/2832)
- Fixed `fetch` of `o->{"x"}` or of a property named by an `int` failing to compile [#2832](https://github.com/zephir-lang/zephir/issues/2832)
- Fixed `fetch a, a[k]` and `fetch k, a[k]` releasing the array or the key before reading it [#2832](https://github.com/zephir-lang/zephir/issues/2832)
- Fixed `isset`, `empty` and `fetch` reading the key silently and a container below the last one noisily, unlike PHP [#2832](https://github.com/zephir-lang/zephir/issues/2832)
- Fixed a property name with an escape such as `o->{"a\"b"}` being read, written and tested with its backslashes kept [#2832](https://github.com/zephir-lang/zephir/issues/2832)
- Fixed a compound assignment, `++` or `--` on an undefined property warning before the dynamic property deprecation, calling `__set()`, and leaving no property when an error handler throws, unlike PHP [#2808](https://github.com/zephir-lang/zephir/issues/2808)
- Fixed a compound assignment, `++` or `--` on a non-object warning instead of throwing PHP's Error [#2808](https://github.com/zephir-lang/zephir/issues/2808)
- Fixed `++` and `--` on an uninitialized typed property writing it after PHP's Error, and on a typed `int` property at its limit throwing the wrong TypeError or none [#2808](https://github.com/zephir-lang/zephir/issues/2808)
- Fixed a compound assignment on a property holding a typed reference throwing the property's TypeError instead of the reference's [#2808](https://github.com/zephir-lang/zephir/issues/2808)
- Fixed assigning a property of a non-object warning instead of throwing PHP's Error [#2808](https://github.com/zephir-lang/zephir/issues/2808)
- Fixed code after a property assignment that throws still running [#2808](https://github.com/zephir-lang/zephir/issues/2808)
- Fixed `o->{n} = v` with a non-string `n`, such as an `int`, warning instead of converting the name as PHP does [#2808](https://github.com/zephir-lang/zephir/issues/2808)
- Fixed `o->p[k] op= v` on a typed property that does not allow an array throwing a TypeError, where PHP creates the array [#2808](https://github.com/zephir-lang/zephir/issues/2808)
- Fixed errors naming an anonymous class cutting its name on PHP 8.6, which prints it whole [#2808](https://github.com/zephir-lang/zephir/issues/2808)
- Fixed a method's return type being resolved in the calling file, so a chained call warned about or was checked against a wrong class [#2824](https://github.com/zephir-lang/zephir/issues/2824)
- Fixed an all-caps class name such as `PDO` failing to parse in a cast, a type hint or `catch`, and `instanceof PDO` reading a constant [#2824](https://github.com/zephir-lang/zephir/issues/2824)
- Fixed named arguments being passed in the order written, and a skipped optional parameter getting `null` instead of its default [#2824](https://github.com/zephir-lang/zephir/issues/2824)
- Fixed a named argument failing to compile after a positional one or with a keyword as its name, such as `strlen(string: s)` [#2824](https://github.com/zephir-lang/zephir/issues/2824)
- Fixed a variadic parameter dropping the named arguments it has no parameter for [#2824](https://github.com/zephir-lang/zephir/issues/2824)
- Fixed a variable first assigned by a by-reference parameter, as in `parse_str(s, result)`, leaking what the callee stored in it [#2824](https://github.com/zephir-lang/zephir/issues/2824)
- Fixed `create_instance_params()` crashing when given arguments for a class without a constructor [#2839](https://github.com/zephir-lang/zephir/issues/2839)
- Fixed `var_export(x, true)` failing to compile when `x` is a cast, a native variable, a literal or another expression [#2774](https://github.com/zephir-lang/zephir/issues/2774)
- Fixed `var_export()` ignoring its `return` argument, so `var_export(x, true)` printed and `var_export(x)` returned the string without printing [#2774](https://github.com/zephir-lang/zephir/issues/2774)
- Fixed `var_export(x, true)` giving a partial string when an exception such as from a property hook stops the export [#2774](https://github.com/zephir-lang/zephir/issues/2774)
- Fixed `var_export()` and `var_dump()` of a string literal reading the variable of that name instead [#2774](https://github.com/zephir-lang/zephir/issues/2774)

## [1.8.0] - 2026-11-12

### Changed
- Added an inline cache to each method and static call site, so a call on the same class from the same class runs the method it resolved before without looking it up again [#2790](https://github.com/zephir-lang/zephir/issues/2790)
- Changed `==` and `!=` between `null` and a `var`, `string` or `array` to PHP's loose comparison, where `false`, `0`, `0.0`, `""` and `[]` equal `null`, reported by the new `loose-null-comparison` warning; use `===` to test for `null` [#2820](https://github.com/zephir-lang/zephir/issues/2820)
- Changed `__METHOD__` to PHP's `Class::method`, with the namespace, the declaring trait of a trait method and the namespaced name in a function [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Changed `__FUNCTION__` and `__METHOD__` in a closure to the name PHP gives it, `Ns\{closure}` before PHP 8.4 and `{closure:Class::method():LINE}` from 8.4 [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Added a cache record to each static property access, so a repeated read or write of `self::x`, `parent::x` or `X::x` skips the property lookup [#2805](https://github.com/zephir-lang/zephir/issues/2805)
- Raised the minimum `ext-zephir_parser` to 2.11.0 for the `X::class` parameter default grammar and the closure start line PHP 8.4 names a closure after [#2825](https://github.com/zephir-lang/zephir/issues/2825)

### Fixed
- Fixed a recursive `this->m()` in a loop, and a call in a loop on a local first assigned with `new`, running the method another object's class resolved to [#2790](https://github.com/zephir-lang/zephir/issues/2790)
- Fixed a computed `bool` in an array literal, such as `["k": a > b]`, being stored as `false` [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed a computed `bool` argument to a PHP function, such as `intval(a > b)`, failing to compile [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed `==` and `===` between a `bool` local or computed `bool` and a `var` always comparing the `var` with `false`, which broke `switch true { case x: }` [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed a `switch true` case such as `typeof x == "string"` never matching [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed a `bool` or `null` compared with a number being compared as numbers instead of as `bool` values [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed `<`, `<=`, `>` and `>=` between a `bool` and a `var`, and comparisons of a `bool` local with an `int` local or another `bool`, or of a native local with `null`, failing to compile [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed comparing a `var` with a `double` crashing the compiler, or failing to load because `zephir_compare_strict_double()` was missing [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed a `double` compared with an integer or a `var` being truncated to an integer, and `===` between an integer and a `double` being true [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed `>` and `>=` against a `var` holding `NAN` being true [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed a `char` extension global in a comparison being emitted as a multi-character C constant [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed a property default array key that is a constant or an expression, such as `self::ON`, failing to compile [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed PHP `bool` constants such as `ZEND_THREAD_SAFE` and `"boolean"` extension globals failing to compile [#2771](https://github.com/zephir-lang/zephir/issues/2771)
- Fixed `<`, `<=`, `>` and `>=` between `null` and a `var`, `string` or `array` comparing types instead of values [#2820](https://github.com/zephir-lang/zephir/issues/2820)
- Fixed `null` compared with an `array` local or a string or array literal failing to compile [#2820](https://github.com/zephir-lang/zephir/issues/2820)
- Fixed an explicit `null` passed to a nullable `array` or `string` parameter becoming `[]` or `""` [#2820](https://github.com/zephir-lang/zephir/issues/2820)
- Fixed `fetch` and `empty` on an empty array element writing into the source array, corrupting OPcache shared memory and Zephir array constants [#2826](https://github.com/zephir-lang/zephir/issues/2826)
- Fixed `X::class` of a global class, such as `DateTime::class`, and `parent::class` of a global parent starting with a backslash [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed `X::class` failing to compile for a class unknown at compile time, and not keeping the case it is written in [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed a `use` alias written in another case, such as `datetime` after `use DateTime`, not naming the imported class [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed `self::class`, `X::class`, `__CLASS__`, `__NAMESPACE__` and `__METHOD__` corrupting a namespace segment that starts like a C escape, such as `\nested` [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed `__METHOD__`, `__CLASS__` and `__NAMESPACE__` in a function crashing the compiler, and `__TRAIT__` being unsupported [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed names in a method, property or constant merged from a trait resolving against the using class's file instead of the trait's [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed `self`, `parent` and `static` in a closure resolving against the closure class instead of the class it is written in and its called class [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed `self`, `parent` and `static` in a closure written in a function not throwing PHP's Error [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed `let this->prop[] = value` in a closure failing to compile [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed `new parent()` and `instanceof parent` with a namespaced PHP parent class failing to compile [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed a class redefining a constant of its parent failing at module startup [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed `self::method()` of a non-static method from a static context crashing instead of throwing PHP's Error [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed a class constant, `X::class` or PHP constant as an array constant element or key, or as a typed or trait property default, failing to compile [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed a property default reading a single-quoted string constant being `null` [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed `\Attribute::TARGET_*` as an array constant key becoming `0` [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed `static::` in a class constant being accepted, where PHP refuses it [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed a class constant read from another class resolving `self::` against the reading class [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed a PHP string constant with a control character, such as `PHP_EOL`, in a declaration producing invalid C [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed `X::class`, and a class constant or `X::class` as an array key, failing to parse as a parameter default [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed a non-empty array parameter default being empty, or failing to compile on an untyped parameter [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed Reflection reporting no default for an untyped parameter and the wrong default for an array, a union-typed or an escaped string parameter [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed IDE stubs escaping a string constant twice, such as `'Stub\\\\Constants'` [#2825](https://github.com/zephir-lang/zephir/issues/2825)
- Fixed reading an uninitialized typed static property, alone or in `+=`, `-=`, `*=` or `.=`, not throwing PHP's Error [#2805](https://github.com/zephir-lang/zephir/issues/2805)
- Fixed `isset` of a static property, and of a property named by a string such as `this->{"x"}`, always being true [#2805](https://github.com/zephir-lang/zephir/issues/2805)
- Fixed a copy read from a property or static property that PHP code holds by reference changing the property [#2805](https://github.com/zephir-lang/zephir/issues/2805)
- Fixed code after a static property assignment that throws, such as a TypeError, still running [#2805](https://github.com/zephir-lang/zephir/issues/2805)
- Fixed a property read answered by `__get()`, such as `o->x`, leaking the value it returned [#2805](https://github.com/zephir-lang/zephir/issues/2805)
- Fixed a static property read in some methods freeing the property's value at the end of the method [#2805](https://github.com/zephir-lang/zephir/issues/2805)
- Fixed a property read such as `o->x` calling `__isset()` before `__get()`, and reading `null` when `__isset()` returned false [#2831](https://github.com/zephir-lang/zephir/issues/2831)
- Fixed reading a protected or private property from outside its class giving `null` instead of throwing PHP's Error [#2784](https://github.com/zephir-lang/zephir/issues/2784)
- Fixed reading an undefined property, or a property of a non-object, not raising PHP's warning [#2808](https://github.com/zephir-lang/zephir/issues/2808)
- Fixed reading an uninitialized typed property giving `null` instead of throwing PHP's Error [#2831](https://github.com/zephir-lang/zephir/issues/2831)
- Fixed `empty o->x` calling `__get()` on an object without `__isset()`, where PHP treats the property as empty [#2831](https://github.com/zephir-lang/zephir/issues/2831)
- Fixed `isset o->x->y` and `empty o->x->y` raising a notice when `o` or `o->x` is not an object [#2831](https://github.com/zephir-lang/zephir/issues/2831)
- Fixed `o->{n}` with a non-string `n`, such as an `int`, always reading `null` and failing `isset` instead of converting the name as PHP does [#2831](https://github.com/zephir-lang/zephir/issues/2831)
- Fixed code after a property read, `isset` or `empty` that throws still running [#2831](https://github.com/zephir-lang/zephir/issues/2831)
- Fixed `isset` of a property in one block of a method and of the same property after that block generating C that does not compile [#2831](https://github.com/zephir-lang/zephir/issues/2831)

## [1.7.0] - 2026-10-30

### Fixed
- Fixed a `bool` compared with `==`, `!=`, `===` or `!==` to `is_array()`, `is_null()`, `is_object()`, `is_string()`, `is_int()` or `is_resource()`, such as `true !== is_array(v)`, giving the wrong result because the condition was emitted without parentheses [#2810](https://github.com/zephir-lang/zephir/issues/2810)
- Fixed `+=`, `-=`, `*=`, `/=`, `%=` and `.=` on a dynamic property such as `this->{name}` overwriting it, and `|=`, `&=`, `^=`, `<<=` and `>>=` on it failing to compile [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed `*=`, `/=` and `%=` on a static property overwriting it instead of applying the operator [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed a compound assignment on a property reading the property before the right-hand side, losing a change the right-hand side makes to it [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed `.=` on an object property crashing the compiler in a method that made a call before it [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed `1 << n` shifting the literal as a 32-bit C `int` [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed bitwise operators truncating a `double` operand to 32 bits and skipping PHP's float to int deprecation [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed a `bool` left operand of a bitwise operator turning a literal right operand into 0 or 1 [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed bitwise operators reading a `var` operand like an `(int)` cast instead of throwing `TypeError`, warning or using GMP's operator as PHP does [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed a `var` local assigned a bitwise or `~` result becoming `bool` or `double` instead of an integer [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed `~` on a `bool` not throwing `TypeError`, and `~` on a `double`, a `string` or a local `var` failing to compile [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed bitwise operators with a `double`, `bool`, string or `null` literal, or a `mixed` or `string` variable, failing to compile or emitting invalid C [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed a bitwise operation on a fractional float literal being folded at compile time instead of deprecating at runtime [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed a bitwise result folded to `PHP_INT_MIN` emitting a C literal that compilers warn about [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed `|=`, `&=`, `^=`, `<<=` and `>>=` on an object or static property failing to compile [#2753](https://github.com/zephir-lang/zephir/issues/2753)
- Fixed `let x[] = value`, `let x[key] = value` and `let x->prop++` on a closure capture being rejected as "local only" [#2736](https://github.com/zephir-lang/zephir/issues/2736)
- Fixed `let x->prop++` and `let x->prop--` on a local variable breaking the C build [#2736](https://github.com/zephir-lang/zephir/issues/2736)
- Fixed a closure capture losing its value when the body assigns it a ternary or a runtime constant [#2736](https://github.com/zephir-lang/zephir/issues/2736)
- Fixed `.=` on a variable captured by reference replacing the reference instead of appending to the shared value [#2736](https://github.com/zephir-lang/zephir/issues/2736)
- Fixed a closure leaking memory when the body assigns a string or an array to a captured `int`, `double` or `bool` [#2736](https://github.com/zephir-lang/zephir/issues/2736)
- Fixed a protected method or static property inherited from a grandparent being rejected at compile time [#2734](https://github.com/zephir-lang/zephir/issues/2734)
- Fixed a protected or private method called on a typed variable from an unrelated class compiling [#2734](https://github.com/zephir-lang/zephir/issues/2734)
- Fixed protected and private methods being callable from any class at runtime instead of throwing `Error` [#2734](https://github.com/zephir-lang/zephir/issues/2734)
- Fixed an inaccessible method not falling back to `__call()` or `__callStatic()`, and a subclass method running instead of the caller's private method of the same name [#2734](https://github.com/zephir-lang/zephir/issues/2734)
- Fixed closures running in the scope of the class of `this` instead of the class they are written in [#2734](https://github.com/zephir-lang/zephir/issues/2734)
- Fixed an `internal` method running in the scope of the object's class instead of its own class [#2734](https://github.com/zephir-lang/zephir/issues/2734)
- Fixed `self::method()` running the method of the object's class instead of the one where the call is written [#2734](https://github.com/zephir-lang/zephir/issues/2734)
- Fixed `static::method()` reusing the private method resolved for another called class [#2734](https://github.com/zephir-lang/zephir/issues/2734)
- Fixed `new` of a class outside the extension or with `static`, and `clone`, ignoring the visibility of `__construct()` and `__clone()` [#2734](https://github.com/zephir-lang/zephir/issues/2734)
- Fixed an array callable crashing when called a second time, and an inaccessible one reported as an undefined function [#2734](https://github.com/zephir-lang/zephir/issues/2734)
- Fixed a key omitted from the `optimizations` section of `config.json` being turned off instead of keeping its default [#2731](https://github.com/zephir-lang/zephir/issues/2731)
- Fixed a key omitted from the `stubs`, `extra` or `api` section of `config.json` breaking `zephir stubs`, `zephir api` and `--indent` instead of keeping its default [#2731](https://github.com/zephir-lang/zephir/issues/2731)
- Fixed `call-gatherer-pass` turned off crashing the compiler on a function and dropping function attributes [#2731](https://github.com/zephir-lang/zephir/issues/2731)
- Fixed a function with an empty body crashing the compiler [#2731](https://github.com/zephir-lang/zephir/issues/2731)
- Fixed a function without parameters or return type raising a `Missing arginfo` warning when the extension loads [#2731](https://github.com/zephir-lang/zephir/issues/2731)
- Fixed a method call on another object reusing the inline cache of `this->method()` calls and running the method of the wrong class [#2731](https://github.com/zephir-lang/zephir/issues/2731)
- Fixed calling a namespaced Zephir function by its short, relative or fully qualified name failing with `Call to undefined function` or calling a PHP function of the same name [#2731](https://github.com/zephir-lang/zephir/issues/2731)
- Fixed `--quiet` and `--verbose` being ignored while `-q` and `-v` worked [#2728](https://github.com/zephir-lang/zephir/issues/2728)
- Fixed `-q`, `-v`, `-V`, `--quiet` or `--verbose` before the command printing the help screen instead of running it [#2728](https://github.com/zephir-lang/zephir/issues/2728)
- Fixed the `verbose` setting and `-v` having no effect instead of printing the stack trace of a failed `generate` or `build` [#2728](https://github.com/zephir-lang/zephir/issues/2728)
- Fixed `--version`, `--dumpversion` and `-dumpversion` printing the help screen instead of the version [#2728](https://github.com/zephir-lang/zephir/issues/2728)
- Fixed `globals_get()` and `globals_set()` rejecting `hash` extension globals [#2726](https://github.com/zephir-lang/zephir/issues/2726)
- Fixed a `hash` global with a default other than `NULL` breaking the C build instead of being reported [#2726](https://github.com/zephir-lang/zephir/issues/2726)
- Fixed an `ini-entry` on a `hash` global being silently ignored [#2726](https://github.com/zephir-lang/zephir/issues/2726)
- Fixed `globals_set()` on a `string` global leaking the value on every call [#2725](https://github.com/zephir-lang/zephir/issues/2725)
- Fixed a `module` `string` global set by `globals_set()` reading freed memory in the next request [#2725](https://github.com/zephir-lang/zephir/issues/2725)
- Fixed `globals_set()` writing an empty string and continuing when the value cannot be converted to `string` [#2725](https://github.com/zephir-lang/zephir/issues/2725)
- Fixed `globals_set()` on a numeric or `char` global writing the value and continuing when the conversion threw [#2725](https://github.com/zephir-lang/zephir/issues/2725)
- Fixed `globals_get()` on a `string` global yielding the text `ZEPHIR_GLOBAL(...)` instead of its value anywhere but a direct `return` [#2725](https://github.com/zephir-lang/zephir/issues/2725)
- Fixed a one character extension global name being rejected while names that are not C identifiers, such as `my-setting` or `1abc`, broke the C build [#2725](https://github.com/zephir-lang/zephir/issues/2725)
- Fixed an extension global nested more than one level deep, or clashing with a struct or a kernel member, being silently merged or breaking the C build instead of being reported [#2725](https://github.com/zephir-lang/zephir/issues/2725)
- Fixed an invalid `globals` entry in `config.json` being reported as an internal error [#2725](https://github.com/zephir-lang/zephir/issues/2725)
- Fixed `{class}::{method}()` failing to compile in C when the method name is a parameter [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed `self::{method}()`, `parent::{method}()` and `Class::{method}()` compiling to nothing [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed `Class::{"method"}()`, `self::{"method"}()` and `static::{"method"}()` compiling to nothing, and `{class}::{"method"}()` reading a variable named after the string [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed `static::{method}()` and `CONSTANT::{method}()` compiling to nothing [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed `{class}::method()` and `{class}::{method}()` used as statements crashing the compiler [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed a dynamic method name that is not a string calling a method named `""` instead of throwing `Error` as PHP does [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed `let name = obj->{name}()` and `let name = {class}::{name}()` reading the method name after clearing it [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed `{class}::method()` dispatching on `stdClass` with a warning for an object or a non-string class instead of using the object's class or throwing `Error` [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed `{class}::method()` with an unknown class raising an uncatchable fatal error after evaluating the arguments [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed a dynamic static call to a non-static method running without `$this` instead of forwarding `$this` or throwing `Error` as PHP does [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed the `__call()` and `__callStatic()` fallback of `self::{method}()` resolving `self` against the calling script and deprecating on PHP 8.2+ [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed `parent::{method}()` naming the wrong class for an undefined method called on a grandchild [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed `mixed` variables being rejected as dynamic class and method names [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed `let param = parent::method()` failing to compile in C [#2723](https://github.com/zephir-lang/zephir/issues/2723)
- Fixed `static::CONSTANT` reading the declaring class constant instead of the called class one [#2711](https://github.com/zephir-lang/zephir/issues/2711)
- Fixed class constant, property and parameter defaults reading a class constant failing to compile, or reflecting `null`, with `static-constant-class-folding` off [#2711](https://github.com/zephir-lang/zephir/issues/2711)
- Fixed a typed variable failing to compile when assigned a class constant with `static-constant-class-folding` off [#2711](https://github.com/zephir-lang/zephir/issues/2711)
- Fixed a PHP internal class constant such as `\PDO::ATTR_PERSISTENT` emitting an undeclared class entry with `static-constant-class-folding` off [#2711](https://github.com/zephir-lang/zephir/issues/2711)
- Fixed compound assignment operators on dynamic variables `let {x} op= v` being compiled as a plain assignment or rejected [#2710](https://github.com/zephir-lang/zephir/issues/2710)
- Fixed dynamic variables ignoring non-string names, accepting `this`, exporting an array literal as `null` and not writing through the caller's variables and references as PHP does [#2710](https://github.com/zephir-lang/zephir/issues/2710)
- Fixed `unset` and `array_key_exists()` looking up a `null` key as a one byte key instead of the empty string [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Fixed `unset` and `array_key_exists()` converting float, bool and resource keys and reporting illegal keys differently from PHP [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Fixed `array_key_exists()` and `in_array()` returning `false` instead of throwing `TypeError` for a non-array [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Fixed an array literal with a variable key failing to compile, or emitting C that does not compile, for most value types [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Fixed `double`, `bool` and literal `null` array keys failing to compile, or emitting invalid C for `empty`, instead of converting as PHP does [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Fixed `fetch` with a literal key crashing the compiler instead of reporting a compile error [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Fixed `let a[k][] = v` on an `array` parameter failing to compile with "Cannot use non-initialized variable as an object" [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Fixed `mixed` array keys, and `uint` and `ulong` keys in `isset`, `fetch`, `unset` and reads, failing to compile or passing the key's address to the kernel [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Fixed `isset this->p[k]` rejecting integer keys [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Fixed float, bool and null keys in class constant and property default arrays failing to compile, becoming string keys, or deprecating on every `new` and at startup instead of being converted as PHP does [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Fixed execution continuing after an array or string offset read, write, `isset`, `fetch`, `empty`, property `isset`, `array_key_exists()` or `in_array()` threw [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Fixed closure class names continuing to count up across compilations in one process, orphaning previously generated files [#2687](https://github.com/zephir-lang/zephir/issues/2687)
- Fixed function and method call cache slots continuing to count up across compilations in one process [#2687](https://github.com/zephir-lang/zephir/issues/2687)
- Fixed arrow closures failing to resolve `use ... as` aliases declared in the file [#2686](https://github.com/zephir-lang/zephir/issues/2686)
- Fixed closures in a sub-namespace resolving unqualified class names against the extension root namespace [#2686](https://github.com/zephir-lang/zephir/issues/2686)
- Fixed optional parameters with a `null` default on methods of extension classes being counted as required, failing calls that omit them [#2763](https://github.com/zephir-lang/zephir/issues/2763)
- Fixed calls passing several arguments to a variadic method of an extension class failing to compile [#2763](https://github.com/zephir-lang/zephir/issues/2763)
- Fixed property shortcuts ignoring the declared property type, leaving the generated getter and setter untyped [#2761](https://github.com/zephir-lang/zephir/issues/2761)
- Fixed a class-typed `@var` on a property shortcut producing an untyped getter, or a compile error with a `set` shortcut, instead of a class type [#2761](https://github.com/zephir-lang/zephir/issues/2761)
- Fixed a typed getter reporting a return-type `TypeError` instead of PHP's uninitialized property `Error` [#2761](https://github.com/zephir-lang/zephir/issues/2761)
- Fixed union-typed parameters accepting any value instead of checking and coercing it as PHP does [#2761](https://github.com/zephir-lang/zephir/issues/2761)
- Fixed `unset this->{"name"}[key]` and `unset this->{name}[key]` silently leaving the key in place [#2705](https://github.com/zephir-lang/zephir/issues/2705)
- Fixed nested `unset a[x][y]` on properties and locals, and `unset self::p[x]`, removing the key from a copy instead of the container [#2705](https://github.com/zephir-lang/zephir/issues/2705)
- Fixed execution continuing after an `unset` threw [#2705](https://github.com/zephir-lang/zephir/issues/2705)
- Fixed a property named by a non-string variable reporting "Cannot access empty property" instead of converting the name as PHP does [#2705](https://github.com/zephir-lang/zephir/issues/2705)
- Fixed `explode()` raising a warning and returning an empty string for a non-string separator or subject instead of coercing it or throwing `TypeError` as PHP does [#2684](https://github.com/zephir-lang/zephir/issues/2684)
- Fixed `explode()` silently converting an invalid limit instead of throwing `TypeError`, and execution continuing after `explode()` threw [#2684](https://github.com/zephir-lang/zephir/issues/2684)
- Fixed `zephir compile` failing on macOS 15 because pre-compiled headers were built without the C standard autoconf adds to the compiler
- Fixed `parent::` method calls, constants and static properties crashing the compiler when the parent class cannot be located instead of reporting a compile error [#2714](https://github.com/zephir-lang/zephir/issues/2714)
- Fixed a class with an array property crashing the compiler when its parent class cannot be located [#2714](https://github.com/zephir-lang/zephir/issues/2714)
- Fixed `let parent::x = v` and its compound forms always failing to compile with "does not extend any class" [#2714](https://github.com/zephir-lang/zephir/issues/2714)
- Fixed `new parent()`, `instanceof parent` and `instanceof self` resolving to a class named `parent` or `self` in the current namespace [#2714](https://github.com/zephir-lang/zephir/issues/2714)
- Fixed `<<` and `>>` between two dynamic variables calling kernel functions that were never defined, so the extension failed to load
- Fixed `<<` and `>>` on integers using C shifts instead of PHP's rules, where a count of 64 or more yields 0 or -1 and a negative count throws `ArithmeticError`, and a negative literal count crashing the compiler
- Fixed unary minus on a dynamic variable negating the variable itself, hanging on an array or object, and ignoring PHP's warnings, `TypeError` and integer overflow to float
- Fixed the short ternary `a ?: b` evaluating `a` twice when it is truthy, repeating its side effects
- Fixed `continue` in a `do`-`while` loop skipping the code that evaluates the condition, so the loop tested a stale or uninitialized value
- Fixed execution continuing after an operator throws, such as `+`, `/`, `%`, `.`, `++`, bitwise and loose comparisons, instead of stopping as PHP does
- Fixed a compound assignment on a property or static property writing the value back after the operator threw, and a static property `+=`/`-=` leaking its new value
- Fixed code after a nested `try` jumping to the inner `catch`, and an exception no `catch` matches being swallowed instead of propagating
- Fixed assigning a non-array value, including `null`, to an `array` variable storing it instead of throwing PHP's `TypeError` [#2689](https://github.com/zephir-lang/zephir/issues/2689)
- Fixed assigning a typed non-array variable or a closure to an `array` variable generating invalid C or storing it instead of failing to compile [#2689](https://github.com/zephir-lang/zephir/issues/2689)
- Fixed `let a[k] += v` and every other compound assignment on an array element, including a property or static property element, overwriting the element instead of applying the operator [#2747](https://github.com/zephir-lang/zephir/issues/2747)
- Fixed a compound assignment on an appended element such as `let a[] -= v` appending `v` instead of applying the operator to `null` [#2747](https://github.com/zephir-lang/zephir/issues/2747)
- Fixed bitwise compound assignments such as `let a[k] &= v` on an array element failing to compile [#2747](https://github.com/zephir-lang/zephir/issues/2747)
- Fixed the index of an element assignment such as `let a[k()] = v()` being evaluated after the right-hand side instead of before it as PHP does [#2747](https://github.com/zephir-lang/zephir/issues/2747)
- Fixed reading a missing array key raising the PHP 5 notice `Undefined index` instead of PHP's `Undefined array key` warning
- Fixed reading an offset of `null` or a scalar being silent or raising `Cannot use a scalar value as an array` instead of PHP's `Trying to access array offset` warning
- Fixed reading an array offset ignoring PHP's float and null offset deprecations, resource offset warning and illegal offset `TypeError`
- Fixed reading an offset of an object without `ArrayAccess` returning `null` instead of using the object's own handler, as for a `SimpleXMLElement` attribute
- Fixed writing an offset of a scalar warning `Cannot use a scalar value as an array (2)` or turning it into an array instead of throwing as PHP does
- Fixed a nested write such as `let a[i][j] = v` on a container that is not an array being a fatal error instead of PHP's behavior
- Fixed writing an offset ignoring PHP's offset conversions, deprecations and `TypeError`, and the deprecation for turning `false` into an array
- Fixed writing an offset of an object without `ArrayAccess` being ignored instead of using the object's own handler or throwing
- Fixed writing an array element that is a reference replacing the reference instead of writing through it
- Fixed writing an offset of a typed property that does not allow arrays turning it into an array instead of throwing `Cannot auto-initialize an array inside property`
- Fixed writing an offset of a property of a non-object being silently ignored instead of throwing `Attempt to modify property`
- Fixed `isset`, `empty()` and `fetch` on an illegal array offset warning `Illegal offset type` instead of throwing PHP's `TypeError`, and ignoring PHP's float, null and resource offset diagnostics
- Fixed `isset`, `empty()` and `fetch` on an object without `ArrayAccess` answering `false` instead of asking the object's own handler, as for a `SimpleXMLElement` attribute
- Fixed `empty(a[k])` written with parentheses reading the offset noisily instead of using PHP's silent `empty()` handler
- Fixed writing an offset through an array element that is a reference to a typed property turning it into an array instead of throwing when the type does not allow one
- Fixed `+`, `-`, `*`, `/` and `%` with a string or array local, or a string, null or array literal, failing to compile instead of computing or throwing `TypeError` as PHP does [#2676](https://github.com/zephir-lang/zephir/issues/2676)
- Fixed `+=`, `-=` and `*=` on a `var` or an object property rejecting a string or bool operand and ignoring `null` [#2676](https://github.com/zephir-lang/zephir/issues/2676)
- Fixed `+`, `-` and `*` with a bool operand applying the wrong operator or yielding a bool instead of PHP's integer result [#2677](https://github.com/zephir-lang/zephir/issues/2677)
- Fixed `+`, `-` and `*` of an integer local with a float literal truncating the result to an integer

### Added
- Added the `lossy-float-key` warning, reporting at compile time a fractional float key in a class constant or property default that PHP deprecates when it evaluates the declaration [#2706](https://github.com/zephir-lang/zephir/issues/2706)
- Added `instanceof static`, which tests against the called class as PHP does [#2714](https://github.com/zephir-lang/zephir/issues/2714)

### Changed
- Raised the minimum `ext-zephir_parser` to 2.10.0 for the `instanceof static` [#2714](https://github.com/zephir-lang/zephir/issues/2714), `static::CONSTANT` [#2711](https://github.com/zephir-lang/zephir/issues/2711), `static::{method}()` and `CONSTANT::{method}()` [#2723](https://github.com/zephir-lang/zephir/issues/2723) grammar
- Released the table a request `hash` global holds at the end of the request, so C code freeing it must reset it to `NULL` [#2726](https://github.com/zephir-lang/zephir/issues/2726)

## [1.6.1] - 2026-10-02

### Fixed
- Fixed a bitwise operator with a dynamic operand under an `int`, `bool` or `double` left operand failing to compile (`invalid operands to binary <<`), and a dynamic operand of a bitwise operator being truncated to 32 bits

## [1.6.0] - 2026-10-01

### Added
- Added a warning for unrecognized top-level settings in `config.json` [#2449](https://github.com/zephir-lang/zephir/issues/2449)
- Added a report for an unrecognized key in the `warnings` or `optimizations` section, and for an unrecognized `-W`, `-w`, `-f` or `-fno-` flag [#2727](https://github.com/zephir-lang/zephir/issues/2727)
- Added an opt-in `<Ns>\Buffer` kernel class holding a fixed-size contiguous C array of doubles or integers, readable from C as a raw pointer [#2721](https://github.com/zephir-lang/zephir/issues/2721)
- Added a kernel fast path so `buffer[i]` in Zephir source reads and writes the element directly instead of dispatching `offsetGet()` or `offsetSet()` [#2721](https://github.com/zephir-lang/zephir/issues/2721)
- Added support for capturing a method parameter by reference in a closure `use (&x)` clause [#2668](https://github.com/zephir-lang/zephir/issues/2668)

### Fixed
- Fixed `(int)`, `intval()` and integer locals reading any object as `1` instead of using its own conversion or warning as PHP does [#2746](https://github.com/zephir-lang/zephir/issues/2746)
- Fixed `(double)`, `doubleval()` and `double` locals reading any object as `1.0` and a resource as `1.0` instead of its handle [#2746](https://github.com/zephir-lang/zephir/issues/2746)
- Fixed an integer conversion of a float string beyond the int range returning `0` instead of saturating as PHP does [#2746](https://github.com/zephir-lang/zephir/issues/2746)
- Fixed a `double` parameter converting any argument instead of coercing it or throwing `TypeError` as a PHP `float` parameter does [#2746](https://github.com/zephir-lang/zephir/issues/2746)
- Fixed `/` always returning a float where PHP returns an int for an exact integer division [#2675](https://github.com/zephir-lang/zephir/issues/2675)
- Fixed `/=` on a `var` variable or an object property overwriting the value instead of dividing it [#2675](https://github.com/zephir-lang/zephir/issues/2675)
- Fixed `/` with a bool operand compiling to a subtraction [#2677](https://github.com/zephir-lang/zephir/issues/2677)
- Fixed `/` with an array, object or non-numeric string operand not throwing `TypeError` as PHP does [#2676](https://github.com/zephir-lang/zephir/issues/2676)
- Fixed `%` with an array, object or non-numeric string operand not throwing `TypeError` as PHP does [#2676](https://github.com/zephir-lang/zephir/issues/2676)
- Fixed `%` with a bool operand compiling to a subtraction [#2677](https://github.com/zephir-lang/zephir/issues/2677)
- Fixed `%` of a `var` with a `double`, or of an integer with `true`, failing to compile [#2676](https://github.com/zephir-lang/zephir/issues/2676)
- Fixed `%=` on a `var` variable or an object property failing to compile or overwriting the value [#2676](https://github.com/zephir-lang/zephir/issues/2676)
- Fixed `/=` and `%=` on a typed local crashing on a zero divisor [#2676](https://github.com/zephir-lang/zephir/issues/2676)
- Fixed `+`, `-` and `*` of a `var` with a native number truncating a float result to int [#2744](https://github.com/zephir-lang/zephir/issues/2744)
- Fixed `+`, `-` and `*` of a `var` with a native number not overflowing to float or throwing `TypeError` as PHP does [#2744](https://github.com/zephir-lang/zephir/issues/2744)
- Fixed `-=` and `*=` on a `var` crashing for a string value and keeping a stale type for an int that overflows to float [#2744](https://github.com/zephir-lang/zephir/issues/2744)
- Fixed assigning a `var` to an integer variable losing precision above 2^53 [#2744](https://github.com/zephir-lang/zephir/issues/2744)
- Fixed `time()` returning the previous second shortly after a second boundary, because it read a different clock than PHP `time()` [#2739](https://github.com/zephir-lang/zephir/issues/2739)
- Fixed `Attribute::*` constants in attribute arguments, class constants, property defaults, parameter defaults and method bodies being frozen to the values of the PHP that ran `zephir generate` [#2738](https://github.com/zephir-lang/zephir/issues/2738)
- Fixed IDE stubs printing a frozen number instead of the source `Attribute::*` expression [#2738](https://github.com/zephir-lang/zephir/issues/2738)
- Fixed a typed property default that is a single `Attribute::*` constant being rejected [#2738](https://github.com/zephir-lang/zephir/issues/2738)
- Fixed a value written through a `use (&x)` capture never releasing the one it replaced [#2668](https://github.com/zephir-lang/zephir/issues/2668)
- Fixed a `use (&x)` capture inside a nested closure being attributed to a same-named parameter of the enclosing method [#2668](https://github.com/zephir-lang/zephir/issues/2668)
- Fixed a static property read and a by-reference function argument writing over a `use (&x)` capture instead of into its shared slot [#2668](https://github.com/zephir-lang/zephir/issues/2668)
- Fixed a compiler warning being discarded in silence when its key was not registered [#2727](https://github.com/zephir-lang/zephir/issues/2727)
- Fixed `non-valid-unset`, `non-valid-require`, `non-valid-require-once` and `extra-parentheses` never printing [#2727](https://github.com/zephir-lang/zephir/issues/2727)
- Fixed `invalid-array-index` and `non-valid-objectupdate` being raised under an unregistered key [#2727](https://github.com/zephir-lang/zephir/issues/2727)
- Fixed a `warnings` key omitted from `config.json` losing its default instead of keeping it [#2727](https://github.com/zephir-lang/zephir/issues/2727)
- Fixed the non-object property increment warning naming the wrong operation [#2727](https://github.com/zephir-lang/zephir/issues/2727)
- Fixed `int`, `uint`, `long`, `ulong`, `double` and `char` extension globals not registering a php.ini directive [#2449](https://github.com/zephir-lang/zephir/issues/2449)
- Fixed a string extension global's php.ini directive never reaching the global [#2449](https://github.com/zephir-lang/zephir/issues/2449)
- Fixed php.ini values for extension globals being discarded at the start of every request [#2449](https://github.com/zephir-lang/zephir/issues/2449)
- Fixed `globals_set()` on a namespaced extension global leaking into the next request [#2449](https://github.com/zephir-lang/zephir/issues/2449)
- Fixed an `int` extension global being declared as a C `int` instead of `zend_long` [#2449](https://github.com/zephir-lang/zephir/issues/2449)
- Fixed `ZEPHIR_USE_PHP_JSON` never being defined on PHP 8.4 and 8.5, where php-src no longer declares `HAVE_JSON`
- Fixed a called method name being lower-cased at code generation, so `__call()` and `__callStatic()` now receive the name as it was written at the call site, as they do in PHP [#2715](https://github.com/zephir-lang/zephir/issues/2715)
- Fixed a method name held in a variable being lower-cased again at runtime by the call macros [#2715](https://github.com/zephir-lang/zephir/issues/2715)
- Fixed a call to an undefined method or function being reported with the lower-cased name instead of the spelling at the call site [#2715](https://github.com/zephir-lang/zephir/issues/2715)
- Fixed `.=` rejecting a `double` or `bool` operand on a `string` or `var` left-hand side [#2664](https://github.com/zephir-lang/zephir/issues/2664)
- Fixed `.= null` leaving the left operand unconverted instead of turning it into a string [#2664](https://github.com/zephir-lang/zephir/issues/2664)
- Fixed `.=` on an object property overwriting it instead of appending for every operand but a string [#2664](https://github.com/zephir-lang/zephir/issues/2664)
- Fixed `.=` on a static property overwriting it instead of appending for a literal operand [#2664](https://github.com/zephir-lang/zephir/issues/2664)
- Fixed the `.` operator rejecting a `bool` or `char` operand [#2664](https://github.com/zephir-lang/zephir/issues/2664)
- Fixed `.=` rejecting an array operand on a local variable, where PHP appends `Array` and raises `Array to string conversion` [#2664](https://github.com/zephir-lang/zephir/issues/2664)
- Fixed a project command run outside a Zephir project to name the missing `config.json` and the subdirectory holding one, instead of `Extension namespace cannot be loaded` [#2431](https://github.com/zephir-lang/zephir/issues/2431)
- Fixed `zephir compile` and `zephir stubs` ending in an uncaught fatal error instead of reporting it and exiting with 1 [#2431](https://github.com/zephir-lang/zephir/issues/2431)
- Fixed `zephir clean` printing a shell `cd` error when there is no `ext/` directory [#2431](https://github.com/zephir-lang/zephir/issues/2431)
- Fixed `zephir api` doing nothing, and the HTML API generation it runs failing on PHP 8 and on Windows [#2431](https://github.com/zephir-lang/zephir/issues/2431)

## [1.5.0] - 2026-09-18

### Added
- Added PHP attributes on a class, interface, trait, property, class constant, method and parameter, reported by Reflection as they are for a PHP class [#2466](https://github.com/zephir-lang/zephir/issues/2466)
- Added `#[\Attribute]` support, so a Zephir class can be used as an attribute class [#2466](https://github.com/zephir-lang/zephir/issues/2466)
- Added PHP attributes on a top-level function and its parameters. On a ZTS PHP up to 8.2 a *named* argument of a function attribute is reported positionally, because php-src's `function_copy_ctor()` copies an attribute argument's value without its name; php-src 8.3 removed that copy and reports the name [#2466](https://github.com/zephir-lang/zephir/issues/2466)

### Changed
- Attribute arguments are folded at compile time, so an argument that is not a constant expression is a compile error [#2466](https://github.com/zephir-lang/zephir/issues/2466)
- Raised the minimum `ext-zephir_parser` to 2.8.0 for the attribute grammar [#2466](https://github.com/zephir-lang/zephir/issues/2466)
- A call to an undefined function or method now throws `Error` with PHP's own message and raises no warning first, instead of `RuntimeException` [#2712](https://github.com/zephir-lang/zephir/issues/2712)

### Removed
- Removed the `is_private_property()` builtin, whose optimizer emitted a kernel function that does not exist [#2712](https://github.com/zephir-lang/zephir/issues/2712)

### Fixed
- Fixed the first write or unset of an array property leaking the separated array, and every object it held, because the dup's only reference was dropped before the release [#2698](https://github.com/zephir-lang/zephir/issues/2698)
- Fixed the persistent keys of an array class constant or array property default being freed by a copy written with a runtime built key, which corrupted the heap [#2699](https://github.com/zephir-lang/zephir/issues/2699)
- Fixed `unset` of a literal offset on a property leaking the offset and emitting the unset twice, which gave an `ArrayAccess` property two `offsetUnset()` calls [#2702](https://github.com/zephir-lang/zephir/issues/2702)
- Fixed `unset` of an offset held in a native `int` variable not compiling [#2702](https://github.com/zephir-lang/zephir/issues/2702)
- Fixed `unset` of an offset on a plain object, on a reference, and from PHP 8.1 on a scalar or `false`, which stayed silent where PHP reports an error [#2702](https://github.com/zephir-lang/zephir/issues/2702)
- Fixed a literal numeric string array offset not resolving to the integer key PHP resolves it to, so `a["3"]` and `a[3]` now name the same element [#2708](https://github.com/zephir-lang/zephir/issues/2708)
- Fixed three duplicated code generation branches emitting a string array offset with a length one byte too long [#2708](https://github.com/zephir-lang/zephir/issues/2708)
- Fixed `let {"name"} = value` emitting a kernel function removed in 0.18.0, so the generated C did not compile [#2710](https://github.com/zephir-lang/zephir/issues/2710)
- Fixed reading a class constant with `static-constant-class-folding` off emitting an undeclared kernel function, and a value where its address was required [#2711](https://github.com/zephir-lang/zephir/issues/2711)
- Fixed an unreachable variable defaults path that called an undefined `add_slashes()`, by deleting it [#2707](https://github.com/zephir-lang/zephir/issues/2707)
- Fixed a method with an empty or comment only body never releasing the memory frame its parameter conversion opened, which retained 232 to 288 bytes per call [#2716](https://github.com/zephir-lang/zephir/issues/2716)
- Fixed a `try` without a `catch` clause never releasing its memory frame when its body throws, since the exception is cleared and control carries on [#2716](https://github.com/zephir-lang/zephir/issues/2716)

## [1.4.0] - 2026-09-08

### Added
- Added PHP compatible string offsets, so reading, writing, `isset()`, `empty()` and `unset()` on a string behave as they do in PHP, including negative offsets, out of range warnings, dynamically typed sources and `for c in s` [#760](https://github.com/zephir-lang/zephir/issues/760)
- Added an `unassigned-variable` warning, on by default, for a local that is read but never assigned [#2654](https://github.com/zephir-lang/zephir/issues/2654)

### Changed
- Widened the `conditional-initialization` warning to every local that can be read before it is assigned, instead of only one assigned exactly once in a deeper branch [#2679](https://github.com/zephir-lang/zephir/issues/2679)

### Fixed
- Fixed `Closure::bindTo()`, `Closure::bind()` and `Closure::call()` dropping a closure's `use (...)` captures, which read back as `null` or crashed the process [#2667](https://github.com/zephir-lang/zephir/issues/2667)
- Fixed `var_dump()` and `print_r()` of a closure crashing the process on PHP 8.4 and later, and reporting the internal capture carrier as `$this` instead of the enclosing object on every version [#2667](https://github.com/zephir-lang/zephir/issues/2667)
- Fixed a compile error being replaced by a deprecation notice on PHP 8.4 and later, by marking six implicitly nullable parameters as nullable and letting a deprecation report as PHP reports it [#2663](https://github.com/zephir-lang/zephir/issues/2663)
- Fixed a by-reference call argument reading a copy of the container instead of its storage slot, which lost or aliased a write to a shared array, reported a missing element PHP creates, and freed the property's array when the callee replaced its argument [#2691](https://github.com/zephir-lang/zephir/issues/2691)
- Fixed a by-reference subscript argument borrowing the container value, which lost the write whenever the value was shared and leaked the `offsetGet()` result for an `ArrayAccess` container [#2691](https://github.com/zephir-lang/zephir/issues/2691)
- Fixed a read-only subscript read of an `ArrayAccess` object releasing the value `offsetGet()` owns, which leaked 96 bytes per call or corrupted the heap, and limited the read-only shortcut to a container proven to hold a native array [#2682](https://github.com/zephir-lang/zephir/issues/2682)
- Fixed `explode()` returning the `limit = 2` result for a limit of `0`, `1` or negative, and looping forever on an empty separator where PHP throws `ValueError` [#2674](https://github.com/zephir-lang/zephir/issues/2674)
- Fixed `fetch` and `empty()` on an `ArrayAccess` object releasing the string offset before `offsetGet()` received it, so the object was silently handed the key `offsetget` [#2656](https://github.com/zephir-lang/zephir/issues/2656)
- Fixed the array `isset` helpers never releasing the `offsetExists()` return value, and holding no reference to the container across the two userland calls, as PHP's own `zend_std_read_dimension()` does [#2656](https://github.com/zephir-lang/zephir/issues/2656)
- Fixed `unset obj->property` leaking the property name string on every call [#2656](https://github.com/zephir-lang/zephir/issues/2656)
- Fixed a leaked exception instance when a `throw` cannot construct its exception, a leaked callable when an internal call names an unknown function, and an uninitialized return slot in the `zephir_return_call_*()` helpers [#2656](https://github.com/zephir-lang/zephir/issues/2656)
- Fixed a declared but never assigned variable reaching userland as an uninitialized zval, printed by `var_dump()` as `UNKNOWN:0`, where PHP evaluates an unset variable as `null` [#2654](https://github.com/zephir-lang/zephir/issues/2654)
- Fixed a variable assigned only inside a conditional branch reaching userland as an uninitialized zval on a path that skips the assignment [#2679](https://github.com/zephir-lang/zephir/issues/2679)
- Fixed the `zephir_array_*_long()` helpers truncating a negative or large index to 32 bits on Windows, where `unsigned long` is narrower than `zend_long`, so `s[-1]` read index 4294967295 and a write tried to grow the string to 4 GB [#2666](https://github.com/zephir-lang/zephir/issues/2666)
- Fixed Zephir `long`/`ulong` mapping to a C `long`, 32-bit on Windows, so a 64-bit value truncated and `Z_PARAM_LONG()` stored 8 bytes into a 4-byte local [#2666](https://github.com/zephir-lang/zephir/issues/2666)
- Fixed the kernel signatures that carry a PHP integer (`zephir_get_intval_ex()`, the comparison, division and modulo helpers, `zephir_substr()`, `zephir_fast_explode()`, `zephir_preg_match()` and the multi-dimensional array key) using a C `long` [#2666](https://github.com/zephir-lang/zephir/issues/2666)
- Fixed a multi-dimensional array index reaching `zephir_array_update_multi()` as a C `int` where the callee reads a `zend_long`, so `a[0][1]` produced keys such as 140733193388033 on Windows [#2666](https://github.com/zephir-lang/zephir/issues/2666)
- Fixed a `uint`/`ulong` multi-dimensional array index being passed by address, so the pointer value became the array key [#2666](https://github.com/zephir-lang/zephir/issues/2666)
- Fixed six `zephir_safe_mod_*()` helpers being declared and emitted but never defined, so any `%` with a float operand died at load with `undefined symbol` [#2666](https://github.com/zephir-lang/zephir/issues/2666)
- Fixed `%` yielding a float instead of an `int`, which lost every result above 2^53 [#2666](https://github.com/zephir-lang/zephir/issues/2666)
- Fixed `/ 0` and `% 0` raising an `E_WARNING` and returning 0 instead of throwing `DivisionByZeroError` as PHP 8 does [#2666](https://github.com/zephir-lang/zephir/issues/2666)
- Fixed `PHP_INT_MIN % -1` crashing the process with SIGFPE [#2666](https://github.com/zephir-lang/zephir/issues/2666)
- Fixed a float divisor being silently truncated to an integer by `/` and `%` [#2666](https://github.com/zephir-lang/zephir/issues/2666)
- Fixed a `-Wformat` warning in `zephir_fclose()` by casting the resource handle to `zend_long` and formatting it with the portable `ZEND_LONG_FMT` macro instead of `%d`, preserving compatibility with PHP 8.0's `int` handle.
- A variable whose only consumer is a closure's `use (...)` clause now counts as used: it is no longer reported as `unused-variable`, and it is declared in the generated C. A declared-but-unassigned capture was skipped by both, so the generated code referenced an undeclared identifier and the extension failed to build. Capturing a variable that was never declared now fails with `Cannot capture variable 'x' because it wasn't declared` instead of a PHP fatal error [#2029](https://github.com/zephir-lang/zephir/issues/2029)
- Fixed array defaults on a class (typed `array` property defaults, trait array property defaults and array class constants), which were one shared table that every instance mutated in place instead of being copy-on-write [#2651](https://github.com/zephir-lang/zephir/issues/2651)
- Fixed the unchecked length arithmetic in the `zephir_concat_*()` helpers, which now throw `String size overflow` like PHP instead of writing past the allocation [#2657](https://github.com/zephir-lang/zephir/issues/2657)
- Fixed `let s .= n` with an integer operand calling the declared but never defined `zephir_concat_self_long()`, so the extension built and then died at load with `undefined symbol`, and made the same append work on a `var` left-hand side [#2660](https://github.com/zephir-lang/zephir/issues/2660)
- Fixed closure `use (...)` captures being shared by every closure created from the same source line, and implemented `use (&x)` as a real reference [#2652](https://github.com/zephir-lang/zephir/issues/2652)
- Fixed the closure `use (...)` clause dropping `const`, which is now a read-only capture, and a by-reference capture of an explicitly typed local [#2653](https://github.com/zephir-lang/zephir/issues/2653)
- Fixed a closure declared inside another closure never having its source file generated, so the extension failed to link, and `this` inside it resolving against the outer closure instead of the enclosing class [#2655](https://github.com/zephir-lang/zephir/issues/2655)
- Fixed every closure invocation leaking one reference of the closure object and of each captured value [#2652](https://github.com/zephir-lang/zephir/issues/2652)

## [1.3.0] - 2026-08-25

### Added
- Anonymous functions can now declare a return type: `function (a) -> int { }`, including after a `use (...)` clause (`function () use (base) -> string { }`), and with `void`, union (`int|string`) and `<Class>` types. The type is declared on the closure's `__invoke`, so Reflection reports it. Requires Zephir Parser 2.6.0 [#1841](https://github.com/zephir-lang/zephir/issues/1841)
- Class constant initializers and class/trait property defaults accept a full constant expression instead of a single literal, so `const INT8_MIN = -0x7f - 1;`, `const MASK = 0xff << 8 | 0x0f;` and `public size = 1024 * 8;` now compile. Arithmetic, bitwise, concatenation, comparison, logical and ternary operators are supported, as are parentheses, other constants (`self::KB * 2`) and expressions inside array constants; the result is folded to a literal at compile time with PHP's own semantics (`4 / 2` is an `int`, `PHP_INT_MAX + 1` a float). An initializer that is not resolvable at compile time is now rejected by name instead of failing as a syntax error. Parameter defaults are unchanged. The new syntax needs Zephir Parser 2.7.0; an older extension is bypassed in favour of the built-in parser (see below) [#2061](https://github.com/zephir-lang/zephir/issues/2061)
- Added an optional `--CONFIG--` section to the `.zept` format, holding a JSON object merged into the throwaway project's `config.json`. This makes a case buildable under a non-default compiler configuration (e.g. `{"optimizations": {"internal-call-transformation": true}}`); `namespace` and `name` stay derived from the sources [#2021](https://github.com/zephir-lang/zephir/issues/2021)
- Added destructuring assignment: `let [a, b, c] = expr;` assigns consecutive array elements to several variables at once, and `let [a, , c] = expr;` skips slots. The right-hand side is evaluated exactly once, a slot past the end of the source array is `null` (as in PHP's `list()`), and a non-array source is rejected at compile time. Nested (`let [[a, b], c] = expr;`) and keyed destructuring are not supported [#2496](https://github.com/zephir-lang/zephir/issues/2496)

### Changed
- The minimum `ext-zephir_parser` accepted as the fast parsing path is now 2.7.0 (was 2.1.0). An installed extension older than that cannot parse everything the compiler accepts, so it is ignored and the built-in pure-PHP parser is used instead — compiling still succeeds, just without the C parser's speed. Upgrade the extension to restore it [#2061](https://github.com/zephir-lang/zephir/issues/2061)
- `zephir build` and `zephir install` now report where the extension was installed (`Extension installed into /usr/local/lib/php/extensions/no-debug-non-zts-20230831`), read from the `EXTENSION_DIR` the build was configured with, so it names the right directory for a build retargeted with `--with-php-config`. The plain `Extension installed.` is kept when the destination cannot be confirmed. The `Add "extension=…"` hint now names the configured `extension-name` rather than the namespace [#2467](https://github.com/zephir-lang/zephir/issues/2467)

### Fixed
- Fixed a `break` written after a `return` (or `throw`) inside a `switch` clause being reported as `Unreachable code` and, worse, stopping the `switch` from satisfying the method's return-type hint, so the snippet in the issue failed with `Reached end of the method without returning a valid type specified in the return-type hints`. A dead `break`/`continue` is a no-op that PHP accepts without any diagnostic, and the completeness check now stops at the first statement that actually transfers control instead of looking only at the last one. A dead `break` nested in an `if` arm is still honoured, because that path leaves the `switch` without returning [#1704](https://github.com/zephir-lang/zephir/issues/1704)
- Fixed the check deciding whether a method can reach its end without returning, which had three overlapping implementations and inspected only one statement of each block. It reported `Reached end of the method without returning a valid type specified in the return-type hints` for dead code written after a `return`, and conversely accepted a method that could fall off its end - an `if`/`elseif`/`else` whose `elseif` arm does not return (the `elseif` arms were never looked at), a `try` whose `catch` body is empty, or a `for`/`while` body that returns although the loop can run zero times - in which case `ZEPHIR_MM_RESTORE()` was skipped too. A single check now models `if`/`elseif`/`else`, `switch`, `try`/`catch` and loops, treating a `loop`/`while true` without a `break` as unable to fall through [#1704](https://github.com/zephir-lang/zephir/issues/1704)
- Fixed `switch` clauses not falling through as they do in PHP. A clause that did not `break` ran the `default` body instead of the next clause's body, because every clause was emitted as an independent `if` with `default` appended unconditionally; `switch a { case 1: let r .= "a"; case 2: let r .= "b"; default: let r .= "d"; }` gave `"ad"` for `1` instead of `"abd"`. Clause bodies are now emitted in source order behind a `goto` dispatch chain, so fall-through, a `default` written in the middle, and `continue` behaving as `break` inside a `switch` all match PHP. A `case` expression after the first match is no longer evaluated either [#1704](https://github.com/zephir-lang/zephir/issues/1704)
- Fixed a `use` statement naming a class of an optional extension warning as `does not exist at compile time` when that extension is not loaded in the PHP running Zephir. The bundled prototypes declare those classes, but they were required after the `use` validation, so building Phalcon without `ext-redis` or `ext-memcached` reported `Redis`, `RedisCluster` and `Memcached` as nonexistent. The prototypes — and any `prototype-dir` of the project — are now loaded before the validation. `RedisException`, which no prototype declared, was added to the `redis` prototype [phalcon/cphalcon#17517](https://github.com/phalcon/cphalcon/issues/17517)
- Fixed a method declared by a parent interface not being resolved, so `abstract class Base implements Outer` with `interface Outer extends Inner` rejected `this->go()` with `Class 'Base' does not implement method: 'go'` unless the class implemented `Inner` directly. An interface now reports the methods of its parent interfaces at any depth, including when it extends several. A concrete class is likewise held to the whole chain at build time instead of failing later as a PHP fatal error [#2635](https://github.com/zephir-lang/zephir/issues/2635)
- Casts now accept every source type. The cast operator enumerated sources per target, so more than half of all combinations failed with `Cannot cast: X to Y` — among them `(string) 5`, `(string) "abc"`, `(array) 5`, `(bool) []`, `(char) 65`, `(int)` of a `long`, and every use of `(uint)`, `(ulong)`, `(uchar)` and `(var)`. Results match PHP, including `(bool) 0.4` being `true` where a C cast would truncate it to `false` [#1841](https://github.com/zephir-lang/zephir/issues/1841)
- Fixed `(array)` and `(object)` casts overwriting the variable being cast: both lower to kernel conversions that run in place, so `let b = (array) a` turned `a` itself into an array [#1841](https://github.com/zephir-lang/zephir/issues/1841)
- Fixed an interface `extends`ing a bundled interface declared in a PHP extension header (e.g. `interface I extends \JsonSerializable, \SeekableIterator`) failing to compile with `'php_json_serializable_ce' undeclared`. The required `#include`s were collected but then discarded for interface files, so the emitted `zend_class_implements()` calls referenced undeclared class entries [#2427](https://github.com/zephir-lang/zephir/issues/2427)
- Fixed the `internal-call-transformation` optimization breaking method overriding. It replaced `this->method()` with a direct call to the callee's C function, which skips PHP's dispatch, so a subclass override was never reached — `Vector::multiply()` calling `this->multiplyMatrix()` always ran `Vector`'s version even on a `ColumnVector`. The direct call is now used only where PHP resolves the target statically anyway: a `final` method, a `private` method of the class being compiled, or `this` in a `final` class. `self::`, `parent::` and `Class::method()` calls are unaffected, and a userland PHP class extending a Zephir one now overrides correctly too. Accessors generated from `{get}`/`{set}` are always public, so they no longer take the direct call [#2021](https://github.com/zephir-lang/zephir/issues/2021)
- Fixed `internal` methods with parameters reading the caller's arguments instead of their own, which crashed the process outright whenever the two arities differed. They are called C-to-C with the caller's `execute_data` and receive their real arguments as trailing pointers, but still ran a `ZEND_PARSE_PARAMETERS` block against that frame; the block is now skipped and every parameter type is bound from the arguments actually passed. Affects the `internal` keyword as well as `internal-call-transformation` [#2021](https://github.com/zephir-lang/zephir/issues/2021)
- Fixed a segfault whenever an exception is created inside an `internal` method — which includes every `throw` out of one, since the constructor runs first. Such a method is called C-to-C on a synthetic `zend_execute_data` whose `func` was `NULL`, and the engine reads a `func`-less frame as a generator placeholder frame only, so the backtrace capture that every Exception constructor performs dereferenced it. The frame now carries an anonymous internal function and is skipped in userland backtraces. `debug_backtrace()` inside an `internal` method crashed for the same reason. Affects the `internal` keyword and `internal-call-transformation` on PHP 8.1 and later [#2639](https://github.com/zephir-lang/zephir/issues/2639)
- Fixed a `.zept` case being written to the wrong `.zep` path when a `--FILE--` comment happens to contain the words `class`, `interface` or `trait` followed by a name. The path is derived by matching the declaration over the whole section body, and prose such as "a method of the class being compiled" won, so the build failed with `Unexpected class name ... in file: 'stub/being.zep'`. A declaration now has to begin a statement [#1098](https://github.com/zephir-lang/zephir/issues/1098)
- Fixed `internal-call-transformation` emitting body-less C functions for `abstract` methods and for generators, and dropping `static` from the generated twin. It also generated each parameter conversion twice, because the twin shared the original method's parameter list — a leak for `string` and `array` parameters, which allocate [#2021](https://github.com/zephir-lang/zephir/issues/2021)
- Fixed capturing a `string` in a closure emitting C that does not compile (`ZVAL_STRING` applied to a `zval`). It affected every `string` held as a zval: a local, a parameter reassigned in the method body, and — with `internal-call-transformation` enabled — any `string` parameter, which was the last file of `stub/` failing to build under that option. Such a capture is no longer boxed a second time [#2638](https://github.com/zephir-lang/zephir/issues/2638)
- Fixed `__FUNCTION__` and `__METHOD__` reporting a compiler-generated method name. Both are folded at compile time from the method being compiled, and the compiler recompiles a method body under a mangled name in two cases: the twin `internal-call-transformation` generates (`<name>_zephir_internal_call`) and the step a generator's body is moved into (`zephir_gen_step_<name>`). They now report the name declared in the `.zep` source, as do compile diagnostics that name the method [#2643](https://github.com/zephir-lang/zephir/issues/2643)
- Fixed the stale shared object not being removed before a full rebuild in projects that set `extension-name`: the cleanup looked for `ext/modules/<namespace>.so`, while the module is built as `ext/modules/<extension-name>.so` [#2467](https://github.com/zephir-lang/zephir/issues/2467)
- Fixed `zephir install` and `zephir build` reporting success when the extension was never installed. The exit status of `sudo make install` was ignored — only the presence of `ext/modules/<name>.so`, which plain `make` produces, was checked — and the CLI discarded the result of the install step on top of that. A missing sudo, a declined password or a read-only extension directory now fails with the exit code and a non-zero status instead of printing `Extension installed.` [#2467](https://github.com/zephir-lang/zephir/issues/2467)

## [1.2.0] - 2026-07-27

### Added
- Added the `::class` magic constant: `self::class`, `parent::class` and `ClassName::class` resolve to the fully-qualified class name at compile time, and `static::class` resolves to the called class at runtime (late static binding) [#2527](https://github.com/zephir-lang/zephir/issues/2527)
- Trait properties can now have array default values (e.g. `trait T { public opts = [1, 2, 3]; }`, including empty, keyed and nested arrays). The default is materialized as a persistent immutable array on the trait's class entry, so it is carried into both Zephir classes and PHP userland classes that `use` the trait, matching native PHP trait semantics. Static array defaults on traits remain rejected (Zephir resolves `self::` in a trait to the trait itself, so each using class could not get its own copy) [#2607](https://github.com/zephir-lang/zephir/issues/2607)
- Class and trait properties can now declare a type, mirroring PHP's typed properties: builtin (`int`, `bool`, `double`, `string`, `array`, `object`), nullable (`?string`), and class types (`<My\Class>`, `?<My\Class>`). The type is emitted via `zend_declare_typed_property`, so Reflection reports it and the engine enforces it; a typed property with no default is uninitialized (`public <Foo> conn;`) rather than `null`, matching PHP [#2608](https://github.com/zephir-lang/zephir/issues/2608)
- Added union types (`int | float`) on method/function parameters and class/trait properties (e.g. `public int|float foo;`, `function f(float|int bar) -> int|float`). Reflection reports a `ReflectionUnionType`; union properties are engine-enforced on write (scalar, `null`/`false`, and one or more `<Class>` members), while a union parameter binds as a mixed value carrying its declared arg-info type mask. Union return types were already supported [#2613](https://github.com/zephir-lang/zephir/issues/2613)
- Added `readonly` properties (e.g. `public readonly array foo`): the property carries `ZEND_ACC_READONLY`, so Reflection reports it and the engine enforces write-once after initialization. Like PHP, a readonly property must be typed, cannot declare a default value and cannot be static (each rejected at compile time). Enforced on PHP 8.1+; on PHP 8.0 it degrades to a plain typed property [#2614](https://github.com/zephir-lang/zephir/issues/2614)
- Added the `+=` (add-assign) operator on arrays, performing PHP array union (`let a += [1, 2]`), for array literals and both `array`-typed and untyped `var` operands [#1280](https://github.com/zephir-lang/zephir/issues/1280)
- Added an opt-in `missing-optimizer` warning that reports function calls with no applicable optimizer, which are dispatched by name through the Zend function table at runtime instead of being inlined. It also covers calls an existing optimizer declined because it does not handle that call form (e.g. `count(a, 0)`), which are otherwise invisible. Enable with `-wmissing-optimizer`; each function is reported once per run, at its first call site [#2468](https://github.com/zephir-lang/zephir/issues/2468)
- Added a `--with-php-config=PATH` option to the `build`, `compile` and `fullclean` commands, so an extension can be built against a PHP installation other than the one in the `PATH` (e.g. a separate ZTS build). `phpize` is taken from the same directory as the given `php-config`, and an unusable or mismatched path is rejected before the build starts. Not available on Windows, where the dev-pack (`%PHP_DEVPACK%`) selects the target PHP [#1834](https://github.com/zephir-lang/zephir/issues/1834)

### Fixed
- Fixed `char`/`uchar` values in dynamic (zval) contexts. A string offset read (`s[i]`) now boxes as a 1-character string when its target is a `var`/`string` variable or an array element, matching PHP's `$s[$i]`: `string ch; let ch = s[i];` used to emit C that did not compile, and `let pieces[] = s[i];` was rejected with `Unknown type: uchar`. A declared `char`/`uchar` variable still boxes as its integer byte value (as `let a = [ch]` and `return ch` already did) — use `(string) ch` for the character — and a direct `return s[i]` is unchanged [#1629](https://github.com/zephir-lang/zephir/issues/1629)
- `char`/`uchar` are now accepted in the remaining scalar positions, each of which previously threw or emitted invalid C: `(uchar)` casts, `(string)`/`(char)` casts of a `uchar`, `uchar` method parameters and globals, keyed array literals (`[1: ch]`), `let a[k] = ch`, object and static property array offsets, and `double`/`bool` targets. A `char` literal reaching a numeric slot no longer emits `ZVAL_LONG(&x, ''a'')`, and assigning an `int` to a `string` (`string s; let s = i;`) no longer emits dead PHP-5 code [#1629](https://github.com/zephir-lang/zephir/issues/1629)
- Fixed `acos()` and `asin()` never using their optimizers on case-sensitive filesystems: optimizer lookup derives `AcosOptimizer.php`/`AsinOptimizer.php` from the function name, but the files were named `ACosOptimizer.php`/`ASinOptimizer.php`, so both calls compiled to a runtime function call on Linux while macOS and Windows inlined them [#2468](https://github.com/zephir-lang/zephir/issues/2468)
- Fixed typed-property and array-class-constant string defaults containing escape sequences (e.g. `protected string x = "A\\B\\C"`) being emitted with the wrong byte length: the length was `strlen()` of the source-escaped PHP value (a `\\` counted as two bytes) while the C string literal is shorter, so the runtime string was over-long and corrupted with trailing garbage bytes. The length is now measured by the C compiler (`SL()` / `sizeof`), correct for every escape sequence [#2617](https://github.com/zephir-lang/zephir/issues/2617)
- Fixed the `Zephir version has changed` warning firing on every rebuild: the version-cache directory existence check used `is_file()` on a path that is always a directory, so the check never matched and the warning degraded to "warn whenever the project was already built". It now fires only on a genuine version change and names the old and new versions [#2621](https://github.com/zephir-lang/zephir/issues/2621)

## [1.1.0] - 2026-07-14

### Added
- Implemented generator (`yield`) support: methods containing `yield;` / `yield expr;` / `yield key, value;` now compile to lazy generators returning an extension-scoped `<Namespace>\Generator` object (`\Iterator` + `send()` + `getReturn()`) with PHP-identical laziness, auto-key, rewind and exhaustion semantics. Suspension works across `while`/`loop`/`if`/`switch`, `for in <array>` (snapshot iteration), `range()` and object iteration; `yield` inside `try/catch`, `for ... in iterator(...)`, closures and functions is rejected at compile time. PHP's `\Generator` is final, so declare `-> <\Iterator>`, `-> <\Traversable>` or omit the return type [#1849](https://github.com/zephir-lang/zephir/issues/1849)
- Added trait support: `trait Name { }` and import inside classes/traits. Zephir traits compile to real `ZEND_ACC_TRAIT` class entries, so PHP userland can `use` them [#504](https://github.com/zephir-lang/zephir/issues/504)

### Changed
- Multi-dimensional array assignments (`let a[i][j] = v`) now skip a redundant final-offset hash lookup in `zephir_array_update_multi_ex` (three hash operations per write down to two), making tight-loop matrix builds ~15–20% faster (measured via `tests/Benchmark/MultiDimArrayBench.php`) [#1884](https://github.com/zephir-lang/zephir/issues/1884)
- Object property reads and writes on `this` with a compile-time-known name now reuse a per-method interned `zend_string` for the name and a per-request inline property cache slot (`zephir_read_property_cached` / `zephir_update_property_zval_cached`), instead of allocating a `zend_string` and re-resolving the property offset by hash lookup on every access. This takes `this->prop` reads from ~0.44× to ~1.35× of native PHP throughput — now faster than interpreted PHP (measured via `tests/Benchmark/PropertyAccessBench.php`) [#1902](https://github.com/zephir-lang/zephir/issues/1902)

### Fixed
- Fixed arithmetic compound-assignment (`+=`, `-=`, `*=`) on an object property overwriting the property instead of accumulating when the right-hand side is a variable (e.g. `let this->total += delta;` compiled to `let this->total = delta;`, dropping the read). The current property value is now read, the operator applied, then written back — matching the already-correct literal-operand path. Arithmetic sibling of the concat-assign fix [#2063](https://github.com/zephir-lang/zephir/issues/2063); found while adding the property inline-cache [#1902](https://github.com/zephir-lang/zephir/issues/1902)
- Pure-PHP parser parity: a closure-arrow (`x => expr`) now requires a bare identifier on the left, matching the C parser grammar `yield "k" => 2;` and `let f = "x" => 2;` are syntax errors again instead of being mis-parsed [#1849](https://github.com/zephir-lang/zephir/issues/1849)
- `for` loops over the `..`/`...` range operators (`for i in 0..n`) now compile to an integer counting loop instead of materializing an intermediate array, matching the existing `for i in range(...)` optimization; this also lets a typed `int` loop variable be used with `..`, which previously failed to compile [#2433](https://github.com/zephir-lang/zephir/issues/2433)
- A static property initialized with an array literal no longer breaks single-file (concatenated) builds: the `zephir_init_static_properties_<Class>()` initializer is now forward-declared at file scope in the project `.c` instead of the per-class header, keeping its declaration and definition in one translation unit so their linkage cannot mismatch (`static` vs non-`static`) [#2601](https://github.com/zephir-lang/zephir/issues/2601)

## [1.0.0] - 2026-07-01

### Added
- Implemented `.zept` (Zephir Test) format and a `zephir test <path>` command: a single file bundles the Zephir implementation (`--FILE--`, repeatable), the PHP usage (`--USAGE--`) and the expected output (`--EXPECT--`/`--EXPECTF--`). Each case is compiled into a throwaway extension (pure-PHP parser forced) and its output checked, so a `.zept` doubles as an end-to-end parser test. A dependency-free runner (`Zephir\Zept\`) backs both the CLI and the `tests/Zephir/BlackBox/ZeptSuiteTest.php` bridge [#1098](https://github.com/zephir-lang/zephir/issues/1098)
- Built-in pure-PHP Zephir parser, removing the hard dependency on the `ext-zephir_parser` PECL C extension. The parser produces the **identical** intermediate representation (IR) the compiler already consumes — verified byte-for-byte (`json_encode` equality) against the C extension over the full `stub/` corpus, the extracted `php-zephir-parser` test snippets, and the entire Phalcon framework (930/930 `.zep` files). Building the bundled stub extension with the PHP parser generates a byte-identical C tree and passes the Extension test suite identically to the C-extension build [#2495](https://github.com/zephir-lang/zephir/issues/2495)

### Changed
- The `ext-zephir_parser` C extension is now **optional**: it is used as a fast path when loaded, otherwise the built-in PHP parser handles parsing. Set the `ZEPHIR_FORCE_PHP_PARSER` environment variable to force the PHP backend even when the extension is present (useful for differential testing and deterministic builds). `Zephir\Parser\Manager::isAvailable()` is now always `true` [#2495](https://github.com/zephir-lang/zephir/issues/2495)

### Deprecated
- The `!` (strict type) modifier on argument types (e.g. `int! a`) now emits a deprecation notice during `zephir generate`. A future parser will no longer recognize it. Suppress with `-Wdeprecated-strict-type` [#2274](https://github.com/zephir-lang/zephir/issues/2274)
- `RedisCluster` prototype (in `prototypes/redis.php`), so Zephir code can resolve its methods and constants when ext-redis is not installed

## [0.23.0] - 2026-06-06

### Added
- Support for array class constants (e.g. `const BAR = [1, 2, 3];`, including nested and keyed arrays). The value is materialized on the class entry as a persistent immutable array (readable from PHP), and `self::CONST` resolves to it in Zephir code [#2533](https://github.com/zephir-lang/zephir/issues/2533)
- Full union return type support, enforced by the engine just like a hand-written PHP union return type. Any combination of classes and/or scalar types is now emitted into the compiled extension's arginfo (via `ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX` / `ZEND_BEGIN_ARG_WITH_RETURN_OBJ_TYPE_MASK_EX`), so `-> <Model> | <Row> | null`, `-> int | string`, `-> <Foo> | int`, etc. are reported by Reflection and enforced at runtime. Previously only `int | false` / `T | null` carried a return type and every other union silently emitted none [#2428](https://github.com/zephir-lang/zephir/issues/2428)

### Changed
- Cached method/static calls now reuse the resolved function handler instead of repeating the method-table lookup in `populate_fcic()`, shaving ~6–10% off per-call dispatch in hot loops (measured via `tests/Benchmark/CallDispatchBench.php`) [#1510](https://github.com/zephir-lang/zephir/issues/1510)
- **BC**: methods declared with a multi-type union return now carry an enforced return type in the compiled extension. PHP subclasses that override such a method must declare a compatible (equal or narrower) return type, where previously the missing return type made any override valid [#2428](https://github.com/zephir-lang/zephir/issues/2428)

### Fixed
- Fixed `let self::prop = "";` (assigning an empty string to a static property) failing to compile. The generated `ZVAL_EMPTY_STRING` was passed the bare variable name instead of its address [#2409](https://github.com/zephir-lang/zephir/issues/2409)
- Fixed double-quoted string escapes not matching PHP: `\u{XXXX}` Unicode codepoints are now UTF-8 encoded (previously emitted literally), and `\xHH` no longer absorbs following hex digits (e.g. `"\x41BC"` is now `"ABC"`). Out-of-range codepoints (`> U+10FFFF`) and a `\x` with no hex digit are emitted safely instead of producing malformed C [#2030](https://github.com/zephir-lang/zephir/issues/2030)
- Fixed assigning a non-constant boolean expression to a dynamic property (e.g. `let this->{key} = value > 5;`) failing to compile with a cryptic `?` error; it now branches at runtime like a regular property. The remaining `?` placeholders in `Backend::updateArray()` and PHP-constant resolution were replaced with descriptive messages [#1790](https://github.com/zephir-lang/zephir/issues/1790)
- Fixed hexadecimal literals (e.g. `0xffffffff << 32`, `0xff + 1`) raising "A non-numeric value encountered" during constant folding. Numeric literals are now decoded to real ints before folding in the bitwise and arithmetical operators [#2014](https://github.com/zephir-lang/zephir/issues/2014)
- Fixed array writes to a property holding an `ArrayAccess` object converting it to a plain array. `let this->prop[key] = value;` now calls the object's `offsetSet()`, and a chained `let this->prop[a][b] = value;` now mirrors native PHP exactly (fetches `offsetGet()` once and raises the "Indirect modification of overloaded element" notice) instead of replacing the object [#2465](https://github.com/zephir-lang/zephir/issues/2465)
- Fixed integer arithmetic with a dynamic operand losing int64 precision (e.g. `1000000000000000000 + var` rounded through a `double`). The result of `zephir_get_numberval()` is now cast to `(zend_long)` in integer contexts [#2010](https://github.com/zephir-lang/zephir/issues/2010)
- Fixed `[ERROR] Unknown char` when a `char`/`uchar` variable is used as an array literal item (e.g. `return [ch1, ch2];`). Such items are now boxed as their byte (integer) value [#1988](https://github.com/zephir-lang/zephir/issues/1988)
- Fixed a false `Unreachable code` warning on a guard reading a variable that holds a constant before a loop but is reassigned inside the loop body (e.g. `let x = false; for ... { if x { ... } let x = true; }`). The constant-folding unreachability check is now skipped inside loops [#1170](https://github.com/zephir-lang/zephir/issues/1170)
- Subtraction with a `-` glued to a digit (e.g. `range(0, len-1)`, `arr[0]-1`) no longer raises `Syntax error`; the parser now treats `-` after a value as a binary operator instead of the sign of a negative literal [#2011](https://github.com/zephir-lang/zephir/issues/2011)
- Fixed `Undefined array key "variable"` when assigning to a nested object property (e.g. `let this->bar->data = value;`). The inner object is now resolved into a temporary and the assignment is handled as a regular object-property write [#2532](https://github.com/zephir-lang/zephir/issues/2532)
- Fixed the static type-inference pass leaking debug output (`StaticTypeInference=...` / `STI=...`) to stdout during compilation when it met a variable type or expression node it did not enumerate (e.g. reassigning a var holding a `(object)` cast). Such cases now silently degrade the variable to dynamic [#1877](https://github.com/zephir-lang/zephir/issues/1877)
- Fixed concat-assign (`let this->prop .= value`) on object properties overwriting the property instead of appending to it; the current value is now read and concatenated [#2063](https://github.com/zephir-lang/zephir/issues/2063)
- Fixed a false `Reached end of the method without returning a valid type` error for a method ending in an exhaustive `switch` (one with a `default` clause that returns/throws on every path) [#1706](https://github.com/zephir-lang/zephir/issues/1706)
- Fixed `char`/`uchar` return values sign-extending when the byte exceeds 127 (e.g. `0x8A` returned `-118` instead of `138`). Char returns are now cast to `unsigned char` to preserve byte semantics [#1291](https://github.com/zephir-lang/zephir/issues/1291)
- Fixed external dependency classes (`external-dependencies` in `config.json`) not being found on case-sensitive filesystems. The `.zep` path was lower-cased wholesale, so a PSR-4 class such as `Phalcon\Support\Collection` looked for `support/collection.zep` instead of `Support/Collection.zep`. The path is now resolved using the namespace casing as written, falling back to the lower-cased path for backward compatibility [#2499](https://github.com/zephir-lang/zephir/pull/2499)
- Fixed `[ERROR] Unknown type: ...` when declaring a local with an expression default value (e.g. `var x = i + 1;`, concat, ternary, method calls). Declaration defaults now infer their type through the same path as `let` assignments [#2394](https://github.com/zephir-lang/zephir/issues/2394)
- Fixed generated PHP stubs dropping all but the first class in a union return type (e.g. `-> <Model> | <Row> | null` produced `Model|null` instead of `Model|Row|null`) [#2428](https://github.com/zephir-lang/zephir/issues/2428)
- Fixed capturing a scalar `string`-typed variable in a closure via `use()` emitting `ZVAL_STRING` on a `zend_string *` and failing to compile; it now boxes with `ZVAL_STR` and the captured value is treated as a zval inside the closure body [#2562](https://github.com/zephir-lang/zephir/issues/2562)
- Fixed default values not being readable through Reflection for parameters that have a class type, such as `<Foo> bar = null`. Before this `getDefaultValue()` threw an error and `isDefaultValueAvailable()` returned `false`. These parameters now use `ZEND_ARG_OBJ_TYPE_MASK`, which keeps the default value, instead of `ZEND_ARG_OBJ_INFO` [#2564](https://github.com/zephir-lang/zephir/issues/2564)
- Fixed class-constant parameter defaults (e.g. `string cipher = self::DEFAULT_CIPHER`) not being readable through Reflection. The `static-constant-access` default was not folded, so the arg_info stored `"null"` and `getDefaultValue()` returned `null` instead of the constant's value. The constant is now folded to its scalar literal for the arg_info, mirroring how the property declaration and method body already resolve it. Follow-up to [#2566](https://github.com/zephir-lang/zephir/pull/2566) [#2564](https://github.com/zephir-lang/zephir/issues/2564)
- Fixed `instanceof` not narrowing the type inside the guarded block. Calling a method that exists only on the subtype, as in `if (x instanceof Sub) { x->subMethod(); }`, no longer fails generation with a "does not implement method" error. The narrowed type applies only inside the `if` block [#2565](https://github.com/zephir-lang/zephir/issues/2565)
- `zephir generate` now fails with a clear error when a concrete class does not implement an abstract method inherited from an abstract parent, instead of letting the engine raise "Cannot instantiate abstract class" only at runtime [#1628](https://github.com/zephir-lang/zephir/issues/1628)
- Fixed `Unknown type ...` error when a property combines a `{get}`/`{set}` shortcut with a `@var` docblock that includes the variable name (e.g. `@var int $foo`). The generated accessor now uses only the type, dropping the variable name and any description [#2543](https://github.com/zephir-lang/zephir/issues/2543)
- Fixed a fatal error when a class constant is initialized from a predefined PHP constant (e.g. `const BAR = PHP_VERSION_ID;`). Such constants are now folded to their literal value at compile time instead of crashing on the unavailable runtime resolution path [#2542](https://github.com/zephir-lang/zephir/issues/2542)

## [0.22.0] - 2026-05-29

### Added
- Added support for variadic functions/methods using the `...` operator (e.g. `function f(int first, ...rest)`) [#2025](https://github.com/zephir-lang/zephir/issues/2025)
- Compiler now recognizes the parser-emitted `yield` AST node (bare `yield;`, `yield expr;`, `yield key, value;`) [#1849](https://github.com/zephir-lang/zephir/issues/1849)
- Added PHPBench-based runtime benchmarks suites under `tests/Benchmark/` [#2541](https://github.com/zephir-lang/zephir/issues/2541)

### Changed
- `for k, v in expr` now skips the unreachable branch when the iterand's dynamic type is known [#1878](https://github.com/zephir-lang/zephir/issues/1878)

### Fixed
- Fixed dynamic init `new {className}()` ignoring constructor visibility, allowing classes with a `protected`/`private` constructor to be instantiated from any scope [#882](https://github.com/zephir-lang/zephir/issues/882)
- Fixed `unset(obj->{variable})` (dynamic property name) and `unset(obj->{"literal"})` (string-literal brace syntax) throwing `CompilerException: Cannot use expression type: property-dynamic-access in "unset"`. `UnsetStatement` now handles `property-dynamic-access` and `property-string-access` nodes, emitting the new `zephir_unset_property_zval()` kernel helper for variable keys [#808](https://github.com/zephir-lang/zephir/issues/808)
- Fixed `continue` inside `for ... in` loops over PHP `Iterator`/`Traversable` objects producing an infinite loop [#2546](https://github.com/zephir-lang/zephir/issues/2546)
- Fixed `elseif` conditions that contain sub-expressions with side effects (such as array element access `myvar[0]`) being evaluated unconditionally before the outer `if`, causing spurious "Cannot use a scalar value as an array" notices when a preceding branch had already returned [#1097](https://github.com/zephir-lang/zephir/issues/1097)
- Fixed cross-class chained `<static>` (and `<self>`/`<parent>`) return-type resolution. The same-class case landed in #2537 by substituting the lexical class for the reserved keyword. The cross-class case — `other->returnsStatic()->method()` where `other` is a local variable typed as a different class — was still resolved against the call site's lexical class, so the chained method lookup ran on the wrong definition and the build aborted with `Class '<EnclosingClass>' does not implement method: '<method>'`. `MethodCall.php` already resolves the receiver's `$classDefinition` earlier in the function (from `$variableVariable->getClassTypes()`); the substitution now uses that definition, which is identical to `$compilationContext->classDefinition` for the `this` branch and preserves existing behavior there. [#2505](https://github.com/zephir-lang/zephir/issues/2505)

### Documentation
- Documented the workaround for `[ClassName, "protectedOrPrivateMethod"]` arrays passed as callbacks to PHP higher-order functions (`array_reduce`, `usort`, `preg_replace_callback`, etc.) [#2167](https://github.com/zephir-lang/zephir/issues/2167)

## [0.21.0] - 2026-05-20

### Added
- Add two templates to structure bug reports and feature requests. [#2525](https://github.com/zephir-lang/zephir/pull/2525)
- Added `<self>` method return-type annotation being emitted as a namespaced literal class name in arginfo [#2505](https://github.com/zephir-lang/zephir/issues/2505)

### Fixed
- Fixed PHP-stub generator emitting *implicit-nullable* parameters (`Foo $x = null`) that PHP 8.4 deprecates [#2426](https://github.com/zephir-lang/zephir/issues/2426)
- Fixed false-positive `possible-wrong-parameter` warning when a `string`, `bool`, `array`, or `callable` argument was passed to a method parameter typed `mixed` [#2512](https://github.com/zephir-lang/zephir/issues/2512)
- Fixed `use` statements registering aliases for non-existent classes silently [#2435](https://github.com/zephir-lang/zephir/issues/2435)
- Fixed `Unknown type: closure` (and other AST-type-name) errors when a `var` declaration was given [#2522](https://github.com/zephir-lang/zephir/issues/2522)
- Fixed segfault when `for k, v in iterator(x)` was given a non-Iterator operand (e.g. `stdClass`, plain array, scalar). [#820](https://github.com/zephir-lang/zephir/issues/820)
- Fixed `--vernum` CLI option silently falling through to the help screen instead of printing the numeric version. [#2454](https://github.com/zephir-lang/zephir/issues/2454)
- Fixed silent generation of uncompilable C when a local `var` was re-declared with the same name as a method parameter. [#2009](https://github.com/zephir-lang/zephir/issues/2009)
- Fixed `string` locals that were initialized to the empty string (`string s = "";` or `let s = "";`) ending up as `null` at runtime when subsequent code paths did not reassign them. [#2393](https://github.com/zephir-lang/zephir/issues/2393)
- Fixed `new static()` falling back to early binding. [#2324](https://github.com/zephir-lang/zephir/issues/2324)
- Fixed `ParseException::__construct()` triggering a fatal PHP 8.4 deprecation (`Implicitly marking parameter $previous as nullable`) when a `.zep` file had a syntax error — the deprecation suppressed the actual parse-error message. Parameter is now declared as `Exception | Throwable | null`.
- Fixed `isset()` returning `true` for object properties and array offsets whose value is `null`. Previously the `isset()` operator emitted `zephir_isset_property*` / `zephir_array_isset*` kernel helpers that only performed key/property existence checks — equivalent to `property_exists()` / `array_key_exists()` — so `isset(obj->p)` where `obj->p === null`, `isset(arr["k"])` where `arr["k"] === null`, and `isset(obj->declaredButNeverAssigned)` all returned `true` instead of PHP's `false`. The codegen now emits new `zephir_isset_property_value*` / `zephir_array_isset_value*` helpers that also reject `IS_NULL`; for objects this delegates to the `has_property` handler with `ZEND_PROPERTY_ISSET` (same path the engine uses for the `ZEND_ISSET_ISEMPTY_PROP_OBJ` opcode), so `__isset` magic and inaccessible/private property scoping behave correctly. The existing key-only helpers stay available for internal callers that genuinely want existence semantics (e.g. `array_key_exists`). [#2385](https://github.com/zephir-lang/zephir/issues/2385)
- Forcing Exception on Failure of Compile Step

## [0.20.1] - 2026-05-15

### Changed
- Migrated Black-box Testing from Sharness to PHPUnit. [#2492](https://github.com/zephir-lang/zephir/issues/2492)

### Fixed
- Fixed method return-type enforcement at runtime for `return this->property`: methods declared with a strict scalar return type (`-> string`, `-> int`, `-> double`, `-> array`) now throw `TypeError` when the property holds a mismatching value instead of silently returning it. PHP only verifies internal-function return types in `ZEND_DEBUG=1` builds, so the generated C code now emits a runtime check via new `RETURN_MEMBER_TYPED` / `RETURN_MM_MEMBER_TYPED` kernel macros. The error message matches PHP's userland format: `Class::method(): Return value must be of type X, Y returned`. Nullable return types (`string | null`) and union/`mixed` returns are left unchecked, as before. [#1991](https://github.com/zephir-lang/zephir/issues/1991), [#2196](https://github.com/zephir-lang/zephir/pull/2196)
- Fixed built-in array methods called on a `var`-typed variable (e.g. `let b = b->join("");` where `b` is declared `var`). Previously these were emitted as `ZEPHIR_CALL_METHOD(b, "join", …)` and surfaced as a `RuntimeException: Trying to call method join on a non-object` (originally a segfault, reduced to an exception over time). When the method name is one of the array-specific built-in names that can't meaningfully be a real object method (`join`, `reversed`, `rev`, `tojson`, `haskey`, `mergerecursive`, `replacerecursive`, `sortbykey`, `reversesort`, `reversesortbykey`), the compiler now dispatches via `ArrayType` — lowering to the matching PHP function call (e.g. `join(glue, array)`), just like statically-typed array variables already did. Common Iterator/Countable-style method names (`count`, `push`, `pop`, `shift`, `sort`, `next`, `current`, `end`, `key`, `reset`, `each`) are deliberately excluded so object dispatch on those is preserved. [#733](https://github.com/zephir-lang/zephir/issues/733), [#2228](https://github.com/zephir-lang/zephir/pull/2228)
- Fixed `let this->prop = value` inside closures: the closure-binding detector from #2497 caught property reads but missed let-statement writes (different AST shape), so writes were rejected as "Property not defined on stub\NN__closure". [#1873](https://github.com/zephir-lang/zephir/issues/1873), [#2203](https://github.com/zephir-lang/zephir/pull/2203)
- Reorganised `populate_fcic()` to pin calling/called scope earlier for direct call paths (`zephir_fcall_ce` and closures). **#2321 is NOT fixed by this change.** The original symptom — `preg_replace_callback(..., [this, 'privateMethod'], ...)` failing with "cannot access private method" — remains; PHP's callable-argument validation walks `prev_execute_data` for the nearest `ZEND_USER_CODE` frame and Zephir methods are `ZEND_INTERNAL_FUNCTION` so they're skipped. **Workaround**: wrap the callback in a Zephir closure that captures `this` — `function (m) { return this->privateMethod(m); }` — closures aren't re-validated by PHP. [#2321](https://github.com/zephir-lang/zephir/issues/2321), [#2325](https://github.com/zephir-lang/zephir/pull/2325)

## [0.20.0] - 2026-05-12
### Added
- Added support of PHP `8.5` [#2459](https://github.com/zephir-lang/zephir/issues/2459), [#2461](https://github.com/zephir-lang/zephir/pull/2461)
- Added closure `this` and `use` support: closures can now reference `this` to call methods and access properties of the enclosing class [#2497](https://github.com/zephir-lang/zephir/issues/2497), [#2503](https://github.com/zephir-lang/zephir/pull/2503)
- Added support for `char` and `uchar` literal/variable values as method arguments to parameters typed `char`/`uchar` [#2469](https://github.com/zephir-lang/zephir/issues/2469), [#2507](https://github.com/zephir-lang/zephir/pull/2507)
- Added support for typed constants (PHP 8.3+) in generated stubs [#2498](https://github.com/zephir-lang/zephir/pull/2498)
- Added PhpStan/Psalm tag pass-through whitelist for class-level docblocks in generated stubs [#2501](https://github.com/zephir-lang/zephir/pull/2501)
- Added validation of `@phpstan-return`, `@phpstan-var`, `@phpstan-type`, `@phpstan-param`, `@phpstan-import-type` and Psalm equivalents (delegates parsing to `phpstan/phpdoc-parser`) [#2502](https://github.com/zephir-lang/zephir/pull/2502)
- Added `ConstructorsCodeGenTest` to verify generated C/H files against reference fixtures [#2482](https://github.com/zephir-lang/zephir/pull/2482)

### Changed
- Refactored string parameter handling to use native `zend_string *` (with companion `zval`) where the parameter isn't mutated, reducing engine round-trips for string params [#2462](https://github.com/zephir-lang/zephir/issues/2462), [#2484](https://github.com/zephir-lang/zephir/pull/2484)
- Refactored type optimizers and added more tests [#2470](https://github.com/zephir-lang/zephir/pull/2470)
- Refactored header compilation logic and updated compatibility checks for PHP 8.5 [#2489](https://github.com/zephir-lang/zephir/pull/2489)
- Bumped `phpstan/phpdoc-parser` from `1.33.0` to `2.3.2` [#2504](https://github.com/zephir-lang/zephir/pull/2504)
- Bumped `squizlabs/php_codesniffer` from `3.13.5` to `4.0.1` [#2473](https://github.com/zephir-lang/zephir/pull/2473)
- Bumped `phpunit/phpunit` from `9.6.32` to `9.6.33` [#2471](https://github.com/zephir-lang/zephir/pull/2471)
- Bumped `codecov/codecov-action` from `3` to `6` [#2472](https://github.com/zephir-lang/zephir/pull/2472), [#2488](https://github.com/zephir-lang/zephir/pull/2488)
- Bumped `actions/checkout` to `6`, `actions/cache` to `5`, `actions/upload-artifact` to `7`, `actions/download-artifact` to `8` [#2474](https://github.com/zephir-lang/zephir/pull/2474), [#2475](https://github.com/zephir-lang/zephir/pull/2475), [#2476](https://github.com/zephir-lang/zephir/pull/2476), [#2477](https://github.com/zephir-lang/zephir/pull/2477), [#2480](https://github.com/zephir-lang/zephir/pull/2480), [#2481](https://github.com/zephir-lang/zephir/pull/2481), [#2464](https://github.com/zephir-lang/zephir/pull/2464)

### Fixed
- Fixed `-Wincompatible-pointer-types` warnings on PHP 8.5+ for `zend_parse_arg_array` (`Z_PARAM_ARRAY`/`Z_PARAM_ARRAY_OR_NULL`) — promoted to error by GCC 14+ [#2462](https://github.com/zephir-lang/zephir/issues/2462), [#2463](https://github.com/zephir-lang/zephir/pull/2463), [#2483](https://github.com/zephir-lang/zephir/pull/2483), [#2508](https://github.com/zephir-lang/zephir/pull/2508)
- Fixed `-Wdiscarded-qualifiers` warnings introduced on PHP 8.5 where `EG(fake_scope)` became `const zend_class_entry *` ([kernel/object.c](kernel/object.c), [kernel/require.c](kernel/require.c), `ZEPHIR_BACKUP_SCOPE`/`ZEPHIR_RESTORE_SCOPE` macros) [#2462](https://github.com/zephir-lang/zephir/issues/2462)
- Fixed memory leak in generated code where native `zend_string *` parameters incremented refcount via `ZVAL_STR_COPY` without a matching decrement on the return path (~3.4 KB per call) [#2500](https://github.com/zephir-lang/zephir/issues/2500), [#2506](https://github.com/zephir-lang/zephir/pull/2506)
- Fixed crash when passing a `char`/`uchar` literal or variable to a method parameter declared as `char`/`uchar` (TypeError in `getResolvedParams`) [#2469](https://github.com/zephir-lang/zephir/issues/2469), [#2507](https://github.com/zephir-lang/zephir/pull/2507)
- Fixed stale `.dep` dependency files causing compilation failures when switching between PHP 8.x versions (now removed during `fullclean`; build order corrected so `make clean` runs before `phpize --clean`) [#2490](https://github.com/zephir-lang/zephir/issues/2490), [#2491](https://github.com/zephir-lang/zephir/pull/2491)
- Fixed missing default values in reflection metadata for method parameters with scalar types [#2457](https://github.com/zephir-lang/zephir/pull/2457)
- Fixed various compiler warnings surfaced by recent GCC/Clang [#2445](https://github.com/zephir-lang/zephir/pull/2445)
- Fixed `backtrace.c` so `PHP_VERSION_ID` is visible (added missing PHP header include)

## [0.19.0] - 2025-05-13
### Added
- Added support of PHP `8.4` [#2440](https://github.com/zephir-lang/zephir/issues/2440), [#2443](https://github.com/zephir-lang/zephir/pull/2443)

### Changed
- Refactor CUFA implementation [#2444](https://github.com/zephir-lang/zephir/pull/2444)

## [0.18.0] - 2024-09-29
### Added
- Added support of PHP `8.3` [#2407](https://github.com/zephir-lang/zephir/issues/2407)
- Added support of multiple return types in stubs
- Changed `PHP_DEBUG` const usage to `ZEND_DEBUG_BUILD`

### Changed
- Changed minimal PHP version to `8.0` [#2407](https://github.com/zephir-lang/zephir/issues/2407)

## [0.17.0] - 2023-02-11
### Added
- Added support of PHP `8.2` [#2255](https://github.com/zephir-lang/zephir/issues/2370)

### Fixed
- Fixed backtrace on alpine [#2397](https://github.com/zephir-lang/zephir/issues/2397)

## [0.16.3] - 2022-09-17
### Fixed
- Fixed segmentation fault on `mixed` return type and PHP 7.4 [#2387](https://github.com/zephir-lang/zephir/issues/2387)

## [0.16.2] - 2022-08-22
### Added
- Added support for `object` return type [#2374](https://github.com/zephir-lang/zephir/issues/2374)

## [0.16.1] - 2022-08-21
### Changed
- Changed usage of `utf8_decode()` function in favour of `mb_convert_encoding()` [#2376](https://github.com/zephir-lang/zephir/issues/2376)

### Fixed
- Fixed generation of `ARG_INFO` for nullable object (`?object`) [#2374](https://github.com/zephir-lang/zephir/issues/2374)

## [0.16.0] - 2022-03-20
### Added
- Added custom list of arg info definition (Phalcon only) [#2341](https://github.com/zephir-lang/zephir/issues/2341)
- Added support for `int|false` return type (PHP >= 8.0 only) [#2338](https://github.com/zephir-lang/zephir/issues/2338)
- Added support of PHP `8.1` [#2255](https://github.com/zephir-lang/zephir/issues/2255)

### Fixed
- Fixed left `null` with `string` condition [#2299](https://github.com/zephir-lang/zephir/issues/2299)
- Improved support of `mixed` type [#2330](https://github.com/zephir-lang/zephir/issues/2330)
- Fixed Interfaces Breaking Child Projects Of Same Root Level Namespace [#2334](https://github.com/zephir-lang/zephir/issues/2334)

## [0.15.2] - 2021-10-24
### Fixed
- Fixed output of `string` type INI in globals [#2312](https://github.com/zephir-lang/zephir/issues/2312)

## [0.15.1] - 2021-10-08
### Fixed
- Fixed support of `string` type in struct globals [#2308](https://github.com/zephir-lang/zephir/issues/2308)

## [0.15.0] - 2021-10-05
### Added
- Added support for `string` type in php.ini [#2280](https://github.com/zephir-lang/zephir/issues/2280)
- Added support for `mixed` [#2276](https://github.com/zephir-lang/zephir/issues/2276)

### Fixed
- Fixed multiple return types in stubs [#2283](https://github.com/zephir-lang/zephir/issues/2283)
- Fixed `bool` return type in stubs [#2272](https://github.com/zephir-lang/zephir/issues/2272)

### Changed
- Removed `.zep` from stubs filenames [#2273](https://github.com/zephir-lang/zephir/issues/2273)

## [0.14.0] - 2021-09-18
### Added
- Added support for `require_once` [#2253](https://github.com/zephir-lang/zephir/issues/2253)

### Changed
- Bumped minimal version of Zephir Parser to `1.4.1`. [#2284](https://github.com/zephir-lang/zephir/issues/2284)

## [0.14.0-beta.3] - 2021-08-06
### Fixed
- Fixed class entry generation of external class [#2261](https://github.com/zephir-lang/zephir/issues/2261)

## [0.14.0-beta.2] - 2021-08-06
### Fixed
- Fixed missing `config/` directory in `zephir.phar` [#2259](https://github.com/zephir-lang/zephir/issues/2259)

## [0.14.0-beta.1] - 2021-08-06
### Fixed
- Fixed nullable dynamic argument definition [#2245](https://github.com/zephir-lang/zephir/issues/2245)

### Changed
- Changed detection of external class entries [#2213](https://github.com/zephir-lang/zephir/issues/2213)

## [0.13.5] - 2021-05-09
### Fixed
- Fixed `zephir build` command [#2240](https://github.com/zephir-lang/zephir/pull/2240)
- Fixed `zephir generate` when processing Closure [#2241](https://github.com/zephir-lang/zephir/pull/2241)
- Fixed stubs generation with variable-length argument [#2239](https://github.com/zephir-lang/zephir/issues/2239)


## [0.13.4] - 2021-04-26
### Fixed
- Fixed cast string from null [#2232](https://github.com/zephir-lang/zephir/issues/2232)
- Fixed strict nullable string type when `null` is passed [#2234](https://github.com/zephir-lang/zephir/issues/2234)


## [0.13.3] - 2021-04-25
### Fixed
- Fixed nullable array [#1094](https://github.com/zephir-lang/zephir/issues/1094)
- Fixed default value detection with Reflection (only PHP 8.0) [#1134](https://github.com/zephir-lang/zephir/issues/1134)
- Updated supported list of class entries for PHP date extension [#2226](https://github.com/zephir-lang/zephir/issues/2226)
- Fixed unset from class property [#1259](https://github.com/zephir-lang/zephir/issues/1259)

### Added
- Added support syntax assign-bitwise operators [#1103](https://github.com/zephir-lang/zephir/issues/1103)


## [0.13.2] - 2021-04-10
### Fixed
- Fixed default value of nullable string parameter [#2180](https://github.com/zephir-lang/zephir/issues/2180)
- Fixed cast of `string` to `int` and `float` [#828](https://github.com/zephir-lang/zephir/issues/828)
- Fix `uint` cast to `unsigned int` in function params [#812](https://github.com/zephir-lang/zephir/issues/812)
- Fixed `null` strict check when variable is `string` type [#2186](https://github.com/zephir-lang/zephir/issues/2186)


## [0.13.1] - 2021-03-31
### Added
- Added jobs `-j, --jobs` option for `zephir compile` [#2174](https://github.com/zephir-lang/zephir/issues/2174)

### Fixed
- Fixed not used arginfo for interface static method without parameters (PHP `>= 8.0` only) [#2178](https://github.com/zephir-lang/zephir/pull/2178)
- Fixed `zephir install` command [#2175](https://github.com/zephir-lang/zephir/issues/2175)


## [0.13.0] - 2021-03-25
### Added
- Added support of PHP `8.0` [#2111](https://github.com/zephir-lang/zephir/pull/2111), [#2165](https://github.com/zephir-lang/zephir/pull/2165)

### Changed
- Dropped support of PHP `< 7.4` versions [#2111](https://github.com/zephir-lang/zephir/pull/2111)
- Removed call of `generate` command inside `compile` call [#2150](https://github.com/zephir-lang/zephir/pull/2150)
- Removed call of `compile` command inside `install` call [#2150](https://github.com/zephir-lang/zephir/pull/2150)

### Fixed
- Fixed parameters type detection in methods/functions (PHP `>= 8.0` only)
- Fixed not adding all build directories [#2144](https://github.com/zephir-lang/zephir/pull/2144)


## [0.12.21] - 2021-03-05
### Fixed
- Fixed path separators in generated `config.m4` file on Windows [#2153](https://github.com/zephir-lang/zephir/issues/2153)


## [0.12.20] - 2020-12-16
### Added
- Added supports void type return value for stubs
  [phalcon/ide-stubs#50](https://github.com/phalcon/ide-stubs/pull/50)
  [#1977](https://github.com/zephir-lang/zephir/issues/1977)

### Fixed
- Fixed missing kernel directory at build time [ice/framework#271](https://github.com/ice/framework/issues/271)
- Fixed stubs generation for case with array declaration with square brackets in params
- Fixed parameters positioning for `implode()` php function [#2120](https://github.com/zephir-lang/zephir/issues/2120)


## [0.12.19] - 2020-05-13
### Fixed
- Fixed duplicate definition with GCC 10
  [ice/framework#266](https://github.com/ice/framework/pull/266)
- Fixed initialization of object properties with default values when
  the object is an instance of a child class
  [#2089](https://github.com/zephir-lang/zephir/issues/2089)

### Changed
- Improved stubs generation for methods which may return object or null
  [#2092](https://github.com/zephir-lang/zephir/issues/2092)


## [0.12.18] - 2020-04-25
### Fixed
- In some cases for C "control characters" aren't properly escaped
  [#2065](https://github.com/zephir-lang/zephir/issues/2065)
- Zephir ignored property visibility and has not thrown error when setting
  private/protected properties in scope that shouldn't intend for it
  [#2078](https://github.com/zephir-lang/zephir/pull/2078),
  [phalcon/cphalcon#14810](https://github.com/phalcon/cphalcon/issues/14810),
  [phalcon/cphalcon#14766](https://github.com/phalcon/cphalcon/issues/14766)


## [0.12.17] - 2020-02-14
### Fixed
- On some platforms special alpha characters aren't correctly escaped.
  [#2058](https://github.com/zephir-lang/zephir/pull/2058)

### Changed
- Changed the internal DI environment mode when compile PHAR
  [#2049](https://github.com/zephir-lang/zephir/pull/2049)


## [0.12.16] - 2020-01-16
### Fixed
- Do not dump config file if config was changed.
  Usually we need dump configuration exactly once - at project initialization.
  There are no needs to dump it for every config change. Also, this patch
  removes `Config::$changed` variable that is no longer needed
  [#2035](https://github.com/zephir-lang/zephir/pull/2035)
- Use a different path for the Kernel cache if possible.
  This patch fixes a cache collision issue. The issue is after creating the
  cache and filling it with a project-specific configuration, there is no
  way to invalidate it. Any next project will use the same Kernel cache and
  the same Kernel configuration (if any).
  [#2036](https://github.com/zephir-lang/zephir/pull/2036)
- Fixed `-V` CLI flag purpose. Initially it was designed to disable verbose mode
  on the fly, e.g. to override project configuration for a single Zephir pass.
  This behavior was returned back.
- Fix increment array elements operation
  [#2020](https://github.com/zephir-lang/zephir/issues/2020)
- Fixed compound addition and subtraction assignment operators for static properties
  [#2038](https://github.com/zephir-lang/zephir/issues/2038)

### Changed
- Improved type hint for arrays when generating stubs
  [#2026](https://github.com/zephir-lang/zephir/issues/2026)


## [0.12.15] - 2019-12-12
### Removed
- Removed `uint` typedef usage


## [0.12.14] - 2019-12-11
### Removed
- Removed `zend_uint` typedef usage


## [0.12.13] - 2019-12-08
### Fixed
- Fixed PHP 7.4 support for macOS [phalcon/cphalcon#14577](https://github.com/phalcon/cphalcon/issues/14577)

### Removed
- Removed `uint` and `ulong` typedefs usage


## [0.12.12] - 2019-11-25
### Added
- Option to set banner for stubs generator
  [#1987](https://github.com/zephir-lang/zephir/1987)

### Fixed
- Calling object methods from static context yields segmentation fault when
  `internal-call-transformation` is set to `TRUE`
  [#2000](https://github.com/zephir-lang/zephir/issues/2000)
- Certain method calls fail when called from static context when
  `internal-call-transformation` is set to `TRUE`
  [#2005](https://github.com/zephir-lang/zephir/issues/2005)
- Method context loses track of `this` after calling static method when
  `internal-call-transformation` is set to `TRUE`
  [#2007](https://github.com/zephir-lang/zephir/issues/2007)
- Fixed incorrect stubs generation for return type hint
  [#1990](https://github.com/zephir-lang/zephir/issues/1990)
- Fixed incorrect stubs generation for classes in the same namespace
  [#2016](https://github.com/zephir-lang/zephir/issues/2016)


## [0.12.11] - 2019-11-02
### Fixed
- Fixed arithmetical operations with `zvals` which stores `double` numbers
- Fixed updating static variables in the loop which represents  `double` and
  `integer` data types [#1494](https://github.com/zephir-lang/zephir/issues/1494)
- Fixed casting char into another of a different type
  [#1988](https://github.com/zephir-lang/zephir/issues/1988)
- Fixed `internal` methods definition when `internal-call-transformation` is enabled
  [#1956](https://github.com/zephir-lang/zephir/issues/1956)
- Fixed aliases using in the `use` statement when generating stubs
  [#1986](https://github.com/zephir-lang/zephir/issues/1986)
- Fixed incorrect namespace on type hinted return when generating API docs
  [#1229](https://github.com/zephir-lang/zephir/issues/1229)


## [0.12.10] - 2019-10-19
### Fixed
- Fixed incorrect behavior in `zephir_get_global` if `zval` reference count <= 1
  [#1961](https://github.com/zephir-lang/zephir/issues/1961)

### Removed
- Removed `--vernum` option from the help for regular commands
- Removed `void` from the return type hint in the generated stubs
  [#1977](https://github.com/zephir-lang/zephir/issues/1977)
- Remove no longer supported `TSRMLS_CC` usage
  [#1865](https://github.com/zephir-lang/zephir/issues/1865)

### Changed
- Disabled PHP warnings for PHP >= 7.3.0 to be able correct work with lowest versions of dependencies
  [zendframework/zend-code#160](https://github.com/zendframework/zend-code/issues/160)
- Introduced support of multi line `@param` body for generated stubs
  [#1968](https://github.com/zephir-lang/zephir/issues/1968)


## [0.12.9] - 2019-10-14
### Added
- Added a single hyphen version of `dumpversion` option (just `-dumpversion`)
- Added `--vernum` option to print compiler version as integer

### Fixed
- Create local `.zephir` only when necessary
- Fixed IDE stubs generation [#1778](https://github.com/zephir-lang/zephir/issues/1778)
- Fixed segfault on cast `IS_UNDEF` to array
  [#1941](https://github.com/zephir-lang/zephir/issues/1941)
- Disables some regression changes introduced in the version `0.12.5`
  [#1941 (comment)](https://github.com/zephir-lang/zephir/issues/1941#issuecomment-538654340)
- Fixed memory leak on update array [#1937](https://github.com/zephir-lang/zephir/issues/1937)
- Fixed IDE stubs generation for classes that extends base classes
  [#1907](https://github.com/zephir-lang/zephir/issues/1907)
- Proper escape slashes in strings [#1495](https://github.com/zephir-lang/zephir/issues/1495)

### Changed
- Print warning during the code generation if the `timecop` extension was detected
  [#1950](https://github.com/zephir-lang/zephir/issues/1950)
- Improved error handling to not print PHP stack traces if `ZEPHIR_DEBUG` is not set

### Removed
- Removed no longer used `zephir_dtor` macro


## [0.12.8] - 2019-10-03
### Fixed
- Fixed `zephir_preg_match` to use `ZVAL_NULL` instead of `ZEPHIR_NULL`
  [#1946](https://github.com/zephir-lang/zephir/issues/1946)
- Fixed `Extension\InternalClassesTest` test to be able run full test suite
  without Phalcon [#1949](https://github.com/zephir-lang/zephir/issues/1949)


## [0.12.7] - 2019-10-03
### Fixed
- Fixed regression introduced in `0.12.5` for those users who doesn't use
  bundled `ext/pcre/php_pcre.h`
  [#1944](https://github.com/zephir-lang/zephir/issues/1944)
  [#1940](https://github.com/zephir-lang/zephir/issues/1940)
- Fixed sitemap API generator [#1940](https://github.com/zephir-lang/zephir/issues/1940)


## [0.12.6] - 2019-10-03
### Fixed
- Fixed regression introduced in `0.12.5` for those users who doesn't use
  bundled `ext/json/php_json.h` [#1940](https://github.com/zephir-lang/zephir/issues/1940)


## [0.12.5] - 2019-10-02
### Changed
- Update `zend_update_static_property` to be compatible with PHP >= 7.3
  [#1904](https://github.com/zephir-lang/zephir/issues/1904)
- Improved error handling

### Fixed
- Fixed IDE stubs generation to properly generate return type hint for `var | null`
  [#1922](https://github.com/zephir-lang/zephir/issues/1922)
- Fixed updating Super Globals [#1917](https://github.com/zephir-lang/zephir/issues/1917)
- Fixed casting variables to array [#1923](https://github.com/zephir-lang/zephir/issues/1923)
- Fixed work with constant which are not present
  [#1928](https://github.com/zephir-lang/zephir/issues/1928)
- Fixed access to Super Globals
  [#1934](https://github.com/zephir-lang/zephir/issues/1934),
  [phalcon/cphalcon#14426](https://github.com/phalcon/cphalcon/issues/14426)


## [0.12.4] - 2019-09-22
### Fixed
- Fixed install template


## [0.12.3] - 2019-09-22
### Fixed
- Fixed concatenation support of strings with `double` numbers
  [#1893](https://github.com/zephir-lang/zephir/issues/1893)
- Fixed 'void' return type hint being ignored
  [#1908](https://github.com/zephir-lang/zephir/issues/1908)
- Fixed updating array properties
  [#1915](https://github.com/zephir-lang/zephir/issues/1915)


## [0.12.2] - 2019-08-05
### Added
- Introduced initial ability to generate `zend_module_deps`
  [#1900](https://github.com/zephir-lang/zephir/pull/1900),
  [phalcon/cphalcon#13702](https://github.com/phalcon/cphalcon/issues/13702),
  [phalcon/cphalcon#13794](https://github.com/phalcon/cphalcon/pull/13794)

### Changed
- Write errors compiler to stderr if available


## [0.12.1] - 2019-07-30
### Added
- Added initial bash completion support (see `zephir-autocomplete` file)

### Changed
- Use local memory management
  [#1859](https://github.com/zephir-lang/zephir/pull/1859),
  [#1880](https://github.com/zephir-lang/zephir/pull/1880)
- Rephrase help strings for common compiler options

### Removed
- Remove HAVE_SPL usage
  [phalcon/cphalcon#14215](https://github.com/phalcon/cphalcon/pull/14215)
- Remove not used redundant command line options
- Cleaning up redundant CLI options

### Fixed
- Fixed segfault when auto-loading class with syntax error
  [#1885](https://github.com/zephir-lang/zephir/issues/1885)
- Optimize memory usage [#1882](https://github.com/zephir-lang/zephir/pull/1882)
- Fixed modifying array values in loops
  [#1879](https://github.com/zephir-lang/zephir/issues/1879)


## [0.12.0] - 2019-06-20
### Added
- Added initial support of "use" keyword in closures
  [#888](https://github.com/zephir-lang/zephir/issues/888),
  [#1848](https://github.com/zephir-lang/zephir/issues/1848)
  [#1860](https://github.com/zephir-lang/zephir/issues/1860)

### Removed
- PHP 5.x is no longer supported

### Changed
- The minimal Zephir Parser version is 1.3.0

### Fixed
- Fixed CLI runner for Windows
  [#1857](https://github.com/zephir-lang/zephir/pull/1857)
- Fixed segfault with fetching and opcache
  [#1855](https://github.com/zephir-lang/zephir/issues/1855)
- Extended classes can't access their private variables
  [#1851](https://github.com/zephir-lang/zephir/issues/1851)
- Incorrect usage of `zend_declare_class_constant_ex`
  [phalcon/cphalcon#14160](https://github.com/phalcon/cphalcon/issues/14160),
  https://bugs.php.net/bug.php?id=78121
- Incorrect implementation of ArrayAccess methods
  [#1871](https://github.com/zephir-lang/zephir/pull/1871)
- Fixed exception on call undefined method
  [#1863](https://github.com/zephir-lang/zephir/issues/1863)


## [0.11.12] - 2019-03-24
### Fixed
- Compilation error for instanceof [#1828](https://github.com/zephir-lang/zephir/issues/1828)
- Fixed `array_shift` behavior to mimicry PHP's "change by reference"
  [#1831](https://github.com/zephir-lang/zephir/issues/1831)
- Fixed reference counting while changing object's properties that are arrays
  [#1833](https://github.com/zephir-lang/zephir/pull/1833)


## [0.11.11] - 2019-02-26
### Fixed
- Objects are not traversable with `foreach`
  [#1818](https://github.com/zephir-lang/zephir/issues/1818)
  [#1595](https://github.com/zephir-lang/zephir/issues/1595)
- Recursion for array_push on PHP 7 [#1140](https://github.com/zephir-lang/zephir/issues/1140)
- Invalid array initialization [#1159](https://github.com/zephir-lang/zephir/issues/1159)


## [0.11.10] - 2019-02-23
### Changed
- Moved internal cache and logs to the user's home directory.
  - On macOS Zephir will use `XDG` if it is possible, otherwise `$HOME/Library`
  - On Windows Zephir will use `LOCALAPPDATA` if it is possible, otherwise home dir as a base path
  - In any other cases, e.g. Linux, BSD and so on, Zephir will use `XDG`if it is possible,
    otherwise `$HOME/.local` and `$HOME/.cache`
- Per project cache used for temporary operations was moved to `%CWD%/.zephir/%VERSION%`
  where `%CWD%` is the current working directory and `%VERSION%` is the current Zephir version e.g. `0.11.10-4a825b8`

### Fixed
- Array of object as return type is reported to PHP as type, not array
  [#1779](https://github.com/zephir-lang/zephir/issues/1779)
- Use namespace as a prefix for ini name [#1604](https://github.com/zephir-lang/zephir/issues/1604)
- Fixed calling anonymous functions by resolving context [#1751](https://github.com/zephir-lang/zephir/issues/1751)
- Fixed a bug when accessing super-global variables that do not exist (only for PHP >= 7.0 )
  [#1775](https://github.com/zephir-lang/zephir/issues/1775)
- Fixed incorrect behavior during work with ArrayAccess [#1061](https://github.com/zephir-lang/zephir/issues/1061),
  [#1400](https://github.com/zephir-lang/zephir/issues/1400)


## [0.11.9] - 2019-01-15
- Fixed `zend_closure` declaration to reflect PHP 7.3 changes


## [0.11.8] - 2018-12-01
### Fixed
- Fixed compilation error with inheritance of prototype interfaces
  [#1758](https://github.com/zephir-lang/zephir/issues/1758)
- Fixed compilation error when a new file is added or removed to the project
  [#1776](https://github.com/zephir-lang/zephir/issues/1776)


## [0.11.7] - 2018-11-27
### Changed
- The cache directory, formerly known as `.temp`, used for temporary operations was moved to
  the new `.zephir` directory. The algorithm for calculating cache path is as follows:
  `%CWD%/.zephir/%HASH%/cache/IR` where `%CWD%` is the current working directory and `%HASH%`
  means a hash calculated from the current Zephir version, environment and configuration
- The compiler's messages was divided into streams. Thus, now it is possible to redirect compiler's
  output as follows: `zephir generate 2> errors.log 1> /dev/null`
- Fixed type hints for scalar arguments for PHP < 7.2
  [#1658](https://github.com/zephir-lang/zephir/pull/1658)
- Coloring the compiler messages in the terminal is temporarily disabled

### Fixed
- Fixed incorrect behavior of `func_get_arg` and `func_get_args` functions for PHP 7.3


## [0.11.6] - 2018-11-19
### Fixed
- Fixed incorrect behavior of `require` statement for ZendEngine3
  [#1621](https://github.com/zephir-lang/zephir/issues/1621)
  [#1403](https://github.com/zephir-lang/zephir/issues/1403)
  [#1428](https://github.com/zephir-lang/zephir/pull/1428)


## [0.11.4] - 2018-11-18
### Added
- Introduced a brand new CLI interface
- The preferred method of installation is to use the Zephir PHAR
  which can be downloaded from the most recent Github Release
- Added `--no-dev` option to force building the extension in production mode
  [#1520](https://github.com/zephir-lang/zephir/issues/1520)
- Zephir development mode will be enabled silently if your PHP binary was compiled in
  a debug configuration [#1520](https://github.com/zephir-lang/zephir/issues/1520)
- Added missed CLI option `--export-classes` to flag whether classes must be exported.
  If export-classes is enabled all headers are copied to `include/php/ext`.

### Fixed
- Fixed regression introduced in the 0.10.12 related to `require` file using protocols
  [#1713](https://github.com/zephir-lang/zephir/issues/1713)


## [0.11.3] - 2018-11-13
### Changed
- Remove legacy installers and provide a common way to install Zephir
  [#1714](https://github.com/zephir-lang/zephir/issues/1714). Supported installation strategies are:
  - Install as a global application (using `composer global require`)
  - Install as a PHAR file. (this feature currently in the testing phase and not released officially)
  - Install as a Git clone (using `git clone` and `composer install` inside cloned project)
  - Install as a project's dependency (using `composer require`)


## [0.11.2] - 2018-11-11
### Added
- Introduced an ability to pack project into one `zephir.phar` file (for PHP 7.1 and later)

### Changed
- Composer now is a mandatory dependency
- Improved Zephir's Compiler error reporting

### Removed
- PHP 5.5 no longer supported

### Fixed
- Correct return types hint check


## [0.11.1] - 2018-10-19
### Added
- Initial support of PHP 7.3 (ported from the 0.10.x branch)


## [0.11.0] - 2018-08-05
### Added
- Add type hints for scalar arguments and return values in ZendEngine 3
  [1656](https://github.com/zephir-lang/zephir/issues/1656)


## [0.10.14] - 2018-11-20
### Fixed
- Fixed incorrect behavior of `func_get_arg` and `func_get_args` functions for PHP 7.3
  (backported from the upstream)


## [0.10.13] - 2018-11-18
### Fixed
- Fixed regression introduced in the 0.10.12 related to `require` file using protocols
  [#1713](https://github.com/zephir-lang/zephir/issues/1713) (backported from the upstream)
- Fixed incorrect behavior of `require` statement for ZendEngine3
  [#1621](https://github.com/zephir-lang/zephir/issues/1621)
  [#1403](https://github.com/zephir-lang/zephir/issues/1403)
  [#1428](https://github.com/zephir-lang/zephir/pull/1428)
  (backported from the upstream)


## [0.10.12] - 2018-10-19
### Added
- Initial support of PHP 7.3


## [0.10.11] - 2018-08-05
### Added
- Allow extension to be loaded prior to the tests

### Fixed
- Fixed [Copy-On-Write](https://en.wikipedia.org/wiki/Copy-on-write) violation for arrays zvals
- Fixed some testing settings
  [5deb64a](https://github.com/zephir-lang/zephir/commit/5deb64a8a1c7c18d45ce1a5a55667c499e2c284f)
- Fixed casting resource to int (only ZendEngine 3)
  [#1524](https://github.com/zephir-lang/zephir/issues/1524)


[Unreleased]: https://github.com/zephir-lang/zephir/compare/1.0.0...HEAD
[1.0.0]: https://github.com/zephir-lang/zephir/compare/0.23.0...1.0.0
[0.23.0]: https://github.com/zephir-lang/zephir/compare/0.22.0...0.23.0
[0.22.0]: https://github.com/zephir-lang/zephir/compare/0.21.0...0.22.0
[0.21.0]: https://github.com/zephir-lang/zephir/compare/0.20.1...0.21.0
[0.20.1]: https://github.com/zephir-lang/zephir/compare/0.20.0...0.20.1
[0.20.0]: https://github.com/zephir-lang/zephir/compare/0.19.0...0.20.0
[0.19.0]: https://github.com/zephir-lang/zephir/compare/0.18.0...0.19.0
[0.18.0]: https://github.com/zephir-lang/zephir/compare/0.17.0...0.18.0
[0.17.0]: https://github.com/zephir-lang/zephir/compare/0.16.3...0.17.0
[0.16.3]: https://github.com/zephir-lang/zephir/compare/0.16.2...0.16.3
[0.16.2]: https://github.com/zephir-lang/zephir/compare/0.16.1...0.16.2
[0.16.1]: https://github.com/zephir-lang/zephir/compare/0.16.0...0.16.1
[0.16.0]: https://github.com/zephir-lang/zephir/compare/0.15.2...0.16.0
[0.15.2]: https://github.com/zephir-lang/zephir/compare/0.15.1...0.15.2
[0.15.1]: https://github.com/zephir-lang/zephir/compare/0.15.0...0.15.1
[0.15.0]: https://github.com/zephir-lang/zephir/compare/0.14.0...0.15.0
[0.14.0]: https://github.com/zephir-lang/zephir/compare/0.14.0-beta.3...0.14.0
[0.14.0-beta.3]: https://github.com/zephir-lang/zephir/compare/0.14.0-beta.2...0.14.0-beta.3
[0.14.0-beta.2]: https://github.com/zephir-lang/zephir/compare/0.14.0-beta.1...0.14.0-beta.2
[0.14.0-beta.1]: https://github.com/zephir-lang/zephir/compare/0.13.5...0.14.0-beta.1
[0.13.5]: https://github.com/zephir-lang/zephir/compare/0.13.4...0.13.5
[0.13.4]: https://github.com/zephir-lang/zephir/compare/0.13.3...0.13.4
[0.13.3]: https://github.com/zephir-lang/zephir/compare/0.13.2...0.13.3
[0.13.2]: https://github.com/zephir-lang/zephir/compare/0.13.1...0.13.2
[0.13.1]: https://github.com/zephir-lang/zephir/compare/0.13.0...0.13.1
[0.13.0]: https://github.com/zephir-lang/zephir/compare/0.12.21...0.13.0
[0.12.21]: https://github.com/zephir-lang/zephir/compare/0.12.20...0.12.21
[0.12.20]: https://github.com/zephir-lang/zephir/compare/0.12.19...0.12.20
[0.12.19]: https://github.com/zephir-lang/zephir/compare/0.12.18...0.12.19
[0.12.18]: https://github.com/zephir-lang/zephir/compare/0.12.17...0.12.18
[0.12.17]: https://github.com/zephir-lang/zephir/compare/0.12.16...0.12.17
[0.12.16]: https://github.com/zephir-lang/zephir/compare/0.12.15...0.12.16
[0.12.15]: https://github.com/zephir-lang/zephir/compare/0.12.14...0.12.15
[0.12.14]: https://github.com/zephir-lang/zephir/compare/0.12.13...0.12.14
[0.12.13]: https://github.com/zephir-lang/zephir/compare/0.12.12...0.12.13
[0.12.12]: https://github.com/zephir-lang/zephir/compare/0.12.11...0.12.12
[0.12.11]: https://github.com/zephir-lang/zephir/compare/0.12.10...0.12.11
[0.12.10]: https://github.com/zephir-lang/zephir/compare/0.12.9...0.12.10
[0.12.9]: https://github.com/zephir-lang/zephir/compare/0.12.8...0.12.9
[0.12.8]: https://github.com/zephir-lang/zephir/compare/0.12.7...0.12.8
[0.12.7]: https://github.com/zephir-lang/zephir/compare/0.12.6...0.12.7
[0.12.6]: https://github.com/zephir-lang/zephir/compare/0.12.5...0.12.6
[0.12.5]: https://github.com/zephir-lang/zephir/compare/0.12.4...0.12.5
[0.12.4]: https://github.com/zephir-lang/zephir/compare/0.12.3...0.12.4
[0.12.3]: https://github.com/zephir-lang/zephir/compare/0.12.2...0.12.3
[0.12.2]: https://github.com/zephir-lang/zephir/compare/0.12.1...0.12.2
[0.12.1]: https://github.com/zephir-lang/zephir/compare/0.12.0...0.12.1
[0.12.0]: https://github.com/zephir-lang/zephir/compare/0.11.12...0.12.0
[0.11.12]: https://github.com/zephir-lang/zephir/compare/0.11.11...0.11.12
[0.11.11]: https://github.com/zephir-lang/zephir/compare/0.11.10...0.11.11
[0.11.10]: https://github.com/zephir-lang/zephir/compare/0.11.9...0.11.10
[0.11.9]: https://github.com/zephir-lang/zephir/compare/0.11.8...0.11.9
[0.11.8]: https://github.com/zephir-lang/zephir/compare/0.11.7...0.11.8
[0.11.7]: https://github.com/zephir-lang/zephir/compare/0.11.6...0.11.7
[0.11.6]: https://github.com/zephir-lang/zephir/compare/0.11.4...0.11.6
[0.11.4]: https://github.com/zephir-lang/zephir/compare/0.11.3...0.11.4
[0.11.3]: https://github.com/zephir-lang/zephir/compare/0.11.2...0.11.3
[0.11.2]: https://github.com/zephir-lang/zephir/compare/0.11.1...0.11.2
[0.11.1]: https://github.com/zephir-lang/zephir/compare/0.11.0...0.11.1
[0.11.0]: https://github.com/zephir-lang/zephir/compare/0.10.14...0.11.0
[0.10.14]: https://github.com/zephir-lang/zephir/compare/0.10.13...0.10.4
[0.10.13]: https://github.com/zephir-lang/zephir/compare/0.10.12...0.10.13
[0.10.12]: https://github.com/zephir-lang/zephir/compare/0.10.11...0.10.12
[0.10.11]: https://github.com/zephir-lang/zephir/compare/0.10.10...0.10.11
