
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-jump.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-jump.cpp2"

using count_odd_ret = cpp2::i32;
[[nodiscard]] auto count_odd(cpp2::impl::in<cpp2::i32> n) -> count_odd_ret;
using find_first_ret = cpp2::i32;


#line 17 "pure2-verify-jump.cpp2"
[[nodiscard]] auto find_first(cpp2::impl::in<cpp2::i32> limit) -> find_first_ret;

#line 33 "pure2-verify-jump.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-jump.cpp2"
[[nodiscard]] auto count_odd(cpp2::impl::in<cpp2::i32> n) -> count_odd_ret

#line 4 "pure2-verify-jump.cpp2"
{
    cpp2::i32 r {0};
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 100]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 5 "pure2-verify-jump.cpp2"
    cpp2::i32 i {0}; 
    for( ; cpp2::impl::cmp_less(i,n); ++i ) 

    {
        if (i % CPP2_ASSERT_NOT_ZERO_LITERAL(CPP2_TYPEOF(i),2) == 0) {
            continue;
        }
        ++r;
    }
    return r; 
}

#line 17 "pure2-verify-jump.cpp2"
[[nodiscard]] auto find_first(cpp2::impl::in<cpp2::i32> limit) -> find_first_ret

#line 20 "pure2-verify-jump.cpp2"
{
    cpp2::i32 r {0};
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_greater(limit,3)) ) { cpp2::proof.report_violation(""); }
#line 21 "pure2-verify-jump.cpp2"
    while( true ) 

#line 24 "pure2-verify-jump.cpp2"
    {
        if (r == 3) {
            break;
        }
        ++r;
    }
    return r; 
}

#line 33 "pure2-verify-jump.cpp2"
auto main() -> int { std::cout << count_odd(10) << " " << find_first(9) << "\n";  }

