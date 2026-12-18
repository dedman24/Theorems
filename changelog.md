### Changelog 2026/12/18.
 - CSE perfomed in `let` statements only; CSE in all is expensive & with little benefit.
 - added `th_typecheck_colon`.
 - reworked `cached_type` into `cached_norm`.
 - made internals of variables `th_astT*`.
 - started work on normalisation stuff.
 - deprecated interpreter.
 - made single `th_ast_bbst_search`, `th_ast_ubst_search`.

 - types of variables, whenever possible, assigned in tokeniser.

### pending changes.
 - arrays.
 - support for `for`, `exists` keywords in types.
 - support for `let operator`, `let subtype`.
 - function polymorphism.
 - subtype coercion.
 - `const` propagation.

> `BEGIN snca;`

adding every AST node to a BST gets very expensive very quickly.

I still don't know how to implement a typechecker, which you could've guessed by a lack of progess this week.

I think the main issue is that there's a constant restructuring of code (CLOC has been at 4500-4700 for a long time) but nothing is actually added.\
I need to add more stuff.

why not have _everything_ be an AST node, down to variable internals?\
normalisation is returning a new AST.\
some definitions, like the inductive definitions of the naturals, tend to become quite inefficient this way (the number `65536` would occupy ~5MiB). we can make this more efficient by introducting a _special form of normalisations_ where whenever a chain of constructors is present we denote an element as just the constructor & how many times it is applied.\
I find this really cool.

> `END snca;`

### Current errors:
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.
 - `th_type_str_construct` may be inaccurate in reporting what the actual type is.
 - `th_value_decode` and our handling of floats is broken (kind of, not yet but will be once we add more stuff).
 - `th_string_add` is severely broken due to our simplification of the basic types. handle it :///.
 - code doesn't compile due to our simplification of type internals to just `th_astT*`. why would it? formalise important types & fix it.

### Things to add (in no particular order):
 - structs, unions, enums.
 - working include stuff with `include` operator.
 - looping constructs.
