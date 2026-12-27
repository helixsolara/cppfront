
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-broken.cpp2"
//  Each function here translates, and -verify must fail to prove each

#line 3 "pure2-verify-broken.cpp2"
[[nodiscard]] auto overflow(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32;

[[nodiscard]] auto int_min(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32;
using wrong_ret = cpp2::i32;


#line 7 "pure2-verify-broken.cpp2"
[[nodiscard]] auto wrong(cpp2::impl::in<cpp2::i32> a) -> wrong_ret;

#line 12 "pure2-verify-broken.cpp2"
[[nodiscard]] auto negative(cpp2::impl::in<cpp2::i32> i) -> cpp2::u64;

[[nodiscard]] auto loops(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32;

#line 22 "pure2-verify-broken.cpp2"
auto needs(cpp2::impl::in<cpp2::i32> x) -> void;
auto use() -> void;

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-broken.cpp2"

#line 3 "pure2-verify-broken.cpp2"
[[nodiscard]] auto overflow(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32 { return a + b;  }

#line 5 "pure2-verify-broken.cpp2"
[[nodiscard]] auto int_min(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32 { 
                                                                        if (cpp2::proof.is_active() && !(b != 0) ) { cpp2::proof.report_violation(""); }return a / CPP2_ASSERT_NOT_ZERO(CPP2_TYPEOF(a),b);  }

#line 7 "pure2-verify-broken.cpp2"
[[nodiscard]] auto wrong(cpp2::impl::in<cpp2::i32> a) -> wrong_ret
{
        cpp2::impl::deferred_init<cpp2::i32> r;
#line 9 "pure2-verify-broken.cpp2"
    r.construct(0);
return std::move(r.value()); }

#line 12 "pure2-verify-broken.cpp2"
[[nodiscard]] auto negative(cpp2::impl::in<cpp2::i32> i) -> cpp2::u64 { return i;  }

#line 14 "pure2-verify-broken.cpp2"
[[nodiscard]] auto loops(cpp2::impl::in<cpp2::i32> n) -> cpp2::i32{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_greater_eq(n,0)) ) { cpp2::proof.report_violation(""); }
#line 15 "pure2-verify-broken.cpp2"
    cpp2::i32 i {0}; 
    while( cpp2::impl::cmp_less_eq(i,n) ) 

    {++i; }
    return i; 
}

#line 22 "pure2-verify-broken.cpp2"
auto needs(cpp2::impl::in<cpp2::i32> x) -> void{
                                                        if (cpp2::proof.is_active() && !(cpp2::impl::cmp_greater(x,0)) ) { cpp2::proof.report_violation(""); }}
#line 23 "pure2-verify-broken.cpp2"
auto use() -> void{needs(0); }

#line 25 "pure2-verify-broken.cpp2"
auto main() -> int{}

