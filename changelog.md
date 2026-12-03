### Changelog 2026/12/3.
 - added binary `-` operator.
 - added right vs left associativity support.

### pending changes.
 - arrays.
 - proper subtyping.
 - stricter type compatibility algorithm.

> `BEGIN snca;`

tbh 4253LOC for a tokeniser and 30-40% of an interpreter isn't that much.\
I'm glad _Theorems_ is small.

support for function types isn't that hard.\
we currently only support curried functions and curried function notation (`f: a -> b -> c`) because I still am learning about dtt and I don't want to add tuples (AKA product types) this early when things might change.\
a function call of type `a -> b -> c` returns a _curried_ function of type `b -> c` which, when called, returns an element of type `c`.\
in this sense, `a -> b -> c` can be thought of as `a -> (b -> c)` and not `(a -> b) -> c`.

now, I _would_ add function types if it didn't mean _deciding stuff about types ahead-of-time_. I really am studying dtt trust me guys.\
I need to work harder still.

> `END snca;`

### Current errors:
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.

### Things to add (in no particular order):
 - simplify types.
 - full typechecking.
 - formalised typechecker.
 - structs, unions, enums.
 - function polymorphism.
 - working include stuff with `include` operator.
 - more ops (arithmetic & non).
 - looping constructs.
 - operator overriding.