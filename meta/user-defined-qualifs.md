# True user-defined qualifiers in th.
With _Theorems_, we ditch qualifiers and type annotations altogether; something like `mut i32` is not a single type, but instead the result of the function `mut : type -> type` applied to the type `i32`.\
In Theorems, function application happens whenever two names are adjacent; that is, whenever one has `f x`, this is interpreted as `f(x)` with or without the brackets. This works for single arguments; multiple args are implemented through tuples as `f(x, y, z)`; `f x, y, z` evaluates to the tuple ((f x), y, z).\
One has that therefore `mut` is a function applied to the single argument `i32`. Since function application groups right-to-left, multiple of these can be chained and something like `noignore mut i32` is just `noignore(mut(i32))` (with brackets explicited).\
At the type level, the result is just mut i32; mut is _unresolvable_.

## Function application order and Theorems.
In Theorems, `f g x` is just `f(g)(x)`. However, for something like `noignore mut i32`, it would be odd for the type to be `noignore(mut)(i32)`, as that makes no sense: `noignore` is of type `type -> type`, not of type `type -> type -> type`, and therefore passing `mut` should lead to a type error.\
Implementing function chaining in the correct order is not _that much more complex_, but it would break _currying_. We can keep our syntax by having _function polymorphism_: `noignore` is defined as:
> `let noignore : type -> type = @unresolvable;`\
> `let noignore : (f: type -> type) = compose(noignore, f);`

With `compose : (f: X -> Y, g: Y -> Z) -> (X -> Z)` implementing function composition. The result is a function of type `type -> type` that's just the composition of `noignore` and `f` (in the original case, therefore, `f` is bound as `mut`).