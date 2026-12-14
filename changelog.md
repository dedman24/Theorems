### Changelog 2026/12/13.
 - made `th_tokeniser_scopeT.curr_id` initialise to `1` instead of `0`.
 - `if` nodes now allowed inside CSE (as it's not impossible imagining `if(x) y else z` be inside a type).
 - `_match`, `_while` AST node types now just `_binary`.
 - removed `_defer`, to be joined to either `program` or `_unary`, based on whether we allow stuff like `defer free(x);` in place of `defer{free(x);}`.
 - nodes now added to CSE context.

### pending changes.
 - arrays.
 - support for `for`, `exists` keywords in types.
 - support for `let operator`, `let subtype`.

> `BEGIN snca;`

all of Theorems measures less than 5k CLOC.\
if I had stayed on cth, I would've never gone this far.\
I have to 10x how much I'm working on ts if I truly want it however.

if I could join all nodes into a single type, I would. down to 7 and it's pretty neat; I don't see how we'd remove any more.

after each assignment, we change ID a given variable name evaluates to.\
this means no AST bullcrap anymore :DDD.

assignment now is a _ternary_ operator storing the two assignees and the new variable representing the result of the assignment.\
_can't we just desugar it using `let` statements?_
I don't think so.

TODO TMRW:
 - add proper `mut`, assignment handling.
 - test code, ensure it works.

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
