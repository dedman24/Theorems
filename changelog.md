### Changelog 2026/12/1::2.
 - removed ternary-if (bloat).
 - started work on typechecker.

### pending changes.
 - arrays.
 - proper subtyping.
 - stricter type compatibility algorithm.
 - reusing old types in `cth_tokeniser_op__declaration_master_type`.
 - certain compound qualifiers (like `immut` & `const`) should be incompatible.

> `BEGIN snca;`

th compiler without repl, convert & friends measures 3742LOC. that is quite a lot...\
most of it is in `src/common`. `src/tokeniser` measures only 1184LOC.\
in `src/common`, it isn't really _any one thing bringing the LOC count up_, except maybe `src/common/linking`.\
idk, maybe 3742LOC isn't that much. hopefully Theorems doesn't grow over 10kloc.

if we want to add repl, interpreter, we _have to formalise and implement the typechecker_.

> `END snca;`

### Current errors:
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.

### Things to add (in no particular order):
 - simplify types.
 - variables `immut` by default, with special `mut` qualifier instead.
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