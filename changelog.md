### Changelog 2026/12/19.
 - updated `README.md`.
 - types of variables, whenever possible, assigned in tokeniser.
 - removed initialising types except for `type` itself.
 - removed initialising `true`, `false` and other literals.
 - added `private` keyword, fixed any token stuff.
 - finally removed the assumption that no AST node is allocated in typechecking, as it is impossible not to.
 - added typechecking and normalising the `,` operator.
 - simplified and changed operator precedence, hopefully for the last time.

### pending changes.
 - fix `name.h` crying about variable internals.
 - finish typechecking functions.
 - add normalisations of functions, which do _not_ support currying, only calling through pairs.

### things code assumes & where.
 - `th_normalise__backend`: when one normalises something, that thing has also been typechecked.
 - `th_normalise_funcall`: functions _must_ name their arguments.
 - `th_normalise_funcall`: `fun->type->internal->lvl_scope` is the `lvl_scope` of where the function is declared.
 - `th_normalise__backend`: all variables allocated are preserved until variable ctx itself is destroyed.

> `BEGIN snca;`

until we decide on an appropriate internal representation of values, there's nothing we can do about `name.h` being evil with us.\
this means we have to formalise all of integer math (-_-) and then do smth with code.\
we also have to completely rework our model of variable internals... TwT

`private` is to be a keyword used like `subtype` is.\
`let private operator & : A -> B -> C` specified an operator valid only within this file. idk why anyone would want to combine these but...\
`const private operator ...` is valid and it looks like shit, so idrk but:
 - why would an operator be `const` anyways?
 - why would one declare an operator `private`?

this syntax is like the 0.01% rarity you see in the most random codebase and it doesn't even look _that_ ugly.\
the best way to do this is to have all private stuff be in its own file and have it be included as `let private x : namespace = include ...;`.

certain operators, namely those implementing the very basic primitives Theorems relies on, cannot be implemented & typechecked as we do now.\
for example, `,` does not operate like `+` does; given _any_ two values `x: A` and `y: B` the value `x, y` is of type `A, B`.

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
