### Changelog 2026/12/29.
 - added initialisation of `type` variable, only thing present at start.
 - started work in debugging `Theorems`.
 - fixed `th_typecheck_colon` not typechecking before normalising type's expression.
 - fixed ugly memory leak regarding `./th repl 'type : type;`.

### pending changes.
 - support in tc, normaliser, tokeniser for `enum` keyword (explicit introduction rules).
 - support for multiple universes, `type: type` not valid or at least universes are properly populated.
 - `const` statements in normaliser.
 - actually using the fast internal representation.

### things code assumes & where:
 - `th_normalise__backend`: when one normalises something, that thing has also been typechecked & populated with appropriate types.
 - `th_normalise_funcall`: functions _must_ name their arguments.

> `BEGIN snca;`

we can't really test the code without basic definitions built in.\
at least, it becomes much harder.\
we NEED low-level support for the `enum` keyword at least.

> `END snca;`

### Current errors:
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.
 - `th_type_str_construct` may be inaccurate in reporting what the actual type is.

### Things to add (in no particular order):
 - typechecking implicit types in functions.
 - proper handling of `=` with types & in normalisation & whatnot.
 - two different `th_variableT` representations: one with `replacement` field and one without.
 - `const` propagation.
 - structs, unions.
 - working include stuff with `include` operator.
 - looping constructs.
 - arrays, perhaps as a primitive at the same level as type pairs.
 - support for `for`, `exists` keywords in types.
 - support for `let operator`, `let subtype`, `let private`.
 - subtype coercion.
