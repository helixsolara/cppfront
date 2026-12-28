
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-quantifier-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-quantifier-broken.cpp2"
[[nodiscard]] constexpr auto square(cpp2::impl::in<cpp2::i32> i) -> cpp2::i64;

#line 5 "pure2-verify-quantifier-broken.cpp2"
auto false_forall(cpp2::impl::in<cpp2::i32> n) -> void;

#line 10 "pure2-verify-quantifier-broken.cpp2"
auto no_trigger(cpp2::impl::in<cpp2::i32> n) -> void;

#line 14 "pure2-verify-quantifier-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-quantifier-broken.cpp2"
[[nodiscard]] constexpr auto square(cpp2::impl::in<cpp2::i32> i) -> cpp2::i64 { 
   if (cpp2::proof.is_active() && !([_0 = 0, _1 = i, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }

#line 3 "pure2-verify-quantifier-broken.cpp2"
return i * i;  }

#line 5 "pure2-verify-quantifier-broken.cpp2"
auto false_forall(cpp2::impl::in<cpp2::i32> n) -> void

#line 8 "pure2-verify-quantifier-broken.cpp2"
{
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }}

#line 10 "pure2-verify-quantifier-broken.cpp2"
auto no_trigger(cpp2::impl::in<cpp2::i32> n) -> void

{}

#line 14 "pure2-verify-quantifier-broken.cpp2"
auto main() -> int{}

