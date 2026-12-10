# Designing a dependent-typed type checker.
I think I have a good enough grasp on dependent type theory, I think I'm ready to design the typechecker.\
This must be done carefully as to not:
 1. introduce technical baggage later on;
 2. accidentally introduce soundness bugs.

## Recap on judgements.
The 4 judgements in (our flavour of) MLTT are:
 - `G ctx` ~ that `G` is a context.
 - `G :- x : A` ~ that `x` is a term/variable/element of type A within `G`. 
 - `G :- A = B` ~ that `A` and `B` are equal types within the context `G`.
 - `G :- a = b : A` ~ that `a` and `b` are equal elements of type `A` within the context `G`.

Normally a judgement of the form `G :- A type` is also included, which we omit as it can be expressed using the second judgement as `G :- A : type`.

## Basic primitives.
Functions are denoted with `->`; `A -> B` is a function taking a type `A` and returning a type `B`. Said argument can be _bound_ to a variable as `x: A -> B`; one cannot declare a function taking an element of type `x : A` because it is a _judgement_.

Product types are denoted as `,`; `A, B` is the product type of `A` times `B`. The more familiar constructor `struct : A, B -> type` exists too.\
Sum types are denoted as `+`; `A + B` is the sum type of `A` and `B`. `enum : A, B -> type` exists too.

Dependent function (pi) types and dependent pair (sigma) types are represented with the keywords `for`, `exists`, in line with a more logical interpretation of their behaviour. We can encode, for example, the type-theoretic axiom of choice introduced in ch.1 of HoTT as:
>`let ac : (for (x:A) exists (y:B)  R x y) -> (exists (f: A -> B) for (x:A) R x (f x));`

We can also state that a '_forall_' statement can be made into an '_exists_' statement, assuming some function `B : A -> type`, as:
>`let conv : (for (x:A) B(x)) -> (exists (x:A) B(x))`

All statements are scoped in the same way the HoTT book scopes them.

Universes are denoted with the type `type`, which can be thought of as a generic unlabelled `U` in dtt. Universes of specific levels can be obtained using the `std.universe : N -> U` function (NOTE: isn't this impossible? but I'd like for there to be a function returning a _specific_ universe).

The identity type `Id` is denoted as `==`, and judgemental equality with `=`.

Lambda functions are denoted with `lambda` as `lambda(x: A) expr`.

## The typechecking algorithm.
We will initially implement a simple typechecking algorithm and we will make it progressively more complex, until it is able to typecheck arbitrary expressions in the _Theorems_ programming language.

### Just normalising everything and checking if it's convertible.
Typechecking is just checking whether the actual type of something is judgementally equal to the expected type of an operation.\
Judgemental equality is _algorithmically decidable_; using `=` to denote it, `a = b` only when `a:A`, `b:A`, `a ↓ b`.

We propose the following algorithm:
 - Whenever assigning a type to something, we don't normalise it instantly; we mark it as being _non-normalised_.
 - Checking whenever two types are equal is done by comparing them.\
   If one is normalised and the other isn't, we normalise the one that isn't and _mark it as such_.\
   If neither is and the two are _unequal_, we normalise both and compare again.

This way, normalisation (very expensive) is only done when _necessary_ (sort of, we can be a _lot smarter_ in checking whenever two types are equal to avoid pointless normalisations by introducing abstractions wherever it may be necessary etc, but this makes the typechecking algorithm much more complex).