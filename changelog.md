### Changelog 2026/12/15.
 - tested code, operations like `1+2;` typecheck without memory leaks.
 - removed memleaks in repl when.
 - added populating cached type in AST nodes when tc, with `void` type used for errors.
 - added typechecking `let` statements.
 - added typechecking function calls.

### pending changes.
 - arrays.
 - support for `for`, `exists` keywords in types.
 - support for `let operator`, `let subtype`.
 - function polymorphism.
 - subtype coercion.

> `BEGIN snca;`

as long as we enforce that the type of anything cannot depend on a `mut`-qualified value, we're fine.

when populating the cached type, we _have_ to have special values for:
 - no type present.
 - type is present.
 - errors out.

perhaps we can use a special error variable to denote errors caught during tc? we want errors to be cached too after all.

ugh I should really make a comprehensive list of all that's missing.

operator precedence is quite a tricky subject because nothing is ever going to make anyone happy.\

> `END snca;`

### Current errors:
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.
 - `th_type_str_construct` may be inaccurate in reporting what the actual type is.
 - `th_value_decode` and our handling of floats is broken (kind of, not yet but will be once we add more stuff).
 - `th_string_add` is severely broken due to our simplification of the basic types. handle it :///.

### Things to add (in no particular order):
 - structs, unions, enums.
 - working include stuff with `include` operator.
 - looping constructs.
