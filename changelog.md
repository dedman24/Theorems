### Changelog 2026/12/28.
 - added typechecking for function calls.
 - finished `th_normalise_funcall__clone`.

### pending changes.
 - fix `name.h` crying about variable internals.
 - add typechecking implicit types in functions.
 - two different `th_variableT` representations: one with `replacement` field and one without.

### things code assumes & where:
 - `th_normalise__backend`: when one normalises something, that thing has also been typechecked & populated with appropriate types.
 - `th_normalise_funcall`: functions _must_ name their arguments.
 - `th_normalise_funcall`: `fun->type->internal->lvl_scope` is the `lvl_scope` of where the function is declared.
 - `th_normalise__backend`: all variables allocated are preserved until variable ctx itself is destroyed.

> `BEGIN snca;` 

I MUST WORK HARDER!!!\
I don't even have that much stuff to do outside of this. LORD help me.

> `END snca;`

### Current errors:
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.
 - `th_type_str_construct` may be inaccurate in reporting what the actual type is.

### Things to add (in no particular order):
 - `const` propagation.
 - structs, unions, enums.
 - working include stuff with `include` operator.
 - looping constructs.
 - arrays, perhaps as a primitive at the same level as type pairs.
 - support for `for`, `exists` keywords in types.
 - support for `let operator`, `let subtype`, `let private`.
 - function polymorphism.
 - subtype coercion.
