
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-termination-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-termination-broken.cpp2"
[[nodiscard]] auto forever(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32;

#line 7 "pure2-verify-termination-broken.cpp2"
[[nodiscard]] constexpr auto endless(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32;

#line 17 "pure2-verify-termination-broken.cpp2"
[[nodiscard]] auto growing(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32;

#line 28 "pure2-verify-termination-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-termination-broken.cpp2"
[[nodiscard]] auto forever(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32

#line 3 "pure2-verify-termination-broken.cpp2"
{
    return forever(n); 
}

#line 7 "pure2-verify-termination-broken.cpp2"
[[nodiscard]] constexpr auto endless(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32 { 

return endless(n);  }

#line 17 "pure2-verify-termination-broken.cpp2"
[[nodiscard]] auto growing(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32

#line 21 "pure2-verify-termination-broken.cpp2"
{
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 100]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 22 "pure2-verify-termination-broken.cpp2"
    if (cpp2::impl::cmp_less(n,100)) {
        return growing(n + 1); 
    }
    return n; 
}

#line 28 "pure2-verify-termination-broken.cpp2"
auto main() -> int{}

