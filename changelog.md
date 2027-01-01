### Changelog 2027/1/1
 - started work on enums, unsure on how they should work.
 - added typechecking, normalisation of `if` statements.
 - deprecated `dispatch.h`.

### pending changes.
 - support for multiple universes, `type: type` not valid or at least universes are properly populated.
 - `const` statements in normaliser.
 - actually using the fast internal representation.

### things code assumes & where:
 - `th_normalise__backend`: when one normalises something, that thing has also been typechecked & populated with appropriate types.
 - `th_normalise_funcall`: functions _must_ name their arguments.

> `BEGIN snca;`

it's 2027!\
when I was a kid I thought I'd be king of the world by this point.

I feel that this year will bring lot of good good time :DDD.

how do we typecheck `if` statements without relying on booleans?\
can we generalise `if` to all types?\
no, but we can have its _implicit truth checking function_ (ykwim) be overloadable.

> `END snca;`

### Current errors:
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.
 - `th_type_str_construct` may be inaccurate in reporting what the actual type is.

### Things to add (in no particular order):
 - `th_typecheck_compatible__ast`. some day.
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
