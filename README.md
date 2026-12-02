# Theorems.
_Theorems_ is a simple dependent-typed programming language with no runtime. It is meant to be a reasonable combination of dependent typing and imperative languages; it tries to offer the _best of both worlds_.

## Building.
To build th, one just has to execute `./build/buildall.sh th`, which handles everything. I didn't use traditional build systems because I don't know how to use them (_cba to learn lol_) & a shell script works just fine.

## Usage.
To compile a program, one writes `th [options] file.th`. All output is written to stdout, save for errors which are written to stderr.

The following mutually exclusive options can be used:
 * `help` ~ prints help string to stdout.
 * `version` ~ prints current version & copyright info to stdout.
 * `check` ~ type-checks code.
 * `repl` ~ starts command-line REPL, useful for debugging programs.
 * `convert` ~ converts program from th to C.

If none of these options are explicited, all code is type-checked & compiled.

## Syntax.
**Functions** are written as `let foo: (src: s_t) -> d_t;`. If multiple return types are specified, they are written as a tuple and separated by commas.\
**Theorems** are written the exact same way. Check out `examples/naturals.th` to see how one can prove addition over natural numbers is commutative in Theorems.\
I tried to give th similar expressiveness as other dependent-typed theorem provers like Rocq or Lean. I consider it successful in this regard, athough more work is needed to ensure it can prove _all kinds of theorems_.

Theorems is **imperative**. This was done to make code faster.

## Why Theorems.
Theorems is a low-level systems programming language that supports dependent typing. It allows one to prove something far stronger than safety: _correctness_. One can prove arbitrary theorems about functions (such that certain operations or states are never valid), and their correctness is enforced by the compiler. Only the _theorem statement_ needs to be checked to ensure it proves what it should, and the actual contents of the theorem can be ignored.\
Another programming language that supports dependent typing, not built for _formal verification of mathematical theorems_ like LEAN, Rocq or Agda is _Idris_. I'd use Idris but it has a heavy runtime and it's garbage collected; I also don't really like them coming out with Idris 2, since it means my programs might _one day break_; if I were to start programming now, I'd have to rewrite them once Idris 3 comes around; this is also why I like to code in C (C99 to be specific) since it'll be supported a hundred years from now.\
I want something that will compile forever, something that can be used for osdev, in drivers or in embedded environments. These could _heavily benefit_ from theorem proving.

### Example use-case: embedded programming.
Suppose one wanted to interact with a vendor-specific embedded library; these are often statically linked blobs of _unknown origin_ and _unknown correctness_. The vendor bindings would just be functions like `let foo : ... -> ...;`. Herein lies the issue: one cannot prove complex theorems other than those implied by the types of the vendor-specific functions. How can program correctness be therefore demonstrated?\
It is up to the vendor to supply theorems about the functions they provide, to augment and aide verification.

## Disclaimer
'Theorems' is a _hobbyist project_ I started to learn more about compilers, that I work on whenever I have time. I may make it seem something really cool and professionally developed in `meta/`, but it really _isn't_. It may _never even be finished_, so please get your hopes up.