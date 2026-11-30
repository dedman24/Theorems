### Changelog 2026/11/30.
 - started work on `let` statements.
 - simplified `names.h` greatly.

### pending changes.
 - `**` pow operator.
 - arrays.
 - proper subtyping.
 - stricter type compatibility algorithm.
 - reusing old types in `cth_tokeniser_op__declaration_master_type`.
 - certain compound qualifiers (like `immut` & `const`) should be incompatible.

> `BEGIN snca;`

where to even start?

my objective is to get a _rough sketch of the language out & working_, possibly with an imperfect implementation of dependent typing; we then extend & formalise this implementation. we don't try to make it correct _from the start_.

LORD help us all.

I really want _Theorems_ to be a dead-simple systems programming language like C is, because I quite like C.\

> `END snca;`

### Current errors:
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.

### Things to add (in no particular order):
 - simplify types.
 - variables `immut` by default, with special `mut` qualifier instead.
 - no more combined types or compound qualifiers.
 - support for user-defined functions-as-qualifiers (like `i32 list(10)` being equal to `list(i32, 10)` for `list: type, int -> type`).
 - full typechecking.
 - formalised typechecker.
 - structs, unions, enums.
 - function types, function calls.
 - function polymorphism.
 - working include stuff with `include` operator.
 - more ops (arithmetic & non).
 - looping constructs.
 - operator overriding.
 - subtyping support fully replacing current type compatibility handling.
 - explicit type conversions added in AST at typechecking.