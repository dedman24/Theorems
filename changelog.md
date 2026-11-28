### Changelog 2026/11/28.
 - added `convert` options in parse.
 - updated `README.md`.
 - started work on `src/convert/convert.h` for conversions.
 - added support for recursive declarations (declarations-inside-declarations, needed for function types) by removing corresponding states.
 - start work on cdecl handling.

### pending changes.
 - finished complex typing/cdecl.
 - `**` pow operator.
 - arrays.
 - proper subtyping.
 - stricter type compatibility algorithm.
 - reusing old types in `cth_tokeniser_op__declaration_master_type`.
 - certain compound qualifiers (like `immut` & `const`) should be incompatible.

> `BEGIN snca;`

by complex type handling I mean stuff like `i32 (*x)[10]` being parsed properly.\
the issue is that C applies smth akin to operator precedence to declarations. `i32* x[10]` is just of type `i32*[10]`, because `prio [] > prio *`.\
however, the ast produced by types is the exact opposite of the one produced by operations. take `i32 (*x)[10]` as a declaration and `(*x)[10]` as an operation; the former should construct an AST with `*` at the top, then `[]` pointing to `i32` and to `10`. the latter is instead an ast with `[]` at the top pointing to `10` and to `*` pointing itself to `x`.\
what can we even do?

we can create a special-case handler just for this.

ughh I _need_ to work harder no one's as disadvantaged as me.\
I need to work 100x harder than the next guy, because I have 100x less.

a lisp would've been so much easier. take the following code:

> `(enum nat_t z (fn succ nat_t -> nat_t))`\
> `(fn add (nat_t a nat_t b) -> nat_t))`\
> `(def (add z b) b)`\
> `(def (add (succ x) b) (succ (add x b)))`\
> `(th add0 (nat_t a) -> (== (add a 0) (add 0 a)))`\
> `(def (add0 z) refl)`\
> `(def (add0 (succ x)) (succ (add0 x)))`\
> `(th add_commutative (nat_t a nat_t b) -> (== (add a b) (add b a)))`\
> `(def (add_commutative z b) (add0 b))`\
> `(def (add_commutative (succ x) b) (succ (add_commutative x b)))`

it isn't even _that_ ugly, it looks like a ripoff ml tbh but it'd be cool.
in fact, why not another ml-style language? I can apprecate ML's syntax but I still hate it. 

> `enum nat_t = z, fn succ(nat_t) -> nat_t;`\
> `fn add(nat_t a, nat_t b) -> nat_t;`

you get the rest. this syntax is _nice_, quite readable & so on.\
idk though, it's not 1:1 with C.

> `END snca;`

### Current errors:
 - compound qualif handling is _really wrong_ (logically, also leaks a lot of memory).
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.

### Things to add (in no particular order):
 - support for user-defined functions-as-qualifiers (like `i32 list(10)` being equal to `list(i32, 10)` for `list: type, int -> type`).
 - cth to c conversion.
 - full typechecking.
 - formalised typechecker.
 - `void`, `void*` types.
 - structs, unions, enums.
 - function types, function calls.
 - function polymorphism.
 - working include stuff with `include` operator.
 - more ops (arithmetic & non).
 - looping constructs.
 - operator overriding.
 - subtyping support fully replacing current type compatibility handling.
 - explicit type conversions added in AST at typechecking.