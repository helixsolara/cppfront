
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-pure.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-pure.cpp2"
[[nodiscard]] constexpr auto half(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;

#line 5 "pure2-verify-pure.cpp2"
[[nodiscard]] constexpr auto larger(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32;

#line 14 "pure2-verify-pure.cpp2"
[[nodiscard]] constexpr auto sum(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32;
using use_ret = cpp2::i32;


#line 26 "pure2-verify-pure.cpp2"
[[nodiscard]] auto use(cpp2::impl::in<cpp2::i32> x) -> use_ret;

#line 34 "pure2-verify-pure.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-pure.cpp2"
[[nodiscard]] constexpr auto half(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32 { 

#line 3 "pure2-verify-pure.cpp2"
return x / CPP2_ASSERT_NOT_ZERO_LITERAL(CPP2_TYPEOF(x),2);  }

#line 5 "pure2-verify-pure.cpp2"
[[nodiscard]] constexpr auto larger(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32

{
    if (cpp2::impl::cmp_greater(a,b)) {
        return a; 
    }
    return b; 
}

#line 14 "pure2-verify-pure.cpp2"
[[nodiscard]] constexpr auto sum(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32

#line 18 "pure2-verify-pure.cpp2"
{
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 19 "pure2-verify-pure.cpp2"
    if (n == 0) {
        return 0; 
    }
    cpp2::i32 smaller {sum(n - 1)}; 
    return n + cpp2::move(smaller); 
}

#line 26 "pure2-verify-pure.cpp2"
[[nodiscard]] auto use(cpp2::impl::in<cpp2::i32> x) -> use_ret

#line 29 "pure2-verify-pure.cpp2"
{
    cpp2::i32 r {0};
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = x, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 30 "pure2-verify-pure.cpp2"
    r = larger(half(x), sum(x));
    return r; 
}

#line 34 "pure2-verify-pure.cpp2"
auto main() -> int { std::cout << use(10) << "\n";  }

