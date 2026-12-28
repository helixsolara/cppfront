
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-lemma.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-lemma.cpp2"
[[nodiscard]] constexpr auto sum(cpp2::impl::in<cpp2::i32> n) -> cpp2::i64;
using total_ret = cpp2::i64;


#line 31 "pure2-verify-lemma.cpp2"
[[nodiscard]] auto total(cpp2::impl::in<cpp2::i32> n) -> total_ret;

#line 41 "pure2-verify-lemma.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-lemma.cpp2"
[[nodiscard]] constexpr auto sum(cpp2::impl::in<cpp2::i32> n) -> cpp2::i64

#line 5 "pure2-verify-lemma.cpp2"
{
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 6 "pure2-verify-lemma.cpp2"
    if (n == 0) {
        return 0; 
    }
    return n + sum(n - 1); 
}

#line 31 "pure2-verify-lemma.cpp2"
[[nodiscard]] auto total(cpp2::impl::in<cpp2::i32> n) -> total_ret

#line 34 "pure2-verify-lemma.cpp2"
{
    cpp2::i64 r {0};
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }

#line 37 "pure2-verify-lemma.cpp2"
    r = sum(n);
    return r; 
}

#line 41 "pure2-verify-lemma.cpp2"
auto main() -> int { std::cout << total(10) << "\n";  }

