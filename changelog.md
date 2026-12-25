### Changelog 2026/12/25.
 - worked on normalisation.

### pending changes.
 - fix `name.h` crying about variable internals.
 - finish typechecking functions, currently does not populate (meta?) variables, doesn't handle dependent function types.

### things code assumes & where.
 - `th_normalise__backend`: when one normalises something, that thing has also been typechecked.
 - `th_normalise_funcall`: functions _must_ name their arguments.
 - `th_normalise_funcall`: `fun->type->internal->lvl_scope` is the `lvl_scope` of where the function is declared.
 - `th_normalise__backend`: all variables allocated are preserved until variable ctx itself is destroyed.

> `BEGIN snca;` 

MERRY CHRISTMAS! the grind never stops.

I want to have norm be finished by the end of the week.\
I now know what I want it to do. it isn't even that complex.

LORD help me.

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
