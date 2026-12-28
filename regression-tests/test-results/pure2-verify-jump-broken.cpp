
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-jump-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-jump-broken.cpp2"

using skips_ret = cpp2::i32;
[[nodiscard]] auto skips(cpp2::impl::in<cpp2::i32> n) -> skips_ret;

#line 17 "pure2-verify-jump-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-jump-broken.cpp2"
[[nodiscard]] auto skips(cpp2::impl::in<cpp2::i32> n) -> skips_ret

#line 4 "pure2-verify-jump-broken.cpp2"
{
    cpp2::i32 r {0};
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 100]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 5 "pure2-verify-jump-broken.cpp2"
    cpp2::i32 i {0}; 
    for( ; cpp2::impl::cmp_less(i,n); ++i ) 

    {
        if (i == 5) {
            continue;
        }
        ++r;
    }
    return r; 
}

#line 17 "pure2-verify-jump-broken.cpp2"
auto main() -> int{}

