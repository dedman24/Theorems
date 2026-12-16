### Changelog 2026/12/16.
 - removed `th_type__internalT` and relevant functions.
 - reworked operator order once and for all.
 - added `const` declarations, relevant varstate.

### pending changes.
 - arrays.
 - support for `for`, `exists` keywords in types.
 - support for `let operator`, `let subtype`.
 - function polymorphism.
 - subtype coercion.
 - `const` propagation.

> `BEGIN snca;`

we have to enforce that types can be 'figured out' at compiletime.\
we still have full theorem proving since theorems are themselves programs checked at compiletime.\
theorems now have to be introduced using `const`.

`const` requires a tokeniser flag per how we're going to use it.\
a `const` declaration sets said flag and all contents of said declaration, until it ends, use said flag to set all variables to `const`.\
does it need to do this? our current approach works pleny fine since tc will execute `const` code anyways.

`testlist.md` was a good idea-ish but I don't see it going anywhere and I have barely used it so far.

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
 - working include stuff with `include` operator.
 - looping constructs.
