
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-lemma.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-lemma.cpp2"
//  A linear induction: what the solver manages of a non-linear one changes
//  with things as small as the file's line endings
#line 3 "pure2-verify-lemma.cpp2"
[[nodiscard]] constexpr auto count_up(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32;
using total_ret = cpp2::i32;


#line 37 "pure2-verify-lemma.cpp2"
[[nodiscard]] auto total(cpp2::impl::in<cpp2::i32> n) -> total_ret;

#line 47 "pure2-verify-lemma.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-lemma.cpp2"

#line 3 "pure2-verify-lemma.cpp2"
[[nodiscard]] constexpr auto count_up(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32

#line 7 "pure2-verify-lemma.cpp2"
{
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 8 "pure2-verify-lemma.cpp2"
    if (n == 0) {
        return 0; 
    }
    cpp2::i32 smaller {count_up(n - 1)}; 
    if (cpp2::impl::cmp_less_eq(smaller,1998)) {
        return smaller + 2; 
    }
    return smaller; 
}

#line 37 "pure2-verify-lemma.cpp2"
[[nodiscard]] auto total(cpp2::impl::in<cpp2::i32> n) -> total_ret

#line 40 "pure2-verify-lemma.cpp2"
{
    cpp2::i32 r {0};
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }

#line 43 "pure2-verify-lemma.cpp2"
    r = count_up(n);
    return r; 
}

#line 47 "pure2-verify-lemma.cpp2"
auto main() -> int { std::cout << total(10) << "\n";  }

