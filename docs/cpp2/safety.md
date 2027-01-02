
# Safety and unchecked code

Cpp2 aims to be safe by default, usually entirely at compile time, and when needed at run time.

When Cpp2 rejects unsafe code (e.g., signed/unsigned comparison) or ensuring safety can require run-time checks (e.g., subscripts bounds checks), you can opt out as needed in two ways:

- at a specific place in your code, using `unchecked_*` functions (these are in namespace `cpp2::`, but can be used unqualified from Cpp2 code)
- for a whole source file, using `-no-*-checks` switches

Nearly always, you should opt out at a specific place in your code where you are confident the result is okay, and if there is a run-time check you have measured that the performance difference matters such as in a hot loop.


### <a id="mixed-sign-comparison"></a> Integer mixed-sign `<`, `<=`, `>`, and `>=` (compile-time enforced)

Comparing signed and unsigned integer values directly using `<`, `<=`, `>`, or `>=` can give wrong results, and so such comparisons are rejected at compile time.

To disable this check at a specific place in your code, use the appropriate `unchecked_cmp_*` function instead of the operator notation: `unchecked_cmp_less`, `unchecked_cmp_less_eq`,`unchecked_cmp_greater`, or `unchecked_cmp_greater_eq`.

For example:

``` cpp title="Integer comparisons" hl_lines="7"
main: () = {
    x: i32 = 42;
    y: u32 = 43;

    if x < y { }                            // unsafe, therefore error by default

    if unchecked_cmp_less(x,y) { }          // ok, explicit "trust me" opt-out
}
```

To disable these checks for the entire source file, you can use cppfront's `-no-comparison-checks` switch:

``` bash title="Disable prevention of mixed-sign integer comparisons" hl_lines="3"
cppfront myfile.cpp2                        # mixed-sign int comparisons banned

cppfront myfile.cpp2 -no-comparison-checks  # mixed-sign int comparisons allowed
```


### <a id="division-by-zero"></a> Division by zero (run-time checked)

Dividing integers by zero is undefined behavior, and is rejected at run time by checking the denominator is nonzero.

To disable this check at a specific place in your code, use `unchecked_div`. For example:

``` cpp title="Division by zero" hl_lines="7"
main: () = {
    x := 42;
    y := 0;

    z := x/y;                               // unsafe, therefore run-time checked

    w := unchecked_div(x,y)                 // ok, explicit "trust me" opt-out
}
```

To disable these checks for the entire source file, you can use cppfront's `-no-div-zero-checks` switch:

``` bash title="Disable prevention of division by zero" hl_lines="3"
cppfront myfile.cpp2                        # division by zero checked

cppfront myfile.cpp2 -no-div-zero-checks    # division by zero not checked
```


### <a id="null-dereference"></a> Null dereference (run-time checked)

Dereferencing a null pointer is undefined behavior, and is rejected at run time by checking the pointer is not null.

To disable this check at a specific place in your code, use `unchecked_dereference`. For example:

``` cpp title="Null dereference" hl_lines="6"
main: () = {
    p: *int = cpp1_func();                  // could be initialized to null

    p* = 42;                                // unsafe, therefore run-time checked

    unchecked_dereference(p) = 42;          // ok, explicit "trust me" opt-out
}
```

To disable these checks for the entire source file, you can use cppfront's `-no-null-checks` switch:

``` bash title="Disable prevention of null deference" hl_lines="3"
cppfront myfile.cpp2                        # null dereferences checked

cppfront myfile.cpp2 -no-null-checks        # null dereferences not checked
```


### <a id="subscript-bounds"></a> Subscript bounds (run-time checked)

Accessing an out of bounds subscript is undefined behavior, and is rejected at run time by checking the subscript is in bounds. For an expression `a[b]` where

- `a` is contiguous and supports `std::size(a)`, and
- `b` is an integral value

the cppfront compiler injects a check that **`0 <= b < std::size(a)`** before the call to `a[b]`.

To disable this check at a specific place in your code, use `unchecked_subscript`. For example:

``` cpp title="Subscript bounds" hl_lines="12 13"
main: () = {
    v: std::vector = ( 1, 2, 3, 4, 5 );
    s: std::span   = v;

    idx := calc_index(s);

    v[idx] += 42;                           // unsafe, therefore run-time checked
    s[idx] += 84;                           // unsafe, therefore run-time checked

    // manually hoist the check and do it myself
    if (0 ..< v.size()).contains(idx) {
        unchecked_subscript(v,idx) += 42;   // ok, explicit "trust me" opt-out
        unchecked_subscript(s,idx) += 84;   // ok, explicit "trust me" opt-out
    }
}
```

To disable these checks for the entire source file, you can use cppfront's `-no-subscript-checks` switch:

``` bash title="Disable prevention of out-of-bounds subscripts" hl_lines="3"
cppfront myfile.cpp2                        # subscript bounds checked

cppfront myfile.cpp2 -no-subscript-checks   # subscript bounds not checked
```



### <a id="return-local-address"></a> Returning a local's address (compile-time enforced)

