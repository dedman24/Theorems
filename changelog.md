### Changelog 2026/12/12.
 - added `operator` keyword, fixed some stuff regarding tokens.
 - added arena allocator in `linking/alloc`.
 - single `let` statement now desugars to multiple in tokenisation; `let` ast node only supports introducing one var.
 - reworked how scopes work; variables in higher scopes cannot replace those in lower ones.

 - proper typechecking for simple expressions, like `1 + 2;`.

### pending changes.
 - arrays.
 - support for `for`, `exists` in types.

> `BEGIN snca;`

I NEED to work HARDER!!!

to support types like `i8`, `i32` and so on we need a better approach than just defining them in code; this is bound to lead to _soundness holes_ or errors.\
we need smth like a `stdcompiler.th` file to be included on startup for all programs that provides those basic definitions Theorems relies on.

`let i8 : type = ...;`\
`let subtype x: i8 -> i16 = ...;`\
`let subtype x: i8 -> i32 = ...;`\
`let subtype x: i8 -> i64 = ...;`

should we allow subtype chaining?\
if `i8` is a subtype of `i16` and `i16` is a subtype of `i32`, then `i8` should be a subtype of `i32`.\
the issue arises when checking how to handle said subtypes and how to figure out what conversion rule to apply to `i8`.\
I don't know, it leads to programs being less verbose...

I need to implement a proper typechecking algorithm, or at least make my own.\
it must:
 - strongly reuse types across different objects _before_ normalisations.
 - be very efficient and conservative in what it allocates.
 - not produce, or possibly discard, `variableT` objects that are not needed anymore.

most types in programs are quite simple.\
uhh idk I just want a fast algorithm o algo.

reusing types is hard, possibly not manageable, because under different contexts `vec n m` can have different meanings. we can't normalise all to the same normal form.\
tokenisation makes variable names globally unique in the form of a 32-bit ID; in a given ctx we can have `vec n m` have a specific meaning different to all. at least we can tokenise _some_ of the program.

ughh I'm so scared to make a decision I don't want to be too hasty and create baggage but indecisiveness leads to _nothing_.

adding new variables to a ctx changes it, but it keeps old bindings valid.\
this is not true for C-style scopes, where variables in higher scopes change the meaning of ones in lower ones, but it _can_ be true if we enforce that higher scopes cannot overwrite variables in lower ones. literally nothing changes, perhaps this is unintuitive to some programmers but idgafQ.\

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
 - function polymorphism.
 - working include stuff with `include` operator.
 - more ops (arithmetic & non).
 - looping constructs.
