
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-pure-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-pure-broken.cpp2"
[[nodiscard]] constexpr auto twice(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;

#line 3 "pure2-verify-pure-broken.cpp2"
[[nodiscard]] constexpr auto half(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;

#line 7 "pure2-verify-pure-broken.cpp2"
[[nodiscard]] constexpr auto positive(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;

#line 11 "pure2-verify-pure-broken.cpp2"
[[nodiscard]] auto use(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;

#line 17 "pure2-verify-pure-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-pure-broken.cpp2"
[[nodiscard]] constexpr auto twice(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32 { return x * 2;  }

#line 3 "pure2-verify-pure-broken.cpp2"
[[nodiscard]] constexpr auto half(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32 { 

return x / CPP2_ASSERT_NOT_ZERO_LITERAL(CPP2_TYPEOF(x),2);  }

#line 7 "pure2-verify-pure-broken.cpp2"
[[nodiscard]] constexpr auto positive(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32 { 
   if (cpp2::proof.is_active() && !(cpp2::impl::cmp_greater(x,0)) ) { cpp2::proof.report_violation(""); }

#line 9 "pure2-verify-pure-broken.cpp2"
return x;  }

#line 11 "pure2-verify-pure-broken.cpp2"
[[nodiscard]] auto use(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32

{
    return positive(x) + twice(x); 
}

#line 17 "pure2-verify-pure-broken.cpp2"
auto main() -> int{}

