### Changelog 2026/12/3.
 - added binary `-` operator.
 - added right vs left associativity support.

### pending changes.
 - arrays.
 - `lambda`, `const` keywords; `..` operator in `common/tok.h`.
 - support for `for`, `exists` in types.
 - stricter type compatibility algorithm.

> `BEGIN snca;`

I am about to cry the HoTT book is devoid of bullshit symbols that fill _principles of dependent type theory_.\
Theorems will implement HoTT it has been decided. HoTT hasn't been shown enough love by any theorem prover.

I was thinking to implement dependent function types with the keyword `for` and dependent pair types with the keyword `exists`, taking a mathematical philosophy to their definition.\
One can state `if !a && !b then !(a || b)` as:
>`(A -> void) -> (B -> void) -> (A+B -> void)`

We can state that a statement involving 'forall' can be converted into a statement of the type 'exists' (the recursion principle for dependent sum types) as:
>`for (C: type) (for (x: A) B(x) -> C) -> (exists (x: A) B(x) -> C)`

In this declaration, `B(x)` is defined beforehand or introduced as a `lambda` function.\
alternatively, or with a more simple syntax, one can write:
>`C: type -> (x:A -> B(x) -> C) -> (x:A, B(x) -> C)`

this second notation uses no special syntax.

Perhaps this requires more work, this is unintuitive.\
LORD help us all.

> `END snca;`

### Current errors:
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.

### Things to add (in no particular order):
 - structs, unions, enums.
 - function polymorphism.
 - working include stuff with `include` operator.
 - more ops (arithmetic & non).
 - looping constructs.
 - operator overriding.
