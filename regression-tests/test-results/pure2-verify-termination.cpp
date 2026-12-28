
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-termination.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-termination.cpp2"
[[nodiscard]] auto count(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32;

#line 12 "pure2-verify-termination.cpp2"
[[nodiscard]] constexpr auto is_even(cpp2::impl::in<cpp2::i32> n) -> bool;

#line 22 "pure2-verify-termination.cpp2"
[[nodiscard]] constexpr auto is_odd(cpp2::impl::in<cpp2::i32> n) -> bool;

#line 32 "pure2-verify-termination.cpp2"
auto ackermann_shape(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> void;

#line 45 "pure2-verify-termination.cpp2"
[[nodiscard]] auto use() -> bool;

#line 49 "pure2-verify-termination.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-termination.cpp2"
[[nodiscard]] auto count(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32

#line 5 "pure2-verify-termination.cpp2"
{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less_eq(0,n)) ) { cpp2::proof.report_violation(""); }
#line 6 "pure2-verify-termination.cpp2"
    if (n == 0) {
        return 0; 
    }
    return count(n - 1); 
}

#line 12 "pure2-verify-termination.cpp2"
[[nodiscard]] constexpr auto is_even(cpp2::impl::in<cpp2::i32> n) -> bool

#line 15 "pure2-verify-termination.cpp2"
{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less_eq(0,n)) ) { cpp2::proof.report_violation(""); }
#line 16 "pure2-verify-termination.cpp2"
    if (n == 0) {
        return true; 
    }
    return is_odd(n - 1); 
}

#line 22 "pure2-verify-termination.cpp2"
[[nodiscard]] constexpr auto is_odd(cpp2::impl::in<cpp2::i32> n) -> bool

#line 25 "pure2-verify-termination.cpp2"
{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less_eq(0,n)) ) { cpp2::proof.report_violation(""); }
#line 26 "pure2-verify-termination.cpp2"
    if (n == 0) {
        return false; 
    }
    return is_even(n - 1); 
}

#line 32 "pure2-verify-termination.cpp2"
auto ackermann_shape(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> void

#line 36 "pure2-verify-termination.cpp2"
{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less_eq(0,a) && [_0 = 0, _1 = b, _2 = 10]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 37 "pure2-verify-termination.cpp2"
    if (cpp2::impl::cmp_greater(b,0)) {
        ackermann_shape(a, b - 1);
    }
    else {if (cpp2::impl::cmp_greater(a,0)) {
        ackermann_shape(a - 1, 10);
    }}
}

#line 45 "pure2-verify-termination.cpp2"
[[nodiscard]] auto use() -> bool { 

return is_even(4);  }

#line 49 "pure2-verify-termination.cpp2"
auto main() -> int { std::cout << count(3) << " " << use() << "\n";  }

