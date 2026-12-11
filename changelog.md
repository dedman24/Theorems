### Changelog 2026/12/11.
 - added `===` as equality type.
 - added `TH_ERROR__TYPE_UNARY`, `TH_ERROR__TYPE_BINARY`.
 - added groundwork for operator overloading, full type checking.
 - added `th_error_report__str_type`, `th_error_report__str_type_2`.

### pending changes.
 - arrays.
 - support for `for`, `exists` in types.
 - stricter type compatibility algorithm.

> `BEGIN snca;`

I was thinking that I should make the symbols representing the equality type and the equality operator distinct.\
For example, if we keep the equality operator as `==` and we make the equality type `===`... but I fear that this is just going to make it more confusing.
> `let eq : true == true === true = refl;`

Not that anyone's actually going to write stuff like this.\
Perhaps make it smth like `=` and make assignment `:=`?
> `let eq : true == true = true := refl;`

idk I'm too used to `=` just being assignment.

> `END snca;`

### Current errors:
 - all strings & characters lead to errors.
 - path stuff in interpreter doesn't work, for most errors no path is printed.
 - hex, octal, binary values do not work.
 - no leading 0 making values octal.
 - `th_type_str_construct` may be inaccurate in reporting what the actual type is.
 - `th_value_decode` and our handling of floats is broken (kind of, not yet but will be once we add more stuff).
 - `th_string_add` is severely broken due to our semplification of the basic types. handle it :///.

### Things to add (in no particular order):
 - structs, unions, enums.
 - function polymorphism.
 - working include stuff with `include` operator.
 - more ops (arithmetic & non).
 - looping constructs.
