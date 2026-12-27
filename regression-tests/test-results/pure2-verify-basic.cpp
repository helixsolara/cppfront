
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-basic.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-basic.cpp2"
//  Functions that Dafny proves with -verify

#line 3 "pure2-verify-basic.cpp2"
[[nodiscard]] auto add(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32;
using half_ret = cpp2::i32;


#line 8 "pure2-verify-basic.cpp2"
[[nodiscard]] auto half(cpp2::impl::in<cpp2::i32> a) -> half_ret;
using count_ret = cpp2::i32;


#line 10 "pure2-verify-basic.cpp2"
[[nodiscard]] auto count(cpp2::impl::in<cpp2::i32> n) -> count_ret;

#line 20 "pure2-verify-basic.cpp2"
auto bump(cpp2::i32& x) -> void;

[[nodiscard]] auto caller() -> cpp2::i32;

#line 30 "pure2-verify-basic.cpp2"
[[nodiscard]] auto narrow(cpp2::impl::in<cpp2::u8> x, cpp2::impl::in<std::size_t> y) -> std::size_t;
using max_ret = cpp2::i32;


#line 38 "pure2-verify-basic.cpp2"
[[nodiscard]] auto max(cpp2::impl::in<cpp2::i32> method, cpp2::impl::in<cpp2::i32> seq) -> max_ret;

#line 42 "pure2-verify-basic.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-basic.cpp2"

#line 3 "pure2-verify-basic.cpp2"
[[nodiscard]] auto add(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32 { 
  if (cpp2::proof.is_active() && !(cpp2::impl::cmp_greater_eq(a,0) && cpp2::impl::cmp_greater_eq(b,0) && cpp2::impl::cmp_less_eq(a,1000) && cpp2::impl::cmp_less_eq(b,1000)) ) { cpp2::proof.report_violation(""); }

#line 6 "pure2-verify-basic.cpp2"
return a + b;  }

#line 8 "pure2-verify-basic.cpp2"
[[nodiscard]] auto half(cpp2::impl::in<cpp2::i32> a) -> half_ret{
                                                           cpp2::impl::deferred_init<cpp2::i32> r; r.construct(a / CPP2_ASSERT_NOT_ZERO_LITERAL(CPP2_TYPEOF(a),2));
#line 9 "pure2-verify-basic.cpp2"
return std::move(r.value()); }
#line 10 "pure2-verify-basic.cpp2"
[[nodiscard]] auto count(cpp2::impl::in<cpp2::i32> n) -> count_ret

#line 13 "pure2-verify-basic.cpp2"
{
    cpp2::i32 i {0};
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_greater_eq(n,0)) ) { cpp2::proof.report_violation(""); }
#line 14 "pure2-verify-basic.cpp2"
    for( ; cpp2::impl::cmp_less(i,n); ++i ) 

#line 17 "pure2-verify-basic.cpp2"
    {}return i; 
}

#line 20 "pure2-verify-basic.cpp2"
auto bump(cpp2::i32& x) -> void{
                                                                          if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less(x,100)) ) { cpp2::proof.report_violation(""); }x += 1; }

#line 22 "pure2-verify-basic.cpp2"
[[nodiscard]] auto caller() -> cpp2::i32{
    cpp2::i32 v {5}; 
    bump(v);
    auto v2 {add(cpp2::move(v), 2)}; 

    return v2; 
}

#line 30 "pure2-verify-basic.cpp2"
[[nodiscard]] auto narrow(cpp2::impl::in<cpp2::u8> x, cpp2::impl::in<std::size_t> y) -> std::size_t

#line 33 "pure2-verify-basic.cpp2"
{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less(x,200u) && cpp2::impl::cmp_less(y,1000u)) ) { cpp2::proof.report_violation(""); }
#line 34 "pure2-verify-basic.cpp2"
    cpp2::u32 z {x + 1u}; 
    return y + cpp2::move(z) + 4u; 
}

#line 38 "pure2-verify-basic.cpp2"
[[nodiscard]] auto max(cpp2::impl::in<cpp2::i32> method, cpp2::impl::in<cpp2::i32> seq) -> max_ret{
        cpp2::impl::deferred_init<cpp2::i32> nat;
#line 39 "pure2-verify-basic.cpp2"
    if (cpp2::impl::cmp_greater_eq(method,seq)) {nat.construct(method); }else {nat.construct(seq); }
return std::move(nat.value()); }

#line 42 "pure2-verify-basic.cpp2"
auto main() -> int{std::cout << "" + cpp2::to_string(add(1, 2)) + " " + cpp2::to_string(count(3)) + " " + cpp2::to_string(caller()) + "\n"; }

