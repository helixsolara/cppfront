
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-quantifier.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-quantifier.cpp2"
[[nodiscard]] constexpr auto square(cpp2::impl::in<cpp2::i32> i) -> cpp2::i64;

#line 5 "pure2-verify-quantifier.cpp2"
auto squares_fit(cpp2::impl::in<cpp2::i32> n) -> void;

#line 10 "pure2-verify-quantifier.cpp2"
[[nodiscard]] constexpr auto has_nine() -> bool;

#line 18 "pure2-verify-quantifier.cpp2"
auto in_code(cpp2::impl::in<cpp2::i32> n) -> void;

#line 24 "pure2-verify-quantifier.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-quantifier.cpp2"
[[nodiscard]] constexpr auto square(cpp2::impl::in<cpp2::i32> i) -> cpp2::i64 { 
   if (cpp2::proof.is_active() && !([_0 = 0, _1 = i, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }

#line 3 "pure2-verify-quantifier.cpp2"
return i * i;  }

#line 5 "pure2-verify-quantifier.cpp2"
auto squares_fit(cpp2::impl::in<cpp2::i32> n) -> void

#line 8 "pure2-verify-quantifier.cpp2"
{
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }}

#line 10 "pure2-verify-quantifier.cpp2"
[[nodiscard]] constexpr auto has_nine() -> bool

#line 13 "pure2-verify-quantifier.cpp2"
{

    return true; 
}

#line 18 "pure2-verify-quantifier.cpp2"
auto in_code(cpp2::impl::in<cpp2::i32> n) -> void

{
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 21 "pure2-verify-quantifier.cpp2"
    if (cpp2::cpp2_default.is_active() && !(cpp2::forall(0, n, [](auto const& i) -> decltype(auto) { return cpp2::impl::cmp_greater_eq(square(i),0); })) ) { cpp2::cpp2_default.report_violation(""); }
}

#line 24 "pure2-verify-quantifier.cpp2"
auto main() -> int{
    squares_fit(3);
    in_code(3);
}