`return x&;` is refused where `x` is destroyed as the function returns: a local
that isn't `static`, a `copy` parameter, or an `in` or `move` parameter that is
held by value.

``` cpp
first: () -> *int = {
    x := 1;
    return x&;      // error: 'x' is destroyed when the function returns
}
```

An `inout` or `in_ref` parameter, a `static` local, a global and a member are
fine, as is an `in` parameter too large to pass by value. Where only the C++
compiler knows whether `x` is a reference, cppfront writes a `static_assert`.

Only the address as the whole result is checked. A pointer stored first
(`p := x&; return p;`), a member's or an element's address (`x.m&`, `x[0]&`),
a returned view and a captured `x&$` aren't.

### <a id="use-after-move"></a> Use after `move` (compile-time enforced)

After `move x`, where `x` is a local or parameter of the function, using `x`
is refused until it is given a new value.

``` cpp
take(move x);
x.size();           // error: 'x' is used after it was moved from
x = "again";
x.size();           // fine
```

A new value is `x = ...`, passing `out x`, `x.clear()`, `x.reset()`,
`x.assign(...)`, `x.emplace(...)`, `x&` (something may fill it through the
pointer), or declaring `x` again, as each turn of a loop does.

`cpp2::unchecked_moved_from(x)` looks at what the move left:

``` cpp
if cpp2::unchecked_moved_from(x) == nullptr { }
```

**Only a value moved on every path is reported**, so that `if a { f(move x); }
if !a { g(x); }` stays valid. Also not reported: a move through a reference or
pointer, a move inside the function called, the right side of `&&` or `||`, a
branch of `inspect`, and `move x.y`. A function that refills a moved `x` through
an `inout` parameter **is** reported: take it as `out`.

### <a id="mutable-globals"></a> Mutable globals (compile-time enforced)

Every thread can reach a namespace-scope object, so it must be `const`, be
[shareable](#sendable) (`std::atomic`, a mutex, `std::once_flag`, a type that
locks), or be marked. The C++ compiler checks, since cppfront has no types.

``` cpp
limit: const int = 10;                  // fine
hits:  std::atomic<int> = 0;            // fine
total: int = 0;                         // error: changed by several threads
names: cpp2::unchecked_shared<std::vector<std::string>> = ();  // on your word
```

A type whose globals are safe for a reason the compiler can't see says so, and
derived types inherit it:

``` cpp
registrar: @polymorphic_base type = {
    public cpp2_unchecked_global: type == std::true_type;
}
```

**This breaks existing code with a plain mutable global**: make it `const`, make
it atomic, or wrap it in `cpp2::unchecked_shared`.

Not checked: a `static` local, a `const` pointer to something that changes, a
`mutable` member, a global declared in Cpp1, and an object named `_`.

## <a id="sendable"></a> What may cross threads: sendable and shareable

This is part of the helixsolara/cppfront fork. It follows Rust's `Send` and `Sync`.

A value is **sendable** if it may go to another thread, and a type is **shareable** if several threads may reach one object of it. `cpp2::is_sendable_v<T>` and `cpp2::is_shareable_v<T>` say which, as do the concepts `cpp2::sendable` and `cpp2::shareable`. They are plain Cpp1 templates in `cpp2util.h`.

A type says what it is with a member alias, which a derived type inherits:

``` cpp title="Marking a type"
thread_bound: @struct type = { cpp2_sendable: type == std::false_type; }
```

`cpp2_sendable` and `cpp2_shareable` are `std::true_type`, `std::false_type` or `cpp2::send_if<Ts...>`, which is yes when every `Ts` is sendable. For a type that can't have the alias, specialize `cpp2::send_rule<T>` with a static `value`.

A type that says nothing is **sendable**, except:

| Type | Sendable |
|---|---|
| pointer (other than a function pointer), reference | no |
| `std::string_view`, `std::span`, `std::reference_wrapper` | no: they don't own what they show |
| `std::function`, `std::move_only_function`, `std::coroutine_handle` | no: what they hold is hidden |
| `std::shared_ptr<T>`, `std::weak_ptr<T>` | when `T` is shareable |
| containers, `optional`, `variant`, `pair`, `tuple`, `expected`, `unique_ptr`, arrays | when what they hold is |

A type that says nothing is **not shareable**, except a `const T` whose `T` is sendable, atomics, mutexes, condition variables, semaphores, latches and stop sources. `mutable` members behind a `const` aren't seen.

### Work run on another thread

C++ can't see what a closure captured, so work must be shown to be sendable: `cpp2::is_sendable_work_v<F>` is true for a function pointer, a closure or function object that holds nothing, and a type marked `cpp2_sendable`, which a [function expression with captures](functions.md#send) is when everything it captures is sendable. `cpp2::shows_sendable_work<F>()` gives the same answer for a `static_assert`, and also stops the build at the capture that may not go, naming it.

### Saying so yourself

`cpp2::unchecked_send(x)` wraps a value, or a piece of work, as sendable without checking, and `cpp2::unchecked_shared<T>` does the same for a value several threads reach.

These checks look at types. They don't see a pointer kept from before a value was sent.
