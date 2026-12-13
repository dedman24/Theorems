### Changelog 2026/12/13.
 - removed `vfastarr` component from all but program ast stuff.
 - removed cloning functions, useless as we now prioritise sharing AST nodes.
 - reworked how AST nodes are initialised.
 - added support for CSE of certain nodes (unary, binary, ID).
 - function calls as normal binary operations and not as special case.

### pending changes.
 - arrays.
 - support for `for`, `exists` keywords in types.
 - support for `let operator`, `let subtype`.

> `BEGIN snca;`

imagine if I worked hard 24/7, _how much work I'd complete_. LORD help me become the best version of myself.

in DTT, under the same ctx, a term has a fixed meaning and it always evaluates to a single thing.\
we can build a _list of known replaceable variables_ under a ctx as a list of bsts using (_trivially_) strings as indices (the raw type) and as obj the relevant normalised type ID. this way, we can _reuse_ common normalised types. this should be quite fast.

non-tokenised types present various differences; take `*i32` and `* i32`; we compare the resulting abstract syntax tree. \
we therefore use the resulting type AST as an index (constructing one, while not the _cheapest thing_, is cheaper than normalisation).

what scope level do we place it at?\
of course, _the lowest one possible_, which is the highest scope out of all variables.\
take the following example:
`let x : vec n m = ...;`\
`...`\
`{`\
`   let y : vec n m = ...;`\
`   ...`\
`}`\
it would make little sense for `x`, `y` to use _different_ types; if we added to the current scope, _exactly this would happen_.\
imagine if `vec n m` was a very expensive compuation; we'd have to _repeat it twice_. that would not do.

how do we figure out what the lowest scope level is?\
idk add a function, `th_name_lvl` or smth.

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
