### Changelog 2026/12/1.
 - simplified `names.h` greatly.
 - added new examples.
 - `let` should now be correct.
 - no more combined types or compound qualifiers.
 - added powerof operator `**`, subtyping operator `<:`, support for the subtyping operator in `let` statements.
 - removed `NULL`.
 - removed `th_type_str_construct`, to be added another day as smth just printing the AST.
 - removed repl, interpreter, convert; moved to `meta/resources/deprecated/`

### pending changes.
 - arrays.
 - proper subtyping.
 - stricter type compatibility algorithm.
 - reusing old types in `cth_tokeniser_op__declaration_master_type`.
 - certain compound qualifiers (like `immut` & `const`) should be incompatible.

> `BEGIN snca;`

what is to be our plan of action?
 1. finishing the tokeniser.
 2. testing it thoroughly.
 3. adding a typechecker.
 4. adding an interpreter and/or smth that converts to llvm IR.

hopefully I can finish this sooner rather than later. it'd be a shame to _not_ have an interpreter; I think I'll work on it after the tokeniser's done.

ugh I want to denote non-nullable pointers (AKA references) with `&` and nullable ones with `*` but that doesn't really work in our stateless context-free tokeniser model. we need a separate `ref : type -> type` and `ptr : type -> type`, which are quite ugly...\
that or special symbols; but then again, how do we represent smth like arrays? `[]` is already used as an indexing operator when it comes _after_ a name, but were it to come before we can have it _resolve to a special function_.\
idea:
 - `[]` denotes _arrays of unknown length_ and _non-nullable pointers_.
 - `?[]` denotes _optional arrays of unknown length_ and therefore _nullable pointers_ by using the option type notation.

a reference to a list type is therefore `[]list` (or `[1]list` for peak type safety), which is much uglier than `&list` or `list&`...\
we can also just have `ref list`, but I hate just looking at this.\
we _could_ overload the unary `*` and unary `&` operators.
 - normal unary `*`, `&` defined as `&T -> T` and `T -> &T` respectively.
 - overloaded to be `type -> std.ptr type` and `type -> std.ref type` respectively.

since `&`, `*` aren't defined on _raw types_, this _could_ work. we just need to ensure function logic doesn't screw with it.
but for smth like `noignore &mut i32`, the `&` symbol would be interpreted as a binary operator between `noignore : type -> type -> type` (in this context at least) and `mut : type -> type`. we can _overload it_ as:
 - `let std.op.and : (left: type -> type -> type, right: type -> type) = compose(left, std.ref right);`\
 - `let std.op.and : (left: type -> type, right : type) = left(ref right);`

this isn't that formal, but it still works. I should formalise this.\
in the end, it looks like we can still use our beloved logical operators in a context-free manner with some evil overloading tricks.

all this polymorphism, I worry how we'll actually implement it...

tbh I'm pretty sure I'm already done with the tokeniser. what else is there?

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