### Changelog 2026/12/21.
 - made typechecker go through function calls for binary & unary operations, just like how normaliser does it.
 - added `->`, `to` keyword handling.
 - changed var field to be an `astT`.

### pending changes.
 - fix `name.h` crying about variable internals.
 - finish typechecking functions

### things code assumes & where.
 - `th_normalise__backend`: when one normalises something, that thing has also been typechecked.
 - `th_normalise_funcall`: functions _must_ name their arguments.
 - `th_normalise_funcall`: `fun->type->internal->lvl_scope` is the `lvl_scope` of where the function is declared.
 - `th_normalise__backend`: all variables allocated are preserved until variable ctx itself is destroyed.

> `BEGIN snca;`

I should start studying HoTT again. such a nice book.

I wanted to implement de brujin indices in functions to make calls faster but I'm eventually going to rewrite the frontend in Theorems anyways.\
remember it as a possible optimisation :DDD.\
 -> no, it's quite slow & inefficient anyways; the alternative isn't that bad.

the issue is that I don't do as much as I could.\
I can't even say 'I tried my hardest and failed anyways'. I don't even do my best. I hate this so much.

normalisation requires a rework, so I think I'll do typecheck for now and worry about it later on when I know what to do with it.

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
