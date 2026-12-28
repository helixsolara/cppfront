
# Verification with Dafny (`-verify`)

This is part of the helixsolara/cppfront fork. It is new, and the part of Cpp2 it can check is small.

`cppfront -verify file.cpp2` proves, with [Dafny](https://dafny.org) 4.11.0, the functions that opt in, and reports what it can't prove as errors at the Cpp2 lines. It writes `file.dfy` beside the `.cpp`; `-emit-dafny` writes it without running Dafny. Dafny is only run by cppfront: nothing in the program you build depends on it.

Building cppfront with MSVC takes `/bigobj`: `cl /bigobj cppfront.cpp -std:c++20 -EHsc`.

Dafny is found through `-dafny <path>`, else the `CPPFRONT_DAFNY` environment variable, else `PATH`. Any other version of Dafny is refused.

## Opting in

A function is verified when it has a [contract](contracts.md) in the `proof` group anywhere in it, whether a `pre`, a `post`, an `assert` or a loop `invariant`. Every contract in such a function is then proved, whatever its group. A [`ghost`](declarations.md#ghost-trusted) function is always verified, and a `==` function also when verified code calls it. Other functions that don't opt in are neither translated nor reported.

```cpp2
count: (n: i32) -> (i: i32 = 0)
    pre<proof>(n >= 0)
    post<proof>(i == n)
= {
    while i < n next i++
        invariant<proof>(0 <= i && i <= n)
        decreases(n - i)
    { }
}
```

## What is proved

- The contracts, and that each loop and each recursion ends. Dafny works out most termination measures itself; where it can't, write `decreases(a, b)` on the function or loop.
- That no arithmetic overflows or wraps around, unsigned arithmetic included, and that nothing is divided by zero.
- That no value changes when it is implicitly converted to another integer type.

## What is supported

- Namespace-scope functions and [members of types](#types), without templates, overloads or `throws`, with a body in braces or `= expression;`.
- `bool`, `char`, `i8` to `i64`, `u8` to `u64`, `int`, `uint`, `short`, `ushort`, `longlong`, `ulonglong`, `std::size_t` and the `std::int8_t` to `std::uint64_t` aliases. Not `long`, whose size differs between platforms.
- The [library types](#library-types) below.
- Namespace constants of those integer types, `char` or `bool`, written `name: type == value;`.
- `in`, `inout` and `out` parameters, and at most one return value, named or not.
- Local variables; `=`, `+=`, `-=`, `*=`, `/=`, `%=`, `++`, `--`; `if`; `while` with `next`, and `break` and `continue` without a label; `return`; `assert`.
- The operators `+ - * / %`, `! && ||` and the comparisons, `old(e)` or `e$` in a `post`, the [bit operations](#bit-operations) and `cpp2::unchecked_narrow` to an unsigned type.
- Calls of verified or `trusted` functions of the same file. A call of a function that isn't `==` is a whole statement, or the whole of an initializer, assignment or `return`.

Anything else in a function that opts in is an error. Nothing is ever skipped silently.

A [`trusted`](declarations.md) function's contracts are assumed and its body isn't looked at.

## Library types

The verifier has its own models of these, and knows only these members of them. Anything else, iterators and range `for` included, is an error.

| Type | What can be done with it |
|---|---|
| `char` | literals, comparisons, arithmetic as the `int` it promotes to, `std::bit_cast` to and from `u8` |
| `std::string_view` | from a literal or another view, `size`, `empty`, `[i]`, `substr`, `==`, `!=` |
| `std::string` | `()`, from a literal, `std::string(x)`, `size`, `empty`, `[i]`, `==`, `!=`, `push_back`, `+=` |
| `std::vector<T>` | `()`, `size`, `empty`, `[i]`, `push_back` |
| `std::optional<T>` | from a `T` or `std::nullopt`, `has_value`, `value` |
| `std::expected<T,E>` | from a `T` or a `std::unexpected`, `has_value`, `value`, `error` |

`[i]`, `value()`, `error()` and `substr` past the end are refused unless proved not to happen, whether C++ would throw or be undefined. An element can be read but not assigned.

So that what a proof says of a value stays true:

- A view can be an `in` parameter or a local made from another view or a literal. It can't be a result, sit inside a vector, optional or expected, or be made from a local `std::string`. A `std::string` can be passed where an `in` view is wanted.
- A variable passed `inout` or `out` can't also appear in an argument that is passed by reference or viewed.
- `push_back` and `+=` are only for code that runs, not ghost code or `==` functions.

## Bit operations

`& | ^ << >>` and the postfix `~` work on unsigned values of 32 or 64 bits. The verifier reasons about numbers, not bits, so what is known of the result depends on the right side:

- `x >> n` and `x << n`, with `n` a literal smaller than the width, are a division and a multiplication; a left shift must be proved not to lose bits.
- `x & mask`, with a literal mask of all ones below some bit, is a remainder.
- Anything else is only known to be in range.

## Types

Verified code can use `@enum` types and types of its own with data members and member functions. A type opts in with an `invariant<proof>` or a proof contract in any member; then all its members are verified. A value is just its data members, so there are no references to reason about.

```cpp2
cursor: type = {
    at:   i32 = 0;
    size: i32 = 0;

    invariant<proof>(0 <= at && at <= size);

    public step: (inout this)
        post<proof>(true)
    = {
        if at < size {
            at++;
        }
    }
}
```

- **The invariant** holds for every value of the type. It is proved when one is made, when a member that changes `this` returns, and when `this` is passed on; a member can break it in between. A type with an invariant has no `public` data.
- **Members** take `this` or `inout this`, or are static. A `==` member can be called in expressions and contracts. Any other call of a member is a whole statement, or the whole of an initializer, assignment or `return`.
- **Constructors:** one `operator=: (out this, ...)` whose body only assigns data members, and `(out this, that) = { }`.
- **In a loop** of a member that changes `this`, the invariant isn't known unless the loop says it, and a loop invariant can't use `x$`: keep a value on entry in a `ghost` local.
- **A `trusted` member** of any type is assumed: its contracts, and the invariant, hold without its body being looked at. It is how code the verifier can't read, such as `std::format`, is called.
- **`double`** can be a data member or a parameter, kept and passed on; nothing is known of its value, and `0.0` is the only literal.
- **Not yet:** bases, templates, nested types, metafunctions other than `@enum`, ghost data members, comparing values of a type, and passing `this` on.

## Pure functions

A `==` function is one expression to the verifier, so contracts and other expressions can call it. Its body is `== expression;`, or braces holding only local declarations, `assert`, lemma calls, `if` and `return`, with a `return` on every path. It takes `in` parameters only and has one unnamed result. A `pre` or `post` that calls its own function must be in the `proof` group, since it would otherwise recurse as the program runs.

```cpp2
sum: (n: i32) -> i64
    pre<proof>(0 <= n <= 1000)
    post<proof>(0 <= sum(n) <= 1000 * n)
    decreases(n)
== {
    if n == 0 {
        return 0;
    }
    return n + sum(n - 1);
}
```

## Ghost code and lemmas

[Ghost](declarations.md#ghost-trusted) parameters, locals, assignments and functions exist for the proof and are left out of the C++. A `ghost` function that isn't `==` and has no result is a lemma: it is proved once, and calling it gives the caller its postconditions. An induction is a lemma that calls itself.

```cpp2
ghost tri: (n: i32) -> i64
    pre<proof>(0 <= n <= 1000)
== n * (n + 1) / 2;

ghost sum_is_tri: (n: i32)
    pre<proof>(0 <= n <= 1000)
    post<proof>(sum(n) == tri(n))
    decreases(n)
= {
    if n > 0 {
        sum_is_tri(n - 1);
    }
}
```

Ghost code can't call a function that isn't `==` or a lemma.

## Quantifiers

`cpp2::forall(lo, hi, :(i) = condition)` and `cpp2::exists(...)` range over the integers from `lo` up to but not including `hi`. In a proof contract they are only proved; anywhere else they run as loops. Inside the lambda, `x$` is the value `x` has now, not on entry.

The condition needs something for the solver to work from, usually a call of a function of the bound name, or it is refused as having no trigger. To prove an `exists`, mention the witness first: `assert<proof>(square(3) == 9);`.

## What a proof rests on

- A verified function assumes its preconditions. A caller that isn't verified is held to a `pre<proof>` only by the run-time check in `cpp2::proof`: that check protects nothing if the group has no handler that ends the program.
- `trusted` functions, lemmas among them: each is an axiom, and a wrong one proves anything.
- The library models in `source/dafny_models.h`: that no string or vector is longer than `PTRDIFF_MAX`, and what the members do.
- That no run runs out of memory: a proof says nothing about one where `push_back` or `+=` throws.
- That callers that aren't verified don't pass one object both to be changed and to be read in the same call.
- `int` is 32 bits, `longlong` and `std::size_t` are 64, and a byte is 8 bits. Nothing checks this yet.
- Dafny, its solver, and this translation.

A proof the solver only just finds may stop being found after a change that means nothing, such as the line endings of the generated file. This has happened with induction over non-linear arithmetic; prefer linear facts, or prove such a step as a lemma of its own.

## Testing

`regression-tests/run-tests.sh` keeps the `.dfy` of each `pure2-verify-*` test, which needs no Dafny. `regression-tests/run-verify-tests.sh <cppfront>` runs Dafny on them, and is skipped without it.
