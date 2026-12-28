### Changelog 2026/12/28::2.
 - added separate efficient and canonical representations to variables.
 - fixed `name.h` crying about variable internals.
 - code finally compiles :DD although untested.

### pending changes.
 - add typechecking implicit types in functions.
 - two different `th_variableT` representations: one with `replacement` field and one without.
 - proper handling of `=` with types & in normalisation & whatnot.

### things code assumes & where:
 - `th_normalise__backend`: when one normalises something, that thing has also been typechecked & populated with appropriate types.
 - `th_normalise_funcall`: functions _must_ name their arguments.
 - `th_normalise_funcall`: `fun->type->internal->lvl_scope` is the `lvl_scope` of where the function is declared.
 - `th_normalise__backend`: all variables allocated are preserved until variable ctx itself is destroyed.

> `BEGIN snca;` 

I MUST WORK HARDER!!!\
I don't even have that much stuff to do outside of this. LORD help me.

should `char` types be like `char8_t`, `char16_t`, `char32_t` or as `char8`, `char16`, `char32`?\
idk. decide though. might be best without `_t` prefix, I'm sorry C.

perhaps we should have that a form is always canonical and only sometimes efficient? might make code simpler.\
NO!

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
