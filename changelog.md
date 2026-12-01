### Changelog 2026/12/1.
 - removed ternary-if (bloat).
 - started work on typechecker.
 - readded _repl_, _interpreter_, this time without typechecking (as it should be done by the formalised one in `typecheck/typecheck.h`).

### pending changes.
 - arrays.
 - proper subtyping.
 - stricter type compatibility algorithm.

> `BEGIN snca;`

I should:
 - formalise what the empty type is (is it `void`? is it `empty`?).\
   for c-style functions, `void` should be like ML's `Unit` type. however, `void` is quite a nice name for an empty type (makes little sense for `void` to have any inhabitants, but if it had to have one I'd call it `nil`).\
   it's not even hard to create an empty type: it's just `enum()`. `Unit` would be defined as `enum( unit )`, and while it would be contiguous with ml-style languages to have such a type, I don't really like it. I think `let void : type = enum( nil );` should be the sole _unit type_, with `Unit` perhaps provided as `std.Unit`. the empty type is just `empty_t` (although some find the `_t` suffix ugly, so perhaps reconsider; don't just call it `empty` as that's too generic).\
   
 - formalise the dependent type theory _Theorems_ will base itself on.
 - code the dependent type checker and test it on various programs with the tokeniser, to _test both_.

I'd like it if values had their own type, or none at all; I think `let x : u8 = 100;` should be possible. Perhaps make a _raw_ type (`rawX_t`).

> `END snca;`

### Current errors:
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.

### Things to add (in no particular order):
 - simplify types.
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