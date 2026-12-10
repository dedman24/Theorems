### Changelog 2026/12/10.

### pending changes.
 - arrays.
 - support for `for`, `exists` in types.
 - stricter type compatibility algorithm.

> `BEGIN snca;`

PLAN:
 - implement typechecker at a high level.
 - fill in gaps.
 - eventually go back and make algorithm faster.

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
