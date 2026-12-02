### Changelog 2026/12/2.

 - added `src/parse/disclaimer.h` (since code really doesn't work that well.)
 - fixed `let` statement in interpreter.

### pending changes.
 - arrays.
 - proper subtyping.
 - stricter type compatibility algorithm.

> `BEGIN snca;`

I was thinking that the empty type should be `void` and the unit type is smth like `effectful`.\
we _can_ denote the empty type as `enum()` which, by definition, has _no inhabitants_, but this usage seems quite ugly.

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