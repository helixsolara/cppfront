
# Verification with Dafny (`-verify`)

This is part of the helixsolara/cppfront fork. It is new, and the part of Cpp2 it can check is small.

`cppfront -verify file.cpp2` proves, with [Dafny](https://dafny.org) 4.11.0, the functions that opt in, and reports what it can't prove as errors at the Cpp2 lines. It writes `file.dfy` beside the `.cpp`; `-emit-dafny` writes it without running Dafny. Dafny is only run by cppfront: nothing in the program you build depends on it.

Building cppfront with MSVC takes `/bigobj`: `cl /bigobj cppfront.cpp -std:c++20 -EHsc`.

Dafny is found through `-dafny <path>`, else the `CPPFRONT_DAFNY` environment variable, else `PATH`. Any other version of Dafny is refused.

## Opting in

A function is verified when it has a [contract](contracts.md) in the `proof` group anywhere in it, whether a `pre`, a `post`, an `assert` or a loop `invariant`. Every contract in such a function is then proved, whatever its group. Functions that don't opt in are neither translated nor reported.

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

- The contracts, and that each loop ends.
- That no arithmetic overflows or wraps around, unsigned arithmetic included, and that nothing is divided by zero.
- That no value changes when it is implicitly converted to another integer type.

## What is supported

- Namespace-scope functions, without templates, overloads or `throws`, with a body in braces or `= expression;`.
- `bool`, `i8` to `i64`, `u8` to `u64`, `int`, `uint`, `short`, `ushort`, `longlong`, `ulonglong` and `std::size_t`. Not `long`, whose size differs between platforms.
- `in`, `inout` and `out` parameters, and at most one return value, named or not.
- Local variables; `=`, `+=`, `-=`, `*=`, `/=`, `%=`, `++`, `--`; `if`; `while` with `next`; `return`; `assert`.
- The operators `+ - * / %`, `! && ||` and the comparisons, and `old(e)` or `e$` in a `post`.
- Calls of verified or `trusted` functions of the same file, as a whole statement or as the whole of an initializer, assignment or `return`.

Anything else in a function that opts in is an error. Nothing is ever skipped silently.

A [`trusted`](declarations.md) function's contracts are assumed and its body isn't looked at.

## What a proof rests on

- A verified function assumes its preconditions. A caller that isn't verified is held to a `pre<proof>` only by the run-time check in `cpp2::proof`: that check protects nothing if the group has no handler that ends the program.
- `trusted` functions.
- `int` is 32 bits, `longlong` and `std::size_t` are 64, and a byte is 8 bits. Nothing checks this yet.
- Dafny, its solver, and this translation.

## Testing

`regression-tests/run-tests.sh` keeps the `.dfy` of each `pure2-verify-*` test, which needs no Dafny. `regression-tests/run-verify-tests.sh <cppfront>` runs Dafny on them, and is skipped without it.
